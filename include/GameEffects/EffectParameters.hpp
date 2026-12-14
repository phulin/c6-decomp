#pragma once

#include "XP2/Types.hpp"

namespace GameEffects {

class EffectParameters {
public:
    EffectParameters(GameEffects::Instance& gameEffects,
                     GameEffects::ModifierDefinitionReference definition,
                     GameEffects::ModifierObjectReference owner);
    ~EffectParameters();

    GameEffects::Instance& GameEffects;
    GameEffects::ModifierDefinitionReference Definition;
    GameEffects::ModifierObjectReference Owner;
};

} // namespace GameEffects
