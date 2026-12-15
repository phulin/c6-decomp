#pragma once

#include "XP2/Types.hpp"

class AutoVariableString;

namespace GameCore::City {

class YieldPerTerrainType {
public:
    YieldPerTerrainType();
    // XP2 declaration 0x289cd50
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    YieldPerTerrainType& operator=(const YieldPerTerrainType&);
    YieldPerTerrainType(const YieldPerTerrainType&);
    YieldPerTerrainType(YieldPerTerrainType&&) noexcept;
    YieldPerTerrainType& operator=(YieldPerTerrainType&&) noexcept;

    [[nodiscard]] bool Matches(TerrainTypes terrain, YieldTypes yield, FixedPoint amount) const;

    GameCore::TerrainTypes m_eTerrainType;  // 0x0
    GameCore::YieldTypes m_eYieldType;  // 0x4
    GameCore::FixedPoint m_xAmount;  // 0x8
};

} // namespace GameCore::City
