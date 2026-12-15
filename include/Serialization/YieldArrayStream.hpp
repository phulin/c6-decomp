#pragma once

#include "Serialization/MessageStream.hpp"

#include <algorithm>
#include <span>

namespace Simulation::MessageStream {

// Definitions in collection index order. The values are signed raw Q8.
struct YieldArrayStream {
    std::span<const std::uint32_t> yields;

    [[nodiscard]] std::int32_t YieldIndex(std::uint32_t key) const;

    bool WriteYields(std::ostream& out, std::span<const std::int32_t> values) const;

    bool ReadYields(std::istream& in, std::span<std::int32_t> values) const;
};

} // namespace Simulation::MessageStream
