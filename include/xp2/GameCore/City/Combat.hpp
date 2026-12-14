#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class Combat {
public:
    // XP2 declaration 0x2872030
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x28adcb0
    Combat();
    // XP2 declaration 0x28ae750
    ~Combat();
    // XP2 declaration 0x28ae770
    GameCore::City::Combat & operator=(GameCore::City::Combat &&);
private:
    xp2::Type<"GameCore::ParentPtr<GameCore::City::Instance>"> m_pkCity;  // 0x0
    int m_iOuterDefenseStrengthModifier;  // 0x8
    int m_iInnerDefenseStrengthModifier;  // 0xc
    int m_iRangedStrikeStrengthModifier;  // 0x10
    int m_iHitPointsModifier;  // 0x14
    bool m_bSiegeProtection;  // 0x18
    int m_iAntiAirDefenseBonus;  // 0x1c
    int m_iCityCombatBonus;  // 0x20
    int m_iCityFriendlyCombatBonus;  // 0x24
    int m_iAttackRangeModifier;  // 0x28
};

} // namespace xp2::GameCore::City
