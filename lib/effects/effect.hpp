#pragma once

#include <vector>

#include "../errors/status.hpp"

class Effect {
   public:
    virtual ~Effect() {}

    virtual Status ApplyEffect(std::vector<double>& buffer) = 0;
};