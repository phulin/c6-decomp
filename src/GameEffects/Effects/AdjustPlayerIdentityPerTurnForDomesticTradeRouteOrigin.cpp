#include "FixedPointT.inl"
#include "GameCore/Player/CulturalIdentity.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a77a0
const char * AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::GetTypeName() { return "EFFECT_ADJUST_PLAYER_IDENTITY_PER_TURN_FOR_DOMESTIC_TRADE_ROUTE_ORIGIN"; }

// Linux XP2 RVA 0x23a77b0
void AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a77c0
bool AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0);
    return true;
}

// Linux XP2 RVA 0x23a7850
bool AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::Apply(GameEffects::PlayerReference object) {
    object->EditCulturalIdentity().ChangeIdentityPerTurnForTradeRouteOrigin(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a7890
bool AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::Remove(GameEffects::PlayerReference object) {
    object->EditCulturalIdentity().ChangeIdentityPerTurnForTradeRouteOrigin(-m_Amount);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin>> autoregAdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin;
}
