#include "gain.hpp"

Status Gain::ApplyEffect(std::vector<double>& buffer){
    for(auto& sample : buffer){
        sample*=gain_;
    }
    return {};
}