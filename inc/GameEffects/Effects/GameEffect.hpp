#pragma once

#include "Libraries.hpp"

#include "GameEffects/Effects/BaseEffect.hpp"
#include "GameEffects/GameReference.hpp"
#include "GameEffects/ModifierObjectReference.hpp"

namespace GameEffects::Effects {

class GameEffect : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x248d020
    GameEffect() = default;
    GameEffect(const GameEffects::Effects::GameEffect &);
    GameEffect(GameEffects::Effects::GameEffect &&);
    GameEffects::Effects::GameEffect & operator=(const GameEffects::Effects::GameEffect &);
    GameEffects::Effects::GameEffect & operator=(GameEffects::Effects::GameEffect &&);
    // XP2 declaration 0x2434320
    virtual ~GameEffect() = default;
    // XP2 declaration 0x2369880
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    virtual bool Apply(GameEffects::GameReference) = 0;
    // XP2 declaration 0x23698c0
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x2369900
    virtual bool Remove(GameEffects::GameReference game);
};

} // namespace GameEffects::Effects
