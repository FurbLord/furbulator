// fun_glitch.h - controlled glitch effects for furbulator's Fun menu: the look and sound of the static
// glitch while the toy keeps working normally.
//
// Visual: the real visual static is 3 KB blocks from elsewhere on the flash landing in the eye's cel
// buffers (bonus/static-glitch.md §6.3): other characters' eye art gives the scrambled tiles, compressed
// audio drawn as pixels gives the noise. FunGlitch::visual() writes exactly that kind of data, taken from
// the real flash files, into the cel buffers in SDRAM (0x64DB70 / 0x65A170 + slot * 0x600, slots 1-16).
// Those buffers are display data only: the firmware draws from them and never reads them back for its
// logic, so it carries on normally, and its next cel load replaces what was written.
//
// NAND corrupter: XORs a contiguous stretch of a file's data (any file, eye art or audio), chosen at
// random, with random bytes, directly in the emulated flash image. Only the pages' data areas are touched,
// never the spare areas holding the FTL's block tags, so the flash still maps correctly: files just hold
// damaged bytes, which the firmware reads the next time it loads them. This one is persistent: it
// survives a reboot that keeps the NAND (undo_nand() puts the last one back; a fresh-NAND reboot clears all).
//
// Firmware corrupter: XORs a contiguous stretch of the running firmware image (GameCode at 0x050000,
// in memory the CPU executes from) with random values: in the code (functions up to about 0x093000:
// crashes, CPU traps, odd behaviour), in the data after it (tables, strings, scripts: strange animations
// and sounds, less often a crash) or anywhere. Immediate, and not persistent: a reboot reloads the image
// from the boot flash; undo_firmware() puts the last one back if the CPU hasn't trapped.
//
// Audio: effects on the emulated DAC's output, so the firmware's speech decoder is never touched:
//   Crackle    clicks (short decaying impulses) and bursts of filtered "radio" static
//   Garble     constant, not in bursts: every sample value mangled (sample-and-hold, bit flips scaled
//              to the signal so silence stays silent, bit-crush), all deeper with the level
//   JunkDecode a corrupted codec stream, the real glitch's kind of sound: in 80-400 ms windows, mostly while
//              the Furby talks, the output is G.722.1-encoded 20 ms at a time, bits are flipped in the
//              current frame (0.2% to 4% by the harshness setting, which also sets how often its header
//              word is scrambled; the level sets how often and how long) and it is decoded again,
//              loudness-matched to what was said, so the words come out garbled rather than muffled.
//              Sometimes a "wrong clip" moment: flash data that isn't audio (misaligned clips, eye art)
//              decoded instead, also loudness-matched. Measured: plain junk decodes 18-22 dB quieter and
//              darker than speech, which is why it isn't simply cross-faded in. Adds 20 ms of delay.
#pragma once

#include <algorithm>
#include <cctype>
#include <deque>
#include <cmath>
#include <cstdlib>
#include <cstdint>
#include <cstdio>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include "furby/amf_audio.h"
#include "furby/fat32.h"
#include "furby/gp_ftl.h"
#include "furby/machine.h"

namespace furby::fun {

class FunGlitch {
 public:
  enum VisualMode { Off, Static, Tiles, Mixed };
  enum AudioMode { AudioOff, Crackle, Garble, JunkDecode, AudioAll };
  int visual_mode = Off, audio_mode = AudioOff;
  int visual_level = 4, audio_level = 4;  // 1..10
  int junk_harshness = 4;                  // 1..10: how damaged JunkDecode's frames are (bit errors, headers)

  // Called once per GUI frame with the emulated time; writes into the cel buffers ~10 times a second.
  void visual(FurbyMachine& m) {
    if (visual_mode == Off || m.powered_off()) return;
    if (!indexed_) index(m);
    if (m.seconds() < next_) return;
    next_ = m.seconds() + 0.1;
    std::uniform_int_distribution<int> pct(0, 99);
    const int chance = visual_level * 7;  // % of buffers hit per tick
    for (uint32_t base : {0x64DB70u, 0x65A170u})
      for (uint32_t slot = 1; slot <= 16; ++slot) {
        if (pct(rng_) >= chance) continue;
        const bool tiles = visual_mode == Tiles || (visual_mode == Mixed && (rng_() & 1));
        const auto& src = tiles && !art_.empty() ? art_ : audio_;
        if (src.empty()) continue;
        write_chunk(m, src, base + slot * 0x600);
      }
  }

