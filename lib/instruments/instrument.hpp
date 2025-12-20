#pragma once

#include <memory>
#include <vector>

#include "../effects/effect.hpp"

class Instrument {
   protected:
    double attack_;

    double release_;

    std::vector<std::unique_ptr<Effect>> effects_;

    virtual double ApplyAttackRelease(double current_note_time, double amplitude,
                              double duration) {
        if (current_note_time < 0) {
            return 0.0;
        }

        if (attack_ > 0 && current_note_time < attack_) {
            return amplitude * (current_note_time / attack_);
        }

        double release_start = duration;
        if (release_ > 0 && current_note_time >= release_start &&
            current_note_time < release_start + release_) {
            double release_time = current_note_time - release_start;
            return amplitude * (1.0 - release_time / release_);
        }

        if (current_note_time >= release_start + release_) {
            return 0.0;
        }

        return amplitude;
    }

   public:
    virtual ~Instrument() = default;

    Instrument(double attack, double release)
        : attack_(attack), release_(release) {}

    virtual double GenerateSample(double current_note_time, double frequency,
                                  double duration, double velocity) = 0;

    Status AddEffect(std::unique_ptr<Effect> effect) {
        effects_.push_back(std::move(effect));

        return {};
    }

    Status ApplyEffects(std::vector<double>& buffer) {
        for (auto& effect : effects_) {
            Status status = effect->ApplyEffect(buffer);
            if (!status.Ok()) {
                return status;
            }
        }
        return {};
    }

    double GetAttack() { return attack_; }

    double GetRelease() { return release_; }
};