#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityIdentityPressureFromAges : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a3370
    static const char * GetTypeName();
    // XP2 declaration 0x23a3380
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435b50
    virtual ~AdjustCityIdentityPressureFromAges();
    // XP2 declaration 0x257b810
    AdjustCityIdentityPressureFromAges();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
