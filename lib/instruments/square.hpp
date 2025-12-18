#pragma once


#include "instrument.hpp"

class Square : public Instrument{
private:
    int duty_cycle_;
public:
    Square(double attack, double release, int duty_cycle) : Instrument(attack, release), duty_cycle_(duty_cycle) {}
    double GenerateSample(double current_note_time, double frequency, double duration, double velocity) override;

};