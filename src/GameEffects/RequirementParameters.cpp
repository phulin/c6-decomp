#include "GameEffects/RequirementParameters.hpp"

#include <utility>

namespace GameEffects {

// Linux XP2 RVA 0x241e040
RequirementParameters::RequirementParameters(GameEffects::Instance& gameEffects,
                                             GameEffects::RequirementDefinitionReference definition,
                                             GameEffects::ModifierObjectReference context,
                                             GameEffects::ModifierObjectReference subject)
    : GameEffects(gameEffects), Definition(std::move(definition)),
      Context(std::move(context)), Subject(std::move(subject)) {}

// Linux XP2 RVA 0x241e080
RequirementParameters::~RequirementParameters() = default;

} // namespace GameEffects
