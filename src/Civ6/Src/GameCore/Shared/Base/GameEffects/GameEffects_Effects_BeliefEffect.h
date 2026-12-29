#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_BaseEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class BeliefEffect : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x246b030
    BeliefEffect() = default;
    BeliefEffect(const GameEffects::Effects::BeliefEffect &);
    BeliefEffect(GameEffects::Effects::BeliefEffect &&);
    GameEffects::Effects::BeliefEffect & operator=(const GameEffects::Effects::BeliefEffect &);
    GameEffects::Effects::BeliefEffect & operator=(GameEffects::Effects::BeliefEffect &&);
    // XP2 declaration 0x2433b60
    virtual ~BeliefEffect() = default;
    // XP2 declaration 0x235e8b0
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    virtual bool Apply(GameEffects::BeliefReference) = 0;
    // XP2 declaration 0x235e8f0
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x235e930
    virtual bool Remove(GameEffects::BeliefReference player);
};

} // namespace GameEffects::Effects
