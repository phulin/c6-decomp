#pragma once

#include "Libraries.hpp"

class AutoVariableString;

namespace GameCore::Player {

struct CasusBelliData {
    bool m_bHolyWar;
    bool m_bReconquestWar;
    bool m_bLiberationWar;
    bool m_bProtectorateWar;
    bool m_bColonialWar;
    bool m_bTerritorialWar;
    bool m_bGoldenAgeWar;
    bool m_bRetributionWar;
    bool m_bIdeologicalWar;
    // XP2 declaration 0x2ab8d10
    AutoVariableString toString() const;
    // XP2 declaration 0x2acc2f0
    CasusBelliData();
};

} // namespace GameCore::Player
