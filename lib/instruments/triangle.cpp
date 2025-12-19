#include "triangle.hpp"

#include <cmath>

double Triangle::GenerateSample(double current_note_time, double frequency,
                                double duration, double velocity) {
    if (current_note_time < 0 || current_note_time >= duration + release_) {
        return 0.0;
    }

    double period = 1.0 / frequency;
    double phase = std::fmod(current_note_time, period) / period;
    double sample;

    if (phase < 0.25) {
        sample = phase * 4;
    } else if (phase < 0.75) {
        sample = 2.0 - 4 * phase;
    } else {
        sample = 4.0 * phase - 4.0;
    }

    return ApplyAttackRelease(current_note_time, sample * velocity, duration);
}