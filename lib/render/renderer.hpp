#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "../errors/result.hpp"
#include "../instruments/instrument.hpp"
#include "pattern_expander.hpp"

class Renderer {
    const int sample_rate_;

    std::unordered_map<std::string, std::vector<Note>> GroupNotesByInstrument(
        std::vector<Note>& notes);

    Status RenderInstrumentTrack(std::vector<Note>& notes,
                                 Instrument* instrument,
                                 std::vector<double>& buffer);

    Status ApplyNormalize(std::vector<double>& buffer);

   public:
    Renderer(int sample_rate) : sample_rate_(sample_rate) {}

    Result<std::vector<double>> Render(
        std::vector<Note>& all_notes,
        std::unordered_map<std::string, std::unique_ptr<Instrument>>&
            instruments);
};