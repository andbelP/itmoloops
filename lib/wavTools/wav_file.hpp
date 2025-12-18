#pragma once

#include <cstdint>
#include <vector>
#include <string>

#include "../errors/status.hpp"
#include "../errors/result.hpp"

struct WavHeader {
    char riff_chunk[4];
    uint32_t riff_chunk_size;
    char format[4];
    
    char fmt_chunk[4];
    uint32_t fmt_chunk_size;
    uint16_t audio_format;
    uint16_t num_channels;
    uint32_t sample_rate;
    uint32_t byte_rate;
    uint16_t block_align;
    uint16_t bits_per_sample;
    
    char data_chunk[4];
    uint32_t data_chunk_size;
};

struct WavFile{
    WavHeader header_;
    std::vector<double> data_;
};

