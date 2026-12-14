#pragma once

#include <cstdint>
#include <iosfwd>
#include <span>

namespace Simulation::TradeOperations { struct Resources; }

namespace Simulation::Map {
bool WriteResourceCounts(std::ostream&, const TradeOperations::Resources&, std::span<const std::int32_t>);
bool ReadResourceCounts(std::istream&, const TradeOperations::Resources&, std::span<std::int32_t>);
} // namespace Simulation::Map
