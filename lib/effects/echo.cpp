#include "echo.hpp"

#include "../errors/status.hpp"

#include <vector>
#include <cstddef>


Status Echo::ApplyEffect(std::vector<double>& buffer) {
    const size_t delay_samples = static_cast<size_t>(delay_ * sample_rate_);

    if (delay_samples == 0 || delay_samples >= buffer.size()) {
        return {};
    }

    for (size_t i = buffer.size() - 1; i >= delay_samples; i--) {
        if (i >= delay_samples) {
            buffer[i] += decay_ * buffer[i - delay_samples];
        }
    }

    return {};
}