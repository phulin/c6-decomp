#pragma once

#include "Libraries.hpp"

#include "GameEffects/Effects/BaseEffect.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class UnitEffect : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x2424860
    UnitEffect() = default;
    UnitEffect(const GameEffects::Effects::UnitEffect &);
    UnitEffect(GameEffects::Effects::UnitEffect &&);
    GameEffects::Effects::UnitEffect & operator=(const GameEffects::Effects::UnitEffect &);
    GameEffects::Effects::UnitEffect & operator=(GameEffects::Effects::UnitEffect &&);
    // XP2 declaration 0x2434e30
    virtual ~UnitEffect() = default;
    // XP2 declaration 0x2371be0
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    virtual bool Apply(GameEffects::UnitReference) = 0;
    // XP2 declaration 0x2371c20
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x2371c60
    virtual bool Remove(GameEffects::UnitReference unit);
};

} // namespace GameEffects::Effects
