#include "square.hpp"

#include <cmath>

double Square::GenerateSample(double current_note_time, double frequency,
                              double duration, double velocity) {
    if (current_note_time < 0 || current_note_time >= duration + release_) {
        return 0.0;
    }

    double period = 1.0 / frequency;
    double phase = std::fmod(current_note_time, period) / period;

    double sample = (phase < duty_cycle_) ? 1.0 : -1.0;

    return ApplyAttackRelease(current_note_time, sample * velocity, duration);
}