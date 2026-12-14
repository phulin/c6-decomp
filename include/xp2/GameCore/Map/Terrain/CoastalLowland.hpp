#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Terrain {

// Native base: public GameCore::Map::Reflection::CoastalLowLand1
class CoastalLowland {
public:
    // XP2 declaration 0x2df30a0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
};

} // namespace xp2::GameCore::Map::Terrain
