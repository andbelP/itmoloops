#pragma once

#include <vector>

#include "effect.hpp"
#include "../errors/status.hpp"

class Gain : public Effect{
    double gain_;
public:
    Gain(double gain) : gain_(gain){}
    Status ApplyEffect(std::vector<double>& buffer) override;
};