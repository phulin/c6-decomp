#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

class CasusBelliData {
public:
    // XP2 declaration 0x2ab8d10
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2acc2f0
    CasusBelliData();
    bool operator==(const CasusBelliData&) const = default;
    bool& operator[](unsigned slot);
    bool operator[](unsigned slot) const;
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

} // namespace GameCore::Player
