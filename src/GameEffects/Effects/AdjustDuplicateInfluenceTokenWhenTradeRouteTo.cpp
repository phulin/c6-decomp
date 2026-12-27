#include "FixedPointT.inl"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustDuplicateInfluenceTokenWhenTradeRouteTo.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustDuplicateInfluenceTokenWhenTradeRouteTo.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234b400
const char * AdjustDuplicateInfluenceTokenWhenTradeRouteTo::GetTypeName() { return "EFFECT_ADJUST_DUPLICATE_INFLUENCE_TOKEN_WHEN_TRADE_ROUTE_TO"; }

// Linux XP2 RVA 0x234b410
void AdjustDuplicateInfluenceTokenWhenTradeRouteTo::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234b420
bool AdjustDuplicateInfluenceTokenWhenTradeRouteTo::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234b4a0
bool AdjustDuplicateInfluenceTokenWhenTradeRouteTo::Apply(GameEffects::PlayerReference object) {
    object->EditInfluence().ChangeDuplicateTokensWhenTradeRouteTo(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234b4c0
bool AdjustDuplicateInfluenceTokenWhenTradeRouteTo::Remove(GameEffects::PlayerReference object) {
    object->EditInfluence().ChangeDuplicateTokensWhenTradeRouteTo(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDuplicateInfluenceTokenWhenTradeRouteTo.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo>> autoregAdjustDuplicateInfluenceTokenWhenTradeRouteTo;
}
