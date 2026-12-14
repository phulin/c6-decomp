#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityRequiredPower : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23cf2a0
    static const char * GetTypeName();
    // XP2 declaration 0x23cf2b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437730
    virtual ~AdjustCityRequiredPower();
    // XP2 declaration 0x25ed500
    AdjustCityRequiredPower();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
