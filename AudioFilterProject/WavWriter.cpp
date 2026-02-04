#include "WavWriter.h"
#include <fstream>
#include <cstdint>

static constexpr uint16_t WAV_FORMAT_PCM = 1;
static constexpr uint16_t CHANNELS = 1;
static constexpr uint16_t BITS_PER_SAMPLE = 16;

static void write_u16_le(std::ofstream& out, uint16_t v) {
    char b[2];
    b[0] = static_cast<char>(v & 0xFF);
    b[1] = static_cast<char>((v >> 8) & 0xFF);
    out.write(b, 2);
}

static void write_u32_le(std::ofstream& out, uint32_t v) {
    char b[4];
    b[0] = static_cast<char>(v & 0xFF);
    b[1] = static_cast<char>((v >> 8) & 0xFF);
    b[2] = static_cast<char>((v >> 16) & 0xFF);
    b[3] = static_cast<char>((v >> 24) & 0xFF);
    out.write(b, 4);
}

bool WavWriter::write(const char* path, const std::vector<double>& samples, int sampleRate) {
    std::ofstream out(path, std::ios::binary);
    if (!out) return false;

    const uint16_t blockAlign = static_cast<uint16_t>(CHANNELS * (BITS_PER_SAMPLE / 8));
    const uint32_t byteRate = static_cast<uint32_t>(sampleRate) * blockAlign;
    const uint32_t dataSize = static_cast<uint32_t>(samples.size()) * blockAlign;
    const uint32_t riffSize = 36u + dataSize;

    // RIFF header
    out.write("RIFF", 4);
    write_u32_le(out, riffSize);
    out.write("WAVE", 4);

    out.write("fmt ", 4);
    write_u32_le(out, 16u);                 // PCM fmt chunk size
    write_u16_le(out, WAV_FORMAT_PCM); 
    write_u16_le(out, CHANNELS);
    write_u32_le(out, static_cast<uint32_t>(sampleRate));
    write_u32_le(out, byteRate);
    write_u16_le(out, blockAlign);
    write_u16_le(out, BITS_PER_SAMPLE);

    // data chunk
    out.write("data", 4);
    write_u32_le(out, dataSize);

    for (double s : samples) {
        if (s > 1.0) s = 1.0;
        if (s < -1.0) s = -1.0;

        const int16_t pcm = static_cast<int16_t>(s * 32767.0);
        write_u16_le(out, static_cast<uint16_t>(pcm));
    }

    return true;
}
