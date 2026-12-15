#pragma once

#include "Serialization/MessageStream.hpp"

#include <algorithm>
#include <span>

namespace Simulation::MessageStream {
namespace Detail {
template<class T>
bool write_array(std::ostream& out, std::span<const T> src) {
    Write(out, std::uint32_t(src.size()));
    const auto bytes = std::uint32_t(src.size_bytes());
    for (const auto value : src.first(bytes / sizeof(T))) Write(out, value);
    return true;
}

template<class T>
std::uint32_t read_array(std::istream& in, std::span<T> dest) {
    std::uint32_t count;
    Read(in, count);
    const auto copied = std::min(count, std::uint32_t(dest.size()));
    for (auto& value : dest.first(copied)) Read(in, value);
    // The stream consumes the excess in bytes, with a 32-bit byte count.
    const auto extra = std::uint32_t((count - copied) * sizeof(T));
    if (extra && in.ignore(extra).gcount() != extra) throw std::runtime_error("short array tail");
    return count;
}
} // namespace Detail

bool WriteArray(std::ostream& out, std::span<const std::uint32_t> src);
std::uint32_t ReadArray(std::istream& in, std::span<std::uint32_t> dest);
bool WriteArray(std::ostream& out, std::span<const std::int32_t> src);
std::uint32_t ReadArray(std::istream& in, std::span<std::int32_t> dest);
bool WriteArray(std::ostream& out, std::span<const std::uint16_t> src);
std::uint32_t ReadArray(std::istream& in, std::span<std::uint16_t> dest);
bool WriteArray(std::ostream& out, std::span<const std::int16_t> src);
std::uint32_t ReadArray(std::istream& in, std::span<std::int16_t> dest);
bool WriteArray(std::ostream& out, std::span<const bool> src);
std::uint32_t ReadArray(std::istream& in, std::span<bool> dest);
} // namespace Simulation::MessageStream
