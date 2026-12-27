#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }

#include "GameEffects/Effects/BaseEffect.hpp"
#include "GameEffects/GovernorReference.hpp"
#include "GameEffects/ModifierObjectReference.hpp"

namespace GameEffects::Effects {

class GovernorEffect : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x25834f0
    GovernorEffect() = default;
    GovernorEffect(const GameEffects::Effects::GovernorEffect &);
    GovernorEffect(GameEffects::Effects::GovernorEffect &&);
    GameEffects::Effects::GovernorEffect & operator=(const GameEffects::Effects::GovernorEffect &);
    GameEffects::Effects::GovernorEffect & operator=(GameEffects::Effects::GovernorEffect &&);
    // XP2 declaration 0x2436d00
    virtual ~GovernorEffect() = default;
    // XP2 declaration 0x23adf00
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23adf10
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    virtual bool Apply(GameEffects::GovernorReference) = 0;
    // XP2 declaration 0x23adf50
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    virtual bool Remove(GameEffects::GovernorReference) = 0;
};

} // namespace GameEffects::Effects
