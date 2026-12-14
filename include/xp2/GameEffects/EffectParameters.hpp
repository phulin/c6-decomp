#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class EffectParameters {
public:
    // XP2 declaration 0x241b760
    EffectParameters(GameEffects::Instance & gameEffects, GameEffects::ModifierDefinitionReference definition, GameEffects::ModifierObjectReference owner);
    // XP2 declaration 0x241b800
    ~EffectParameters();
private:
    xp2::Type<"GameEffects::Instance &"> GameEffects;  // 0x0
    GameEffects::ModifierDefinitionReference Definition;  // 0x8
    GameEffects::ModifierObjectReference Owner;  // 0x18
};

} // namespace xp2::GameEffects
