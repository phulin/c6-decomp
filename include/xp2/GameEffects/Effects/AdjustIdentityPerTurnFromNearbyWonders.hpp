#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustIdentityPerTurnFromNearbyWonders : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d18f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d1900
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437ae0
    virtual ~AdjustIdentityPerTurnFromNearbyWonders();
    // XP2 declaration 0x25f6e60
    AdjustIdentityPerTurnFromNearbyWonders();
private:
    bool m_DomesticCities;  // 0x8
    bool m_ForeignCities;  // 0x9
    GameCore::FixedPoint m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
