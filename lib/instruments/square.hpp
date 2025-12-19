#pragma once

#include "instrument.hpp"

class Square : public Instrument {
   private:
    double duty_cycle_;

   public:
    Square(double attack, double release, int duty_cycle)
        : Instrument(attack, release),
          duty_cycle_(static_cast<double>(duty_cycle) / 100.0) {}
    double GenerateSample(double current_note_time, double frequency,
                          double duration, double velocity) override;
};