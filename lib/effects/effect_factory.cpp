#include "effect_factory.hpp"

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "../errors/error.hpp"
#include "../errors/result.hpp"
#include "../errors/status.hpp"
#include "../parser/parser.hpp"
#include "echo.hpp"
#include "effect.hpp"
#include "gain.hpp"
#include "tremolo.hpp"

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

namespace {

std::pair<int, int> ParseLoop(std::string str) {
    int comma_it = str.find(',');
    std::string start_str = str.substr(0, comma_it);
    std::string end_str = str.substr(comma_it + 1);
    return {stoi(start_str), stoi(end_str)};
}

Result<std::string> ParseParameter(
    const std::string key,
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

int EffectFactory::kDefaultSampleRate = 44100;

Result<std::unique_ptr<Effect>> EffectFactory::CreateEffect(
    RawEffect raw_effect) {
    if (raw_effect.type == "echo") {
        return CreateEcho(raw_effect);
    } else if (raw_effect.type == "gain") {
        return CreateGain(raw_effect);
    } else if (raw_effect.type == "tremolo") {
        return CreateTremolo(raw_effect);
    }

    return Result<std::unique_ptr<Effect>>(ErrorType::kInputFileError,
                                           "Undefined effect type");
}

Result<std::unique_ptr<Effect>> EffectFactory::CreateGain(
    RawEffect raw_effect) {
    auto gain_str = ParseParameter("gain", raw_effect.params);
    RETURN_RES_IF_ERROR(gain_str, std::unique_ptr<Effect>);

    double gain = stod(gain_str.value);

    return Result<std::unique_ptr<Effect>>(std::make_unique<Gain>(gain));
}

Result<std::unique_ptr<Effect>> EffectFactory::CreateEcho(
    RawEffect raw_effect) {
    auto delay_str = ParseParameter("delay", raw_effect.params);
    RETURN_RES_IF_ERROR(delay_str, std::unique_ptr<Effect>);
    double delay = stod(delay_str.value);

    auto decay_str = ParseParameter("decay", raw_effect.params);
    RETURN_RES_IF_ERROR(decay_str, std::unique_ptr<Effect>);
    double decay = stod(delay_str.value);

    return Result<std::unique_ptr<Effect>>(
        std::make_unique<Echo>(delay, decay, kDefaultSampleRate));
}

Result<std::unique_ptr<Effect>> EffectFactory::CreateTremolo(
    RawEffect raw_effect) {
    auto freq_str = ParseParameter("freq", raw_effect.params);
    RETURN_RES_IF_ERROR(freq_str, std::unique_ptr<Effect>);
    double freq = stod(freq_str.value);

    auto depth_str = ParseParameter("depth", raw_effect.params);
    RETURN_RES_IF_ERROR(depth_str, std::unique_ptr<Effect>);
    double depth = stod(depth_str.value);

    return Result<std::unique_ptr<Effect>>(
        std::make_unique<Echo>(freq, depth, kDefaultSampleRate));
}
