#pragma once

#include <cstdint>

namespace Simulation::Stats {

using Int = std::int32_t;
using Hash = std::uint32_t;

enum class Signal { transfer, damage };

} // namespace Simulation::Stats
