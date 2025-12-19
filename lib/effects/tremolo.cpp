#include <cmath>
#include <vector>
#include <numbers>
#include <cstddef>

#include "tremolo.hpp"
#include "../errors/status.hpp"

Status Tremolo::ApplyEffect(std::vector<double>& buffer){
    for(size_t i = 0; i < buffer.size(); i++){
        double time = static_cast<double>(i) / sample_rate_;

        double velocity = 1.0 - depth_ + depth_ * sin(std::numbers::pi * 2 * freq_ * time);

        buffer[i] *= velocity;
    }

    return {};
}

