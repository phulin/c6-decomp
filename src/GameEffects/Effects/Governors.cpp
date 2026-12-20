#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameEffects/Effects/Governors.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/ReferenceIndices.hpp"
#include "GameCore/Definition/References.hpp"
#include "GameCore/City/Gold.hpp"
#include "RecycledIDContainer.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <type_traits>

namespace Simulation::Governors {
namespace {
Int negate(Int a) { return static_cast<Int>(0u - static_cast<std::uint32_t>(a)); }
}
}

namespace Simulation::Governors {

namespace {

bool ChangeTitleYield(GameCore::City::Instance& city, GameCore::YieldTypes yield, int amount) {
    auto& districts = city.EditDistricts();
    auto* player = districts.world ? districts.EditPlayer() : nullptr;
    if (!player || int(yield) < 0) return false;
    auto* active = player->active_upkeep();
    auto* manager = active ? active->governors : nullptr;
    if (!manager && player->game && player->game->components) {
        auto* registry = player->game->components->ActiveManager();
        if (registry) manager = GameCore::Player::Governors::Edit(*registry, player->GetID());
    }
    if (!manager) return false;
    for (auto& site : manager->cities) {
        if (site.city != &city && &site.identity != &city.identity) continue;
        site.ChangeYieldModifierPerGovernorTitle(*manager, int(yield), amount);
        return true;
    }
    return false;
}

std::optional<Int> recipient(GameCore::Player::Governors& m, GameCore::Governor::Instance& g) {
    const auto* city = g.EditAssignedCity(m);
    if (!city) return {};
    if (!m.envoys) throw std::logic_error("governor influence effect needs EnvoyOrders");
    const auto owner = city->identity.owner;
    if (!Influence::CanReceiveInfluenceFrom(m.envoys->Target(owner, g.GetOwner()), g.GetOwner()))
        return {};
    return owner;
}

} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5250
bool AdjustGovernorIdentityPressure::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_DomesticCities = args.GetBooleanValue("DomesticCities", false);
    m_ForeignCities = args.GetBooleanValue("ForeignCities", false);
    m_OncePerCity = args.GetBooleanValue("OncePerCity", false);
    return true;
}

// Linux XP2 RVA 0x23a5350
bool AdjustGovernorIdentityPressure::Apply(GovernorReference governor) {
    const int amount = m_Amount;
    auto& manager = governor->Manager();
    if (m_DomesticCities) {
        if (m_OncePerCity) governor->EditIdentityPressureDomesticOncePerCity(manager, amount);
        else governor->EditIdentityPressureDomestic(manager, amount);
    } else if (m_ForeignCities) {
        if (m_OncePerCity) governor->EditIdentityPressureForeignOncePerCity(manager, amount);
        else governor->EditIdentityPressureForeign(manager, amount);
    }
    return true;
}

// Linux XP2 RVA 0x23a53b0
bool AdjustGovernorIdentityPressure::Remove(GovernorReference governor) {
    const int amount = Simulation::Governors::negate(m_Amount);
    auto& manager = governor->Manager();
    if (m_DomesticCities) {
        if (m_OncePerCity) governor->EditIdentityPressureDomesticOncePerCity(manager, amount);
        else governor->EditIdentityPressureDomestic(manager, amount);
    } else if (m_ForeignCities) {
        if (m_OncePerCity) governor->EditIdentityPressureForeignOncePerCity(manager, amount);
        else governor->EditIdentityPressureForeign(manager, amount);
    }
    return true;
}

// Linux XP2 RVA 0x23ade40
bool GovernorAdjustIdentityPerTitle::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    iIdentity = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23adec0
bool GovernorAdjustIdentityPerTitle::Apply(GovernorReference governor) {
    governor->ChangeIdentityPerTitle(iIdentity);
    return true;
}

// Linux XP2 RVA 0x23adee0
bool GovernorAdjustIdentityPerTitle::Remove(GovernorReference governor) {
    governor->ChangeIdentityPerTitle(Simulation::Governors::negate(iIdentity));
    return true;
}