  // Keeps a pool of decoded junk audio for JunkDecode (call once per GUI frame; cheap when the pool is full).
  void prepare(FurbyMachine& m) {
    if (!(audio_mode == JunkDecode || audio_mode == AudioAll) || m.powered_off()) return;
    if (!indexed_) index(m);
    if (pool_.size() - std::min(pool_.size(), size_t(pool_pos_)) > amf::kRate) return;  // over 1 s left
    std::vector<int16_t> fresh;
    for (int chunk = 0; chunk < 4; ++chunk) {  // 4 x 25 frames = 2 s
      const bool voice = !audio_.empty() && (art_.empty() || (rng_() & 1));
      const auto& pages = voice ? audio_ : art_;
      if (pages.empty()) break;
      const uint8_t* pg = m.nand.image() + size_t(pages[rng_() % pages.size()]) * NandTc58bvg0s3::kPageSize;
      const size_t skew = voice ? 1 + rng_() % (amf::kFrameBytes - 1) : 0;  // misaligned real audio
      auto pcm = amf::decode(pg + skew, 25);
      fresh.insert(fresh.end(), pcm.begin(), pcm.end());
    }
    if (pool_pos_ < pool_.size()) fresh.insert(fresh.begin(), pool_.begin() + long(pool_pos_), pool_.end());
    pool_ = std::move(fresh);
    pool_pos_ = 0;
  }

  // Called on each block of DAC output (interleaved stereo, 16-bit) before it goes to the sound card.
  void audio(std::vector<int16_t>& s, int rate) {
    if (audio_mode == AudioOff || s.empty() || rate <= 0) return;
    const double lv = audio_level / 10.0;
    const bool crackle = audio_mode == Crackle || audio_mode == AudioAll;
    const bool garble = audio_mode == Garble || audio_mode == AudioAll;
    const bool junk = audio_mode == JunkDecode || audio_mode == AudioAll;  // wrong-clip moments need the pool
    std::uniform_real_distribution<double> u(0, 1);
    const int fade = std::max(8, rate / 500);  // 2 ms cross-fades
    if (junk && std::abs(rate - int(amf::kRate)) < 400) codec_corrupt(s, lv);
    else if (!delay_.empty()) delay_.clear(), fifo_.clear();
    const size_t frames = s.size() / 2;
    for (size_t i = 0; i < frames; ++i) {
      double l = s[2 * i], r = s[2 * i + 1];
      if (garble) {
        // Continuous: every sample's value is mangled, nothing comes in bursts.
        // Sample-and-hold: values held for 1-4 samples (with a little jitter): a lo-fi, aliased sound.
        if (--hold_left_ <= 0) {
          hold_left_ = 1 + int(lv * 2.5) + int(u(rng_) * (1 + lv * 1.5));
          held_l_ = l;
          held_r_ = r;
        }
        l = held_l_;
        r = held_r_;
        // Bit flips scaled to the signal: a random bit below the sample's own top bit, so loud sounds get
        // roughed up and silence stays silent.
        auto flip = [&](double v) {
          const int x = int(v), mag = std::abs(x);
          if (mag < 64 || u(rng_) >= 0.04 + 0.5 * lv) return v;
          int top = 0;
          while ((mag >> (top + 1)) != 0) ++top;
          const int lowest = std::max(0, top - 2 - int(lv * 4));
          const int bit = lowest + int(u(rng_) * (top - lowest + 1));
          return double(x ^ (1 << bit));
        };
        l = flip(l);
        r = flip(r);
        // Bit-crush: down to ~4 bits at level 10.
        const double q = double(1 << std::clamp(2 + int(lv * 10), 2, 12));
        l = std::round(l / q) * q;
        r = std::round(r / q) * q;
      }
      if (crackle) {
        if (u(rng_) < lv * 40.0 / rate) click_ = ((rng_() & 1) ? 1 : -1) * (8000 + 18000 * u(rng_)) * std::sqrt(lv);
        l += click_;
        r += click_;
        click_ *= -0.78;  // a short ringing tick, not a flat spike
        if (static_left_ == 0 && u(rng_) < lv * 1.5 / rate) static_total_ = static_left_ = int(rate * (0.01 + 0.06 * u(rng_)));
        if (static_left_ > 0) {
          lp_ += ((u(rng_) * 2 - 1) - lp_) * 0.35;  // filtered: hiss rather than white noise
          const double e = std::min(1.0, std::min(double(static_total_ - static_left_), double(static_left_)) / (fade * 2.0));
          l += lp_ * 14000 * lv * e;
          r += lp_ * 14000 * lv * e;
          --static_left_;
        }
      }
      s[2 * i] = int16_t(std::clamp(int(l), -32768, 32767));
      s[2 * i + 1] = int16_t(std::clamp(int(r), -32768, 32767));
    }
  }

