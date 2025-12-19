#pragma once

#include <vector>

#include "../errors/status.hpp"
#include "effect.hpp"

class Echo : public Effect {
    double delay_;
    double decay_;
    int sample_rate_;

   public:
    Echo(double delay, double decay, int sample_rate)
        : delay_(delay), decay_(decay), sample_rate_(sample_rate) {}
    Status ApplyEffect(std::vector<double>& buffer) override;
};