// Linux XP2 RVA 0x23d1b10
bool AdjustIgnoreIdentityPressure::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bIgnoreIdentityPressure = args.GetBooleanValue("Ignore", false);
    return true;
}

// Linux XP2 RVA 0x23d1b70
bool AdjustIgnoreIdentityPressure::Apply(GovernorReference governor) {
    governor->ChangeIgnoreIdentityPressure(governor->Manager(), m_bIgnoreIdentityPressure ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d1ba0
bool AdjustIgnoreIdentityPressure::Remove(GovernorReference governor) {
    governor->ChangeIgnoreIdentityPressure(governor->Manager(), m_bIgnoreIdentityPressure ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23d0d90
bool AdjustGovernorAlliancePoints::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d0e10
bool AdjustGovernorAlliancePoints::Apply(GovernorReference governor) {
    governor->ChangeAlliancePoints(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d0e30
bool AdjustGovernorAlliancePoints::Remove(GovernorReference governor) {
    governor->ChangeAlliancePoints(Simulation::Governors::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23d0e70
bool AdjustGovernorGrievenceScore::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Score = GameCore::FixedPoint::AsInt(args.GetNumericValue("Score", 0));
    m_Turns = GameCore::FixedPoint::AsInt(args.GetNumericValue("Turns", 0));
    return true;
}

// Linux XP2 RVA 0x23d0f40
bool AdjustGovernorGrievenceScore::Apply(GovernorReference governor) {
    governor->AddModifiedGrievancePoints(m_Score, m_Turns);
    return true;
}

// Linux XP2 RVA 0x23d0f60
bool AdjustGovernorGrievenceScore::Remove(GovernorReference governor) {
    governor->RemoveModifiedGrievancePoints(m_Score, m_Turns);
    return true;
}

// Linux XP2 RVA 0x23d61f0
bool AdjustPreventStructuralDamage::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bPreventStructuralDamage = args.GetBooleanValue("Prevent", false);
    return true;
}

// Linux XP2 RVA 0x23d6250
bool AdjustPreventStructuralDamage::Apply(GovernorReference governor) {
    governor->ChangePreventStructuralDamage(m_bPreventStructuralDamage ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d6280
bool AdjustPreventStructuralDamage::Remove(GovernorReference governor) {
    governor->ChangePreventStructuralDamage(m_bPreventStructuralDamage ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23a76e0
bool AdjustPlayerGovernorPoints::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iGovernorPointDelta = GameCore::FixedPoint::AsInt(args.GetNumericValue("Delta", 0));
    return true;
}

// Linux XP2 RVA 0x23a7760
bool AdjustPlayerGovernorPoints::Apply(PlayerReference player) {
    auto& owner = player->game->components->ActiveManager()->roster.at(player->GetID());
    GameCore::Player::Governors::Edit(&owner).ChangeGovernorPoints(m_iGovernorPointDelta);
    return true;
}

// Linux XP2 RVA 0x23a7780
bool AdjustPlayerGovernorPoints::Remove(PlayerReference player) {
    auto& owner = player->game->components->ActiveManager()->roster.at(player->GetID());
    GameCore::Player::Governors::Edit(&owner).ChangeGovernorPoints(Simulation::Governors::negate(m_iGovernorPointDelta));
    return true;
}

// Linux XP2 RVA 0x257f360
AdjustCityYieldModifierPerGovernorTitle::AdjustCityYieldModifierPerGovernorTitle() = default;

// Linux XP2 RVA 0x23a3ee0
bool AdjustCityYieldModifierPerGovernorTitle::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a3fb0
bool AdjustCityYieldModifierPerGovernorTitle::Apply(CityReference city) { return Simulation::Governors::ChangeTitleYield(*city, m_Yield, m_Amount.raw); }

// Linux XP2 RVA 0x23a3ff0
bool AdjustCityYieldModifierPerGovernorTitle::Remove(CityReference city) { return Simulation::Governors::ChangeTitleYield(*city, m_Yield, (-m_Amount).raw); }

// Linux XP2 RVA 0x23a29c0
bool AdjustCityAmenitiesFromGovernors::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a2a40
bool AdjustCityAmenitiesFromGovernors::Apply(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromGovernors(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a2a60
bool AdjustCityAmenitiesFromGovernors::Remove(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromGovernors(Simulation::Governors::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23adb00
bool GovernorAdjustCityTokensGranted::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    iNumTokens = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23adb80
bool GovernorAdjustCityTokensGranted::Apply(GovernorReference governor) {
    auto& manager = governor->Manager();
    if (auto city = Simulation::Governors::recipient(manager, *governor))
        manager.envoys->ChangeVirtualTokensReceived(*city, governor->GetOwner(), iNumTokens);
    return true;
}

// Linux XP2 RVA 0x23adc00
bool GovernorAdjustCityTokensGranted::Remove(GovernorReference governor) {
    auto& manager = governor->Manager();
    if (auto city = Simulation::Governors::recipient(manager, *governor))
        manager.envoys->ChangeVirtualTokensReceived(*city, governor->GetOwner(), Simulation::Governors::negate(iNumTokens));
    return true;
}

// Linux XP2 RVA 0x23adca0
bool GovernorAdjustCityTokensGrantedModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    iPercentageModifier = GameCore::FixedPoint::AsInt(args.GetNumericValue("Percent", 0));
    return true;
}

// Linux XP2 RVA 0x23add20
bool GovernorAdjustCityTokensGrantedModifier::Apply(GovernorReference governor) {
    auto& manager = governor->Manager();
    if (auto city = Simulation::Governors::recipient(manager, *governor))
        manager.envoys->ChangeTokensReceivedModifier(*city, governor->GetOwner(), iPercentageModifier);
    return true;
}

// Linux XP2 RVA 0x23adda0
bool GovernorAdjustCityTokensGrantedModifier::Remove(GovernorReference governor) {
    auto& manager = governor->Manager();
    if (auto city = Simulation::Governors::recipient(manager, *governor))
        manager.envoys->ChangeTokensReceivedModifier(*city, governor->GetOwner(), Simulation::Governors::negate(iPercentageModifier));
    return true;
}

// Linux XP2 RVA 0x23ad9f0
bool GovernorAdjustCityCopyLuxuriesForImport::Initialize(const EffectParameters&) {
    return true;
}

// Linux XP2 RVA 0x23ada00
bool GovernorAdjustCityCopyLuxuriesForImport::Apply(GovernorReference governor) {
    auto& manager = governor->Manager();
    if (auto city = Simulation::Governors::recipient(manager, *governor))
        manager.envoys->IncrementCopyLuxuriesCount(*city, governor->GetOwner());
    return true;
}

// Linux XP2 RVA 0x23ada70
bool GovernorAdjustCityCopyLuxuriesForImport::Remove(GovernorReference governor) {
    auto& manager = governor->Manager();
    if (auto city = Simulation::Governors::recipient(manager, *governor))
        manager.envoys->DecrementCopyLuxuriesCount(*city, governor->GetOwner());
    return true;
}

// Linux XP2 RVA 0x23dca60
bool GovernorAdjustCityCopyStrategicsForImport::Initialize(const EffectParameters&) {
    return true;
}

// Linux XP2 RVA 0x23dca70
bool GovernorAdjustCityCopyStrategicsForImport::Apply(GovernorReference governor) {
    auto& manager = governor->Manager();
    if (auto city = Simulation::Governors::recipient(manager, *governor))
        manager.envoys->IncrementCopyStrategicsCount(*city, governor->GetOwner());
    return true;
}

// Linux XP2 RVA 0x23dcae0
bool GovernorAdjustCityCopyStrategicsForImport::Remove(GovernorReference governor) {
    auto& manager = governor->Manager();
    if (auto city = Simulation::Governors::recipient(manager, *governor))
        manager.envoys->DecrementCopyStrategicsCount(*city, governor->GetOwner());
    return true;
}

// Linux XP2 RVA 0x23ce440
const char* AdjustCanFaithPurchaseDistricts::GetTypeName() { return "EFFECT_ADJUST_CAN_FAITH_PURCHASE_DISTRICTS"; }

// Linux XP2 RVA 0x23ce450
void AdjustCanFaithPurchaseDistricts::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23ce520
const char* AdjustChangeResourcePowerProvidedGovernor::GetTypeName() { return "EFFECT_ADJUST_RESOURCE_POWER_PROVIDED_GOVERNOR"; }

// Linux XP2 RVA 0x23ce530
void AdjustChangeResourcePowerProvidedGovernor::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a29a0
const char* AdjustCityAmenitiesFromGovernors::GetTypeName() { return "EFFECT_ADJUST_CITY_AMENITIES_FROM_GOVERNORS"; }

// Linux XP2 RVA 0x23a29b0
void AdjustCityAmenitiesFromGovernors::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a2ba0
const char* AdjustCityCanPurchaseDistricts::GetTypeName() { return "EFFECT_ADJUST_CITY_CAN_PURCHASE_DISTRICTS"; }

// Linux XP2 RVA 0x23a2bb0
void AdjustCityCanPurchaseDistricts::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a3ec0
const char* AdjustCityYieldModifierPerGovernorTitle::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_MODIFIER_PER_GOVERNOR_TITLE"; }

// Linux XP2 RVA 0x23a3ed0
void AdjustCityYieldModifierPerGovernorTitle::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d02e0
const char* AdjustExtraHealGovernor::GetTypeName() { return "EFFECT_ADJUST_EXTRA_HEAL_GOVERNOR"; }

// Linux XP2 RVA 0x23d02f0
void AdjustExtraHealGovernor::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d03c0
const char* AdjustFeatureNoImprovementAppealGovernor::GetTypeName() { return "EFFECT_ADJUST_FEATURE_NO_IMPROVEMENT_APPEAL_GOVERNOR"; }

// Linux XP2 RVA 0x23d03d0
void AdjustFeatureNoImprovementAppealGovernor::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d0d70
const char* AdjustGovernorAlliancePoints::GetTypeName() { return "EFFECT_ADJUST_GOVERNOR_ALLIANCE_POINTS"; }

// Linux XP2 RVA 0x23d0d80
void AdjustGovernorAlliancePoints::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d0e50
const char* AdjustGovernorGrievenceScore::GetTypeName() { return "EFFECT_ADJUST_GOVERNOR_GRIEVENCE_SCORE"; }

// Linux XP2 RVA 0x23d0e60
void AdjustGovernorGrievenceScore::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a5120
const char* AdjustGovernorIdentityPressure::GetTypeName() { return "EFFECT_ADJUST_GOVERNOR_IDENTITY_PRESSURE"; }

// Linux XP2 RVA 0x23a5130
void AdjustGovernorIdentityPressure::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustGovernorIdentityPressure");
    info.SubjectInterface<GameEffects::IGovernorInterface>();
    info.Description("Game Effect for adjusting the external domestic and foreign identity pressure strengths of a Governor.");
    info.Argument("Amount")
        .Description("The delta amount of pressure to modify the strength.")
        .ArgumentType("int")
        .DefaultValue(nullptr);
    info.Argument("DomesticCities")
        .Description("If true, the effect will apply the value to the Governor's external domestic pressure.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("ForeignCities")
        .Description("If true, the effect will apply the value to the Governor's external foreign pressure.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("ForeignCities")
        .Description("If true, the effect will apply only once per")
        .ArgumentType("bool")
        .DefaultValue("false");
}

// Linux XP2 RVA 0x23d1af0
const char* AdjustIgnoreIdentityPressure::GetTypeName() { return "EFFECT_ADJUST_IGNORE_IDENTITY_PRESSURE"; }

// Linux XP2 RVA 0x23d1b00
void AdjustIgnoreIdentityPressure::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a76c0
const char* AdjustPlayerGovernorPoints::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GOVERNOR_POINTS"; }

// Linux XP2 RVA 0x23a76d0
void AdjustPlayerGovernorPoints::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d61d0
const char* AdjustPreventStructuralDamage::GetTypeName() { return "EFFECT_ADJUST_PREVENT_STRUCTURAL_DAMAGE"; }

// Linux XP2 RVA 0x23d61e0
void AdjustPreventStructuralDamage::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23ad9d0
const char* GovernorAdjustCityCopyLuxuriesForImport::GetTypeName() { return "EFFECT_GOVERNOR_ADJUST_CITY_COPY_LUXURIES_FOR_IMPORT"; }

// Linux XP2 RVA 0x23ad9e0
void GovernorAdjustCityCopyLuxuriesForImport::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23dca40
const char* GovernorAdjustCityCopyStrategicsForImport::GetTypeName() { return "EFFECT_GOVERNOR_ADJUST_CITY_COPY_STRATEGICS_FOR_IMPORT"; }

// Linux XP2 RVA 0x23dca50
void GovernorAdjustCityCopyStrategicsForImport::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23adae0
const char* GovernorAdjustCityTokensGranted::GetTypeName() { return "EFFECT_GOVERNOR_ADJUST_CITY_TOKENS_GRANTED"; }

// Linux XP2 RVA 0x23adaf0
void GovernorAdjustCityTokensGranted::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23adc80
const char* GovernorAdjustCityTokensGrantedModifier::GetTypeName() { return "EFFECT_GOVERNOR_ADJUST_CITY_TOKENS_GRANTED_MODIFIER"; }

// Linux XP2 RVA 0x23adc90
void GovernorAdjustCityTokensGrantedModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23ade20
const char* GovernorAdjustIdentityPerTitle::GetTypeName() { return "EFFECT_GOVERNOR_ADJUST_IDENITITY_PER_TITLE"; }

// Linux XP2 RVA 0x23ade30
void GovernorAdjustIdentityPerTitle::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d0300
bool AdjustExtraHealGovernor::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d0380
bool AdjustExtraHealGovernor::Apply(GovernorReference governor) {
    governor->ChangeExtraHeal(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d03a0
bool AdjustExtraHealGovernor::Remove(GovernorReference governor) {
    governor->ChangeExtraHeal(Simulation::Governors::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23ce540
bool AdjustChangeResourcePowerProvidedGovernor::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23ce5c0
bool AdjustChangeResourcePowerProvidedGovernor::Apply(GovernorReference governor) {
    governor->ChangeResourcePowerProvidedChange(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23ce5e0
bool AdjustChangeResourcePowerProvidedGovernor::Remove(GovernorReference governor) {
    governor->ChangeResourcePowerProvidedChange(Simulation::Governors::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a2bc0
bool AdjustCityCanPurchaseDistricts::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    b_CanPurchase = args.GetBooleanValue("CanPurchase", false);
    return true;
}

// Linux XP2 RVA 0x23a2c20
bool AdjustCityCanPurchaseDistricts::Apply(CityReference city) {
    city->EditGold().SetCanPurchaseDistricts(b_CanPurchase);
    return true;
}

// Linux XP2 RVA 0x23a2c40
bool AdjustCityCanPurchaseDistricts::Remove(CityReference city) {
    city->EditGold().SetCanPurchaseDistricts(!b_CanPurchase);
    return true;
}

// Linux XP2 RVA 0x23ce460
bool AdjustCanFaithPurchaseDistricts::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bFaithPurchaseDistricts = args.GetBooleanValue("CanPurchase", false);
    return true;
}

// Linux XP2 RVA 0x23ce4c0
bool AdjustCanFaithPurchaseDistricts::Apply(GovernorReference governor) {
    governor->ChangeFaithPurchaseDistricts(m_bFaithPurchaseDistricts ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23ce4f0
bool AdjustCanFaithPurchaseDistricts::Remove(GovernorReference governor) {
    governor->ChangeFaithPurchaseDistricts(m_bFaithPurchaseDistricts ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23d03e0
bool AdjustFeatureNoImprovementAppealGovernor::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d0460
bool AdjustFeatureNoImprovementAppealGovernor::Apply(GovernorReference governor) {
    governor->ChangeFeatureNoImprovementAppealModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d0480
bool AdjustFeatureNoImprovementAppealGovernor::Remove(GovernorReference governor) {
    governor->ChangeFeatureNoImprovementAppealModifier(Simulation::Governors::negate(m_Amount));
    return true;
}

} // namespace GameEffects::Effects
