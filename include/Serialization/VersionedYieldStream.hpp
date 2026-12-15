#pragma once

#include "Serialization/YieldArrayStream.hpp"

namespace Simulation::MessageStream {

// The int fallback is expressed in whole units, unlike the raw Q8 wire values.
bool ReadVersionedYields(std::istream& in, std::span<const std::uint32_t> yields,
                                std::span<std::int32_t> values, std::int32_t version,
                                std::int32_t first, std::int32_t whole);

} // namespace Simulation::MessageStream
