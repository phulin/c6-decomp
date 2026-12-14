#include "GameEffects/EffectParameters.hpp"

#include <utility>

namespace GameEffects {

// Linux XP2 RVA 0x241b760
EffectParameters::EffectParameters(GameEffects::Instance& gameEffects,
                                   GameEffects::ModifierDefinitionReference definition,
                                   GameEffects::ModifierObjectReference owner)
    : GameEffects(gameEffects), Definition(std::move(definition)), Owner(std::move(owner)) {}

// Linux XP2 RVA 0x241b800
EffectParameters::~EffectParameters() = default;

} // namespace GameEffects
