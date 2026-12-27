#pragma once

#include "Libraries.hpp"

#include "GameEffects/Effects/BaseEffect.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class PlayerEffect : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x2468a90
    PlayerEffect() = default;
    PlayerEffect(const GameEffects::Effects::PlayerEffect &);
    PlayerEffect(GameEffects::Effects::PlayerEffect &&);
    GameEffects::Effects::PlayerEffect & operator=(const GameEffects::Effects::PlayerEffect &);
    GameEffects::Effects::PlayerEffect & operator=(GameEffects::Effects::PlayerEffect &&);
    // XP2 declaration 0x2434d00
    virtual ~PlayerEffect() = default;
    // XP2 declaration 0x2370dc0
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    virtual bool Apply(GameEffects::PlayerReference) = 0;
    // XP2 declaration 0x2370e00
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x2370e40
    virtual bool Remove(GameEffects::PlayerReference player);
};

} // namespace GameEffects::Effects
