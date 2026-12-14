#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class CasusBelliData {
public:
    // XP2 declaration 0x2ab8d10
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2acc2f0
    CasusBelliData();
private:
    bool m_bHolyWar;  // 0x0
    bool m_bReconquestWar;  // 0x1
    bool m_bLiberationWar;  // 0x2
    bool m_bProtectorateWar;  // 0x3
    bool m_bColonialWar;  // 0x4
    bool m_bTerritorialWar;  // 0x5
    bool m_bGoldenAgeWar;  // 0x6
    bool m_bRetributionWar;  // 0x7
    bool m_bIdeologicalWar;  // 0x8
};

} // namespace xp2::GameCore::Player
