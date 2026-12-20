#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "Simulation/Score/Player.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "FixedPointT.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace Simulation::Initialization {
namespace {
void add(Id& value, Id amount) {
    value = static_cast<Id>(static_cast<Hash>(value) + amount);
}

Hash event_index(Id event, const GameCore::Player::Instance::EventIndex& lookup) {
    if (event == -1) return none;
    return static_cast<Hash>(lookup ? lookup(event) : event);
}
} // namespace

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b304c0
Simulation::Initialization::Id Instance::GetCivilizationType(const GameCore::Configuration::Game::Instance& config) const {
    return static_cast<Simulation::Initialization::Id>(config.GetPlayerConfiguration(id).civilization);
}

// Linux XP2 RVA 0x2b30490
bool Instance::IsValid(const GameCore::Configuration::Game::Instance& config) const {
    return IsInitialized() && GetCivilizationType(config) != -1;
}

// Linux XP2 RVA 0x242c960
void Instance::ChangeTerrainWorkImpassable(Simulation::Initialization::Id amount, Simulation::Initialization::Id terrain) {
    Simulation::Initialization::add(terrain_work_impassable.at(terrain), amount);
}

// Linux XP2 RVA 0x2b32e50
void Instance::ChangeCO2GenerationReduction(Simulation::Initialization::Id usage, Simulation::Initialization::Id amount) {
    if (static_cast<Simulation::Initialization::Hash>(usage) < co2_reductions.size()) Simulation::Initialization::add(co2_reductions[usage], amount);
}

// Linux XP2 RVA 0x2b32410
bool Instance::GetAvoidedRandomEvents(RandomEventTypes event) const {
    const int type = int(event);
    return std::ranges::find(avoided_events, type) != avoided_events.end();
}

// Linux XP2 RVA 0x2b324e0
void Instance::SetAvoidedRandomEvents(RandomEventTypes event) {
    const int type = int(event);
    if (type != -1) avoided_events.push_back(type);
}

// Linux XP2 RVA 0x2b32470
void Instance::RemoveAvoidedRandomEvents(RandomEventTypes event) {
    const int type = int(event);
    // The successful branch at 0x2b324d5 pops the tail even for a non-tail match.
    for (Simulation::Initialization::Id entry : avoided_events) {
        if (entry != type) continue;
        avoided_events.pop_back();
        return;
    }
}

// Linux XP2 RVA 0x2b32510
void Instance::ChangeRandomEventNoUnitDamage(Simulation::Initialization::Id amount, Simulation::Initialization::Id event, const EventIndex& lookup) {
    const auto index = Simulation::Initialization::event_index(event, lookup);
    if (index < random_event_no_unit_damage.size()) Simulation::Initialization::add(random_event_no_unit_damage[index], amount);
}

// Linux XP2 RVA 0x2b32560
bool Instance::GetRandomEventNoUnitDamage(Simulation::Initialization::Id event, const EventIndex& lookup) const {
    const auto index = Simulation::Initialization::event_index(event, lookup);
    return index < random_event_no_unit_damage.size() && random_event_no_unit_damage[index] > 0;
}

// Linux XP2 RVA 0x2b325b0
void Instance::ChangeRandomEventModifiedDamageOpposingPlayer(Simulation::Initialization::Id amount, Simulation::Initialization::Id event, const EventIndex& lookup) {
    const auto index = Simulation::Initialization::event_index(event, lookup);
    if (index < opposing_damage.size()) Simulation::Initialization::add(opposing_damage[index], amount);
}

