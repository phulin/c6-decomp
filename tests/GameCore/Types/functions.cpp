#include "GameCore/Types/functions.hpp"
#include "GameCore/Definitions/functions.hpp"
#include "definition_context.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/Gossip.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definition/agenda.hpp"
#include "GameCore/Definition/ai_scout_use.hpp"
#include "GameCore/Definition/alliance.hpp"
#include "GameCore/Definition/belief.hpp"
#include "GameCore/Definition/building.hpp"
#include "GameCore/Definition/civilization.hpp"
#include "GameCore/Definition/civilization_level.hpp"
#include "GameCore/Definition/coastal_lowland.hpp"
#include "GameCore/Definition/commemoration_type.hpp"
#include "GameCore/Definition/continent.hpp"
#include "GameCore/Definition/defeat.hpp"
#include "GameCore/Definition/deforestation_effect.hpp"
#include "GameCore/Definition/deforestation_level.hpp"
#include "GameCore/Definition/difficulty.hpp"
#include "GameCore/Definition/diplomatic_action.hpp"
#include "GameCore/Definition/diplomatic_state.hpp"
#include "GameCore/Definition/discussion.hpp"
#include "GameCore/Definition/district.hpp"
#include "GameCore/Definition/emergency_alliance.hpp"
#include "GameCore/Definition/era.hpp"
#include "GameCore/Definition/government_bonus_name.hpp"
#include "GameCore/Definition/governor_promotion.hpp"
#include "GameCore/Definition/great_person_class.hpp"
#include "GameCore/Definition/great_person_individual.hpp"
#include "GameCore/Definition/great_work.hpp"
#include "GameCore/Definition/great_work_object_type.hpp"
#include "GameCore/Definition/great_work_slot_type.hpp"
#include "GameCore/Definition/happiness.hpp"
#include "GameCore/Definition/improvement.hpp"
#include "GameCore/Definition/leader.hpp"
#include "GameCore/Definition/loyalty_level.hpp"
#include "GameCore/Definition/map.hpp"
#include "GameCore/Definition/minor_civ_bonus.hpp"
#include "GameCore/Definition/moment.hpp"
#include "GameCore/Definition/named_desert.hpp"
#include "GameCore/Definition/named_mountain.hpp"
#include "GameCore/Definition/named_river.hpp"
#include "GameCore/Definition/named_volcano.hpp"
#include "GameCore/Definition/policy.hpp"
#include "GameCore/Definition/pseudo_yield.hpp"
#include "GameCore/Definition/quest.hpp"
#include "GameCore/Definition/random_event.hpp"
#include "GameCore/Definition/realism_setting.hpp"
#include "GameCore/Definition/religion.hpp"
#include "GameCore/Definition/target_type.hpp"
#include "GameCore/Definition/terrain_class.hpp"
#include "GameCore/Definition/unit.hpp"
#include "GameCore/Definition/unit_ability.hpp"
#include "GameCore/Definition/unit_command.hpp"
#include "GameCore/Definition/unit_promotion.hpp"
#include "GameCore/Definition/unit_promotion_class.hpp"
#include "GameCore/Definition/unit_rockband_result_xp2.hpp"
#include "GameCore/Definition/victory.hpp"
#include "GameCore/Definition/war.hpp"
#include "GameCore/Definition/yield.hpp"
#include "c6/builder/builder.hpp"
#include "c6/builder/builder_operations.hpp"
#include "c6/civics/civics.hpp"
#include "c6/congress/congress.hpp"
#include "c6/governors/governors.hpp"
#include "c6/influence/influence.hpp"
#include "c6/plot_yield/plot_yield.hpp"
#include "c6/policies/policies.hpp"
#include "c6/research/research.hpp"
#include "c6/turn.hpp"
#include "c6/unit_operations/unit_operations.hpp"

#include <concepts>
#include <stdexcept>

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
    rows.push_back(std::move(row));
    const auto* first = rows.At(0);
    check(GetHash(key) == first->GetTypeHash() && GetIndex(key) == key &&
          GetName(key) == first->GetTypeName(), "enum overloads use this catalog");
    check(GetHashT<Enum>(0) == first->GetTypeHash() && GetIndexT<Enum>(0) == key &&
          GetNameT<Enum>(0) == first->GetTypeName(), "HashID forwards to the matching overload");
    if constexpr (requires { first->GetName(); })
        check(GetTypeDisplayNameT(rows, key) == first->GetName(), "row display name");
    if constexpr (requires { first->GetDescription(); })
        check(GetTypeDisplayDescriptionT(rows, key) == first->GetDescription(), "row description");
    rows.clear();
}

void catalogs() {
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
    check(GetTypeHashT(rows, high) == 0x80000000u && GetTypeDisplayNameT(rows, high) == rows.At(2)->GetName(),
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
    c6::test::DefinitionContext fixture;
    fixture.context.m_pkDefinitions = std::make_unique<Definition::Repository>();
    catalogs();
    units();
    descriptions();
}
