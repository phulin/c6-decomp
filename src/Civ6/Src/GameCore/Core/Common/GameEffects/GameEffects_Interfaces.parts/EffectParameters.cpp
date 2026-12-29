#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "au/GameEffects/EffectParameters.cpp.h"

namespace GameEffects {

// Linux XP2 RVA 0x241b760
EffectParameters::EffectParameters(GameEffects::Instance & gameEffects, GameEffects::ModifierDefinitionReference definition, GameEffects::ModifierObjectReference owner)
    : GameEffects(gameEffects), Definition(std::move(definition)), Owner(std::move(owner)) {}

} // namespace GameEffects
