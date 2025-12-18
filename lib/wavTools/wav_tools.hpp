#pragma once

#include "wav_file.hpp"
#include "../errors/result.hpp"

class Wav16Tools{
public:

    static Result<WavFile> ReadFile(const std::string& filename);
    static Status SaveFile(const WavFile& file, std::string filename);

private:
    static Status ReadRiffChunk(std::fstream& file, WavFile& wav_file);
    static Status ReadFMTChunk(std::fstream& file, WavFile& wav_file);
    static Status ReadDataChunkHeader(std::fstream& file, WavFile& wav_file);

    static Status ReadHeader(std::fstream& file, WavFile& wav_file);

    static Status WriteHeader(std::fstream& file, WavFile& wav_file);

    static Status ReadData(std::fstream& file, WavFile& wav_file);

};