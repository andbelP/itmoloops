#pragma once

#include "../errors/result.hpp"
#include "wav_file.hpp"


class Wav16Tools {
   public:
    Wav16Tools(int sample_rate) : kDefaultSampleRate(sample_rate){}

    Result<WavFile> ReadFile(const std::string& filename);
    Status SaveFile(const WavFile& file, std::string filename);

    WavFile CreateMonoWav16FromSamples(const std::vector<double>& samples);

   private:
    const int kDefaultSampleRate;

    Status ReadRiffChunk(std::fstream& file, WavFile& wav_file);
    Status ReadFMTChunk(std::fstream& file, WavFile& wav_file);
    Status ReadDataChunkHeader(std::fstream& file, WavFile& wav_file);

    Status ReadHeader(std::fstream& file, WavFile& wav_file);

    Status WriteHeader(std::fstream& file, WavFile& wav_file);

    Status ReadData(std::fstream& file, WavFile& wav_file);
};