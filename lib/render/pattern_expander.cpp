#include <vector>
#include <utility>

#include "pattern_expander.hpp"

#include "../errors/result.hpp"
#include "../errors/error.hpp"
#include "../parser/parser.hpp"

Result<std::vector<Note>> PatternExpander::ExpandPatterns(
    const std::vector<RawPattern>& raw_patterns) {
    patterns_cache_.clear();

    return ExpandPatternsRecursive(raw_patterns, "@main", 0.0);
}

Result<std::vector<Note>> PatternExpander::ExpandPatternsRecursive(
    const std::vector<RawPattern>& raw_patterns, std::string pattern_name,
    double time_offset) {
    auto cache_it = patterns_cache_.find(pattern_name);
    if (cache_it != patterns_cache_.end()) {
        std::vector<Note> result;
        for (auto& cached_note : cache_it->second) {
            Note note = cached_note;
            note.start += time_offset;
            result.push_back(note);
        }

        return Result<std::vector<Note>>(std::move(result));
    }

    const RawPattern* founded_pattern_ptr = nullptr;
    for (auto& pattern : raw_patterns) {
        if (pattern.name == pattern_name) {
            founded_pattern_ptr = &pattern;
        }
    }

    if (founded_pattern_ptr == nullptr) {
        return Result<std::vector<Note>>(
            ErrorType::kInputFileError,
            "Can't find pattern definition in file");
    }

    const RawPattern& founded_pattern = *founded_pattern_ptr;

    const double unit_duration = (60.0 / bpm_) / founded_pattern.resolution;

    std::vector<Note> pattern_notes;

    std::vector<Note> absolute_notes;

    for (auto& command : founded_pattern.commands) {
        if (command.type == NotePatternLine::Type::kNote) {
            Note note;

            note.instrument = command.note.instrument_name;

            if (notes_frequency_.find(command.note.pitch) ==
                notes_frequency_.end()) {
                return Result<std::vector<Note>>(
                    Error(ErrorType::kInputFileError, "Cant find pitch"));
            }
            auto freq = notes_frequency_[command.note.pitch];

            note.pitch = freq;
            note.start = time_offset + command.note.start_units * unit_duration;
            note.duration = command.note.duration_units * unit_duration;
            note.velocity = command.note.velocity / 100.0;

            Note cached_note = note;
            cached_note.start = command.note.start_units * unit_duration;

            pattern_notes.push_back(cached_note);

            absolute_notes.push_back(note);
        } else {
            double call_time = command.pattern_call.start_units * unit_duration;

            double new_offset = time_offset + call_time;

            auto sub_notes = ExpandPatternsRecursive(
                raw_patterns, command.pattern_call.pattern_name, new_offset);

            if (!sub_notes.Ok()) {
                return Result<std::vector<Note>>(sub_notes.error);
            }

            absolute_notes.insert(absolute_notes.end(), sub_notes.value.begin(),
                                  sub_notes.value.end());

            auto cached_notes =
                patterns_cache_[command.pattern_call.pattern_name];

            for (auto& note : cached_notes) {
                note.start += command.pattern_call.start_units * unit_duration;
            }

            pattern_notes.insert(pattern_notes.end(), cached_notes.begin(),
                                 cached_notes.end());
        }
    }
    patterns_cache_[pattern_name] = pattern_notes;

    return Result(std::move(absolute_notes));
}