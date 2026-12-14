#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class GovernorEffect : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x23adf00
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2436d00
    virtual ~GovernorEffect();
    // XP2 declaration 0x25834f0
    GovernorEffect();
};

} // namespace xp2::GameEffects::Effects