  enum NandTarget { AnyFile, EyeArt, AudioFiles };
  // Corrupts `length` bytes in one file of the target kind; returns what was done (or why not).
  std::string corrupt_nand(FurbyMachine& m, size_t length, int target) {
    if (!indexed_) index(m);
    const auto& list = target == EyeArt ? art_ : target == AudioFiles ? audio_ : all_;
    const auto& names = target == EyeArt ? art_file_ : target == AudioFiles ? audio_file_ : all_file_;
    if (list.empty()) return "no files of that kind on the flash";
    length = std::max<size_t>(1, length);
    size_t i = rng_() % list.size();
    const uint16_t file = names[i];
    // start inside the page, then walk this file's pages in order; stop at the file's end
    size_t in_page = rng_() % NandTc58bvg0s3::kMain, done = 0;
    uint8_t* img = m.nand.image();
    NandEdit edit;
    edit.what = file_names_[file];
    while (done < length && i < list.size() && names[i] == file) {
      const size_t base = size_t(list[i]) * NandTc58bvg0s3::kPageSize;
      for (; in_page < NandTc58bvg0s3::kMain && done < length; ++in_page, ++done) {
        edit.bytes.push_back({uint32_t(base + in_page), img[base + in_page]});
        img[base + in_page] ^= uint8_t(1 + rng_() % 255);  // never 0: every byte really changes
      }
      in_page = 0;
      ++i;
    }
    undo_.push_back(std::move(edit));
    char b[300];
    std::snprintf(b, sizeof b, "corrupted %zu bytes of %s on the flash (data area only)", done, undo_.back().what.c_str());
    return b;
  }
  // Puts the last corruption back. Returns what was undone, or "" if there was nothing.
  std::string undo_nand(FurbyMachine& m) {
    if (undo_.empty()) return "";
    uint8_t* img = m.nand.image();
    for (const auto& [off, orig] : undo_.back().bytes) img[off] = orig;
    char b[300];
    std::snprintf(b, sizeof b, "restored %zu bytes of %s", undo_.back().bytes.size(), undo_.back().what.c_str());
    undo_.pop_back();
    return b;
  }
  size_t nand_edits() const { return undo_.size(); }

  enum FwRegion { FwAnywhere, FwCode, FwData };
  static constexpr uint32_t kFwBase = 0x050000, kFwCodeEnd = 0x093000;  // code ends about here (last function 0x091F80)
  std::string corrupt_firmware(FurbyMachine& m, size_t length_bytes, int region) {
    const uint32_t words_total = m.spi_synth_bytes ? uint32_t(m.spi_synth_bytes / 2) : 0x6FEF7u;  // stock: 458,487
    const uint32_t end = kFwBase + words_total;
    uint32_t lo = kFwBase + 0x20, hi = end;  // skip the boot header
    if (region == FwCode) hi = std::min(hi, kFwCodeEnd);
    if (region == FwData) lo = std::min(kFwCodeEnd, hi - 1);
    if (hi <= lo) return "the firmware image is too small";
    const uint32_t words = uint32_t(std::max<size_t>(1, (length_bytes + 1) / 2));
    const uint32_t start = lo + uint32_t(rng_() % (hi - lo));
    auto& bus = m.soc.bus();
    FwEdit edit;
    edit.start = start;
    for (uint32_t a = start; a < hi && a < start + words; ++a) {
      const uint16_t old = bus.cpu_read(a);
      edit.words.push_back({a, old});
      bus.cpu_write(a, uint16_t(old ^ uint16_t(1 + rng_() % 0xFFFF)));  // never 0: every word changes
    }
    m.request_sync();
    fw_undo_.push_back(edit);
    char b[200];
    std::snprintf(b, sizeof b, "corrupted %zu words of the running firmware at %06X-%06X (%s)", edit.words.size(), start,
                  start + uint32_t(edit.words.size()) - 1, start < kFwCodeEnd ? "code" : "data");
    return b;
  }
  std::string undo_firmware(FurbyMachine& m) {
    if (fw_undo_.empty()) return "";
    auto& bus = m.soc.bus();
    for (const auto& [a, old] : fw_undo_.back().words) bus.cpu_write(a, old);
    char b[160];
    std::snprintf(b, sizeof b, "restored %zu firmware words at %06X", fw_undo_.back().words.size(), fw_undo_.back().start);
    fw_undo_.pop_back();
    return b;
  }
  size_t firmware_edits() const { return fw_undo_.size(); }
  void forget_firmware_edits() { fw_undo_.clear(); }  // after any reboot: the image was reloaded
  void forget_nand_edits() { undo_.clear(); }  // after a fresh-NAND reboot: nothing left to undo

