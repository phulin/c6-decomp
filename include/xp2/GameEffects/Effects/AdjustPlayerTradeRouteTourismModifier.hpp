#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerTradeRouteTourismModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23513f0
    static const char * GetTypeName();
    // XP2 declaration 0x2351400
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24324f0
    virtual ~AdjustPlayerTradeRouteTourismModifier();
    // XP2 declaration 0x24a0160
    AdjustPlayerTradeRouteTourismModifier();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
