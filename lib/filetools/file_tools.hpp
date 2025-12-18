#pragma once

#include <cstdint>
#include <fstream>

#include "../errors/error.hpp"
#include "../errors/result.hpp"
#include "../errors/status.hpp"

namespace filetools {

Status WriteUInt64(const uint64_t& num, std::fstream& file_to_write);

Result<uint64_t> ReadUInt64(std::fstream& file_to_write);

Status WriteUInt32(const uint32_t& num, std::fstream& file_to_write);

Result<uint32_t> ReadUInt32(std::fstream& file_to_write);

Status WriteUInt16(const uint16_t& num, std::fstream& file_to_write);

Result<uint16_t> ReadUInt16(std::fstream& file_to_write);

Status WriteUInt8(const uint8_t& num, std::fstream& file_to_write);

Result<uint8_t> ReadUInt8(std::fstream& file_to_write);

}  // namespace filetools