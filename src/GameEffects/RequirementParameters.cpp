#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Instance.hpp"
#include "au/GameEffects/RequirementParameters.cpp.h"

namespace GameEffects {

// Linux XP2 RVA 0x241e040
RequirementParameters::RequirementParameters(GameEffects::Instance & gameEffects, GameEffects::RequirementDefinitionReference definition, GameEffects::ModifierObjectReference context, GameEffects::ModifierObjectReference subject)
    : GameEffects(gameEffects), Definition(std::move(definition)),
      Context(std::move(context)), Subject(std::move(subject)) {}

} // namespace GameEffects
