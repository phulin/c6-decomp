#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class TradeRouteEffect : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x23af6b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2436f10
    virtual ~TradeRouteEffect();
    // XP2 declaration 0x2592790
    TradeRouteEffect();
};

} // namespace xp2::GameEffects::Effects
