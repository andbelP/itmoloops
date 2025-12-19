#pragma once

#include "instrument.hpp"

class Triangle : public Instrument {
   public:
    Triangle(double attack, double release) : Instrument(attack, release) {}
    double GenerateSample(double current_note_time, double frequency,
                          double duration, double velocity) override;
};