#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cstddef>
#include <utility>
#include <ios>

#include "parser.hpp"

#include "../errors/result.hpp"
#include "../errors/status.hpp"
#include "../errors/error.hpp"


namespace {

void DeleteComments(std::string& line) {
    if (!line.empty() && line[0] == '#') {
        line.clear();
    }
    size_t pos = line.find(" #");
    if (pos != std::string::npos) {
        line.erase(pos);
    }
}

void Trim(std::string& line) {
    size_t pos = line.find_last_not_of(" \t");
    if (pos != std::string::npos) {
        line.erase(pos + 1);
    } else {
        line.clear();
    }

    pos = line.find_first_not_of(" \t");
    if (pos != std::string::npos) {
        line.erase(0, pos);
    } else {
        line.clear();
    }
}

Result<std::pair<std::string, std::string>> GetParam(const std::string& line) {
    size_t pos = line.find('=');
    if (pos == std::string::npos) {
        return Result<std::pair<std::string, std::string>>(
            ErrorType::kInputFileError, "Can-t get instrument parameter");
    }

    std::string key = line.substr(0, pos);
    std::string value = line.substr(pos + 1);

    return Result<std::pair<std::string, std::string>>({key, value});
}

std::vector<std::string> SplitLine(const std::string& line,
                                   char delimiter = ' ') {
    std::vector<std::string> words;
    size_t start = line.find_first_not_of(delimiter, 0);
    size_t end = line.find(delimiter, start);

    while (start != std::string::npos) {
        words.push_back(line.substr(start, end - start));
        start = line.find_first_not_of(delimiter, end);
        end = line.find(delimiter, start);
    }

    return words;
}
}  // namespace

#define CHECK_STATUS(STATUS)    \
    {                           \
        do {                    \
            if (!STATUS.Ok()) { \
                return STATUS;  \
            }                   \
        } while (0);            \
    }

Status Parser::ParseFile(const std::string& filename) {
    std::fstream file;
    file.open(filename, std::ios::in);
    if (!file.is_open()) {
        return Status(ErrorType::kFileSystemError, "Can't open the file");
    }

    std::string line;
    while (std::getline(file, line)) {
        switch (state_) {
            case (ParsingState::kParsingGlobal): {
                Status status = ParseGlobalLine(line);
                CHECK_STATUS(status);
                break;
            }
            case (ParsingState::kParsingInstrument): {
                Status status = ParseInstrumentLine(line);
                CHECK_STATUS(status);
                break;
            }
            case (ParsingState::kParsingPattern): {
                Status status = ParsePatternLine(line);
                CHECK_STATUS(status);
                break;
            }
            case (ParsingState::kWaitingBPM): {
                Status status = ParseWaitingBPMLine(line);
                CHECK_STATUS(status);
            }
        }
    }
    return {};
}

#define CHECK_STREAM(STREAM)                              \
    {                                                     \
        do {                                              \
            if (STREAM.fail()) {                          \
                return Status(ErrorType::kInputFileError, \
                              "Invalid file format");     \
            }                                             \
        } while (0);                                      \
    }

Status Parser::ParseWaitingBPMLine(std::string& line) {
    DeleteComments(line);
    Trim(line);

    if (line.empty()) {
        return {};
    }
    auto values = SplitLine(line);
    if (values.size() != 2) {
        return Status(ErrorType::kInputFileError, "Invalid bpm line");
    }
    if (values[0] != "bpm") {
        return Status(ErrorType::kInputFileError,
                      "First line must be bpm <int>");
    }
    bpm_ = stoi(values[1]);
    state_ = ParsingState::kParsingGlobal;
    return {};
}

Status Parser::ParseGlobalLine(std::string& line) {
    DeleteComments(line);
    Trim(line);
    if (line.empty()) {
        return {};
    }

    std::stringstream ss(line);
    std::string command_type;
    ss >> command_type;
    CHECK_STREAM(ss);

    if (command_type == "instrument") {
        std::string instrument_name;
        ss >> instrument_name;
        CHECK_STREAM(ss);

        std::string instrument_type;
        ss >> instrument_type;
        CHECK_STREAM(ss);

        curr_instr_parse_.name = instrument_name;
        curr_instr_parse_.type = instrument_type;
        state_ = ParsingState::kParsingInstrument;
    } else if (command_type == "pattern") {
        std::string pattern_name;
        ss >> pattern_name;
        CHECK_STREAM(ss);

        std::string resolution;
        ss >> resolution >> resolution;
        CHECK_STREAM(ss);

        int resolution_num = stoi(resolution);

        curr_patt_parse_.resolution = resolution_num;
        curr_patt_parse_.name = '@' + pattern_name;
        state_ = ParsingState::kParsingPattern;
    } else {
        return Status(ErrorType::kInputFileError, "Invalid file format");
    }

    return {};
}

Status Parser::ParseInstrumentLine(std::string& line) {
    DeleteComments(line);
    Trim(line);

    if (line.empty()) {
        return {};
    }

    if (line == "end") {
        raw_instruments_.push_back(curr_instr_parse_);
        state_ = ParsingState::kParsingGlobal;

        curr_instr_parse_.params.clear();
        curr_instr_parse_.effects.clear();
        return {};
    }

    auto values = SplitLine(line);
    if (values.empty()) {
        return Status(ErrorType::kInputFileError, "Invalid instrument line");
    }
    if (values[0] == "effect") {
        RawEffect effect;
        if (values.size() < 2) {
            return Status(ErrorType::kInputFileError,
                          "Not enough arguments for effect");
        }
        effect.type = values[1];
        for (int i = 2; i < values.size(); i++) {
            Result result = GetParam(values[i]);
            if (!result.Ok()) {
                return result.error;
            }

            effect.params.push_back(result.value);
        }
        curr_instr_parse_.effects.push_back(effect);
    }

    Result key_value = GetParam(line);
    if (!key_value.Ok()) {
        return key_value.error;
    }

    curr_instr_parse_.params.push_back(key_value.value);

    return {};
}

Status Parser::ParsePatternLine(std::string& line) {
    DeleteComments(line);
    Trim(line);

    if (line.empty()) {
        return {};
    }

    if (line == "end") {
        raw_patterns_.push_back(curr_patt_parse_);
        state_ = ParsingState::kParsingGlobal;

        curr_patt_parse_.commands.clear();
        return {};
    }

    auto values = SplitLine(line);
    
    if (values.size() == 2) {
        NotePatternLine pattern;
        pattern.type = NotePatternLine::Type::kPattern;
        pattern.pattern_call.pattern_name = values[1];
        pattern.pattern_call.start_units = stoll(values[0]);

        curr_patt_parse_.commands.push_back(pattern);
    } else if (values.size() == 5) {
        NotePatternLine note;
        note.type = NotePatternLine::Type::kNote;

        note.note.start_units = stoll(values[0]);
        note.note.instrument_name = values[1];
        note.note.pitch = values[2];
        note.note.duration_units = stoll(values[3]);
        note.note.velocity = stoi(values[4]);

        curr_patt_parse_.commands.push_back(note);
    } else {
        return Status(ErrorType::kInputFileError,
                      "Invalid count of parameters in note/pattern");
    }

    return {};
}