  // Number of eye-art and audio pages found on the flash (0 before the first use or without a NAND).
  size_t art_pages() const { return art_.size(); }
  size_t audio_pages() const { return audio_.size(); }
  void reindex() { indexed_ = false; }

 private:

  // JunkDecode, frame by frame (320 samples = 20 ms at 16 kHz), with one frame of delay.
  void codec_corrupt(std::vector<int16_t>& s, double lv) {
    std::uniform_real_distribution<double> u(0, 1);
    const size_t n = s.size() / 2;
    for (size_t i = 0; i < n; ++i) fifo_.push_back(int16_t((int(s[2 * i]) + int(s[2 * i + 1])) / 2));
    if (delay_.empty()) delay_.assign(amf::kFrameSamples, 0);  // one frame of latency while the mode is on
    while (fifo_.size() >= amf::kFrameSamples) {
      std::vector<int16_t> cur(fifo_.begin(), fifo_.begin() + amf::kFrameSamples);
      fifo_.erase(fifo_.begin(), fifo_.begin() + amf::kFrameSamples);
      double e = 0;
      for (int16_t x : cur) e += double(x) * x;
      const double rms_in = std::sqrt(e / cur.size());
      fenv_ += (rms_in - fenv_) * 0.3;
      if (junk_frames_ == 0 && u(rng_) < lv * (fenv_ > 500 ? 0.09 : 0.006)) {
        junk_frames_ = 4 + int(u(rng_) * 16 * (0.5 + lv / 2));
        wrong_clip_ = !pool_.empty() && u(rng_) < 0.12 + 0.2 * lv;
      }
      std::vector<int16_t> outf = cur;
      if (junk_frames_ > 0) {
        --junk_frames_;
        std::vector<int16_t> g;
        if (wrong_clip_) {  // another clip entirely: flash data that isn't audio, decoded
          for (unsigned k = 0; k < amf::kFrameSamples; ++k) {
            g.push_back(pool_[size_t(pool_pos_)]);
            pool_pos_ += 1;
            if (pool_pos_ >= pool_.size()) pool_pos_ = 0;
          }
        } else {  // this clip with bit errors: encode prev + current, corrupt, decode, keep the current frame
          std::vector<int16_t> two(prev_);
          two.insert(two.end(), cur.begin(), cur.end());
          auto bits = amf::encode(two, 2);
          const int h = std::clamp(junk_harshness, 1, 10);
          // Bit errors in the current frame only: errors in the previous (context) frame spill over through
          // the codec's overlap and make the decoder mute the result. Measured on Base.AMF speech: similarity
          // to the clean words 0.86 at 0.2% errors, 0.54 at 1%, ~0.45 from 3% up; loudness stays the same.
          const double p = 0.002 * std::pow(20.0, (h - 1) / 9.0);  // 0.2% (harshness 1) .. 4% (harshness 10)
          for (size_t k = amf::kFrameBytes; k < bits.size(); ++k)
            for (int bit = 0; bit < 8; ++bit)
              if (u(rng_) < p) bits[k] ^= uint8_t(1 << bit);
          if (u(rng_) < 0.04 * h) bits[amf::kFrameBytes] ^= uint8_t(rng_()), bits[amf::kFrameBytes + 1] ^= uint8_t(rng_());
          auto dec = amf::decode(bits.data(), 2);
          g.assign(dec.begin() + amf::kFrameSamples, dec.end());
        }
        double eg = 0;
        for (int16_t x : g) eg += double(x) * x;
        const double rms_g = std::sqrt(eg / g.size()) + 1;
        const double target = std::max(rms_in, wrong_clip_ ? fenv_ : 0.0) * (0.9 + 0.4 * lv);
        const double gain = std::clamp(target / rms_g, 0.2, 40.0);
        for (unsigned k = 0; k < amf::kFrameSamples; ++k) {
          // 2 ms fades at the window's edges so the switch itself doesn't click
          const double w = std::min(1.0, std::min(double(k), double(amf::kFrameSamples - 1 - k)) / 32.0);
          const double edge = (first_junk_ && k < 32) || (junk_frames_ == 0 && k >= amf::kFrameSamples - 32) ? w : 1.0;
          outf[k] = int16_t(std::clamp(int(cur[k] * (1 - edge) + g[k] * gain * edge), -32768, 32767));
        }
        first_junk_ = false;
      } else {
        first_junk_ = true;
      }
      prev_ = cur;
      delay_.insert(delay_.end(), outf.begin(), outf.end());
    }
    // emit exactly as many samples as came in (the delay line keeps one frame back)
    for (size_t i = 0; i < n; ++i) {
      const int16_t x = delay_.front();
      delay_.pop_front();
      s[2 * i] = s[2 * i + 1] = x;
    }
  }

