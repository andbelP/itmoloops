#pragma once

#include <unordered_map>
#include <vector>

#include "../parser/parser.hpp"

struct Note {
    std::string instrument;
    double pitch;
    double start;
    double duration;
    double velocity;
};

class PatternExpander {
   private:
    std::unordered_map<std::string, double> notes_frequency_;

    const int bpm_;

    std::unordered_map<std::string, std::vector<Note>> patterns_cache_;

    Result<std::vector<Note>> ExpandPatternsRecursive(
        const std::vector<RawPattern>& raw_patterns, std::string pattern_name,
        double time_offset);

   public:
    PatternExpander(
        const std::unordered_map<std::string, double>& notes_frequency, int bpm)
        : notes_frequency_(notes_frequency), bpm_(bpm) {}

    Result<std::vector<Note>> ExpandPatterns(
        const std::vector<RawPattern>& raw_patterns);
};