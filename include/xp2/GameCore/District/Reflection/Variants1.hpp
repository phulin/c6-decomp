#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::District::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x2726780
    Variants1();
    // XP2 declaration 0x27267c0
    ~Variants1();
    // XP2 declaration 0x2726ba0
    Variants1(GameCore::District::Reflection::Variants1 &&);
    // XP2 declaration 0x2727530
    Variants1(const GameCore::District::Reflection::Variants1 &);
    // XP2 declaration 0x2728720
    GameCore::District::Reflection::Variants1 & operator=(const GameCore::District::Reflection::Variants1 &);
private:
    GameCore::PlayerTypes m_eOwner;  // 0x0
    GameCore::IDType m_iCityID;  // 0x4
    int m_iGarrisonDamage;  // 0x8
    int m_iOuterDefensesDamage;  // 0xc
    int m_iRemainingAttacks;  // 0x10
    int m_iExtraRegionalRange;  // 0x14
    int m_iExtraRegionalEntertainment;  // 0x18
    bool m_bIsComplete;  // 0x1c
    bool m_bIsPillaged;  // 0x1d
    bool m_bUnderSiege;  // 0x1e
    int m_iAirSlots;  // 0x20
    GameCore::District::Reflection::ComponentIDArray m_aChildUnits;  // 0x28
};

} // namespace xp2::GameCore::District::Reflection
