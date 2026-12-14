#pragma once

#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

namespace Simulation {

// Ordered declarations made against the shared default variant manager.
// A missing type is a name-only registration, distinct from the wire value.
using VariantKeys = std::vector<std::pair<std::uint32_t, std::optional<std::uint32_t>>>;

} // namespace Simulation
