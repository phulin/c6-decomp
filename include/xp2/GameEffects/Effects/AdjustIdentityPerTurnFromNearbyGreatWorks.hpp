#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustIdentityPerTurnFromNearbyGreatWorks : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d16f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d1700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437ac0
    virtual ~AdjustIdentityPerTurnFromNearbyGreatWorks();
    // XP2 declaration 0x25f68c0
    AdjustIdentityPerTurnFromNearbyGreatWorks();
private:
    bool m_DomesticCities;  // 0x8
    bool m_ForeignCities;  // 0x9
    GameCore::FixedPoint m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
