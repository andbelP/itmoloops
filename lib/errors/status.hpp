#pragma once

#include <string>

#include "error.hpp"

struct Status{

    Error error;

    Status() : error(Error()) {};
    Status(Error _error) : error(_error){};
    Status(ErrorType _error_type, std::string message) : error(Error(_error_type, message)){}

    bool Ok(){
        return error.Ok();
    }
};



