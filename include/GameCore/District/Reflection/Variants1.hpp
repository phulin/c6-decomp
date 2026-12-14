#pragma once

#include "XP2/Types.hpp"
#include "Types/Vector.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"

namespace GameCore::District::Reflection {

class Variants1 {
public:
    Variants1();
    ~Variants1();
    Variants1(GameCore::District::Reflection::Variants1 &&);
    Variants1(const GameCore::District::Reflection::Variants1 &);
    GameCore::District::Reflection::Variants1 & operator=(const GameCore::District::Reflection::Variants1 &);

    GameCore::PlayerTypes m_eOwner;  // 0x0
    unsigned int m_iCityID;  // 0x4
    int m_iGarrisonDamage;  // 0x8
    int m_iOuterDefensesDamage;  // 0xc
    int m_iRemainingAttacks;  // 0x10
    int m_iExtraRegionalRange;  // 0x14
    int m_iExtraRegionalEntertainment;  // 0x18
    bool m_bIsComplete;  // 0x1c
    bool m_bIsPillaged;  // 0x1d
    bool m_bUnderSiege;  // 0x1e
    int m_iAirSlots;  // 0x20
    ::Types::Vector<GameCore::Player::ComponentID, ::Types::LinearAlloc::Default<1, 0>> m_aChildUnits;  // 0x28
};

} // namespace GameCore::District::Reflection
