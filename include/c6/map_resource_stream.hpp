#pragma once

#include <cstdint>
#include <iosfwd>
#include <span>

namespace c6::trade_operations { struct Resources; }

namespace c6::map {
bool WriteResourceCounts(std::ostream&, const trade_operations::Resources&, std::span<const std::int32_t>);
bool ReadResourceCounts(std::istream&, const trade_operations::Resources&, std::span<std::int32_t>);
} // namespace c6::map