  // Physical flash pages of every .CEL (art) and .AMF (audio) file, through the FTL and the FAT volume.
  void index(FurbyMachine& m) {
    indexed_ = true;
    art_.clear();
    audio_.clear();
    all_.clear();
    art_file_.clear();
    audio_file_.clear();
    all_file_.clear();
    file_names_.clear();
    std::vector<int32_t> page_map;
    const auto vol = GpFtl::rebuild(m.nand.image(), NandTc58bvg0s3::kImageSize, nullptr, nullptr, &page_map);
    Fat32 fat;
    std::string e;
    if (vol.empty() || !fat.open(&vol, &e)) return;
    std::vector<std::string> dirs = {"/"};
    while (!dirs.empty()) {
      const std::string d = dirs.back();
      dirs.pop_back();
      std::vector<Fat32::Entry> ents;
      if (!fat.list(d, &ents, &e)) continue;
      for (const auto& en : ents) {
        const std::string path = (d == "/" ? "/" : d + "/") + en.name;
        if (en.dir) {
          dirs.push_back(path);
          continue;
        }
        std::string up = en.name;
        for (auto& c : up) c = char(std::toupper(static_cast<unsigned char>(c)));
        const bool cel = up.size() > 4 && up.compare(up.size() - 4, 4, ".CEL") == 0;
        const bool amf = up.size() > 4 && up.compare(up.size() - 4, 4, ".AMF") == 0;
        std::vector<uint64_t> offs;
        uint32_t size = 0;
        if (!fat.extents(path, &offs, &size, &e)) continue;
        const uint16_t id = uint16_t(file_names_.size());
        file_names_.push_back(path);
        for (uint64_t o : offs) {  // one cluster (one 512-byte sector) each; keep whole flash pages
          const uint64_t vp = o / NandTc58bvg0s3::kMain;
          if (o % NandTc58bvg0s3::kMain || vp >= page_map.size() || page_map[vp] < 0) continue;
          const uint32_t pp = uint32_t(page_map[vp]);
          all_.push_back(pp);
          all_file_.push_back(id);
          if (cel) art_.push_back(pp), art_file_.push_back(id);
          if (amf) audio_.push_back(pp), audio_file_.push_back(id);
        }
      }
    }
  }

  // 3 KB (one cel) from 1.5 consecutive pages of the chosen kind, into a cel buffer.
  void write_chunk(FurbyMachine& m, const std::vector<uint32_t>& pages, uint32_t dst) {
    const size_t i = rng_() % pages.size();
    const uint8_t* a = m.nand.image() + size_t(pages[i]) * NandTc58bvg0s3::kPageSize;
    const uint8_t* b = m.nand.image() + size_t(pages[(i + 1) % pages.size()]) * NandTc58bvg0s3::kPageSize;
    auto& bus = m.soc.bus();
    for (uint32_t k = 0; k < 1536; ++k) {
      const uint32_t o = 2 * k;
      const uint8_t* p = o < 2048 ? a + o : b + (o - 2048);
      bus.write(dst + k, uint16_t(p[0] | p[1] << 8));
    }
  }

  std::mt19937 rng_{0xF00D};
  bool indexed_ = false;
  std::vector<uint32_t> art_, audio_, all_;  // physical pages, in file order
  std::vector<uint16_t> art_file_, audio_file_, all_file_;  // which file each page belongs to
  std::vector<std::string> file_names_;
  struct NandEdit {
    std::string what;
    std::vector<std::pair<uint32_t, uint8_t>> bytes;  // image offset, original value
  };
  std::vector<NandEdit> undo_;
  struct FwEdit {
    uint32_t start = 0;
    std::vector<std::pair<uint32_t, uint16_t>> words;  // address, original value
  };
  std::vector<FwEdit> fw_undo_;
  double next_ = 0;
  int static_left_ = 0, static_total_ = 1, hold_left_ = 0;
  double held_l_ = 0, held_r_ = 0;
  double click_ = 0, lp_ = 0, pool_pos_ = 0;
  std::vector<int16_t> pool_;  // decoded junk audio at 16 kHz
  std::deque<int16_t> fifo_, delay_;
  std::vector<int16_t> prev_ = std::vector<int16_t>(amf::kFrameSamples, 0);
  int junk_frames_ = 0;
  bool wrong_clip_ = false, first_junk_ = true;
  double fenv_ = 0;
};

}  // namespace furby::fun
