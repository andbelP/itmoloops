#pragma once

#include <memory>
#include <unordered_map>
#include <string>

#include "instrument.hpp"
#include "sine.hpp"
#include "square.hpp"
#include "triangle.hpp"
#include "sampler.hpp"

#include "../parser/parser.hpp"
#include "../errors/result.hpp"

class InstrumentFactory {
public:
    static Result<std::unique_ptr<Instrument>> Create(const RawInstrument& raw_instr, const std::unordered_map<std::string, double>& note_freqs);

private:
    static Result<std::unique_ptr<Instrument>> CreateSampler(const RawInstrument& raw_instr, const std::unordered_map<std::string, double>& note_freqs);
    static Result<std::unique_ptr<Instrument>> CreateSquare(const RawInstrument& raw_instr);
    static Result<std::unique_ptr<Instrument>> CreateSine(const RawInstrument& raw_instr);
    static Result<std::unique_ptr<Instrument>> CreateTriangle(const RawInstrument& raw_instr);

};