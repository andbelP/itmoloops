#pragma once

#include <string>
#include <utility>

#include "error.hpp"

template <typename T>
struct Result {
    T value;
    Error error;

    Result(T&& _value) : value(std::move(_value)) {}
    Result(const Error& _error) : error(_error) {}
    Result(Error&& _error) : error(_error) {}

    Result(ErrorType error_type, std::string message)
        : value(), error(error_type, std::move(message)) {}

    Result& operator=(Result&& other) {
        value = std::move(other.value);
        error = std::move(other.error);
        return *this;
    }

    ~Result() = default;
    Result(Result&& other) = default;

    Result(const T&) = delete;
    Result& operator=(const Result&) = delete;
    Result(const Result&) = delete;

    bool Ok() const { return error.Ok(); }
};
