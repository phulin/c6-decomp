#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityYieldPerFlood : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23cf6f0
    static const char * GetTypeName();
    // XP2 declaration 0x23cf700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24377b0
    virtual ~AdjustCityYieldPerFlood();
    // XP2 declaration 0x25eea80
    AdjustCityYieldPerFlood();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
