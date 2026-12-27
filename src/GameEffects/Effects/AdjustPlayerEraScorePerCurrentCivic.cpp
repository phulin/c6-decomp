#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerCurrentCivic.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerEraScorePerCurrentCivic.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a67a0
const char * AdjustPlayerEraScorePerCurrentCivic::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_CURRENT_CIVIC"; }

// Linux XP2 RVA 0x23a67b0
void AdjustPlayerEraScorePerCurrentCivic::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a67c0
bool AdjustPlayerEraScorePerCurrentCivic::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerCurrentCivic.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic>> autoregAdjustPlayerEraScorePerCurrentCivic;
}
