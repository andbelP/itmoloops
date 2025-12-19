#pragma once

#include "instrument.hpp"

class Sine : public Instrument {
   private:
    static constexpr double kPi = 3.14159265358979323846;

   public:
    Sine(double attack, double release) : Instrument(attack, release) {}
    double GenerateSample(double current_note_time, double frequency,
                          double duration, double velocity) override;
};