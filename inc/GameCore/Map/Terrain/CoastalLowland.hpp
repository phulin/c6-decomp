#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/Map/Reflection/CoastalLowLand1.hpp"

namespace GameCore::Map::Terrain {

class CoastalLowland : public GameCore::Map::Reflection::CoastalLowLand1 {
public:
    // XP2 declaration 0x2df30a0
    AutoVariableString toString() const;
};

} // namespace GameCore::Map::Terrain
