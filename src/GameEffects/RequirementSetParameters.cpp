#include "GameEffects/RequirementSetParameters.hpp"

#include <utility>

namespace GameEffects {

// Linux XP2 RVA 0x241e130
RequirementSetParameters::RequirementSetParameters(GameEffects::Instance& gameEffects,
                                                   GameEffects::RequirementSetDefinitionReference definition,
                                                   GameEffects::ModifierObjectReference context,
                                                   GameEffects::ModifierObjectReference subject)
    : GameEffects(gameEffects), Definition(std::move(definition)),
      Context(std::move(context)), Subject(std::move(subject)) {}

// Linux XP2 RVA 0x241e170
RequirementSetParameters::~RequirementSetParameters() = default;

} // namespace GameEffects
