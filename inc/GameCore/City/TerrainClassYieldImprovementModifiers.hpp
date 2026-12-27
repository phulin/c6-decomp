#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/YieldTypes.hpp"

namespace GameCore::City {

struct TerrainClassYieldImprovementModifiers {
    GameCore::ImprovementTypes m_eImprovementType;
    GameCore::YieldTypes m_eYieldType;
    int m_iAmount;
    // XP2 declaration 0x289cee0
    AutoVariableString toString() const;
};

} // namespace GameCore::City
