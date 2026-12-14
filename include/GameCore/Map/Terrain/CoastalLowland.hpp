#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Map::Terrain {

// Native base: public GameCore::Map::Reflection::CoastalLowLand1
class CoastalLowland {
public:
    // XP2 declaration 0x2df30a0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Map::Terrain
