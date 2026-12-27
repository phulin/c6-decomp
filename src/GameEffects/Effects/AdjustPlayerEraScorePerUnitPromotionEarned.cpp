#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerUnitPromotionEarned.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerEraScorePerUnitPromotionEarned.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a74b0
const char * AdjustPlayerEraScorePerUnitPromotionEarned::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_UNIT_PROMOTION_EARNED"; }

// Linux XP2 RVA 0x23a74c0
void AdjustPlayerEraScorePerUnitPromotionEarned::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a74d0
bool AdjustPlayerEraScorePerUnitPromotionEarned::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerUnitPromotionEarned.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned>> autoregAdjustPlayerEraScorePerUnitPromotionEarned;
}
