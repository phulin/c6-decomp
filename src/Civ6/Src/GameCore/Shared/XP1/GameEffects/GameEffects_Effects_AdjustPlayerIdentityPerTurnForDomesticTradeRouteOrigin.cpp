#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin>> autoregAdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin;
}
