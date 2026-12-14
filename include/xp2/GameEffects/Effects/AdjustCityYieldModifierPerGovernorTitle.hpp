#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityYieldModifierPerGovernorTitle : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a3ec0
    static const char * GetTypeName();
    // XP2 declaration 0x23a3ed0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435cb0
    virtual ~AdjustCityYieldModifierPerGovernorTitle();
    // XP2 declaration 0x257f360
    AdjustCityYieldModifierPerGovernorTitle();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    GameCore::FixedPoint m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
