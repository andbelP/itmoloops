
#include "wav_tools.hpp"

#include <cstdint>
#include <cstring>
#include <fstream>
#include <vector>
#include <utility>
#include <string>
#include <ios>

#include "../errors/result.hpp"
#include "../errors/error.hpp"
#include "../errors/status.hpp"
#include "../filetools/file_tools.hpp"
#include "wav_file.hpp"

#define RETURN_STAT_IF_ERROR(RESPONSE)         \
    {                                          \
        do {                                   \
            if (!RESPONSE.Ok()) {              \
                return Status(RESPONSE.error); \
            }                                  \
        } while (0);                           \
    }

#define RETURN_RES_IF_ERROR(RESPONSE, T)          \
    {                                             \
        do {                                      \
            if (!RESPONSE.Ok()) {                 \
                return Result<T>(RESPONSE.error); \
            }                                     \
        } while (0);                              \
    }

#define CHECK_FSTREAM(FSTREAM)                                    \
    {                                                             \
        do {                                                      \
            if (!FSTREAM.good()) {                                \
                return Status(ErrorType::kFileSystemError,        \
                              "fstream isn't in good condition"); \
            }                                                     \
        } while (0);                                              \
    }

Result<WavFile> Wav16Tools::ReadFile(const std::string& filename) {
    WavFile result_file;

    std::fstream file;
    file.open(filename, std::ios::binary | std::ios::in);
    if (!file.is_open()) {
        return Result<WavFile>(ErrorType::kFileSystemError,
                               "Cant open wav file");
    }

    Status status = ReadHeader(file, result_file);
    RETURN_RES_IF_ERROR(status, WavFile);

    status = ReadData(file, result_file);
    RETURN_RES_IF_ERROR(status, WavFile);

    return Result(std::move(result_file));
}

Status Wav16Tools::SaveFile(const WavFile& wav_file, std::string filename) {
    Status status;
    std::fstream file;
    file.open(filename, std::ios::binary | std::ios::out | std::ios::trunc);
    if (!file.is_open()) {
        return {ErrorType::kFileSystemError, "Cant create file"};
    }

    file.write(wav_file.header_.riff_chunk, 4);
    status = filetools::WriteUInt32(wav_file.header_.riff_chunk_size, file);
    RETURN_STAT_IF_ERROR(status);

    file.write(wav_file.header_.format, 4);

    file.write(wav_file.header_.fmt_chunk, 4);
    status = filetools::WriteUInt32(wav_file.header_.fmt_chunk_size, file);
    RETURN_STAT_IF_ERROR(status);

    status = filetools::WriteUInt16(wav_file.header_.audio_format, file);
    RETURN_STAT_IF_ERROR(status);

    status = filetools::WriteUInt16(wav_file.header_.num_channels, file);
    RETURN_STAT_IF_ERROR(status);

    status = filetools::WriteUInt32(wav_file.header_.sample_rate, file);
    RETURN_STAT_IF_ERROR(status);

    status = filetools::WriteUInt32(wav_file.header_.byte_rate, file);
    RETURN_STAT_IF_ERROR(status);

    status = filetools::WriteUInt16(wav_file.header_.block_align, file);
    RETURN_STAT_IF_ERROR(status);

    status = filetools::WriteUInt16(wav_file.header_.bits_per_sample, file);
    RETURN_STAT_IF_ERROR(status);

    file.write(wav_file.header_.data_chunk, 4);
    status = filetools::WriteUInt32(wav_file.header_.data_chunk_size, file);
    RETURN_STAT_IF_ERROR(status);

    for (double sample : wav_file.data_) {
        if (sample < -1.0) sample = -1.0;
        if (sample > 1.0) sample = 1.0;

        int16_t int_sample = static_cast<int16_t>(sample * 32767.0);
        uint16_t raw_sample;
        std::memcpy(&raw_sample, &int_sample, sizeof(int16_t));
        status = filetools::WriteUInt16(raw_sample, file);
        RETURN_STAT_IF_ERROR(status);
    }

    return {};
}

Status Wav16Tools::ReadRiffChunk(std::fstream& file, WavFile& wav_file) {
    Status status;

    file.seekg(0);

    WavHeader& header = wav_file.header_;

    file.read(header.riff_chunk, sizeof(header.riff_chunk));
    CHECK_FSTREAM(file);

    Result<uint32_t> result_32 = filetools::ReadUInt32(file);
    RETURN_STAT_IF_ERROR(result_32)
    header.riff_chunk_size = result_32.value;

    file.read(header.format, sizeof(header.format));
    CHECK_FSTREAM(file)

    return Status();
}

