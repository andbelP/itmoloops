#pragma once

#include <string>
#include <utility>

#include "error.hpp"

template<typename T>
struct Result {
    T value;
    Error error;
    
    Result(T&& val) : value(std::move(val)), error() {}
    
    Result(Error err) :value(), error(std::move(err)) {}
    
    Result(ErrorType error_type, std::string message) 
        : error(error_type, std::move(message)) {}

    Result(Result&& other) = default;
    Result& operator=(Result&& other) = default;
    
    Result(const Result&) = delete;
    Result& operator=(const Result&) = delete;
    
    bool Ok() const { return error.Ok(); }
    
    ~Result() = default;
};
