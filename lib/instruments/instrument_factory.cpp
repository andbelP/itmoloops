#include <utility>
#include <memory>
#include <vector>
#include <string>
#include <unordered_map>

#include "instrument_factory.hpp"

#include "../effects/effect_factory.hpp"
#include "../wavTools/wav_tools.hpp"
#include "../errors/result.hpp"
#include "../errors/error.hpp"
#include "../parser/parser.hpp"

#include "sampler.hpp"
#include "sine.hpp"
#include "square.hpp"
#include "triangle.hpp"
#include "instrument.hpp"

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

Result<std::unique_ptr<Instrument>> InstrumentFactory::Create(
    const RawInstrument& raw_instr,
    const std::unordered_map<std::string, double>& note_freqs) {
    std::unique_ptr<Instrument> instrument;

    if (raw_instr.type == "sampler") {
        auto res = CreateSampler(raw_instr, note_freqs);
        RETURN_RES_IF_ERROR(res, std::unique_ptr<Instrument>);

        instrument = std::move(res.value);
    } else if (raw_instr.type == "square") {
        auto res = CreateSquare(raw_instr);
        RETURN_RES_IF_ERROR(res, std::unique_ptr<Instrument>);

        instrument = std::move(res.value);
    } else if (raw_instr.type == "sine") {
        auto res = CreateSine(raw_instr);
        RETURN_RES_IF_ERROR(res, std::unique_ptr<Instrument>);

        instrument = std::move(res.value);
    } else if (raw_instr.type == "triangle") {
        auto res = CreateTriangle(raw_instr);
        RETURN_RES_IF_ERROR(res, std::unique_ptr<Instrument>);

        instrument = std::move(res.value);
    } else {
        return Result<std::unique_ptr<Instrument>>(
            ErrorType::kInvalidInstrument, "Invalid instrument type");
    }
    EffectFactory effect_fact(default_sample_rate_);
    for (auto& raw_effect : raw_instr.effects) {
        auto effect_res = effect_fact.CreateEffect(raw_effect);
        RETURN_RES_IF_ERROR(effect_res, std::unique_ptr<Instrument>);

        instrument->AddEffect(std::move(effect_res.value));
    }

    return Result<std::unique_ptr<Instrument>>(std::move(instrument));
}

namespace {

std::pair<int, int> ParseLoop(std::string str) {
    int comma_it = str.find(',');
    std::string start_str = str.substr(0, comma_it);
    std::string end_str = str.substr(comma_it + 1);
    return {stoi(start_str), stoi(end_str)};
}

Result<std::string> ParseParameter(
    const std::string& key,
    const std::vector<std::pair<std::string, std::string>> key_value) {
    for (auto element : key_value) {
        if (element.first == key) {
            return Result(std::move(element.second));
        }
    }
    return Result<std::string>(ErrorType::kInvalidParameter,
                               "Cannot find parameter with key" + key);
}

}  // namespace

Result<std::unique_ptr<Instrument>> InstrumentFactory::CreateSampler(
    const RawInstrument& raw_instr,
    const std::unordered_map<std::string, double>& note_freqs) {
    auto sample_filename = ParseParameter("sample", raw_instr.params);
    RETURN_RES_IF_ERROR(sample_filename, std::unique_ptr<Instrument>);

    auto root_note = ParseParameter("root", raw_instr.params);
    RETURN_RES_IF_ERROR(root_note, std::unique_ptr<Instrument>);

    auto it = note_freqs.find(root_note.value);
    if (it == note_freqs.end()) {
        return Result<std::unique_ptr<Instrument>>(
            ErrorType::kInvalidNoteFrequency,
            "Can't find note frequency in file");
    }
    double root_freq = it->second;

    auto loop = ParseParameter("loop", raw_instr.params);
    bool has_loop = loop.Ok();
    int loop_start, loop_end;

    if (has_loop) {
        auto loop_pair = ParseLoop(loop.value);
        loop_start = loop_pair.first;
        loop_end = loop_pair.second;
    }

    auto attack_str = ParseParameter("attack", raw_instr.params);
    double attack;
    if (attack_str.Ok()) {
        attack = stod(attack_str.value);
    } else {
        attack = 0;
    }
    auto release_str = ParseParameter("release", raw_instr.params);
    double release;
    if (release_str.Ok()) {
        release = stod(release_str.value);
    } else {
        release = 0;
    }

    Wav16Tools wav_tools(default_sample_rate_);

    auto sample = wav_tools.ReadFile(sample_filename.value);
    RETURN_RES_IF_ERROR(sample, std::unique_ptr<Instrument>);

    if (sample.value.header_.sample_rate != 44100) {
        return Result<std::unique_ptr<Instrument>>(
            Error(ErrorType::kInvalidParameter, "sample rate must be 44100"));
    }

    if (has_loop) {
        auto result = std::make_unique<Sampler>(
            attack, release, sample.value.data_, root_freq,
            sample.value.header_.sample_rate, loop_start, loop_end);
        return Result<std::unique_ptr<Instrument>>(
            std::unique_ptr<Instrument>(std::move(result)));
    }

    auto result =
        std::make_unique<Sampler>(attack, release, sample.value.data_,
                                  root_freq, sample.value.header_.sample_rate);
    return Result<std::unique_ptr<Instrument>>(
        std::unique_ptr<Instrument>(std::move(result)));
}

Result<std::unique_ptr<Instrument>> InstrumentFactory::CreateSquare(
    const RawInstrument& raw_instr) {
    auto attack_str = ParseParameter("attack", raw_instr.params);
    double attack;
    if (attack_str.Ok()) {
        attack = stod(attack_str.value);
    } else {
        attack = 0;
    }

    auto release_str = ParseParameter("release", raw_instr.params);
    double release;
    if (release_str.Ok()) {
        release = stod(release_str.value);
    } else {
        release = 0;
    }

    auto duty_str = ParseParameter("duty", raw_instr.params);
    RETURN_RES_IF_ERROR(duty_str, std::unique_ptr<Instrument>);
    int duty = stoi(duty_str.value);

    auto result = std::make_unique<Square>(attack, release, duty);
    return Result<std::unique_ptr<Instrument>>(
        std::unique_ptr<Instrument>(std::move(result)));
}

Result<std::unique_ptr<Instrument>> InstrumentFactory::CreateSine(
    const RawInstrument& raw_instr) {
    auto attack_str = ParseParameter("attack", raw_instr.params);
    double attack;
    if (attack_str.Ok()) {
        attack = stod(attack_str.value);
    } else {
        attack = 0;
    }

    auto release_str = ParseParameter("release", raw_instr.params);
    double release;
    if (release_str.Ok()) {
        release = stod(release_str.value);
    } else {
        release = 0;
    }

    auto result = std::make_unique<Sine>(attack, release);
    return Result<std::unique_ptr<Instrument>>(
        std::unique_ptr<Instrument>(std::move(result)));
}

Result<std::unique_ptr<Instrument>> InstrumentFactory::CreateTriangle(
    const RawInstrument& raw_instr) {
    auto attack_str = ParseParameter("attack", raw_instr.params);
    double attack;
    if (attack_str.Ok()) {
        attack = stod(attack_str.value);
    } else {
        attack = 0;
    }

    auto release_str = ParseParameter("release", raw_instr.params);
    double release;
    if (release_str.Ok()) {
        release = stod(release_str.value);
    } else {
        release = 0;
    }

    auto result = std::make_unique<Triangle>(attack, release);
    return Result<std::unique_ptr<Instrument>>(
        std::unique_ptr<Instrument>(std::move(result)));
}
