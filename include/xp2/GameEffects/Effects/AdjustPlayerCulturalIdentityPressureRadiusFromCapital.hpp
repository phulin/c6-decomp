#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerCulturalIdentityPressureRadiusFromCapital : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a5ba0
    static const char * GetTypeName();
    // XP2 declaration 0x23a5bb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435fb0
    virtual ~AdjustPlayerCulturalIdentityPressureRadiusFromCapital();
    // XP2 declaration 0x2586570
    AdjustPlayerCulturalIdentityPressureRadiusFromCapital();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
