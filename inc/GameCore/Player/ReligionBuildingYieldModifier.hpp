#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/YieldTypes.hpp"

namespace GameCore::Player {

struct ReligionBuildingYieldModifier {
    GameCore::YieldTypes m_eYield;
    int m_iMultiplier;
    bool m_bFounderOnly;
    // XP2 declaration 0x2b62570
    ReligionBuildingYieldModifier();
    // XP2 declaration 0x2b62850
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
