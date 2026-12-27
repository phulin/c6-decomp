#pragma once

#include "Libraries.hpp"

namespace GameEffects { class Instance; }

#include "GameEffects/ModifierDefinitionReference.hpp"
#include "GameEffects/ModifierObjectReference.hpp"

namespace GameEffects {

struct EffectParameters {
    GameEffects::Instance & GameEffects;
    GameEffects::ModifierDefinitionReference Definition;
    GameEffects::ModifierObjectReference Owner;
    // XP2 declaration 0x241b760
    EffectParameters(GameEffects::Instance & gameEffects, GameEffects::ModifierDefinitionReference definition, GameEffects::ModifierObjectReference owner);
};

} // namespace GameEffects
