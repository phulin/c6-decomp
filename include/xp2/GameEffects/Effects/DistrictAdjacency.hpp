#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class DistrictAdjacency : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23ad3a0
    static const char * GetTypeName();
    // XP2 declaration 0x23ad3b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436be0
    // XP2 declaration 0x2436c10
    virtual ~DistrictAdjacency();
    // XP2 declaration 0x259e900
    DistrictAdjacency();
private:
    GameCore::DistrictTypes m_District;  // 0x8
    GameCore::YieldTypes m_Yield;  // 0xc
    int m_TilesRequired;  // 0x10
    int m_Amount;  // 0x14
    GameCore::LocalizationString m_Description;  // 0x18
};

} // namespace xp2::GameEffects::Effects
