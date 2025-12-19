#include "sine.hpp"

#include <cmath>

double Sine::GenerateSample(double current_note_time, double frequency,
                            double duration, double velocity) {
    if (current_note_time < 0 || current_note_time >= duration + release_) {
        return 0.0;
    }

    double sample = sin(2 * kPi * frequency * current_note_time);

    return ApplyAttackRelease(current_note_time, velocity * sample, duration);
}