Status Wav16Tools::ReadFMTChunk(std::fstream& file, WavFile& wav_file) {
    WavHeader& header = wav_file.header_;

    file.seekg(sizeof(char) * 8 + sizeof(uint32_t));

    file.read(header.fmt_chunk, sizeof(header.fmt_chunk));
    CHECK_FSTREAM(file)

    Result<uint32_t> result_32 = filetools::ReadUInt32(file);
    RETURN_STAT_IF_ERROR(result_32)
    header.fmt_chunk_size = result_32.value;

    Result<uint16_t> result_16 = filetools::ReadUInt16(file);
    RETURN_STAT_IF_ERROR(result_16);
    header.audio_format = result_16.value;

    result_16 = filetools::ReadUInt16(file);
    RETURN_STAT_IF_ERROR(result_16);
    header.num_channels = result_16.value;

    result_32 = filetools::ReadUInt32(file);
    RETURN_STAT_IF_ERROR(result_32);
    header.sample_rate = result_32.value;

    result_32 = filetools::ReadUInt32(file);
    RETURN_STAT_IF_ERROR(result_32);
    header.byte_rate = result_32.value;

    result_16 = filetools::ReadUInt16(file);
    RETURN_STAT_IF_ERROR(result_16);
    header.block_align = result_16.value;

    result_16 = filetools::ReadUInt16(file);
    RETURN_STAT_IF_ERROR(result_16);
    header.bits_per_sample = result_16.value;

    return Status();
}

Status Wav16Tools::ReadDataChunkHeader(std::fstream& file, WavFile& wav_file) {
    WavHeader& header = wav_file.header_;

    file.seekg(sizeof(char) * 12 + sizeof(uint32_t) * 4 + sizeof(uint16_t) * 4);

    file.read(header.data_chunk, sizeof(header.data_chunk));
    CHECK_FSTREAM(file);

    Result<uint32_t> result_32 = filetools::ReadUInt32(file);
    RETURN_STAT_IF_ERROR(result_32)
    header.data_chunk_size = result_32.value;

    return Status();
}

Status Wav16Tools::ReadHeader(std::fstream& file, WavFile& wav_file) {
    Status status;

    status = ReadRiffChunk(file, wav_file);
    RETURN_STAT_IF_ERROR(status);

    status = ReadFMTChunk(file, wav_file);
    RETURN_STAT_IF_ERROR(status);

    status = ReadDataChunkHeader(file, wav_file);
    RETURN_STAT_IF_ERROR(status);

    return Status();
}

Status Wav16Tools::ReadData(std::fstream& file, WavFile& wav_file) {
    if (wav_file.header_.num_channels != 1 ||
        wav_file.header_.bits_per_sample != 16) {
        return {ErrorType::kInputFileError,
                "Invalid WAV file. Supports only 16 bit mono format"};
    }

    WavHeader& header = wav_file.header_;
    std::vector<double>& data = wav_file.data_;
    constexpr int kBytesPerSample = 2;
    data.resize(header.data_chunk_size / kBytesPerSample);

    int ind = 0;
    while (ind < data.size()) {
        Result<uint16_t> result = filetools::ReadUInt16(file);
        RETURN_STAT_IF_ERROR(result);

        double normalized_result = static_cast<int16_t>(result.value) / 32768.0;

        data[ind++] = normalized_result;
    }
    return {};
}


WavFile Wav16Tools::CreateMonoWav16FromSamples(const std::vector<double>& samples) {
    WavFile wav{};

    wav.header_.riff_chunk[0] = 'R';
    wav.header_.riff_chunk[1] = 'I';
    wav.header_.riff_chunk[2] = 'F';
    wav.header_.riff_chunk[3] = 'F';

    wav.header_.format[0] = 'W';
    wav.header_.format[1] = 'A';
    wav.header_.format[2] = 'V';
    wav.header_.format[3] = 'E';

    wav.header_.fmt_chunk[0] = 'f';
    wav.header_.fmt_chunk[1] = 'm';
    wav.header_.fmt_chunk[2] = 't';
    wav.header_.fmt_chunk[3] = ' ';

    wav.header_.fmt_chunk_size = 16;
    wav.header_.audio_format = 1;
    wav.header_.num_channels = 1;
    wav.header_.sample_rate = default_sample_rate_;
    wav.header_.bits_per_sample = 16;

    wav.header_.block_align =
        wav.header_.num_channels * wav.header_.bits_per_sample / 8;

    wav.header_.byte_rate = wav.header_.sample_rate * wav.header_.block_align;

    wav.header_.data_chunk[0] = 'd';
    wav.header_.data_chunk[1] = 'a';
    wav.header_.data_chunk[2] = 't';
    wav.header_.data_chunk[3] = 'a';

    wav.data_ = samples;

    wav.header_.data_chunk_size =
        static_cast<uint32_t>(wav.data_.size() * sizeof(int16_t));

    wav.header_.riff_chunk_size = 36 + wav.header_.data_chunk_size;

    return wav;
}