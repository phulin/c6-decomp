#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit {

class MovementModifiers {
public:
    // XP2 declaration 0x2c2cac0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    int m_iExtraMoves;  // 0x0
    int m_iClearTerrainStartMovement;  // 0x4
    int m_iFriendlyTerritoryStartMovement;  // 0x8
    int m_iEnemyTerritoryStartMovement;  // 0xc
    int m_iJumpRange;  // 0x10
    bool m_bEnterForeignLands;  // 0x14
    bool m_bIgnoreRivers;  // 0x15
    bool m_bIgnoreCliffs;  // 0x16
    bool m_bIgnoreShores;  // 0x17
    bool m_bEscortMobility;  // 0x18
    bool m_bCanParadrop;  // 0x19
};

} // namespace xp2::GameCore::Unit
