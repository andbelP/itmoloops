

#include "sampler.hpp"

#include <cmath>

double Sampler::CalculateSamplePos(double current_note_time, double speed) {
    double position = sample_rate_ * current_note_time * speed;

    if (!has_loop_ && position >= sample_data_.size()) {
        return -1.0;
    }

    if (!has_loop_) {
        return position;
    }

    if (position < loop_.first) {
        return position;
    }

    if (loop_.second > sample_data_.size()) {
        loop_.second = sample_data_.size();
    }

    double loop_length = loop_.second - loop_.first;
    double loop_pos = position - loop_.first;
    loop_pos = std::fmod(loop_pos, loop_length);
    return loop_.first + loop_pos;
}

double Sampler::GenerateSample(double current_note_time, double frequency,
                               double duration, double velocity) {
    if (sample_data_.empty()) {
        return 0.0;
    }
    if (current_note_time < 0 || current_note_time >= duration + release_) {
        return 0;
    }

    double speed = frequency / root_freq_;
    double sample_pos = CalculateSamplePos(current_note_time, speed);
    if (sample_pos == -1.0) {
        return 0.0;
    }

    int index = static_cast<int>(sample_pos);

    if (index >= sample_data_.size() || index < 0) {
        return 0.0;
    }

    double sample_value = sample_data_[index];

    double amplitude = velocity / 100;

    sample_value *= amplitude;

    return ApplyAttackRelease(current_note_time, sample_value, duration);
}