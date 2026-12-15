#pragma once

#include "GameCore/PlotCoord.hpp"

#include <cstdint>

namespace Simulation { using GameCore::PlotCoord; }

namespace Simulation::Initialization {

using Id = std::int32_t;
using Hash = std::uint32_t;
inline constexpr Hash none = 0xffffffffu;
inline constexpr Hash major = 0x253718b0, barbarian = 0xd959ec24, free_cities = 0x04e6b0a0;
inline constexpr PlotCoord invalid{-9999, -9999};

} // namespace Simulation::Initialization
