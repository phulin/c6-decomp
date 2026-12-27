#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerTradeRouteCompleted.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerEraScorePerTradeRouteCompleted.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a7380
const char * AdjustPlayerEraScorePerTradeRouteCompleted::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_TRADE_ROUTE_COMPLETED"; }

// Linux XP2 RVA 0x23a7390
void AdjustPlayerEraScorePerTradeRouteCompleted::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a73a0
bool AdjustPlayerEraScorePerTradeRouteCompleted::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerEraScorePerTradeRouteCompleted.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted>> autoregAdjustPlayerEraScorePerTradeRouteCompleted;
}
