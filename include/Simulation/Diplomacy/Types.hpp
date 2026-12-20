#pragma once

#include <cstdint>

namespace Simulation::Diplomacy {

using Int = std::int32_t;
using Id = std::uint32_t;

inline constexpr Int incoming = 0, outgoing = 1, either = 2;

[[nodiscard]] Id MakeID(Int first, Int second);

} // namespace Simulation::Diplomacy
