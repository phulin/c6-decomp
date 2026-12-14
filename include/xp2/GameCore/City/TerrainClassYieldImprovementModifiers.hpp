#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class TerrainClassYieldImprovementModifiers {
public:
    // XP2 declaration 0x289cee0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::ImprovementTypes m_eImprovementType;  // 0x0
    GameCore::YieldTypes m_eYieldType;  // 0x4
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameCore::City
