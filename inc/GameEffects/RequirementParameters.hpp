#pragma once

#include "Libraries.hpp"

namespace GameEffects { class Instance; }

#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/RequirementDefinitionReference.hpp"

namespace GameEffects {

struct RequirementParameters {
    GameEffects::Instance & GameEffects;
    GameEffects::RequirementDefinitionReference Definition;
    GameEffects::ModifierObjectReference Context;
    GameEffects::ModifierObjectReference Subject;
    // XP2 declaration 0x241e040
    RequirementParameters(GameEffects::Instance & gameEffects, GameEffects::RequirementDefinitionReference definition, GameEffects::ModifierObjectReference context, GameEffects::ModifierObjectReference subject);
};

} // namespace GameEffects
