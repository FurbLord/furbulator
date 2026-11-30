#include "furby/amf_audio.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <fstream>

extern "C" {
#include "defs.h"  // third_party/g7221/common
void decoder(Bit_Obj*, Rand_Obj*, Word16, Word16*, Word16*, Word16*, Word16*, Word16);
void rmlt_coefs_to_samples(Word16*, Word16*, Word16*, Word16, Word16);
void encoder(Word16, Word16, Word16*, Word16, Word16*);
Word16 samples_to_rmlt_coefs(const Word16*, Word16*, Word16*, Word16);
}

namespace furby::amf {

static uint32_t u32(const std::vector<uint8_t>& d, size_t o) {
  return o + 4 <= d.size() ? uint32_t(d[o] | d[o + 1] << 8 | d[o + 2] << 16 | uint32_t(d[o + 3]) << 24) : 0;
}

std::vector<Clip> scan(const std::vector<uint8_t>& d) {
  std::vector<Clip> out;
  size_t at = u32(d, 4);
  while (at + 6 <= d.size()) {
    const uint32_t len = u32(d, at);
    const unsigned rate = d[at + 4] | d[at + 5] << 8;
    if (rate != kRate || len < 2 || (len - 2) % kFrameBytes || at + 4 + len > d.size()) break;
    Clip c;
    c.offset = uint32_t(at);
    c.frames = (len - 2) / kFrameBytes;
    out.push_back(c);
    at += 4 + len;
  }
  return out;
}

int clip_at(const std::vector<Clip>& clips, uint32_t off) {
  auto it = std::upper_bound(clips.begin(), clips.end(), off, [](uint32_t o, const Clip& c) { return o < c.offset; });
  if (it == clips.begin()) return -1;
  --it;
  return off < it->data() + it->bytes() ? int(it - clips.begin()) : -1;
}

std::vector<int16_t> decode(const uint8_t* p, size_t n) {
  std::vector<int16_t> out(n * kFrameSamples);
  Bit_Obj bo;
  Rand_Obj ro = {1, 1, 1, 1};
  Word16 mlt[DCT_LENGTH], old_mlt[DCT_LENGTH] = {0}, old_s[DCT_LENGTH] = {0}, words[20];
  Word16 mag = 0, old_mag = 0;
  for (size_t f = 0; f < n; ++f, p += kFrameBytes) {
    for (int w = 0; w < 20; ++w) words[w] = Word16(p[2 * w] | p[2 * w + 1] << 8);
    bo.code_word_ptr = words;
    bo.current_word = words[0];
    bo.code_bit_count = 0;
    bo.number_of_bits_left = 320;
    decoder(&bo, &ro, NUMBER_OF_REGIONS, mlt, &mag, &old_mag, old_mlt, 0);
    rmlt_coefs_to_samples(mlt, old_s, out.data() + f * kFrameSamples, DCT_LENGTH, mag);
  }
  return out;
}

std::vector<uint8_t> encode(const std::vector<int16_t>& pcm, size_t n) {
  std::vector<uint8_t> out(n * kFrameBytes);
  std::vector<Word16> in((n + 1) * kFrameSamples, 0);
  std::copy_n(pcm.begin(), std::min(pcm.size(), in.size()), in.begin());
  Word16 old_in[DCT_LENGTH] = {0}, coefs[DCT_LENGTH], words[20];
  // Frame f of the decoder's output reconstructs encoder input frame f - 1, so encode from frame 1 of
  // a stream that starts one frame early: prime with input frame 0, then emit frames 1..n.
  samples_to_rmlt_coefs(in.data(), old_in, coefs, DCT_LENGTH);
  for (size_t f = 0; f < n; ++f) {
    const Word16 sh = samples_to_rmlt_coefs(in.data() + (f + 1) * kFrameSamples, old_in, coefs, DCT_LENGTH);
    encoder(320, NUMBER_OF_REGIONS, coefs, sh, words);
    for (int w = 0; w < 20; ++w) {
      out[f * kFrameBytes + 2 * w] = uint8_t(uint16_t(words[w]));
      out[f * kFrameBytes + 2 * w + 1] = uint8_t(uint16_t(words[w]) >> 8);
    }
  }
  return out;
}

std::vector<int16_t> resample(const std::vector<float>& in, unsigned from, unsigned to) {
  std::vector<int16_t> out;
  if (!from || !to || in.empty()) return out;
  const double ratio = double(to) / from, cutoff = std::min(1.0, ratio);  // low-pass at the lower Nyquist
  const int half = 16;                                                 // taps per side (at the output rate)
  const size_t n = size_t(std::floor(in.size() * ratio));
  out.resize(n);
  const double pi = 3.14159265358979323846;
  for (size_t i = 0; i < n; ++i) {
    const double centre = i / ratio;
    const int lo = int(std::floor(centre - half / cutoff)), hi = int(std::ceil(centre + half / cutoff));
    double acc = 0, wsum = 0;
    for (int k = lo; k <= hi; ++k) {
      if (k < 0 || size_t(k) >= in.size()) continue;
      const double x = (k - centre) * cutoff;
      const double sinc = std::abs(x) < 1e-9 ? 1.0 : std::sin(pi * x) / (pi * x);
      const double win = 0.5 + 0.5 * std::cos(pi * std::clamp(x / half, -1.0, 1.0));  // Hann
      acc += in[size_t(k)] * sinc * win;
      wsum += sinc * win;
    }
    const double v = wsum != 0 ? acc / wsum : 0;
    out[i] = int16_t(std::clamp(std::lround(v * 32767.0), -32768L, 32767L));
  }
  return out;
}

bool read_wav(const std::string& path, std::vector<int16_t>* pcm, std::string* err, unsigned* src_rate) {
  std::ifstream f(path, std::ios::binary);
  if (!f) return *err = "can't open " + path, false;
  std::vector<uint8_t> d((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
  if (d.size() < 12 || std::memcmp(d.data(), "RIFF", 4) || std::memcmp(d.data() + 8, "WAVE", 4))
    return *err = "not a WAV file", false;
  unsigned fmt = 0, ch = 0, rate = 0, bits = 0;
  const uint8_t* data = nullptr;
  size_t data_n = 0;
  for (size_t o = 12; o + 8 <= d.size();) {
    const uint32_t sz = u32(d, o + 4);
    const size_t body = o + 8, avail = std::min<size_t>(sz, d.size() - body);
    if (!std::memcmp(d.data() + o, "fmt ", 4) && avail >= 16) {
      fmt = d[body] | d[body + 1] << 8;
      ch = d[body + 2] | d[body + 3] << 8;
      rate = u32(d, body + 4);
      bits = d[body + 14] | d[body + 15] << 8;
      if (fmt == 0xFFFE && avail >= 26) fmt = d[body + 24] | d[body + 25] << 8;  // WAVE_FORMAT_EXTENSIBLE
    } else if (!std::memcmp(d.data() + o, "data", 4)) {
      data = d.data() + body;
      data_n = avail;
    }
    o = body + sz + (sz & 1);
  }
  if (!data || !ch || !rate) return *err = "WAV has no fmt/data", false;
  const bool is_float = fmt == 3 && bits == 32, is_pcm = fmt == 1 && (bits == 8 || bits == 16 || bits == 24 || bits == 32);
  if (!is_float && !is_pcm) return *err = "unsupported WAV encoding (use PCM 8/16/24/32-bit or float32)", false;
  const unsigned bps = bits / 8;
  const size_t frames = data_n / (bps * ch);
  std::vector<float> mono(frames);
  for (size_t i = 0; i < frames; ++i) {
    double s = 0;
    for (unsigned c = 0; c < ch; ++c) {
      const uint8_t* p = data + (i * ch + c) * bps;
      double v;
      if (is_float) {
        float fv;
        std::memcpy(&fv, p, 4);
        v = fv;
      } else if (bits == 8) {
        v = (p[0] - 128) / 128.0;
      } else if (bits == 16) {
        v = int16_t(p[0] | p[1] << 8) / 32768.0;
      } else if (bits == 24) {
        v = int32_t(uint32_t(p[0] << 8 | p[1] << 16 | uint32_t(p[2]) << 24)) / 2147483648.0;
      } else {
        v = int32_t(uint32_t(p[0] | p[1] << 8 | p[2] << 16 | uint32_t(p[3]) << 24)) / 2147483648.0;
      }
      s += v;
    }
    mono[i] = float(s / ch);
  }
  if (src_rate) *src_rate = rate;
  *pcm = resample(mono, rate, kRate);
  return true;
}

bool write_wav(const std::string& path, const std::vector<int16_t>& pcm, unsigned rate, std::string* err) {
  std::ofstream f(path, std::ios::binary);
  if (!f) return *err = "can't write " + path, false;
  auto le32 = [&](uint32_t v) { const uint8_t b[4] = {uint8_t(v), uint8_t(v >> 8), uint8_t(v >> 16), uint8_t(v >> 24)}; f.write(reinterpret_cast<const char*>(b), 4); };
  auto le16 = [&](uint16_t v) { const uint8_t b[2] = {uint8_t(v), uint8_t(v >> 8)}; f.write(reinterpret_cast<const char*>(b), 2); };
  const uint32_t bytes = uint32_t(pcm.size() * 2);
  f.write("RIFF", 4); le32(36 + bytes); f.write("WAVEfmt ", 8); le32(16);
  le16(1); le16(1); le32(rate); le32(rate * 2); le16(2); le16(16);
  f.write("data", 4); le32(bytes);
  for (int16_t s : pcm) le16(uint16_t(s));
  return bool(f) || (*err = "write failed: " + path, false);
}

}  // namespace furby::amf
