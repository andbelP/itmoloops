#include <cstdint>
#include <cstring>
#include <fstream>
#include <utility>

#include "../errors/error.hpp"
#include "../errors/result.hpp"
#include "../errors/status.hpp"

namespace filetools {

constexpr int kBitsInByte = 8;
constexpr int kSizeOfUInt64 = 8;
constexpr int kSizeOfUInt32 = 4;
constexpr int kSizeOfUInt16 = 2;
constexpr int kSizeOfUInt8 = 1;

Status WriteUInt64(const uint64_t& num_to_write, std::fstream& file_to_write) {
    if (!file_to_write.is_open()) {
        return Status(ErrorType::kFileSystemError,
                      "WriteUInt64: fstream must be opened!");
    }

    uint64_t num = num_to_write;
    unsigned char byte;
    for (int i = 0; i < kSizeOfUInt64; i++) {
        byte = num & 0xFF;
        file_to_write.put(byte);
        num = num >> kBitsInByte;
    }

    if (!file_to_write.good()) {
        return Status(ErrorType::kFileSystemError,
                      "WriteUInt64: error while writing number");
    }
    return Status();
}

Result<uint64_t> ReadUInt64(std::fstream& file_to_read) {
    if (!file_to_read.is_open()) {
        return Result<uint64_t>(ErrorType::kFileSystemError,
                                "ReadUInt64: fstream must be opened!");
    }

    uint64_t result = 0;
    for (int i = 0; i < kSizeOfUInt64; i++) {
        unsigned char byte = file_to_read.get();
        result = result | static_cast<uint64_t>(byte) << i * kBitsInByte;
    }

    if (!file_to_read.good()) {
        return Result<uint64_t>(ErrorType::kFileSystemError,
                                "ReadUInt64: error while reading number");
    }
    return Result(std::move(result));
}

Status WriteUInt32(const uint32_t& num_to_write, std::fstream& file_to_write) {
    if (!file_to_write.is_open()) {
        return Status(ErrorType::kFileSystemError,
                      "WriteUInt32: fstream must be opened!");
    }

    uint32_t num = num_to_write;
    unsigned char byte;
    for (int i = 0; i < kSizeOfUInt32; i++) {
        byte = num & 0xFF;
        file_to_write.put(byte);
        num = num >> kBitsInByte;
    }

    if (!file_to_write.good()) {
        return Status(ErrorType::kFileSystemError,
                      "WriteUInt32: error while writing number");
    }
    return Status();
}

Result<uint32_t> ReadUInt32(std::fstream& file_to_read) {
    if (!file_to_read.is_open()) {
        return Result<uint32_t>(ErrorType::kFileSystemError,
                                "ReadUInt32: fstream must be opened!");
    }

    uint32_t result = 0;
    for (int i = 0; i < kSizeOfUInt32; i++) {
        unsigned char byte = file_to_read.get();
        result = result | static_cast<uint32_t>(byte) << i * kBitsInByte;
    }

    if (!file_to_read.good()) {
        return Result<uint32_t>(ErrorType::kFileSystemError,
                                "ReadUInt32: error while reading number");
    }
    return Result(std::move(result));
}

Status WriteUInt16(const uint16_t& num_to_write, std::fstream& file_to_write) {
    if (!file_to_write.is_open()) {
        return Status(ErrorType::kFileSystemError,
                      "WriteUInt16: fstream must be opened!");
    }

    uint16_t num = num_to_write;
    unsigned char byte;
    for (int i = 0; i < kSizeOfUInt16; i++) {
        byte = num & 0xFF;
        file_to_write.put(byte);
        num = num >> kBitsInByte;
    }

    if (!file_to_write.good()) {
        return Status(ErrorType::kFileSystemError,
                      "WriteUInt16: error while writing number");
    }
    return Status();
}

Result<uint16_t> ReadUInt16(std::fstream& file_to_read) {
    if (!file_to_read.is_open()) {
        return Result<uint16_t>(ErrorType::kFileSystemError,
                                "ReadUInt16: fstream must be opened!");
    }

    uint16_t result = 0;
    for (int i = 0; i < kSizeOfUInt16; i++) {
        unsigned char byte = file_to_read.get();
        result = result | static_cast<uint16_t>(byte) << i * kBitsInByte;
    }

    if (!file_to_read.good()) {
        return Result<uint16_t>(ErrorType::kFileSystemError,
                                "ReadUInt16: error while reading number");
    }
    return Result(std::move(result));
}

Status WriteUInt8(const uint8_t& num, std::fstream& file_to_write) {
    if (!file_to_write.is_open()) {
        return Status(ErrorType::kFileSystemError,
                      "WriteUInt8: fstream must be opened!");
    }

    file_to_write.put(static_cast<unsigned char>(num));

    if (!file_to_write.good()) {
        return Status(ErrorType::kFileSystemError,
                      "WriteUInt8: error while writing number");
    }
    return Status();
}

Result<uint8_t> ReadUInt8(std::fstream& file_to_read) {
    if (!file_to_read.is_open()) {
        return Result<uint8_t>(ErrorType::kFileSystemError,
                               "ReadUInt8: fstream must be opened!");
    }

    unsigned char buffer = file_to_read.get();

    if (!file_to_read.good()) {
        return Result<uint8_t>(ErrorType::kFileSystemError,
                               "ReadUInt8: error while reading number");
    }
    return Result(static_cast<uint8_t>(std::move(buffer)));
}

}  // namespace filetools