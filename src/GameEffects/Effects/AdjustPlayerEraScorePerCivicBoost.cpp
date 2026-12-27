#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerCivicBoost.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerEraScorePerCivicBoost.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a62e0
const char * AdjustPlayerEraScorePerCivicBoost::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_CIVIC_BOOST"; }

// Linux XP2 RVA 0x23a62f0
void AdjustPlayerEraScorePerCivicBoost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a6300
bool AdjustPlayerEraScorePerCivicBoost::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerCivicBoost.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost>> autoregAdjustPlayerEraScorePerCivicBoost;
}
