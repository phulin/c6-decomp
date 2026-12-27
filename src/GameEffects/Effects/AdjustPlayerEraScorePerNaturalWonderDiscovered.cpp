#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerNaturalWonderDiscovered.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerEraScorePerNaturalWonderDiscovered.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a6d90
const char * AdjustPlayerEraScorePerNaturalWonderDiscovered::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_NATURAL_WONDER_DISCOVERED"; }

// Linux XP2 RVA 0x23a6da0
void AdjustPlayerEraScorePerNaturalWonderDiscovered::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a6db0
bool AdjustPlayerEraScorePerNaturalWonderDiscovered::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerNaturalWonderDiscovered.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered>> autoregAdjustPlayerEraScorePerNaturalWonderDiscovered;
}
