#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::City {

class YieldPerTerrainType {
public:
    // XP2 declaration 0x289cb10
    YieldPerTerrainType();
    // XP2 declaration 0x289cd50
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x289e660
    GameCore::City::YieldPerTerrainType & operator=(const GameCore::City::YieldPerTerrainType &);
    // XP2 declaration 0x289e770
    YieldPerTerrainType(const GameCore::City::YieldPerTerrainType &);
    // XP2 declaration 0x28aa970
    YieldPerTerrainType(GameCore::City::YieldPerTerrainType &&);
    // XP2 declaration 0x28aaac0
    GameCore::City::YieldPerTerrainType & operator=(GameCore::City::YieldPerTerrainType &&);
private:
    GameCore::TerrainTypes m_eTerrainType;  // 0x0
    GameCore::YieldTypes m_eYieldType;  // 0x4
    GameCore::FixedPoint m_xAmount;  // 0x8
};

} // namespace GameCore::City
