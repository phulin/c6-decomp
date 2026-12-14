#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerEmergencyFavorModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d3410
    static const char * GetTypeName();
    // XP2 declaration 0x23d3420
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437dc0
    virtual ~AdjustPlayerEmergencyFavorModifier();
    // XP2 declaration 0x25fe550
    AdjustPlayerEmergencyFavorModifier();
private:
    bool m_AffectsTarget;  // 0x8
    bool m_AffectsMember;  // 0x9
    int m_iAmount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
