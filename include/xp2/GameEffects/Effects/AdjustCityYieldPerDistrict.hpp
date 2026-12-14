#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityYieldPerDistrict : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2349590
    static const char * GetTypeName();
    // XP2 declaration 0x23495a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431720
    virtual ~AdjustCityYieldPerDistrict();
    // XP2 declaration 0x247e790
    AdjustCityYieldPerDistrict();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
