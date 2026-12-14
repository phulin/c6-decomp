#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityIdentityPerCitizen : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a2ff0
    static const char * GetTypeName();
    // XP2 declaration 0x23a3000
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435af0
    virtual ~AdjustCityIdentityPerCitizen();
    // XP2 declaration 0x257a7e0
    AdjustCityIdentityPerCitizen();
private:
    GameCore::FixedPoint m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
