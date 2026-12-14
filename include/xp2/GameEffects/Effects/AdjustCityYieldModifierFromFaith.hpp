#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityYieldModifierFromFaith : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2349470
    static const char * GetTypeName();
    // XP2 declaration 0x2349480
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431700
    virtual ~AdjustCityYieldModifierFromFaith();
    // XP2 declaration 0x247e230
    AdjustCityYieldModifierFromFaith();
private:
    GameCore::YieldTypes m_YieldType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
