// Furby Connect speech/sound clips (.AMF files) and their codec.
//
// An .AMF is a u32 offset table (entry 1 onward point at clips; entry 0 points at a second index whose
// layout differs between files) followed by chained clips:
//   [u32 len][u16 16000][(len - 2) / 40 frames of 40 bytes]
// Each frame is 20 little-endian 16-bit words of G.722.1 at 16 kHz, 16 kbit/s (20 ms, 320 samples).
// GeneralPlus calls the format "A1800". Decoding with the ITU reference (third_party/g7221) matches the
// emulated firmware's own decoder (Base.AMF clip 1509: correlation 1.0000, residual 0.25%).
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace furby::amf {

constexpr unsigned kRate = 16000, kFrameSamples = 320, kFrameBytes = 40;

struct Clip {
  uint32_t offset = 0;  // byte offset of the [u32 len] header in the file
  uint32_t frames = 0;
  uint32_t data() const { return offset + 6; }  // first frame
  uint32_t bytes() const { return frames * kFrameBytes; }
  double seconds() const { return frames * 0.02; }
};

// Walks the clip chain from table entry 1. Stops at the first word that is not a clip header.
std::vector<Clip> scan(const std::vector<uint8_t>& amf);
// Index of the clip holding byte offset off (header or frames), or -1.
int clip_at(const std::vector<Clip>& clips, uint32_t off);

// frames: n * 40 bytes. Output: n * 320 samples.
std::vector<int16_t> decode(const uint8_t* frames, size_t n);
// Encodes exactly n frames from pcm (16 kHz mono; shorter input is padded with silence, longer is cut).
// The input is advanced by the codec's one-frame delay, so decode(encode(x)) lines up with x.
std::vector<uint8_t> encode(const std::vector<int16_t>& pcm, size_t n);

// WAV: reads PCM 8/16/24/32-bit or float32, any channel count (mixed to mono), any rate (resampled to
// 16 kHz with a windowed-sinc filter). Writes 16-bit mono.
bool read_wav(const std::string& path, std::vector<int16_t>* pcm16k, std::string* err, unsigned* src_rate = nullptr);
bool write_wav(const std::string& path, const std::vector<int16_t>& pcm, unsigned rate, std::string* err);
std::vector<int16_t> resample(const std::vector<float>& in, unsigned from, unsigned to);

}  // namespace furby::amf
