#include "renderer.hpp"

#include <cmath>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include <cstddef>
#include <utility>

#include "../errors/result.hpp"
#include "../errors/status.hpp"
#include "../instruments/instrument.hpp"
#include "pattern_expander.hpp"

Result<std::vector<double>> Renderer::Render(
    std::vector<Note>& all_notes,
    std::unordered_map<std::string, std::unique_ptr<Instrument>>& instruments) {
    double total_duration = 0.0;
    for (const auto& note : all_notes) {
        double note_end = note.start + note.duration;
        if (note_end > total_duration) {
            total_duration = note_end;
        }
    }

    size_t total_samples = static_cast<size_t>(total_duration * sample_rate_);
    std::vector<double> final_buffer(total_samples, 0.0);

    auto notes_by_instrument = GroupNotesByInstrument(all_notes);

    for (const auto& instrument : instruments) {
        auto notes_it = notes_by_instrument.find(instrument.first);
        if (notes_it == notes_by_instrument.end()) {
            continue;
        }

        std::vector<double> instrument_buffer(total_samples, 0.0);

        Status status =
            RenderInstrumentTrack(notes_by_instrument[instrument.first],
                                  instrument.second.get(), instrument_buffer);
        if (!status.Ok()) {
            return Result<std::vector<double>>(status.error);
        }

        for (size_t i = 0; i < total_samples; i++) {
            final_buffer[i] += instrument_buffer[i];
        }
    }

    ApplyNormalize(final_buffer);

    return Result<std::vector<double>>(std::move(final_buffer));
}

std::unordered_map<std::string, std::vector<Note>>
Renderer::GroupNotesByInstrument(std::vector<Note>& notes) {
    std::unordered_map<std::string, std::vector<Note>> result;
    for (auto& note : notes) {
        result[note.instrument].push_back(note);
    }
    return result;
}

Status Renderer::RenderInstrumentTrack(std::vector<Note>& notes,
                                       Instrument* instrument,
                                       std::vector<double>& buffer) {
    for (auto& note : notes) {
        size_t start_samples = static_cast<size_t>(note.start * sample_rate_);
        size_t duration_samples =
            static_cast<size_t>(note.duration * sample_rate_ +
                                instrument->GetRelease() * sample_rate_);

        for (size_t sample = start_samples;
             sample < duration_samples + start_samples &&
             sample < buffer.size();
             sample++) {
            buffer[sample] += instrument->GenerateSample(
                static_cast<double>(sample) / sample_rate_ - note.start,
                note.pitch, note.duration, note.velocity);
        }
    }

    return instrument->ApplyEffects(buffer);
}

Status Renderer::ApplyNormalize(std::vector<double>& buffer) {
    double max_amplitude = 0.0;
    for (auto& sample : buffer) {
        if (std::abs(sample) > max_amplitude) {
            max_amplitude = std::abs(sample);
        }
    }

    if(std::abs(max_amplitude) <= 1){
        return {};
    }

    if (max_amplitude == 0) {
        return {};
    }

    double koef = 1.0 / max_amplitude;

    for (auto& sample : buffer) {
        sample *= koef;
    }

    return {};
}
