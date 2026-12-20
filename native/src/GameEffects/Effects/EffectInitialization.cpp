#include "FixedPointT.inl"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AdjustActiveBuildingProduction.hpp"
#include "GameEffects/Effects/AdjustCultureBombConvertsCity.hpp"
#include "GameEffects/Effects/AdjustDisablePatronage.hpp"
#include "GameEffects/Effects/AdjustPlayerBanPolicy.hpp"
#include "GameEffects/Effects/AdjustPlayerBanUnitProductionYield.hpp"
#include "GameEffects/Effects/AdjustPlayerGainTilesEnRoute.hpp"
#include "GameEffects/Effects/AdjustPlayerImmediateTradingPost.hpp"
#include "GameEffects/Effects/AdjustPlayerImprovedRouteLevel.hpp"
#include "GameEffects/Effects/AdjustPlayerValidUnitBuild.hpp"
#include "GameEffects/Effects/AdjustUnitMilitaryFormation.hpp"
#include "GameEffects/Effects/AdjustUnitTradeRoutePlunderImmunity.hpp"
#include "GameEffects/Effects/AdjustValidFeaturesWonders.hpp"
#include "GameEffects/Effects/CityGrantHero.hpp"
#include "GameEffects/Effects/DiplomacyOneSidedTrades.hpp"
#include "GameEffects/Effects/GrantCityLoyalty.hpp"
#include "GameEffects/Effects/GrantPlayerYieldUnitCost.hpp"
#include "GameEffects/Effects/PlayerDiscoverHero.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2344710
bool AdjustActiveBuildingProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_ProductionModifier = args.GetNumericValue("Amount", 0).AsInt();
    m_Building = GameCore::BuildingTypes(
        args.GetDefinitionIndex("BuildingType", GameCore::Definitions::GetBuildingDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2349dd0
bool AdjustCultureBombConvertsCity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bConvertsCity = args.GetBooleanValue("ConvertsCity", true);
    return true;
}

// Linux XP2 RVA 0x23a4830
bool AdjustDisablePatronage::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bDisable = args.GetBooleanValue("Disable", false);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23d2a40
bool AdjustPlayerBanPolicy::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_ePolicy = GameCore::PolicyTypes(
        args.GetDefinitionIndex("PolicyType", GameCore::Definitions::GetPolicyDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23d2c40
bool AdjustPlayerBanUnitProductionYield::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eProductionYield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23a7600
bool AdjustPlayerGainTilesEnRoute::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    i_GainTileRadius = args.GetNumericValue("GainTileRadius", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a78f0
bool AdjustPlayerImmediateTradingPost::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iImmediateTradingPost = args.GetNumericValue("ImmediateTradingPost", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234ebf0
bool AdjustPlayerImprovedRouteLevel::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iImprovedRouteLevel = args.GetNumericValue("ImprovedRouteLevel", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2352320
bool AdjustPlayerValidUnitBuild::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Unit = GameCore::UnitTypes(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2359700
bool AdjustUnitMilitaryFormation::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    const auto name = args.GetStringValue("MilitaryFormationType", "NO_MILITARY_FORMATION");
    m_eFormationType = GameCore::Definition::Utility::NameToMilitaryFormationType(GameCore::Utilities::MakeHash(name.c_str()));
    return true;
}

// Linux XP2 RVA 0x235bd30
bool AdjustUnitTradeRoutePlunderImmunity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    const auto name = args.GetStringValue("DomainType", "");
    m_DomainType = GameCore::Definition::Utility::NameToDomainType(GameCore::Utilities::MakeHash(name.c_str()));
    return true;
}

// Linux XP2 RVA 0x235c390
bool AdjustValidFeaturesWonders::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Feature = GameCore::FeatureTypes(
        args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x235ec80
bool CityGrantHero::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_HeroClassType = GameCore::HeroClassTypes(
        args.GetDefinitionIndex("HeroClassType", GameCore::Definitions::GetHeroClassDefinitions(), -1));
    m_LocationBuildingType = GameCore::BuildingTypes(
        args.GetDefinitionIndex("LocationBuildingType", GameCore::Definitions::GetBuildingDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2367730
bool DiplomacyOneSidedTrades::DiplomacySimpleEffect_Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_TradeValuePerModifierPoint = args.GetNumericValue("TradeValuePerModifierPoint", 10).AsInt();
    return true;
}

// Linux XP2 RVA 0x23ae100
bool GrantCityLoyalty::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0);
    return true;
}

// Linux XP2 RVA 0x236c310
bool GrantPlayerYieldUnitCost::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), 0));
    m_UnitCostPercent = args.GetNumericValue("UnitCostPercent", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23705e0
bool PlayerDiscoverHero::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eHeroClassType = GameCore::HeroClassTypes(
        args.GetDefinitionIndex("HeroClassType", GameCore::Definitions::GetHeroClassDefinitions(), -1));
    m_bRandomHero = args.GetBooleanValue("RandomHero", true);
    return true;
}

} // namespace GameEffects::Effects
