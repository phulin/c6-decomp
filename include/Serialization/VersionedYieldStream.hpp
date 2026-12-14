#pragma once

#include "Serialization/YieldArrayStream.hpp"

namespace Simulation::MessageStream {

// The int fallback is expressed in whole units, unlike the raw Q8 wire values.
// Linux XP2 RVA 0x28c8980
inline bool ReadVersionedYields(std::istream& in, std::span<const std::uint32_t> yields,
                                std::span<std::int32_t> values, std::int32_t version,
                                std::int32_t first, std::int32_t whole) {
    if (version >= first) return YieldArrayStream{yields}.ReadYields(in, values);
    if (values.size() != yields.size()) throw std::invalid_argument("yield array size mismatch");
    std::ranges::fill(values, std::int32_t(std::uint32_t(whole) << 8));
    return true;
}

} // namespace Simulation::MessageStream