// Linux XP2 RVA 0x2b32600
Simulation::Initialization::Id Instance::GetRandomEventModifiedDamageOpposingPlayer(Simulation::Initialization::Id event, const EventIndex& lookup) const {
    const auto index = Simulation::Initialization::event_index(event, lookup);
    return index < opposing_damage.size() ? opposing_damage[index] : 0;
}

} // namespace GameCore::Player

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234c190
bool AdjustFeaturePrereq::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eFeature = GameCore::FeatureTypes(
        args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));
    m_eCivic = GameCore::CivicTypes(
        args.GetDefinitionIndex("CivicType", GameCore::Definitions::GetCivicDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x234c240
bool AdjustFeaturePrereq::Apply(PlayerReference player) {
    if (int(m_eCivic) != -1) player->EditCulture()->SetFeatureModifiedUnlock(m_eFeature, m_eCivic);
    return true;
}

// Linux XP2 RVA 0x234c270
bool AdjustFeaturePrereq::Remove(PlayerReference) {
    return false;
}

// Linux XP2 RVA 0x234c280
bool AdjustFeaturePrereq::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236fee0
bool PlayerAdjustFeatureRequiredForSpecialtyDistricts::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eFeatureType = GameCore::FeatureTypes(
        args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x236ff50
bool PlayerAdjustFeatureRequiredForSpecialtyDistricts::Apply(PlayerReference player) {
    player->EditDistricts()->AddFeatureRequiredForSpecialtyDistricts(int(m_eFeatureType));
    return true;
}

// Linux XP2 RVA 0x236ff70
bool PlayerAdjustFeatureRequiredForSpecialtyDistricts::Remove(PlayerReference player) {
    player->EditDistricts()->RemoveFeatureRequiredForSpecialtyDistricts(int(m_eFeatureType));
    return true;
}

// Linux XP2 RVA 0x2370100
bool PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::Initialize(const EffectParameters&) {
    return true;
}

// Linux XP2 RVA 0x2370120
bool PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::Apply(PlayerReference player) {
    Simulation::Score::Player rules;
    rules.zoning = player->EditDistricts();
    for (const auto& row : GameCore::Definitions::GetDistrictDefinitions()) {
        if (!row) continue;
        const int type = int(row->GetCollectionIndex());
        if (rules.IsSpecialtyDistrict(type)) player->EditDistricts()->AddDistrictCannotBeBuiltAdjacentToCity(type);
    }
    return true;
}

// Linux XP2 RVA 0x23701a0
bool PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::Remove(PlayerReference player) {
    Simulation::Score::Player rules;
    rules.zoning = player->EditDistricts();
    for (const auto& row : GameCore::Definitions::GetDistrictDefinitions()) {
        if (!row) continue;
        const int type = int(row->GetCollectionIndex());
        if (rules.IsSpecialtyDistrict(type)) player->EditDistricts()->RemoveDistrictCannotBeBuiltAdjacentToCity(type);
    }
    return true;
}

// Linux XP2 RVA 0x234e500
bool AdjustPlayerEmbarkUnitPass::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Unit = GameCore::UnitTypes(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x234e570
bool AdjustPlayerEmbarkUnitPass::Apply(PlayerReference player) {
    player->EditUnits()->movement.AddEmbarkUnitPass(int(m_Unit));
    return true;
}

// Linux XP2 RVA 0x234e590
bool AdjustPlayerEmbarkUnitPass::Remove(PlayerReference player) {
    player->EditUnits()->movement.RemoveEmbarkUnitPass(int(m_Unit));
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::PlayerEffects {

// Linux XP2 RVA 0x1fccdb0
Id AsInt(Id amount_q8) { return FixedPointT<8>::AsInt(amount_q8); }

// Linux XP2 RVA 0x21f1680
Id NameToResourceUsageType(Hash hash) {
    switch (hash) {
    case 0xcd4108be: return 0;
    case 0xd72e4156: return 1;
    case 0x579ccfef: return 2;
    case 0x8e18c5e2: return 3;
    default: return -1;
    }
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234a0e0
bool AdjustDistrictAirSlots::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234a160
bool AdjustDistrictAirSlots::Apply(DistrictReference district) {
    district->ChangeAirSlotsModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234a180
bool AdjustDistrictAirSlots::Remove(DistrictReference district) {
    district->ChangeAirSlotsModifier(-m_Amount);
    return true;
}

// Linux XP2 RVA 0x2369a00
bool GrantAirSlots::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2369a80
bool GrantAirSlots::Apply(UnitReference unit) {
    unit->ChangeAirSlotModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2369aa0
bool GrantAirSlots::Remove(UnitReference unit) {
    unit->ChangeAirSlotModifier(-m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d9900
bool CityRecommissionReactor::Initialize(const EffectParameters&) {
    return true;
}

// Linux XP2 RVA 0x23d9910
bool CityRecommissionReactor::Apply(CityReference city) {
    if (!city->GetLocation().IsValid()) return false;
    auto* game = GameCore::Context::Globals::GetGame();
    auto* fallout = game && game->components ? GameCore::Game::Fallout::Manager::GetInstance(*game->components) : nullptr;
    if (!fallout) return false;
    for (const auto& row : GameCore::Definitions::GetBuilding_XP2Definitions()) {
        if (!row || !row->IsNuclearReactor()) continue;
        const auto* building = GameCore::Definitions::GetBuildingDefinitions().Find(row->GetTypeHash());
        if (!building) continue;
        const int plot = city->GetBuildings().GetBuildingLocation(int(building->GetCollectionIndex()));
        if (plot < 0) continue;
        fallout->ResetReactorAge(plot);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23d99f0
bool CityRecommissionReactor::Remove(CityReference) {
    return false;
}

// Linux XP2 RVA 0x23d4240
bool AdjustPlayerRandomEventsAvoided::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Event = GameCore::RandomEventTypes(
        args.GetDefinitionIndex("RandomEventType", GameCore::Definitions::GetRandomEventDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d42b0
bool AdjustPlayerRandomEventsAvoided::Apply(PlayerReference player) {
    player->SetAvoidedRandomEvents(m_Event);
    return true;
}

// Linux XP2 RVA 0x23d42d0
bool AdjustPlayerRandomEventsAvoided::Remove(PlayerReference player) {
    player->RemoveAvoidedRandomEvents(m_Event);
    return true;
}

// Linux XP2 RVA 0x23d5410
bool AdjustPlayerTerrainWorkImpassableModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bValid = args.GetBooleanValue("Ignore", false);
    m_eTerrain = GameCore::TerrainTypes(
        args.GetDefinitionIndex("TerrainType", GameCore::Definitions::GetTerrainDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d54b0
bool AdjustPlayerTerrainWorkImpassableModifier::Apply(PlayerReference player) {
    player->ChangeTerrainWorkImpassable(m_bValid ? 1 : -1, int(m_eTerrain));
    return true;
}

// Linux XP2 RVA 0x23d54e0
bool AdjustPlayerTerrainWorkImpassableModifier::Remove(PlayerReference player) {
    player->ChangeTerrainWorkImpassable(m_bValid ? -1 : 1, int(m_eTerrain));
    return true;
}

// Linux XP2 RVA 0x23d63f0
bool AdjustRandomEventNoUnitDamage::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_NoDamage = args.GetBooleanValue("NoDamage", false);
    m_Event = GameCore::RandomEventTypes(
        args.GetDefinitionIndex("RandomEventType", GameCore::Definitions::GetRandomEventDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d6490
bool AdjustRandomEventNoUnitDamage::Apply(PlayerReference player) {
    player->ChangeRandomEventNoUnitDamage(m_NoDamage ? 1 : -1, int(m_Event));
    return true;
}

// Linux XP2 RVA 0x23d64c0
bool AdjustRandomEventNoUnitDamage::Remove(PlayerReference player) {
    player->ChangeRandomEventNoUnitDamage(m_NoDamage ? -1 : 1, int(m_Event));
    return true;
}

// Linux XP2 RVA 0x23d62d0
bool AdjustRandomEventModifiedDamageOpposingPlayer::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Event = GameCore::RandomEventTypes(
        args.GetDefinitionIndex("RandomEventType", GameCore::Definitions::GetRandomEventDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d6390
bool AdjustRandomEventModifiedDamageOpposingPlayer::Apply(PlayerReference player) {
    player->ChangeRandomEventModifiedDamageOpposingPlayer(m_Amount, int(m_Event));
    return true;
}

// Linux XP2 RVA 0x23d63b0
bool AdjustRandomEventModifiedDamageOpposingPlayer::Remove(PlayerReference player) {
    player->ChangeRandomEventModifiedDamageOpposingPlayer(-m_Amount, int(m_Event));
    return true;
}

// Linux XP2 RVA 0x23ce310
bool AdjustCO2GenerationReduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    const auto usage = args.GetStringValue("ResourceUsageType", "");
    m_ResourceUsageType = GameCore::ResourceUsageType(
        Simulation::PlayerEffects::NameToResourceUsageType(GameCore::Utilities::MakeHash(usage.c_str())));
    return true;
}

// Linux XP2 RVA 0x23ce400
bool AdjustCO2GenerationReduction::Apply(PlayerReference player) {
    player->ChangeCO2GenerationReduction(int(m_ResourceUsageType), m_Amount);
    return true;
}

// Linux XP2 RVA 0x23ce420
bool AdjustCO2GenerationReduction::Remove(PlayerReference player) {
    player->ChangeCO2GenerationReduction(int(m_ResourceUsageType), -m_Amount);
    return true;
}

// Linux XP2 RVA 0x23ce2f0
const char* AdjustCO2GenerationReduction::GetTypeName() { return "EFFECT_ADJUST_CO2_GENERATION_REDUCTION"; }

// Linux XP2 RVA 0x23ce300
void AdjustCO2GenerationReduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234a0c0
const char* AdjustDistrictAirSlots::GetTypeName() { return "EFFECT_ADJUST_PLAYER_DISTRICT_AIR_SLOTS"; }

// Linux XP2 RVA 0x234a0d0
void AdjustDistrictAirSlots::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234c170
const char* AdjustFeaturePrereq::GetTypeName() { return "EFFECT_ADJUST_FEATURE_PREREQ"; }

// Linux XP2 RVA 0x234c180
void AdjustFeaturePrereq::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234e4e0
const char* AdjustPlayerEmbarkUnitPass::GetTypeName() { return "EFFECT_ADJUST_PLAYER_EMBARK_UNIT_PASS"; }

// Linux XP2 RVA 0x234e4f0
void AdjustPlayerEmbarkUnitPass::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d4220
const char* AdjustPlayerRandomEventsAvoided::GetTypeName() { return "EFFECT_ADJUST_PLAYER_RANDOM_EVENT_AVOID"; }

// Linux XP2 RVA 0x23d4230
void AdjustPlayerRandomEventsAvoided::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d53f0
const char* AdjustPlayerTerrainWorkImpassableModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TERRAIN_WORK_IMPASSABLE_MODIFIER"; }

// Linux XP2 RVA 0x23d5400
void AdjustPlayerTerrainWorkImpassableModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d62b0
const char* AdjustRandomEventModifiedDamageOpposingPlayer::GetTypeName() { return "EFFECT_ADJUST_RANDOM_EVENT_MODIFIED_DAMAGE_OPPOSING_PLAYER"; }

// Linux XP2 RVA 0x23d62c0
void AdjustRandomEventModifiedDamageOpposingPlayer::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d63d0
const char* AdjustRandomEventNoUnitDamage::GetTypeName() { return "EFFECT_ADJUST_RANDOM_EVENT_NO_UNIT_DAMAGE"; }

// Linux XP2 RVA 0x23d63e0
void AdjustRandomEventNoUnitDamage::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d98e0
const char* CityRecommissionReactor::GetTypeName() { return "EFFECT_CITY_RECOMMISSION_REACTOR"; }

// Linux XP2 RVA 0x23d98f0
void CityRecommissionReactor::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23699e0
const char* GrantAirSlots::GetTypeName() { return "EFFECT_GRANT_AIR_SLOTS"; }

// Linux XP2 RVA 0x23699f0
void GrantAirSlots::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236fe90
const char* PlayerAdjustFeatureRequiredForSpecialtyDistricts::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FEAUTE_REQUIRED_FOR_SPECIALTY_DISTRICTS"; }

// Linux XP2 RVA 0x236fea0
void PlayerAdjustFeatureRequiredForSpecialtyDistricts::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("FeatureType")
        .ArgumentType("database")
        .DatabaseKind("KIND_FEATURE")
        .IsRequired();
}

// Linux XP2 RVA 0x23700e0
const char* PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SPECIALTY_DISTRICT_CANNOT_BE_BUILT_ADJACENT_TO_CITY"; }

// Linux XP2 RVA 0x23700f0
void PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
