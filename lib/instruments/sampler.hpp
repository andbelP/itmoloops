#pragma once

#include <vector>

#include "../errors/status.hpp"
#include "instrument.hpp"

class Sampler : public Instrument {
    std::vector<double> sample_data_;

    double root_freq_;

    int sample_rate_;

    std::pair<int, int> loop_;
    bool has_loop_;

    double CalculateSamplePos(double current_note_time, double speed);

   public:
    Sampler(double attack, double release, std::vector<double> data,
            double root_freq, int sample_rate, int loop_start = -1,
            int loop_end = -1.)
        : Instrument(attack, release),
          root_freq_(root_freq),
          sample_rate_(sample_rate),
          sample_data_(data),
          loop_({loop_start, loop_end}),
          has_loop_(loop_.first != -1) {}

    double GenerateSample(double current_note_time, double frequency,
                          double duration, double velocity) override;
};