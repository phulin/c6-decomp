#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustModifiedFreePowerInCity : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23d1dc0
    static const char * GetTypeName();
    // XP2 declaration 0x23d1dd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437b60
    virtual ~AdjustModifiedFreePowerInCity();
    // XP2 declaration 0x25f83f0
    AdjustModifiedFreePowerInCity();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
