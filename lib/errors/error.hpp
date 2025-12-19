#pragma once

#include <string>

enum class ErrorType {
    kOk = 0,
    kFileSystemError = 1,
    kReadBeforeGetDataWav = 2,
    kInputFileError = 3,
    kInvalidInstrument = 4,
    kInvalidParameter = 5,
    kInvalidNoteFrequency = 6,
    kInvalidNotesFile = 7
};

struct Error {
    std::string message;
    ErrorType error_type;

    Error() : error_type(ErrorType::kOk) {};
    Error(ErrorType _error, std::string _message)
        : error_type(_error), message(_message) {};

    bool Ok() const { return error_type == ErrorType::kOk; }
};