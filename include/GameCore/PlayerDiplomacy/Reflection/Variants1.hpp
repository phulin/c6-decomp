#pragma once

#include "xp2/types.hpp"
#include <array>
#include <string>

namespace GameCore::PlayerDiplomacy::Reflection {

// Implicit special members.
// Linux XP2 RVA 0x27cf120 0x27cf130 0x27cf150 0x27d0180 0x27d0850
class Variants1 {
public:
    std::array<bool, 64> m_bAtWarWith;  // 0x0
    std::array<int, 64> m_iMetTurn;  // 0x40
    std::array<bool, 64> m_bCanDeclareWarOn;  // 0x140
    std::array<bool, 64> m_bCanLiberateCityTo;  // 0x180
    std::array<bool, 64> m_bCanMakePeaceWith;  // 0x1c0
    std::array<bool, 64> m_bIsEnforcingBorders;  // 0x200
    std::array<int, 64> m_iAtWarChangeTurn;  // 0x240
    std::array<GameCore::DiplomaticVisibilityTypes, 64> m_diplomaticVisibility;  // 0x340
    std::array<int, 64> m_iAllianceLevel;  // 0x440
    std::array<int, 64> m_iAlliancePoints;  // 0x540
    std::array<int, 64> m_iAlliancePointsForLevel;  // 0x640
    std::array<int, 64> m_iAlliancePointsPerTurn;  // 0x740
    std::array<int, 64> m_iAllianceType;  // 0x840
    std::array<int, 64> m_iAllianceTurnsToExpiration;  // 0x940
    std::array<std::string, 64> m_sAlliancePointTooltips;  // 0xa40
    std::array<int, 64> m_iGrievances;  // 0xc40
    int m_iSpyCapacity;  // 0xd40
};

} // namespace GameCore::PlayerDiplomacy::Reflection
