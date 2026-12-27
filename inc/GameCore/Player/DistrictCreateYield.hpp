#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/YieldTypes.hpp"

namespace GameCore::Player {

struct DistrictCreateYield {
    GameCore::DistrictTypes m_eDistrict;
    GameCore::YieldTypes m_eYield;
    int m_iAmount;
    bool m_bYieldBasedOnAppeal;
    bool m_bMustReplaceImprovement;
    GameCore::ImprovementTypes m_eImprovement;
    // XP2 declaration 0x2ae4850
    AutoVariableString toString() const;
    // XP2 declaration 0x2ae4340
    DistrictCreateYield();
};

} // namespace GameCore::Player
