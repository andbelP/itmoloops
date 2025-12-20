#pragma once

#include <memory>

#include "../errors/result.hpp"
#include "../errors/status.hpp"
#include "../parser/parser.hpp"
#include "echo.hpp"
#include "effect.hpp"
#include "gain.hpp"
#include "tremolo.hpp"

class EffectFactory {
    const int kDefaultSampleRate;

    Result<std::unique_ptr<Effect>> CreateGain(RawEffect raw_effect);
    Result<std::unique_ptr<Effect>> CreateTremolo(RawEffect raw_effect);
    Result<std::unique_ptr<Effect>> CreateEcho(RawEffect raw_effect);

   public:
    EffectFactory(int sample_rate) : kDefaultSampleRate(sample_rate){}

    Result<std::unique_ptr<Effect>> CreateEffect(RawEffect raw_effect);
};