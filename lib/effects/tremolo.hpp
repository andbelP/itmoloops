#pragma once

#include <vector>

#include "effect.hpp"
#include "../errors/status.hpp"

class Tremolo : public Effect{
    double freq_;
    double depth_;
    int sample_rate_;
public:
    Tremolo(double freq, double depth, int sample_rate) : freq_(freq), depth_(depth), sample_rate_(sample_rate){}
    Status ApplyEffect(std::vector<double>& buffer) override;
};