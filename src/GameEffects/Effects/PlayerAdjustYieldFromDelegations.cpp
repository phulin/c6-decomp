#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/PlayerAdjustYieldFromDelegations.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AddBelief.hpp"
#include "GameEffects/Effects/AddUpgradeMilitaryFormationOnCityConquest.hpp"
#include "GameEffects/Effects/AdjustAccumulatingBonus.hpp"
#include "GameEffects/Effects/AdjustActiveBuildingProduction.hpp"
#include "GameEffects/Effects/AdjustAnyonePlunderFavor.hpp"
#include "GameEffects/Effects/AdjustAnyoneTradeToFavor.hpp"
#include "GameEffects/Effects/AdjustBonusRate.hpp"
#include "GameEffects/Effects/AdjustCityProperty.hpp"
#include "GameEffects/Effects/AdjustCultureBombConvertsCity.hpp"
#include "GameEffects/Effects/AdjustDisablePatronage.hpp"
#include "GameEffects/Effects/AdjustGovernorUseFavor.hpp"
#include "GameEffects/Effects/AdjustPlayerBanPolicy.hpp"
#include "GameEffects/Effects/AdjustPlayerBanUnitProductionYield.hpp"
#include "GameEffects/Effects/AdjustPlayerEraScore.hpp"
#include "GameEffects/Effects/AdjustPlayerGainTilesEnRoute.hpp"
#include "GameEffects/Effects/AdjustPlayerImmediateTradingPost.hpp"
#include "GameEffects/Effects/AdjustPlayerImprovedRouteLevel.hpp"
#include "GameEffects/Effects/AdjustPlayerNoOccupationPenalties.hpp"
#include "GameEffects/Effects/AdjustPlayerProperty.hpp"
#include "GameEffects/Effects/AdjustPlayerScienceVP.hpp"
#include "GameEffects/Effects/AdjustPlayerValidUnitBuild.hpp"
#include "GameEffects/Effects/AdjustValidFeaturesWonders.hpp"
#include "GameEffects/Effects/AssignPlayerProperty.hpp"
#include "GameEffects/Effects/CityGrantHero.hpp"
#include "GameEffects/Effects/CityRemoveOtherReligions.hpp"
#include "GameEffects/Effects/GrantCityOwnerInfluenceTokenWonder.hpp"
#include "GameEffects/Effects/GrantYieldPerResourceTypeInCity.hpp"
#include "GameEffects/Effects/PlayerDiscoverHero.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/PlayerAdjustYieldFromDelegations.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2370340
const char * PlayerAdjustYieldFromDelegations::GetTypeName() { return "EFFECT_PLAYER_ADJUST_YIELD_FROM_DELEGATIONS"; }

// Linux XP2 RVA 0x2370350
void PlayerAdjustYieldFromDelegations::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2370360
bool PlayerAdjustYieldFromDelegations::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Yield = static_cast<GameCore::YieldTypes>(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2370420
bool PlayerAdjustYieldFromDelegations::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeYieldPerDelegation(m_Amount, m_Yield);
    return true;
}

// Linux XP2 RVA 0x2370440
bool PlayerAdjustYieldFromDelegations::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeYieldPerDelegation(static_cast<int>(0u - m_Amount), m_Yield);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/PlayerAdjustYieldFromDelegations.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromDelegations>> autoregPlayerAdjustYieldFromDelegations;
}
