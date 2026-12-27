#pragma once

#include "Libraries.hpp"

namespace GameEffects { class Instance; }

#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/RequirementSetDefinitionReference.hpp"

namespace GameEffects {

struct RequirementSetParameters {
    GameEffects::Instance & GameEffects;
    GameEffects::RequirementSetDefinitionReference Definition;
    GameEffects::ModifierObjectReference Context;
    GameEffects::ModifierObjectReference Subject;
    // XP2 declaration 0x241e130
    RequirementSetParameters(GameEffects::Instance & gameEffects, GameEffects::RequirementSetDefinitionReference definition, GameEffects::ModifierObjectReference context, GameEffects::ModifierObjectReference subject);
};

} // namespace GameEffects
