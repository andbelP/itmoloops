#pragma once

#include <memory>

#include "effect.hpp"
#include "gain.hpp"
#include "tremolo.hpp"
#include "echo.hpp"
#include "../errors/status.hpp"
#include "../errors/result.hpp"
#include "../parser/parser.hpp"



class EffectFactory{

    static int kDefaultSampleRate;


    static Result<std::unique_ptr<Effect>> CreateGain(RawEffect raw_effect);
    static Result<std::unique_ptr<Effect>> CreateTremolo(RawEffect raw_effect);
    static Result<std::unique_ptr<Effect>> CreateEcho(RawEffect raw_effect);

public:
    static Result<std::unique_ptr<Effect>> CreateEffect(RawEffect raw_effect);
};