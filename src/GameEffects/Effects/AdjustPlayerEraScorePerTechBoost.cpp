#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerTechBoost.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerEraScorePerTechBoost.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a7250
const char * AdjustPlayerEraScorePerTechBoost::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_TECH_BOOST"; }

// Linux XP2 RVA 0x23a7260
void AdjustPlayerEraScorePerTechBoost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a7270
bool AdjustPlayerEraScorePerTechBoost::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerTechBoost.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost>> autoregAdjustPlayerEraScorePerTechBoost;
}
