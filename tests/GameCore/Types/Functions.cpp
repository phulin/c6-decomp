#include "GameCore/Definition/Project.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/Gossip.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/CoastalLowland.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/Defeat.hpp"
#include "GameCore/Definition/DeforestationEffect.hpp"
#include "GameCore/Definition/DeforestationLevel.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GovernmentBonusName.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/LoyaltyLevel.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Moment.hpp"
#include "GameCore/Definition/NamedDesert.hpp"
#include "GameCore/Definition/NamedMountain.hpp"
#include "GameCore/Definition/NamedRiver.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RealismSetting.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Unit_RockbandResult_XP2.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definition/War.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

#include <concepts>
#include <stdexcept>
#include <string_view>

namespace {
using namespace GameCore;
using namespace GameCore::Types;

void check(bool result, const char* message) {
    if (!result) throw std::runtime_error(message);
}

// The fixture owns a mutable repository. XP2 exposes its collections read-only
// after startup, so populate one through its getter before exercising lookups.
template<class Row>
auto& mutable_rows(const Definition::DefinitionCollectionWithTypeIndex<Row>& collection) {
    return const_cast<Definition::DefinitionCollectionWithTypeIndex<Row>&>(collection);
}

template<class Enum, class Row>
void catalog(const Definition::DefinitionCollectionWithTypeIndex<Row>& collection) {
    auto& rows = mutable_rows(collection);
    const auto key = Enum(0);
    check(GetHash(key) == UINT32_MAX && GetIndex(key) == Enum(-1) && !*GetName(key), "empty catalog");
    auto row = std::make_unique<Row>();
    if constexpr (std::same_as<Row, Definition::Civic> || std::same_as<Row, Definition::Technology>) {
        row->SetName("LOC_DISPLAY");
        check(row->GetName() == row->name.c_str(), "borrowed display name");
    }
    if constexpr (requires { GetDisplayName(key); }) {
        check(!*GetDisplayName(key), "empty display catalog");
        row->SetName("LOC_DISPLAY");
    }
    rows.push_back(std::move(row));
    const auto* first = rows.At(0);
    check(GetHash(key) == first->GetTypeHash() && GetIndex(key) == key &&
          GetName(key) == first->GetTypeName(), "enum overloads use this catalog");
    check(GetHashT<Enum>(0) == first->GetTypeHash() && GetIndexT<Enum>(0) == key &&
          GetNameT<Enum>(0) == first->GetTypeName(), "HashID forwards to the matching overload");
    if constexpr (requires { GetDisplayName(key); }) {
        check(GetDisplayName(key) == first->GetName() &&
              std::string_view(GetDisplayName(key)) == "LOC_DISPLAY" &&
              !*GetDisplayName(Enum(1)), "display overload borrows the populated field");
    }
    if constexpr (requires { first->GetName(); })
        check(GetTypeDisplayNameT(rows, key) == first->GetName(), "row display name");
    if constexpr (requires { first->GetDescription(); })
        check(GetTypeDisplayDescriptionT(rows, key) == first->GetDescription(), "row description");
    rows.clear();
}

template<class Enum, class Row>
void expansion_lookup(const Definition::DefinitionCollectionWithTypeIndex<Row>& collection,
                      void (Row::*set_type)(const char*), const char* name) {
    auto& rows = mutable_rows(collection);
    auto row = std::make_unique<Row>();
    (row.get()->*set_type)(name);
    row->SetCollectionIndex(17);
    const auto hash = row->GetTypeHash();
    const auto* text = row->GetTypeName();
    rows.push_back(std::move(row));
    const auto key = Enum(hash);
    check(hash >= 2048 && GetTypeHashT(rows, Enum(0)) == hash && GetTypeHashT(rows, key) == hash &&
          GetTypeIndexT(rows, Enum(0)) == Enum(0) && GetTypeIndexT(rows, key) == Enum(17) &&
          GetTypeNameT(rows, Enum(0)) == text && GetTypeNameT(rows, key) == text,
          "primary and hashed lookups share the row and distinguish stored index");
    const auto missing = Enum(hash ^ 1u);
    check(GetTypeHashT(rows, missing) == (hash ^ 1u) && GetTypeIndexT(rows, missing) == Enum(-1) &&
          !*GetTypeNameT(rows, missing), "unknown hash survives only hash conversion");
    check(GetTypeHashT(rows, Enum(1)) == UINT32_MAX && GetTypeIndexT(rows, Enum(1)) == Enum(-1) &&
          !*GetTypeNameT(rows, Enum(1)), "reject out-of-range small keys");
    rows.clear();
}

void catalogs() {
    expansion_lookup<WMDTypes>(Definitions::GetWMDDefinitions(),
        &Definition::WMD::SetWeaponType, "WMD_TEST");
    expansion_lookup<SecretSocietyTypes>(Definitions::GetSecretSocietyDefinitions(),
        &Definition::SecretSociety::SetSecretSocietyType, "SOCIETY_TEST");
    expansion_lookup<HeroClassTypes>(Definitions::GetHeroClassDefinitions(),
        &Definition::HeroClass::SetHeroClassType, "HERO_TEST");
    catalog<AgendaTypes>(Definitions::GetAgendaDefinitions());
    catalog<AI::AiEvent>(Definitions::GetAiEventDefinitions());
    catalog<AI::AiScoutUseType>(Definitions::GetAiScoutUseDefinitions());
    catalog<AllianceTypes>(Definitions::GetAllianceDefinitions());
    catalog<AI::MoveType>(Definitions::GetAllowedMoveDefinitions());
    catalog<BeliefTypes>(Definitions::GetBeliefDefinitions());
    catalog<BuildingTypes>(Definitions::GetBuildingDefinitions());
    catalog<CivicTypes>(Definitions::GetCivicDefinitions());
    catalog<CivilizationTypes>(Definitions::GetCivilizationDefinitions());
    catalog<CivilizationLevelTypes>(Definitions::GetCivilizationLevelDefinitions());
    catalog<CoastalLowlandTypes>(Definitions::GetCoastalLowlandDefinitions());
    catalog<CommemorationTypes>(Definitions::GetCommemorationTypeDefinitions());
    catalog<ContinentTypes>(Definitions::GetContinentDefinitions());
    catalog<DefeatTypes>(Definitions::GetDefeatDefinitions());
    catalog<DeforestationEffectTypes>(Definitions::GetDeforestationEffectDefinitions());
    catalog<DeforestationTypes>(Definitions::GetDeforestationLevelDefinitions());
    catalog<HandicapTypes>(Definitions::GetDifficultyDefinitions());
    catalog<AI::DiplomaticActions>(Definitions::GetDiplomaticActionDefinitions());
    catalog<AI::DiplomaticStates>(Definitions::GetDiplomaticStateDefinitions());
    catalog<DiscussionTypes>(Definitions::GetDiscussionDefinitions());
    catalog<DistrictTypes>(Definitions::GetDistrictDefinitions());
    catalog<EmergencyTypes>(Definitions::GetEmergencyAllianceDefinitions());
    catalog<EraTypes>(Definitions::GetEraDefinitions());
    catalog<FeatureTypes>(Definitions::GetFeatureDefinitions());
    catalog<GameSpeedTypes>(Definitions::GetGameSpeedDefinitions());
    catalog<GossipTypes>(Definitions::GetGossipDefinitions());
    catalog<GovernmentTypes>(Definitions::GetGovernmentDefinitions());
    catalog<GovernmentBonusTypes>(Definitions::GetGovernmentBonusNameDefinitions());
    catalog<GovernorTypes>(Definitions::GetGovernorDefinitions());
    catalog<GovernorPromotionTypes>(Definitions::GetGovernorPromotionDefinitions());
    catalog<GreatPersonClassTypes>(Definitions::GetGreatPersonClassDefinitions());
    catalog<GreatPersonIndividualTypes>(Definitions::GetGreatPersonIndividualDefinitions());
    catalog<GreatWorkTypes>(Definitions::GetGreatWorkDefinitions());
    catalog<GreatWorkObjectTypes>(Definitions::GetGreatWorkObjectTypeDefinitions());
    catalog<GreatWorkSlotTypes>(Definitions::GetGreatWorkSlotTypeDefinitions());
    catalog<HappinessTypes>(Definitions::GetHappinessDefinitions());
    catalog<HeroClassTypes>(Definitions::GetHeroClassDefinitions());
    catalog<ImprovementTypes>(Definitions::GetImprovementDefinitions());
    catalog<LeaderTypes>(Definitions::GetLeaderDefinitions());
    catalog<LoyaltyLevels>(Definitions::GetLoyaltyLevelDefinitions());
    catalog<MapSizeTypes>(Definitions::GetMapDefinitions());
    catalog<MinorCivBonusTypes>(Definitions::GetMinorCivBonusDefinitions());
    catalog<MomentTypes>(Definitions::GetMomentDefinitions());
    catalog<NamedDesertTypes>(Definitions::GetNamedDesertDefinitions());
    catalog<NamedMountainTypes>(Definitions::GetNamedMountainDefinitions());
    catalog<NamedRiverTypes>(Definitions::GetNamedRiverDefinitions());
    catalog<NamedVolcanoTypes>(Definitions::GetNamedVolcanoDefinitions());
    catalog<AI::BehaviorTree::NODE_TYPE>(Definitions::GetNodeDefinitionDefinitions());
    catalog<AI::CitySiteConditions>(Definitions::GetPlotEvalConditionDefinitions());
    catalog<PolicyTypes>(Definitions::GetPolicyDefinitions());
    catalog<ProjectTypes>(Definitions::GetProjectDefinitions());
    catalog<PseudoYieldTypes>(Definitions::GetPseudoYieldDefinitions());
    catalog<QuestTypes>(Definitions::GetQuestDefinitions());
    catalog<RandomEventTypes>(Definitions::GetRandomEventDefinitions());
    catalog<RealismSettingTypes>(Definitions::GetRealismSettingDefinitions());
    catalog<ReligionTypes>(Definitions::GetReligionDefinitions());
    catalog<ResolutionTypes>(Definitions::GetResolutionDefinitions());
    catalog<ResourceTypes>(Definitions::GetResourceDefinitions());
    catalog<RouteTypes>(Definitions::GetRouteDefinitions());
    catalog<SecretSocietyTypes>(Definitions::GetSecretSocietyDefinitions());
    catalog<AI::CitySettlementPreferences>(Definitions::GetSettlementPreferenceDefinitions());
    catalog<AI::AiTargetType>(Definitions::GetTargetTypeDefinitions());
    catalog<TechTypes>(Definitions::GetTechnologyDefinitions());
    catalog<TerrainTypes>(Definitions::GetTerrainDefinitions());
    catalog<TerrainClassTypes>(Definitions::GetTerrainClassDefinitions());
    catalog<TurnSegmentTypes>(Definitions::GetTurnSegmentDefinitions());
    catalog<UnitTypes>(Definitions::GetUnitDefinitions());
    catalog<UnitAbilityTypes>(Definitions::GetUnitAbilityDefinitions());
    catalog<UnitCommandTypes>(Definitions::GetUnitCommandDefinitions());
    catalog<UnitOperationTypes>(Definitions::GetUnitOperationDefinitions());
    catalog<UnitPromotionTypes>(Definitions::GetUnitPromotionDefinitions());
    catalog<UnitPromotionClassTypes>(Definitions::GetUnitPromotionClassDefinitions());
    catalog<RockBandResultTypes>(Definitions::GetUnit_RockbandResult_XP2Definitions());
    catalog<VictoryTypes>(Definitions::GetVictoryDefinitions());
    catalog<WMDTypes>(Definitions::GetWMDDefinitions());
    catalog<WarTypes>(Definitions::GetWarDefinitions());
    catalog<YieldTypes>(Definitions::GetYieldDefinitions());
}

void units() {
    auto& rows = mutable_rows(Definitions::GetUnitDefinitions());
    constexpr auto zero = UnitTypes(0);
    constexpr auto invalid = UnitTypes(-1);
    constexpr auto low = UnitTypes(2047);
    constexpr auto threshold = UnitTypes(2048);
    constexpr auto high = UnitTypes(0x80000000u);
    check(GetTypeHashT(rows, zero) == UINT32_MAX && GetTypeIndexT(rows, zero) == invalid,
          "no primary indices in an empty catalog");
    check(GetTypeHashT(rows, threshold) == 2048 && GetTypeIndexT(rows, threshold) == invalid,
          "an absent hash survives only the hash query");
    check(!*GetTypeNameT(rows, high) && !*GetTypeDisplayNameT(rows, high), "empty text on a miss");

    auto add = [&](unsigned hash, unsigned index, const char* name, const char* display) {
        auto row = std::make_unique<Definition::Unit>();
        row->m_UnitTypeHash = hash;
        row->m_CollectionIndex = index;
        row->m_UnitType = name;
        row->m_Name = display;
        rows.push_back(std::move(row));
    };
    add(2048, 17, "UNIT_SCOUT", "LOC_UNIT_SCOUT_NAME");
    add(2047, 12, "UNIT_WARRIOR", "LOC_UNIT_WARRIOR_NAME");
    add(0x80000000u, 8, "UNIT_ARCHER", "LOC_UNIT_ARCHER_NAME");
    check(GetTypeHashT(rows, zero) == 2048 && GetTypeIndexT(rows, zero) == zero,
          "the primary index survives even when the row stores a different index");
    check(GetTypeNameT(rows, zero) == rows.At(0)->GetTypeName() &&
          GetTypeDisplayNameT(rows, zero) == rows.At(0)->GetName(), "return borrowed strings");
    check(rows.Find(2047u) && GetTypeIndexT(rows, low) == invalid && GetTypeHashT(rows, low) == UINT32_MAX &&
          !*GetTypeNameT(rows, low) && !*GetTypeDisplayNameT(rows, low), "reject a small out-of-range key");
    check(GetHash(zero) == 2048 && GetIndex(threshold) == UnitTypes(17) &&
          GetName(threshold) == rows.At(0)->GetTypeName(), "enum overloads");
    check(GetHashT<UnitTypes>(0) == 2048 && GetIndexT<UnitTypes>(0x80000000u) == UnitTypes(8) &&
          GetNameT<UnitTypes>(0x80000000u) == rows.At(2)->GetTypeName(), "HashID forwarding");
    check(GetTypeHashT(rows, high) == 0x80000000u && GetDisplayName(high) == rows.At(2)->GetName(),
          "unsigned key and display field");
    add(2048, 32, "UNIT_SETTLER", "LOC_UNIT_SETTLER_NAME");
    check(GetTypeIndexT(rows, threshold) == UnitTypes(32) &&
          GetTypeNameT(rows, threshold) == rows.At(3)->GetTypeName(), "first by secondary index for duplicate hashes");
    add(UINT32_MAX, 71, "UNIT_BUILDER", "LOC_UNIT_BUILDER_NAME");
    check(GetTypeIndexT(rows, invalid) == UnitTypes(71), "IsHash includes the invalid ID bit pattern");

    rows.m_Definitions.resize(2049);
    check(GetTypeIndexT(rows, threshold) == threshold && GetTypeHashT(rows, threshold) == UINT32_MAX &&
          !*GetTypeNameT(rows, threshold) && !*GetTypeDisplayNameT(rows, threshold),
          "a null primary slot above 2047 prevents hash fallback");
    check(rows.GetCount() == 2049 && rows.m_DefinitionsByHash.size() == 5, "lookups leave both indexes intact");
}

void descriptions() {
    auto& rows = mutable_rows(Definitions::GetContinentDefinitions());
    auto row = std::make_unique<Definition::Continent>();
    row->m_ContinentTypeHash = 2048;
    rows.push_back(std::move(row));
    check(GetTypeDisplayDescriptionT(rows, ContinentTypes(0)) == nullptr &&
          GetTypeDisplayDescriptionT(rows, ContinentTypes(2048)) == nullptr, "preserve a null row field");
    rows.m_Definitions[0]->m_Description = "LOC_CONTINENT_AFRICA_DESCRIPTION";
    check(GetTypeDisplayDescriptionT(rows, ContinentTypes(0)) == rows.At(0)->GetDescription() &&
          GetTypeDisplayDescriptionT(rows, ContinentTypes(2048)) == rows.At(0)->GetDescription(),
          "description lookup by primary index and hash");
    check(!*GetTypeDisplayDescriptionT(rows, ContinentTypes(1)) &&
          !*GetTypeDisplayDescriptionT(rows, ContinentTypes(2049)), "missing description row returns empty string");
}
} // namespace

int main() {
    Simulation::Test::DefinitionContext fixture;
    fixture.context.m_pkDefinitions = std::make_unique<Definition::Repository>();
    catalogs();
    units();
    descriptions();
}
