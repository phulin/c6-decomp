#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityGreatPersonPointsModifier : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a2e30
    static const char * GetTypeName();
    // XP2 declaration 0x23a2e40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435ab0
    virtual ~AdjustCityGreatPersonPointsModifier();
    // XP2 declaration 0x2579cf0
    AdjustCityGreatPersonPointsModifier();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
