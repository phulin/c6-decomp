#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityYieldFromPoweredBuilding : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23cf5d0
    static const char * GetTypeName();
    // XP2 declaration 0x23cf5e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437790
    virtual ~AdjustCityYieldFromPoweredBuilding();
    // XP2 declaration 0x25ee520
    AdjustCityYieldFromPoweredBuilding();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
