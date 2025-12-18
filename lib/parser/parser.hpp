#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <unordered_map>

#include "../errors/status.hpp"
#include "../errors/result.hpp"

struct RawNote{
    uint64_t start_units;
    std::string instrument_name;
    std::string pitch;
    uint64_t duration_units;
    int velocity;
};

struct RawPatternCall{
    uint64_t start_units;
    std::string pattern_name;
};

struct RawEffect{
    std::string type;
    std::vector<std::pair<std::string, std::string>> params;
};

struct NotePatternLine{
    enum class Type{
        kPattern,
        kNote
    };

    Type type;
    RawNote note;
    RawPatternCall pattern_call; 

};

struct RawPattern{
    std::string name;
    int resolution;
    std::vector<NotePatternLine> commands;
};

struct RawInstrument{
    std::string name;
    std::string type;
    std::vector<std::pair<std::string, std::string>> params;
    std::vector<RawEffect> effects;
};


class Parser {
private:

    enum class ParsingState{
        kWaitingBPM,
        kParsingInstrument,
        kParsingPattern,
        kParsingGlobal
    };

    ParsingState state=ParsingState::kWaitingBPM;

    RawInstrument curr_instr_parse;
    RawPattern curr_patt_parse;

    // static Result<std::unordered_map<std::string, double>> GetNotes(std::string filename);

    Status ParseGlobalLine(std::string& line);
    Status ParseInstrumentLine(std::string& line);
    Status ParsePatternLine(std::string& line);
    Status ParseWaitingBPMLine(std::string& line);


    int bpm_;
    std::vector<RawInstrument> raw_instruments_;
    std::vector<RawPattern> raw_patterns_;

public:
    Status ParseFile(const std::string& filename);
    double GetBpm() const { return bpm_; }
    const std::vector<RawInstrument>& GetInstruments() const {return raw_instruments_; };
    const std::vector<RawPattern>& GetPatterns() const {return raw_patterns_; }
};