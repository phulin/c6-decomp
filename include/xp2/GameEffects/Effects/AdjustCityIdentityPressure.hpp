#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityIdentityPressure : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a3250
    static const char * GetTypeName();
    // XP2 declaration 0x23a3260
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435b30
    virtual ~AdjustCityIdentityPressure();
    // XP2 declaration 0x257b2b0
    AdjustCityIdentityPressure();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
