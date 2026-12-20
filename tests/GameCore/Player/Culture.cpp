#include "GameCore/Player/CultureRows.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "ResearchFixture.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "CivicsFixture.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include <array>
#include <iostream>
#include <limits>
#include <memory>
#include <utility>
#include <stdexcept>

namespace {
using Simulation::Test::CultureRows::BuildingFavor;
using Simulation::Test::CultureRows::Location;
using Simulation::Test::CultureRows::PolicyFavor;
using Simulation::Test::CultureRows::TourismFavor;
using Simulation::Test::CultureRows::Trigger;
using Simulation::Test::CultureRows::Unlock;

using namespace Simulation::Civics;
using GameCore::Player::TourismLocation;

void Check(bool value, const char* message) {
    if (!value) {
        throw std::runtime_error(message);
    }
}

template<class Action>
void CheckInvalid(Action action, const char* message) {
    try {
        action();
    } catch (const std::invalid_argument&) {
        return;
    }
    throw std::runtime_error(message);
}

void CheckCivicConstruction() {
    auto row = GameCore::Definition::Civic::Create();
    Check(row.GetDatabaseRowId() == 0 && row.GetCost() == 0 && row.GetCollectionIndex() == 0
        && row.name.empty() && row.type_name.empty() && row.era_type.empty() && !row.advisor_type
        && !row.description && !row.embark_unit_type && !row.ui_tree_row, "initial fields");
    Check(row.boost_refs && row.boost_refs->empty() && !row.prerequisites.GetCount()
        && row.buildings.empty() && row.districts.empty() && row.improvement_tourism.empty()
        && row.mandatory_obsolete_units.empty() && row.obsolete_units.empty() && row.policies.empty()
        && row.units.empty() && row.governments.empty() && row.starting_civics.empty(), "initial reference collections");
    row.SetAdvisorType("advisor");
    row.SetDescription("");
    row.SetName("name");
    row.SetUITreeRow(-5);
    Check(row.advisor_type == "advisor" && row.description == "" && row.name == "name"
        && row.ui_tree_row == -5, "independent fields preserve empty and negative values");
    row.SetAdvisorType(nullptr);
    row.SetDescription(nullptr);
    row.SetName(nullptr);
    row.SetUITreeRow(std::nullopt);
    Check(!row.advisor_type && !row.description && row.name.empty() && !row.ui_tree_row, "clear fields");
}

void CheckCivic() {
    GameCore::Definition::Civic row{90};
    row.SetDatabaseRowId(-42);
    row.SetCollectionIndex(0xfeedabcdU);
    row.SetCivicType("CIVIC_CODE_OF_LAWS");
    Check(row.GetDatabaseRowId() == -42 && row.GetCollectionIndex() == 0xfeedabcdU,
          "row ID and collection index are independent");
    Check(row.GetTypeName() == row.type_name.c_str() && row.GetCivicType() == row.GetTypeName()
        && row.GetTypeHash() == row.hash && row.GetCivicTypeHash() == row.GetTypeHash()
        && row.hash != 0, "type accessors refer to the same stored name and hash");
    row.SetCivicType(nullptr);
    Check(*row.GetTypeName() == '\0' && *row.GetCivicType() == '\0'
        && row.GetTypeHash() == 0 && row.GetCivicTypeHash() == 0, "cleared type aliases");

    auto graph = Example();
    auto& game = *graph;
    game.definitions[0].SetCost(127);
    Check(game.definitions[0].GetCost() == 127 && game.GetCivicCost(0, true) == 127,
          "unspecified node cost falls back to whole civic cost");
    row.SetCost(std::numeric_limits<std::int32_t>::min());
    Check(row.GetCost() == std::numeric_limits<std::int32_t>::min(), "full signed cost");
    for (int flags = 0; flags < 8; ++flags) {
        row.SetIsBarbarianFree(flags & 1);
        row.SetIsEmbarkAll(flags & 2);
        row.SetIsRepeatable(flags & 4);
        Check(row.IsBarbarianFree() == bool(flags & 1) && row.IsEmbarkAll() == bool(flags & 2)
            && row.IsRepeatable() == bool(flags & 4), "independent civic flags");
    }
    row.SetEmbarkUnitType("UNIT_SCOUT");
    Check(row.GetEmbarkUnitType() == row.embark_unit_type->c_str()
        && *row.embark_unit_type == "UNIT_SCOUT", "embark type borrows owned string");
    row.SetEmbarkUnitType("");
    Check(row.GetEmbarkUnitType() && !*row.GetEmbarkUnitType(), "valid empty embark type");
    row.SetEmbarkUnitType(nullptr);
    Check(!row.GetEmbarkUnitType() && row.IsEmbarkAll(), "clear optional embark type only");

    row.SetEraReference(4);
    row.SetEraType("ERA_MEDIEVAL");
    Check(row.GetEraReference() == 4 && row.GetEraType() == row.era_type.c_str()
        && row.era_type == "ERA_MEDIEVAL", "era name and resolved reference");
    row.SetEraType(nullptr);
    Check(*row.GetEraType() == '\0' && row.GetEraReference() == 4, "clear era name only");
    row.SetEraReference(-1);
    Check(row.GetEraReference() == -1, "null era reference");

    const auto& boosts = row.GetBoostCollectionRef();
    const auto& prereqs = row.GetPrereqCivicCollection();
    Check(!boosts && !prereqs.GetCount(), "initial reference collections");
    GameCore::Definition::Boost fourth, secondBoost;
    fourth.SetCollectionIndex(4);
    secondBoost.SetCollectionIndex(2);
    GameCore::Definition::BoostReferenceCollection refs;
    refs.push_back(&fourth);
    refs.push_back(nullptr);
    refs.push_back(&secondBoost);
    row.SetBoostCollectionRef(std::move(refs));
    Check(row.m_BoostCollectionRef.At(0) == &fourth && row.m_BoostCollectionRef.At(1) == nullptr &&
          row.m_BoostCollectionRef.At(2) == &secondBoost, "borrowed civic boost rows");
    GameCore::Definition::CivicPrereq first, second;
    GameCore::Definition::CivicPrereqReferenceCollection links;
    links.m_Items = {&first, &second, &first};
    row.SetPrereqCivicCollection(std::move(links));
    Check(boosts && *boosts == std::vector<std::int32_t>{4, -1, 2}
        && prereqs.GetCount() == 3 && prereqs.At(0) == &first && prereqs.At(1) == &second
        && prereqs.At(2) == &first, "borrowed collections preserve row order");
    row.SetBoostCollectionRef({});
    row.SetPrereqCivicCollection({});
    Check(boosts && boosts->empty() && !prereqs.GetCount(), "explicit empty collection replaces rows");
}

void CheckCivicCollection() {
    const CivicCollection empty{};
    Check(!empty.size() && !empty.GetCount() && !empty.At(0) && !empty.AtRow(0), "empty catalog");
    auto graph = Example();
    auto& game = *graph;
    game.definitions[0].SetDatabaseRowId(-7);
    game.definitions[1].present = false;
    game.definitions[2].SetDatabaseRowId(-7);
    game.definitions[4].SetDatabaseRowId(12);
    game.definitions[4].hash = 99;
    const CivicCollection rows{game.definitions};
    Check(rows.size() == 5 && rows.GetCount() == 5, "count includes null slots");
    Check(rows.At(0) == &game.definitions[0] && !rows.At(1) && rows.At(4) == &game.definitions[4]
        && !rows.At(5) && !rows.At(0xffffffffU), "bounded unsigned slot lookup");
    Check(!rows.At(99) && game.FindCivic(99) == rows.At(4), "At never searches by hash");
    Check(rows.AtRow(-7) == rows.At(0) && rows.AtRow(12) == rows.At(4) && !rows.AtRow(99),
          "first signed database row match");
}

void CheckPlayerReset() {
    auto graph = Example();
    auto& game = *graph;
    Simulation::Policies::Rules rules;
    rules.governments.resize(3);
    rules.policies.resize(4);
    Simulation::Policies::PlayerPolicies p(rules);
    GameCore::Player::Culture player(game);
    CivicEffects effects;
    player.effects = &effects;
    player.owner = 14;
    player.completed_civic = 3;
    int events = 0;
    for (bool value : {true, true, false}) {
        player.SetCivicCompletedThisTurn(value, [&](Report type, int id) {
            Check(type == Report::civic_completion_changed && id == -1
                && player.completed_this_turn == value && player.completed_civic == 3,
                "completion write reports even on repeat and leaves ID alone");
            ++events;
        });
    }
    Check(events == 3, "one event per setter");
    player.acquired[1] = player.boost_triggered[1] = true;
    player.queue = {1};
    player.progress_q8[1] = player.overflow_q8 = player.lifetime_culture_q8 = 7;
    player.completed_this_turn = player.government_change_considered = true;
    player.staycationers = player.tourism_on_q8[63] = player.turns_until_dominant[63] = 30;
    player.tourists_from[0] = player.alliance_culture_q8 = player.modified_boost = 10;
    player.dominant_over[63] = true;
    player.locations.push_back(Location(0, 1));
    player.AddBuildingCultureBombTrigger(0, true);
    player.SetFeatureModifiedUnlock(GameCore::FeatureTypes(1), GameCore::CivicTypes(2));
    player.SetFavorPerTurnFromBuilding(GameCore::BuildingTypes(3), 4);
    player.AddTourismIntoFavor(5, 6);
    player.other_government_intolerance_multiplier_q8 = player.auto_themed_building_slots = 7;
    player.auto_themed_wonder_slots = player.auto_themed_building = 0;
    p.current = p.pending = p.adopted = p.policy_change_turn = p.anarchy_end = 1;
    p.government_grants[1] = p.grants[0] = p.enacted[0] = p.active[0] = p.purchased[0] = true;
    p.banned = {false, true, true, true};
    p.usage[1] = 3;
    p.by_tier = {0};
    p.slots = p.previous = {{0, 1}};
    p.removals = p.additions = {0};
    p.replacements = {{1, 2, true}};
    p.modifiers = {{1, 2, 1}};
    p.SetFavorPerTurnFromPolicy(GameCore::PolicyTypes(1), 3);

    GameCore::Player::GreatWorkObjectTourismModifier initial;
    Check(initial.type == -1 && initial.modifier == 0 && !initial.no_tourism, "great work defaults");
    game.great_work_object_types = {5, 2, 9};
    game.definitions.resize(2);
    rules.governments.resize(2);
    rules.governments_by_tier = {{1}, {}, {0}};
    rules.policies.resize(2);
    player.Reset(game, p, rules);
    GameCore::Player::Culture expected(game);
    expected.effects = &effects;
    expected.owner = 14;
    Check(player == expected && player.progress_q8.size() == 2 && player.turns_until_dominant[63] == -1
        && player.other_government_intolerance_multiplier_q8 == 256 && player.auto_themed_building == -1
        && player.auto_themed_wonder_slots == std::numeric_limits<int>::max()
        && player.auto_themed_building_slots == std::numeric_limits<int>::max(), "full culture reset");
    Check(player.great_work_tourism.size() == 3 && player.great_work_tourism[0].type == 5
        && player.great_work_tourism[1].type == 2 && player.great_work_tourism[2].type == 9,
        "great works use definition order");
    Check(p.current == -1 && p.pending == -1 && p.adopted == 0 && p.anarchy_end == -1
        && p.policy_change_turn == -1 && p.government_grants == std::vector<bool>(2)
        && p.usage == std::vector<int>(2) && p.by_tier == std::vector<int>(3, -1),
        "reset government and all tiers including unused");
    const std::vector<bool> clear(2);
    Check(p.grants == clear && p.purchased == clear && p.enacted == clear && p.active == clear
        && p.banned == std::vector<bool>{false, true} && p.slots.empty() && p.previous.empty()
        && p.additions.empty() && p.removals.empty() && p.replacements.empty() && p.modifiers.empty()
        && p.policy_favor.empty(), "policy flags, history and modifiers");
    player.great_work_tourism[1].no_tourism = true;
    rules.policies.resize(4);
    player.Reset(game, p, rules);
    Check(player == expected && p.banned == std::vector<bool>{false, true, false, false},
        "reset rebuilds great works and preserves only the surviving ban prefix");
}

void CheckCultureInitialization() {
    auto graph = Example();
    auto& game = *graph;
    game.great_work_object_types = {4, 3};
    Simulation::Policies::Rules rules;
    rules.policies.resize(2);
    Simulation::Policies::PlayerPolicies policies{rules};
    GameCore::Player::Culture player{game};
    GameCore::Player::Instance participant, observer;
    GameCore::Player::Culture bound{&participant};
    Check(&bound.GetPlayer() == &participant && bound.archive_id == UINT32_MAX
        && bound.queue.empty() && bound.progress_q8.empty() && bound.great_work_tourism.empty(),
        "construction binds the player before graph and archive initialization");
    participant.id = 9;
    participant.ever_alive = true;
    {
        GameCore::Player::Culture other{game, &participant};
        other.queue = {1, 2};
        other.locations.push_back(Location(4, 8, 3));
        Check(other.GetTouristsAt(4) == 3 && !player.GetTouristsAt(4), "independent player tourism history");
    }
    Check(&bound.GetPlayer() == &participant && participant.GetID() == 9 && player.queue.empty(),
          "culture teardown preserves borrowed player and sibling component");
    observer.id = 14;
    player.EditCivicQueue().push_back(3);
    Check(player.GetProgressingCivic() == 3, "editable civic queue is live");
    policies.adopted = 5;
    policies.banned[1] = true;
    Check(GameCore::Player::Culture::GetTurnAdopted(policies) == 5, "read adoption turn from policy state");
    player.Initialize(participant, game, policies, rules);
    Check(&player.GetPlayer() == &participant && player.owner == 9 && player.archive_id == 0x170009u
        && player.queue.empty() && policies.banned[1] && !GameCore::Player::Culture::GetTurnAdopted(policies),
        "participant binding and full culture reset");
    player.EditPlayer().score = 41;
    player.Reset(game, policies, rules);
    Check(participant.score == 41 && &player.GetPlayer() == &participant && player.archive_id == 0x170009u,
        "live parent and archive survive reset");
    player.EditCivicQueue() = {2};
    player.Uninitialize();
    Check(player.archive_id == UINT32_MAX && &player.GetPlayer() == &participant
        && player.GetProgressingCivic() == 2, "only release archive ID");
    player.Initialize(observer, game, policies, rules);
    Check(player.owner == 14 && &player.EditPlayer() == &observer && player.archive_id == UINT32_MAX
        && player.queue.empty(), "nonparticipant gets a new parent and reset without an archive");
}

void CheckCatalogRequirements() {
    Simulation::Test::DefinitionContext fixture;
    fixture.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    Simulation::Components::Context context;
    Simulation::Components::Game components{context, {}};
    GameCore::Game::Culture::RegisterComponent(components, "Culture", [] { return new GameCore::Game::Culture(); });
    components.AddComponent(std::make_unique<GameCore::Game::Culture>(), "Culture");
    fixture.game.components = &components;
    auto& game = *GameCore::Game::Culture::Edit(components);
    Simulation::Test::SetResearchNodes(game, {{0}, {1}, {2}});
    GameCore::Player::Culture player(game);
    player.acquired = {true, false, true};

    using namespace GameCore;
    auto& civics = const_cast<Definition::CivicCollection&>(Definitions::GetCivicDefinitions());
    for (auto index : {0u, 1u, 2u}) {
        auto civic = std::make_unique<GameCore::Definition::Civic>();
        civic->SetCivicType(index ? "CIVIC_FIRST" : "CIVIC_OTHER");
        civic->SetCollectionIndex(index);
        civics.push_back(std::move(civic));
    }
    auto check = [&]<class Type, class Row>(Type type, const Definition::DefinitionCollectionWithTypeIndex<Row>& rows) {
        auto& catalog = const_cast<Definition::DefinitionCollectionWithTypeIndex<Row>&>(rows);
        Check(!player.HasCivicsFor(type) && !player.HasCivicsFor(Type(-1)), "absent definition");
        auto row = std::make_unique<Row>();
        auto* item = row.get();
        catalog.push_back(std::move(row));
        Check(player.HasCivicsFor(type), "no prerequisite");
        item->SetPrereqCivic("UNKNOWN");
        Check(player.HasCivicsFor(type), "missing prerequisite row");
        item->SetPrereqCivic("CIVIC_FIRST");
        Check(!player.HasCivicsFor(type), "first duplicate hash controls ownership");
        player.acquired[1] = true;
        Check(player.HasCivicsFor(type), "owned prerequisite");
        game.nodes[1].m_bActive = false;
        Check(!player.HasCivicsFor(type), "inactive civic");
        game.nodes[1].m_bActive = true;
        player.acquired[1] = false;
    };
    check(BuildingTypes(0), Definitions::GetBuildingDefinitions());
    check(DistrictTypes(0), Definitions::GetDistrictDefinitions());
    Check(player.DoesLockExist(PolicyTypes(-1)) && player.DoesLockExist(GovernmentTypes(-1))
        && player.DoesLockExist(PolicyTypes(1)) && player.DoesLockExist(GovernmentTypes(1)), "constant locks");
    Check(player.FindFeatureModifiedUnlock(FeatureTypes(3)) == CivicTypes(-1), "empty feature list");
    player.SetFeatureModifiedUnlock(GameCore::FeatureTypes(1), GameCore::CivicTypes(9));
    player.SetFeatureModifiedUnlock(GameCore::FeatureTypes(3), GameCore::CivicTypes(4));
    player.SetFeatureModifiedUnlock(GameCore::FeatureTypes(3), GameCore::CivicTypes(5));
    Check(player.FindFeatureModifiedUnlock(FeatureTypes(3)) == CivicTypes(4)
        && player.FindFeatureModifiedUnlock(FeatureTypes(2)) == CivicTypes(-1), "first matching unlock");
}

void CheckCivicRequirements() {
    auto graph = Example();
    auto& game = *graph;
    auto& row = game.definitions[1];
    row.hash = GameCore::Utilities::MakeHash("CIVIC_TEST");
    game.definitions[2].hash = row.hash;
    game.unit_civics = {std::nullopt, "CIVIC_TEST", "CIVIC_UNKNOWN"};
    game.improvement_civics = {"CIVIC_TEST", "CIVIC_UNKNOWN", std::nullopt};
    GameCore::Player::Culture player{game};
    Check(Detail::UnitCivicMatches(row, row.hash) && !Detail::UnitCivicMatches(row, 0)
        && Detail::ImprovementCivicMatches(row, row.hash) && !Detail::ImprovementCivicMatches(row, 0),
        "definition type hash predicates");
    Check(!player.HasCivicsForUnit(game, -1) && !player.HasCivicsForImprovement(game, 3)
        && player.HasCivicsForUnit(game, 0) && player.HasCivicsForImprovement(game, 2)
        && player.HasCivicsForUnit(game, 2) && player.HasCivicsForImprovement(game, 1),
        "missing definition fails, null or unknown prerequisite succeeds");
    player.acquired[2] = true;
    Check(!player.HasCivicsForUnit(game, 1) && !player.HasCivicsForImprovement(game, 0),
        "first duplicate governs");
    player.acquired[1] = true;
    Check(player.HasCivicsForUnit(game, 1) && player.HasCivicsForImprovement(game, 0), "acquired");
    game.nodes[1].m_bActive = false;
    Check(!player.HasCivicsForUnit(game, 1) && !player.HasCivicsForImprovement(game, 0), "inactive civic");
}

void CheckCultureBombTriggers() {
    auto graph = Example();
    GameCore::Player::Culture player{*graph};
    std::array<Simulation::ZoningDefinition, 3> defs{};
    defs[0].hash = 0x4321;
    const std::array replacements{2, 1, 2};
    GameCore::Player::Districts districts{defs, {}};
    districts.build_districts = replacements;
    bool capture = true;
    Check(!player.IsBuildingCultureBombTrigger(2, &capture) && capture
        && !player.IsDistrictCultureBombTrigger(districts, 2, &capture) && capture,
        "missing trigger leaves output untouched");
    player.SetCultureBombConvertsCity(true);
    Check(player.DoesCultureBombConvertsCity(), "conversion enabled");
    player.SetCultureBombConvertsCity(false);
    player.AddBuildingCultureBombTrigger(2, false);
    player.AddDistrictCultureBombTrigger(0x4321, false);
    player.AddImprovementCultureBombTrigger(2, true);
    player.AddDistrictCultureBombTrigger(0, true);
    player.AddDistrictCultureBombTrigger(0, true);
    player.AddBuildingCultureBombTrigger(2, true);
    player.AddImprovementCultureBombTrigger(2, true);
    Check(!player.DoesCultureBombConvertsCity() && player.culture_bomb_triggers ==
        decltype(player.culture_bomb_triggers){
            Trigger(2, -1, -1, false), Trigger(-1, 0x4321, -1, false), Trigger(-1, -1, 2, true),
            Trigger(-1, 0, -1, true), Trigger(-1, 0, -1, true), Trigger(2, -1, -1, true), Trigger(-1, -1, 2, true)},
        "trigger fields and duplicates in insertion order");
    capture = false;
    Check(player.IsBuildingCultureBombTrigger(2, &capture) && capture && player.IsBuildingCultureBombTrigger(2),
        "capture wins over earlier building trigger");
    player.RemoveBuildingCultureBombTrigger(2, true);
    Check(player.IsBuildingCultureBombTrigger(2, &capture) && !capture, "building removal matches flag");
    player.RemoveDistrictCultureBombTrigger(2, true);
    player.RemoveDistrictCultureBombTrigger(0, true);
    Check(player.IsDistrictCultureBombTrigger(districts, 2, &capture) && capture
        && player.IsDistrictCultureBombTrigger(districts, 2)
        && !player.IsDistrictCultureBombTrigger(districts, 0), "resolve district only when querying");
    player.RemoveDistrictCultureBombTrigger(0, true);
    Check(player.IsDistrictCultureBombTrigger(districts, 2, &capture) && !capture,
        "hashed district maps to replacement");
    player.RemoveImprovementCultureBombTrigger(2, false);
    player.RemoveImprovementCultureBombTrigger(2, true);
    Check(player.culture_bomb_triggers == decltype(player.culture_bomb_triggers){
        Trigger(2, -1, -1, false), Trigger(-1, 0x4321, -1, false), Trigger(-1, -1, 2, true)}, "remove one exact trigger");
}

void CheckCultureModifiers() {
    auto graph = Example();
    auto& game = *graph;
    GameCore::Player::Culture player{game};
    player.SetFeatureModifiedUnlock(GameCore::FeatureTypes(4), GameCore::CivicTypes(7));
    player.SetFeatureModifiedUnlock(GameCore::FeatureTypes(4), GameCore::CivicTypes(6));
    player.SetFeatureModifiedUnlock(GameCore::FeatureTypes(-1), GameCore::CivicTypes(-1));
    Check(player.feature_unlocks == decltype(player.feature_unlocks){Unlock(4, 7), Unlock(4, 6), Unlock(-1, -1)},
          "feature unlocks append in order without filtering or replacing");
    player.ChangeFreeCivicBoostWonderEra(INT32_MAX);
    player.ChangeFreeCivicBoostWonderEra(1);
    player.ChangeReligiousTourismReduction(50);
    player.ChangeReligiousTourismReduction(-50);
    player.ChangeOverallTourismReduction(INT32_MIN);
    player.ChangeOverallTourismReduction(-1);
    player.ChangeExtraTradeRouteTourismModifier(7);
    player.ChangeExtraTradeRouteTourismModifier(-8);
    player.SetAlwaysFullReligiousTourism(true);
    Check(player.GetFreeCivicBoostWonderEra() == INT32_MIN && !player.GetReligiousTourismReduction()
        && player.GetOverallTourismReduction() == INT32_MAX && player.GetExtraTradeRouteTourismModifier() == -1
        && player.IsAlwaysFullReligiousTourism(), "signed counters wrap and allow negative totals");
    player.SetAlwaysFullReligiousTourism(false);
    Check(!player.IsAlwaysFullReligiousTourism(), "religious bypass clears");
    Simulation::Policies::Rules rules;
    rules.governments.resize(3);
    rules.governments[0].slots = {{1, 2}};
    rules.governments[1].slots = {{2, 5}};
    rules.governments[2].slots = {{1, 1}, {2, 1}};
    player.ChangeOtherGovernmentIntoleranceModifier(3);
    player.ChangeOtherGovernmentIntoleranceModifier(-7);
    Check(player.GetOtherGovernmentIntoleranceModifier(rules, 0, 1) == -4
        && !player.GetOtherGovernmentIntoleranceModifier(rules, 0, 2)
        && !player.GetOtherGovernmentIntoleranceModifier(rules, -1, -1),
        "distinct governments with equal slot row counts, regardless of slot totals");
    player.ChangeOtherGovernmentIntoleranceMultiplier(-2);
    Check(player.GetOtherGovernmentIntoleranceMultiplier() == -256, "whole change on Q8 multiplier");
    player.ChangeOtherGovernmentIntoleranceMultiplier(0x1000001);
    Check(player.GetOtherGovernmentIntoleranceMultiplier() == 0, "fixed point conversion wraps");
    player.locations = {Location(4, 8), Location(4, 7, 2), Location(1, 2, 3)};
    const auto& first = player.locations.front();
    Check(first.MatchesPlot(4) && first.MatchesVisitorPlot(4) && !first.MatchesPlot(8)
        && !first.MatchesVisitorPlot(8) && !player.GetTouristsAt(4) && player.GetTouristsAt(1) == 3
        && !player.GetTouristsAt(8), "first matching plot only, empty or absent gives zero visitors");
}

void CheckGraph() {
    GameCore::Game::Culture game{67};
    game.definitions = {{20, 0}, {40, 1}, {50, 2}, {1, 0}, {70, 3}, {25}};
    Simulation::Test::SetResearchNodes(game, {{1}, {1, false, 51 * 256 + 255}, {0, true, -1}, {3}, {4}, {2}, {2}});
    game.nodes[1].m_vPrereqs = {GameCore::CivicTypes{3}, GameCore::CivicTypes{4}};
    Check(game.GetCivicPrerequisites(GameCore::CivicTypes{1}).data() == game.nodes[1].m_vPrereqs.data()
        && game.GetCivicPrerequisites(GameCore::CivicTypes{1}).size() == 2, "inactive node retains prerequisites");
    Check(game.GetCivicPrerequisites(GameCore::CivicTypes{5}).empty() && game.GetCivicPrerequisites(GameCore::CivicTypes{no_civic}).empty(),
        "missing node returns empty prerequisites");
    game.eras = {{1}, {2}, {0}, {1}};
    game.current_era = 0;
    Check(game.GetCivicNode(1) == &game.nodes[1] && !game.HasCivic(1), "prefer matching index");
    Check(game.GetCivicNode(2) == &game.nodes[5] && game.HasCivic(2), "first fallback match");
    Check(!game.GetCivicNode(no_civic) && game.GetCivicCost(5) == -1, "missing node");
    Check(game.GetCivicCost(0) == 13, "negative fraction selects definition");
    Check(game.GetCivicCost(1, true) == 51 && game.GetCivicCost(1) == 41,
        "whole inactive node cost, then era and speed");
    Check(game.GetCivicCost(2) == 26 && game.GetCivicCost(4) == 56, "chronology and tie");
    Check(game.GetCivicCost(3) == 0, "positive fractional result floors to zero");
    game.nodes[3].m_xCost = 0;
    Check(game.GetCivicCost(3) == 1, "nonpositive result clamped");
    CheckInvalid([] { GameCore::Game::Culture bad{80}; }, "unsupported speed");
}

void CheckOwnership() {
    auto graph = Example();
    auto& game = *graph;
    const auto& active = game.GetActiveCivics();
    Check(&active == &game.iteration && active.size() == 4, "live civic list");
    GameCore::Player::Culture player{game};
    Check(!player.IsRemainingCivic(game, no_civic) && player.IsRemainingCivic(game, 0),
        "missing definition and unowned choice");
    game.definitions[3].present = false;
    game.iteration = {GameCore::CivicTypes{3}};
    Check(active.size() == 1 && active.front() == GameCore::CivicTypes{3}, "active order changes in place");
    Check(!player.IsRemainingCivic(game, 3) && !player.MoreCivics(game), "absent repeatable");
    game.definitions[3].present = true;
    game.iteration = {GameCore::CivicTypes{0}, GameCore::CivicTypes{1}, GameCore::CivicTypes{2}, GameCore::CivicTypes{3}};
    Check(!player.CanProgress(game, -1) && !player.CanProgress(game, 4), "invalid or inactive");
    Check(!player.IsCivicRevealed(game, 2) && player.CanProgress(game, 0), "initial state");
    player.TriggerBoost(game, 2);
    Check(player.IsCivicRevealed(game, 2) && !player.CanProgress(game, 2), "inspiration reveals");
    player.ReverseBoost(game, 2);
    player.SetCivic(game, 0, true);
    Check(player.IsCivicRevealed(game, 2) && !player.CanProgress(game, 2), "one prerequisite");
    player.SetCivic(game, 1, true);
    Check(player.CanProgress(game, 2) && !player.CanProgress(game, 1), "both prerequisites");
    player.SetCivic(game, 2, true);
    player.SetCivic(game, 3, true);
    player.SetCivic(game, 3, true);
    player.SetCivic(game, 4, true);
    player.SetCivic(game, -1, true);
    Check(player.acquired[4] && !player.HasCivic(game, 4), "inactive write retained");
    Check(player.GetNumCivicsCompleted(game, false) == 4 && player.GetNumCivicsCompleted(game, true) == 5,
        "ownership count filters inactive nodes");
    Check(player.GetPercentCompleteAllCivics(game) == 80, "iteration divided by definitions");
    Check(!player.IsRemainingCivic(game, 1) && player.IsRemainingCivic(game, 3),
        "only repeatables remain after acquisition");
    Check(player.CanProgress(game, 3) && player.MoreCivics(game), "repeatable remains");
    game.iteration = {GameCore::CivicTypes{0}, GameCore::CivicTypes{1}};
    Check(!player.MoreCivics(game) && player.GetPercentCompleteAllCivics(game) == 40, "iteration");
    game.nodes[4].m_bActive = true;
    Check(player.HasCivic(game, 4), "reactivation exposes bit");
    player.SetCivic(game, 4, false);
    Check(!player.HasCivic(game, 4), "explicit revocation");
    const GameCore::Game::Culture empty;
    Check(GameCore::Player::Culture{empty}.GetPercentCompleteAllCivics(empty) == 100, "empty tree");
}

void CheckQueueReports() {
    auto graph = Example();
    auto& game = *graph;
    GameCore::Player::Culture player{game};
    std::vector<CivicId> items{0, 1, 1, 2, 1, 3};
    Detail::RemoveByValue(items, 1);
    Detail::RemoveByValue(items, 9);
    Check(items == std::vector<CivicId>{0, 1, 2, 1, 3}, "first match only");
    Detail::Remove(items, std::array{1, 1, 0});
    Detail::Remove(items, {});
    Check(items == std::vector<CivicId>{2, 3}, "all overlaps removed in place");

    using Events = std::vector<std::pair<Report, CivicId>>;
    Events events;
    const Observer report = [&](Report event, CivicId id) {
        if (event == Report::progress_changed) Check(player.GetProgressingCivic() == id, "published front");
        events.emplace_back(event, id);
    };
    const auto both = [&](CivicId id) {
        Check(events == Events{{Report::progress_changed, id}, {Report::queue_changed, -1}},
            "progress report precedes queue report");
        events.clear();
    };
    const auto only_queue = [&] {
        Check(events == Events{{Report::queue_changed, -1}}, "only the queue was reported");
        events.clear();
    };
    player.SetProgressingCivic(game, 1, InsertMode::Back, report);
    both(1);
    player.SetProgressingCivic(game, 1, InsertMode::Replace, report);
    player.SetProgressingCivic(game, 1, InsertMode::Front, report);
    player.SetProgressingCivic(game, 1, InsertMode::Back, report);
    game.definitions[3].present = false;
    player.SetProgressingCivic(game, 3, InsertMode::Replace, report);
    player.SetProgressingCivic(game, 4, InsertMode::Replace, report);
    Check(events.empty() && player.queue == std::vector<CivicId>{1}, "silent rejection");
    player.SetProgressingCivic(game, 0, InsertMode::Back, report);
    only_queue();
    player.SetCivic(game, 1, true);
    player.SetProgressingCivic(game, 1, InsertMode::Replace, report);
    only_queue();
    Check(player.queue.size() == 1, "replace acquired front discards tail");
    player.queue = {1, 0, 2, 0};
    player.SetProgressingCivic(game, 0, InsertMode::Front, report);
    both(0);
    Check(player.queue == std::vector<CivicId>{0, 1, 2, 0}, "front moves only first duplicate");
    player.SetProgressingCivic(player.queue, InsertMode::Back, report);
    Check(events.empty(), "identical batch is silent");
    player.SetProgressingCivic({0, 2}, InsertMode::Back, report);
    both(0);
    player.SetProgressingCivic({0, 0}, InsertMode::Front, report);
    only_queue();
    player.SetProgressingCivic({2, 2}, InsertMode::Front, report);
    both(2);
    player.SetProgressingCivic({2}, InsertMode::Replace, report);
    only_queue();
    player.SetProgressingCivic({}, InsertMode::Replace, report);
    both(no_civic);
}

void CheckRemoval() {
    Detail::Pool pool{{4, -8}, {9, -1}, {7, 1}, {3, 5}};
    Check(Detail::Erase(pool, 4) == pool.end() && pool.size() == 4, "out of range erase");
    const auto next = Detail::Erase(pool, 1);
    Check(next == pool.begin() + 1 && *next == Detail::WeightedElement{7, 1}
        && pool.back().weight == 5, "erase returns successor and moves whole entries");
    const auto last = Detail::Erase(pool, 2);
    Check(last == pool.end(), "erase last returns new end");
    GameCore::Random gameplay;
    gameplay.Initialize(1);
    Check(Detail::RemoveAtRandom(pool, gameplay) == 4 && pool.size() == 1
        && pool.front().weight == 1 && gameplay.calls == 1, "uniform draw ignores weights");
    Check(Detail::RemoveAtRandom(pool, gameplay) == 7 && pool.empty() && gameplay.calls == 2
        && gameplay.seed == 2524885223u, "singleton still draws");
    CheckInvalid([&] { Detail::RemoveAtRandom(pool, gameplay); }, "empty draw rejected locally");
    Check(gameplay.calls == 2, "rejected draw preserves RNG");
    pool.resize(65537, {10, 1});
    pool.front().id = 11;
    Check(Detail::RemoveAtRandom(pool, gameplay) == 11 && gameplay.seed == 662824084
        && gameplay.calls == 3 && pool.size() == 65536, "bound narrows to sixteen bits");
}

void CheckQueueAndForecast() {
    auto graph = Example();
    auto& game = *graph;
    GameCore::Player::Culture player{game};
    Check(player.GetProgressingCivic() == no_civic && !player.IsProgressingCivic(no_civic), "empty");
    player.SetProgressingCivic(game, 0, InsertMode::Replace);
    Check(player.GetProgressingCivic() == 0, "selected civic at front");
    player.SetProgressingCivic(game, 2, InsertMode::Back);
    player.SetProgressingCivic(game, 2, InsertMode::Back);
    Check(player.queue == std::vector<CivicId>{0, 2}, "enqueue bypasses eligibility");
    player.SetProgressingCivic(game, 2, InsertMode::Front);
    player.SetProgressingCivic(game, 4, InsertMode::Replace);
    Check(player.queue == std::vector<CivicId>{2, 0}, "front moves and inactive rejected");
    player.SetProgressingCivic({1, 2, 1}, InsertMode::Front);
    player.SetProgressingCivic({2, 3, 3}, InsertMode::Back);
    Check(player.queue == std::vector<CivicId>{1, 2, 1, 0, 3, 3}, "batch keeps new duplicates");
    player.SetProgressingCivic({}, InsertMode::Replace);
    Check(player.queue.empty(), "batch clear");

    Check(player.GetTurnsLeft(game, no_civic, 1) == -1 && player.GetCultureCost(game, 0) == 20,
        "no target and current cost");
    const std::array cities{3 * 256, 5 * 256};
    CultureInputs input{.cities_q8 = cities, .beliefs_q8 = 2 * 256};
    Check(player.GetTurnsLeftOnCurrentCivic(game, input) == -1, "no current target");
    player.queue = {0, 1};
    player.overflow_q8 = -1;
    const auto prior = player;
    Check(player.GetTurnsLeft(game, 1, input) == 5 && player.GetTurnsLeft(game, no_civic, input) == -1,
        "specific target uses full yield independent of the queue");
    Check(player.GetTurnsLeftOnCurrentCivic(game, input) == 3,
        "current target uses front and overflow");
    input.in_anarchy = true;
    Check(player.GetTurnsLeftOnCurrentCivic(game, input) == -1 && player == prior,
        "zero yield and forecasts preserve player state");
    player.queue.clear();
    player.overflow_q8 = -1;
    Check(player.GetTurnsLeft(game, 0, 2560) == 3, "negative overflow extends forecast");
    player.overflow_q8 = 2560;
    Check(player.GetTurnsLeft(game, 0, 2560) == 1, "positive overflow");
    player.overflow_q8 = 0;
    game.nodes[1].m_vPrereqs = {GameCore::CivicTypes{0}};
    Check(player.EstimateTurnsTo(game, 2, 2560) == 13, "common ancestor counted twice");
    player.SetCivic(game, 0, true);
    Check(player.EstimateTurnsTo(game, 2, 0) == 900, "ten times cost fallback omits owned nodes");
    game.nodes[1].m_vPrereqs = {GameCore::CivicTypes{2}};
    CheckInvalid([&] { (void)player.EstimateTurnsTo(game, 2, 1); }, "cyclic graph");
}

void CheckStateQueries() {
    auto graph = Example();
    GameCore::Player::Culture player{*graph};
    player.lifetime_culture_q8 = 100 * 256 + 17;
    player.staycationers = -3;
    player.completed_civic = 4;
    player.government_change_considered = true;
    const auto before = player;
    Check(player.GetStaycationers() == -3, "stored signed staycationer count");
    Check(player.GetLifetimeCulture() == 100 * 256 + 17, "lifetime retains fractional ticks");
    Check(!player.CivicCompletedThisTurn(), "stored ID does not set completion flag");
    Check(player.GetCivicCompletedThisTurn() == 4, "inactive civic ID survives cleared flag");
    Check(player.GovernmentChangeConsidered(), "government consideration independent of completion");
    Check(player == before, "culture queries preserve player state");
}

void CheckCultureYield() {
    auto graph = Example();
    GameCore::Player::Culture player{*graph};
    int changes = 0;
    const Observer rate = [&](Report report, int id) {
        Check(report == Report::culture_changed && id == -1, "rate event type");
        ++changes;
    };
    player.SetCultureRateChange(-1, rate);
    player.SetCultureRateChange(-1, rate);
    player.ChangeCultureRateChange(0, rate);
    player.ChangeCultureRateChange(17, rate);
    Check(changes == 2 && player.GetCultureRateChange() == 16, "rate changes only");
    const std::array cities{1025, 511};
    CultureInputs input{false, cities, 256, -16, 512, -1, 2, 30 * 256, -5 * 256, 257};
    const auto value = player.CalculateCultureYield(input);
    Check(value.base.Value() == 2560 && value.modifier.Value() == 8456
        && player.GetCultureYield(input) == 3405, "alliance ratio uses modified culture");
    input.in_anarchy = true;
    Check(player.GetCultureYield(input) == 0, "anarchy blocks every source including rate");
    input.in_anarchy = false;
    input.great_people_percent_q8 = -130 * 256;
    Check(player.CalculateCultureYield(input).modifier.Value() == -25600
        && player.GetCultureYield(input) == 0, "zero modified yield skips alliance division");
    player.SetCultureRateChange(0);
    input = {};
    input.alliances_q8 = 256;
    Check(player.GetCultureYield(input) == 0, "alliances require culture before their contribution");
    input.beliefs_q8 = -777;
    Check(player.CalculateCultureYield(input).modifier.Value() == -8434
        && player.GetCultureYield(input) == -522, "negative alliance ratio truncates toward zero");
    player.SetCultureRateChange(std::numeric_limits<int>::max());
    player.ChangeCultureRateChange(1);
    Check(player.GetCultureRateChange() == std::numeric_limits<int>::min(), "rate wraps at 32 bits");
}

void CheckTourismYield() {
    auto graph = Example();
    auto& game = *graph;
    GameCore::Player::Culture owner{game}, other{game};
    std::array majors{Major{2, 0, owner}, Major{4, 1, other}};
    auto& target = majors[1];
    std::array cities{TourismCity{11, 2, 0, 50}, TourismCity{0, 1, 1, 25}, TourismCity{-5, 1}};
    TourismWorld world{majors[0], majors, 2, cities};
    owner.alliance_tourism_q8 = 17;
    owner.ChangeExtraTradeRouteTourismModifier(5);
    world.religion_created = 1;
    target.majority_religion = 2;
    target.era = 1;
    other.ChangeReligiousTourismReduction(30);
    // 11 -> 7 -> 3, plus two nonreligious and one in the second city.
    Check(owner.ComputeTourismOn(game, world, target) == 6 * 256 + 17, "two religious reductions");
    owner.SetAlwaysFullReligiousTourism(true);
    Check(owner.ComputeTourismOn(game, world, target) == 8 * 256 + 17,
        "full religious bypass leaves different-religion penalty");
    target.majority_religion = -1;
    target.era = 0;
    Check(owner.ComputeTourismOn(game, world, target) == 20 * 256 + 17,
        "era enhancement uses target chronology and truncates per city");
    target.trade_route = target.open_borders_from = true;
    majors[0].government = 4;
    majors[0].intolerance = -4;
    target.government = 2;
    target.intolerance = -6;
    world.monopoly_bonus = 3;
    other.ChangeOverallTourismReduction(13);
    Check(owner.ComputeTourismOn(game, world, target) == 27 * 256 + 17,
        "trade, borders, different government, monopoly and overall modifier");
    target.government = 4;
    world.monopoly_bonus = -50;
    Check(owner.ComputeTourismOn(game, world, target) == 7287,
        "same government and negative monopoly ignored, fractional tourism retained");
    other.ChangeOverallTourismReduction(237);
    Check(owner.ComputeTourismOn(game, world, target) == 17, "alliance after floor");
    world.cities = {};
    Check(owner.ComputeTourismOn(game, world, target) == 17, "alliance with no city");
    owner.ChangeTourismOn(21, 7);
    owner.ChangeTourismOn(21, -8);
    owner.ChangeTourismOn(22, 100);
    owner.ChangeTourismOn(-1, 200);
    Check(owner.GetTourismOn(21) == -1 && owner.GetTourismOn(22) == 0 && owner.GetTourismOn(-1) == 0
        && owner.tourism_on_q8[22] == 0, "tourism only changes for IDs zero through 21");
}

void CheckTouristFlows() {
    auto graph = Example();
    auto& game = *graph;
    GameCore::Player::Culture a{game}, b{game}, c{game};
    std::array majors{Major{4, 0, a}, Major{1, 0, b}, Major{6, 1, c}};
    TourismWorld world{majors[0], majors, 4};
    majors[0].met.set(1).set(6);
    majors[1].met.set(4).set(6);
    majors[2].met.set(4);
    a.lifetime_culture_q8 = 300 * 256;
    b.ChangeTourismOn(4, 4 * 800 * 256 - 1);
    c.ChangeTourismOn(4, 2 * 800 * 256);
    Check(b.GetTheoreticalTouristsFrom(game, world, majors[0]) == 5
        && b.ComputeTouristsFrom(game, world, majors[0]) == 1
        && c.ComputeTouristsFrom(game, world, majors[0]) == 1, "scarce citizens truncate per destination");
    Check(a.GetTotalTouristsFromMyCiv(game, world) == 2, "recompute outflows from tourism");
    a.total_tourists_from_my_civ = 99;
    a.SetCulturalProgress(game, 0, 1, &world);
    Check(a.staycationers == 1, "positive progress uses current outflows instead of injected count");
    a.lifetime_culture_q8 = 500 * 256;
    Check(a.GetTotalTouristsFromMyCiv(game, world) == 5, "supply equal to demand");
    majors[0].met.reset(6);
    Check(a.GetTotalTouristsFromMyCiv(game, world) == 3, "unmet destination excluded");
    game.tourism_to_move_citizen = 0;
    Check(b.ComputeTouristsFrom(game, world, majors[0]) == 0, "invalid tourism divisor");
    CheckInvalid([&] { (void)b.GetTheoreticalTouristsFrom(game, world, majors[0]); },
        "direct zero divisor rejected");
    game.tourism_to_move_citizen = 200;
    world.ever_alive_majors = 0;
    Check(b.ComputeTouristsFrom(game, world, majors[0]) == 0
        && b.GetTheoreticalTouristsFrom(game, world, majors[0]) == 0, "invalid major count");
    world.ever_alive_majors = 4;
    b.lifetime_culture_q8 = 200 * 256;
    b.ChangeStaycationers(2);
    a.ChangeTourismOn(1, 800 * 256 - 17);
    world.alliances_q8 = 17;
    a.ApplyTourism(game, world);
    Check(a.alliance_tourism_q8 == 17 && a.GetTourismOn(1) == 800 * 256 && a.GetTourismOn(6) == 0
        && a.GetTouristsFrom(1) == 1 && b.staycationers == 1, "met teammate receives alliance tourism");
    a.ChangeTourismOn(1, -1);
    a.RecomputeTourismOn(game, world, majors[1]);
    Check(b.staycationers == 2 && a.GetTouristsFrom(1) == 0, "lost tourist returns immediately");
    majors[0].met.reset();
    world.alliances_q8 = 42;
    a.ApplyTourism(game, world);
    Check(a.alliance_tourism_q8 == 17, "no contacts leave alliance amount untouched");
}

void CheckCultureRows() {
    using namespace GameCore;
    Check(Player::FeatureUnlock{} == Unlock(-1, -1), "no feature or civic");
    Check(Player::CultureBombTrigger{} == Trigger(-1, -1, -1, true), "empty trigger captures owned tiles");
    Check(Player::TourismIntoFavor{} == TourismFavor(0, 0), "zero conversion fields");
    Check(Player::PolicyFavor{} == PolicyFavor(-1, 0), "no policy or favor");
    Check(Player::BuildingFavor{} == BuildingFavor(-1, 0), "no building or favor");

    alignas(TourismLocation) std::byte storage[sizeof(TourismLocation)];
    auto* row = std::construct_at(reinterpret_cast<TourismLocation*>(storage));
    row->m_iPlotIndex = 5;
    row->m_iLifetimeTourism = 12;
    row->m_aTouristCounts.push_back({PlayerTypes(9), 1});
    TourismLocation source(*row);
    std::destroy_at(row);
    row = std::construct_at(reinterpret_cast<TourismLocation*>(storage));
    Check(row->m_aTouristCounts.empty() && source.m_aTouristCounts.size() == 1,
          "reused location has no counts and its copy survives destruction");
    std::destroy_at(row);

    source.m_iPlotIndex = 3;
    source.m_iLifetimeTourism = -17;
    source.m_aTouristCounts = {{PlayerTypes(9), 4}, {PlayerTypes(1), 7}};
    TourismLocation copy(source);
    auto assigned = Location(0, 6, 1);
    Check(&(assigned = source) == &assigned && assigned == source && copy == source,
          "copy construction and assignment preserve both scalars and ordered counts");
    source.m_aTouristCounts.front().m_iTouristCount = 8;
    Check(copy == assigned && copy.m_aTouristCounts.front().m_iTouristCount == 4,
          "copies own their counts");
    const auto* counts = copy.m_aTouristCounts.data();
    TourismLocation moved(std::move(copy));
    Check(moved == assigned && moved.m_aTouristCounts.data() == counts, "move construction takes storage");
    Check(&(source = std::move(moved)) == &source && source == assigned &&
          source.m_aTouristCounts.data() == counts, "move assignment replaces existing storage");
}

void CheckLocationOrder() {
    Check(TourismLocation::HigherTourism(Location(1, 2), Location(2, 1))
        && !TourismLocation::HigherTourism(Location(1, 2), Location(2, 2)), "strict descending tourism");
    TourismLocation::Sort({});
    eastl::vector<TourismLocation> plots;
    for (int i = 0; i < 28; ++i) plots.push_back(Location(i, 1));
    TourismLocation::Sort(plots);
    Check(plots.front().m_iPlotIndex == 0 && plots.back().m_iPlotIndex == 27, "small equal range stays stable");
    // The mirrored input reaches the heap fallback after 16 partitions.
    plots.clear();
    for (int i = 0; i < 256; ++i) plots.push_back(Location(i, i < 128 ? i : 255 - i, i + 1));
    TourismLocation::Sort(plots);
    for (int i = 0; i < 256; ++i) {
        Check(plots[i].m_iLifetimeTourism == 127 - i / 2
            && plots[i].m_iPlotIndex + plots[i ^ 1].m_iPlotIndex == 255
            && plots[i].m_aTouristCounts.size() == 1
            && plots[i].m_aTouristCounts.front().m_iTouristCount == plots[i].m_iPlotIndex + 1,
            "large symmetric range preserves both plots for each value");
    }
}

void CheckLocations() {
    auto graph = Example();
    const auto& game = *graph;
    GameCore::Player::Culture a{game}, b{game}, c{game};
    std::array majors{Major{0, 0, a}, Major{3, 1, b}, Major{1, 2, c}};
    majors[0].met.set(3);
    TourismWorld world{majors[0], majors, 3};
    a.ChangeTourismModifier(-125);
    Check(a.GetTourismModifier() == -100, "plot rate lower limit");
    a.ChangeTourismModifier(175);
    Check(a.GetTourismModifier() == 50, "plot rate retains raw value");
    a.AddTourismAtPlot(8, 3);
    a.AddTourismAtPlot(4, 3);
    a.AddTourismAtPlot(7, 3);
    Check(a.locations == eastl::vector<TourismLocation>{Location(8, 4), Location(4, 4), Location(7, 4)},
        "ordered plot accumulation and whole amounts");
    a.tourists_from[0] = 100;
    a.tourists_from[3] = 2;
    a.tourists_from[1] = 2;
    Check(a.GetTouristsTo(world) == 2, "victory counts only met foreign players");
    a.DistributeTourists(world);
    Check(a.locations == eastl::vector<TourismLocation>{Location(8, 4, 2), Location(4, 4, 1), Location(7, 4, 1)},
        "distribution includes unmet foreign tourists, remainder goes to first");
    a.AddTourismAtPlot(7, 40);
    Check(a.locations.back() == Location(7, 64, 1), "accumulate without clearing previous count");
    a.tourists_from[1] = 0;
    a.DistributeTourists(world);
    Check(a.locations == eastl::vector<TourismLocation>{Location(7, 64, 2), Location(8, 4), Location(4, 4)},
        "largest receives both tourists, old counts cleared");
    a.tourists_from[3] = 10;
    a.locations = {Location(0, 100), Location(1, 1), Location(2, 5)};
    a.DistributeTourists(world);
    Check(a.locations == eastl::vector<TourismLocation>{Location(0, 100, 9), Location(2, 5, 1), Location(1, 1)},
        "positive minimum allocation for a rounded zero");
    a.locations = {Location(1, 0)};
    a.locations.front().m_aTouristCounts = {{GameCore::PlayerTypes(8), 2}, {GameCore::PlayerTypes(7), 4}};
    const auto counts = a.locations.front().m_aTouristCounts;
    a.AddTourismAtPlot(1, 0);
    Check(a.GetTouristsAt(1) == 2 && a.locations.front().m_aTouristCounts == counts,
          "accumulation retains every count and lookup uses the first");
    a.DistributeTourists(world);
    Check(a.locations[0].m_aTouristCounts.empty(), "clear on zero tourism");
    a.locations.clear();
    for (int i = 0; i < 29; ++i) a.locations.push_back(Location(i, 1));
    a.DistributeTourists(world);
    Check(a.locations.front() == Location(28, 1, 1) && a.locations.back().m_iPlotIndex == 0
        && a.locations[10].m_aTouristCounts.empty(), "native partition reverses an equal 29-plot range");
}

void CheckDominance() {
    auto graph = Example();
    const auto& game = *graph;
    GameCore::Player::Culture a{game}, b{game}, c{game};
    std::array majors{Major{2, 0, a}, Major{5, 3, b}, Major{0, 0, c}};
    TourismWorld world{majors[0], majors, 3};
    majors[0].met.set(0).set(5);
    a.tourists_from[5] = 8;
    b.staycationers = 12;
    b.SetLastTurnStaycationers(11);
    Check(b.GetLastTurnStaycationers() == 11 && a.ComputeTurnsUntilDominant(world, majors[1]) == -1,
        "no previous visitors");
    a.SetLastTurnTouristsTo(6);
    Check(a.GetLastTurnTouristsTo() == 6 && a.ComputeTurnsUntilDominant(world, majors[1]) == 6,
        "distance plus one divided by net rate then one more turn");
    a.SetDominantOver(0, true);
    a.SetTurnsUntilDominant(0, 2);
    std::vector<std::pair<Report, int>> reports;
    const Observer report = [&](Report type, int id) { reports.emplace_back(type, id); };
    a.CheckForDominance(world, report);
    Check(!a.IsDominantOver(0) && a.GetTurnsUntilDominant(0) == -1 && a.GetTurnsUntilVictory(world) == 6
        && reports == decltype(reports){{Report::my_victory_soon, -1}, {Report::other_victory_soon, 5},
            {Report::other_victory_soon, 0}}, "victory excludes teammate but notifies all contacts");
    world.winning_team = true;
    b.staycationers = 7;
    reports.clear();
    a.CheckForDominance(world, report);
    a.CheckForDominance(world, report);
    Check(a.IsDominantOver(5) && a.GetTurnsUntilDominant(5) == 0 && reports == decltype(reports){
        {Report::my_dominant_culture, 5}, {Report::other_dominant_culture, 5}},
        "dominance transition reported once after victory");
    b.staycationers = 8;
    a.CheckForDominance(world, report);
    Check(a.IsDominantOver(5) && a.GetTurnsUntilDominant(5) == 0, "tie preserves both fields");
    b.staycationers = 15;
    a.CheckForDominance(world);
    Check(!a.IsDominantOver(5) && a.GetTurnsUntilVictory(world) == -1, "losing ground");
    majors[0].met.reset(5);
    a.SetTurnsUntilDominant(5, 7);
    a.CheckForDominance(world);
    Check(a.GetTurnsUntilDominant(5) == -1, "unmet player clears forecast");
}

void CheckActivation() {
    namespace policy = Simulation::Policies;
    auto graph = Example();
    auto& game = *graph;
    GameCore::Player::Culture a{game}, b{game};
    policy::Rules rules;
    rules.governments.resize(1);
    rules.governments[0].slots = {{0, 1}};
    rules.policies = {{0}, {0, 0}};
    rules.obsolete = {{0, 1}};
    policy::PlayerPolicies state{rules};
    GameCore::Game::Techs techs;
    GameCore::Player::Techs player_techs{techs};
    policy::Context context{rules, game, a, techs, player_techs, 10};
    state.anarchy_end = 0;
    Check(a.IsInAnarchy(state), "turn zero still in anarchy");
    a.EndAnarchy(state);
    Check(!a.IsInAnarchy(state) && state.anarchy_end == -1, "end clears turn");
    std::vector<Report> reports;
    CultureTurn turn;
    turn.report = [&](Report type, int id) {
        if (type == Report::anarchy_ended) {
            Check(!a.IsInAnarchy(state) && !a.completed_this_turn && state.current == -1,
                "end report precedes flags and government");
        }
        if (type == Report::completed) {
            Check(id == 0 && a.HasCivic(game, id) && a.progress_q8[id] == 0
                && a.completed_civic == -1 && a.GetProgressingCivic() == id, "completion report order");
        }
        reports.push_back(type);
    };
    a.CheckGovernmentNotifications(turn.report);
    Check(reports == std::vector{Report::consider_government, Report::fill_civic_slot},
        "government prompts in order");
    reports.clear();
    Check(!a.ChangeCulturalProgress(game, 4, 8, nullptr, turn.report)
        && reports == std::vector{Report::culture_changed}, "unavailable target reports banked change");
    reports.clear();
    a.queue = {0, 1};
    state.anarchy_end = 11;
    state.pending = 0;
    turn.policies = &state;
    turn.context = &context;
    turn.yield.beliefs_q8 = 256;
    a.DoCulture(game, turn);
    Check(a.progress_q8[0] == 8 && !a.completed_this_turn && a.IsInAnarchy(state)
        && reports == std::vector{Report::progress_changed, Report::consider_government,
            Report::fill_civic_slot, Report::consider_government, Report::fill_civic_slot,
            Report::choose_civic, Report::culture_turn}, "ongoing anarchy spends overflow only");
    context.turn = 11;
    reports.clear();
    a.DoCulture(game, turn);
    Check(a.completed_this_turn && state.current == 0 && state.adopted == 11 && a.progress_q8[0] == 264
        && reports == std::vector{Report::anarchy_ended, Report::government_changed,
            Report::consider_government, Report::fill_civic_slot, Report::progress_changed,
            Report::consider_government, Report::fill_civic_slot, Report::consider_government,
            Report::fill_civic_slot, Report::choose_civic, Report::culture_turn},
        "pending government restored and yield resumes on expiration turn");
    a.DoEndTurn();
    reports.clear();
    context.turn = 12;
    state.slots[0].policy = 0;
    state.SetPolicyActive(0, true);
    a.staycationers = 9;
    a.lifetime_culture_q8 = 99 * 256;
    a.progress_q8[0] = 19 * 256;
    b.lifetime_culture_q8 = 100 * 256;
    b.staycationers = 1;
    a.ChangeTourismOn(1, 399 * 256);
    std::array majors{Major{0, 0, a}, Major{1, 1, b}};
    majors[0].met.set(1);
    majors[1].met.set(0);
    std::array<TourismCity, 1> cities{TourismCity{0, 1}};
    const TourismWorld world{majors[0], majors, 2, cities};
    turn.tourism = &world;
    a.AddTourismAtPlot(8, 1);
    bool obsolete = false;
    turn.policy_signal = [&](const auto&, policy::Signal signal, int id) {
        obsolete = signal == policy::Signal::PolicyObsoleted && id == 0
            && a.GetLastTurnTouristsTo() == 1 && a.IsDominantOver(1);
    };
    a.DoCulture(game, turn);
    Check(obsolete && !state.IsPolicyActive(0) && b.staycationers == 0
        && a.locations == eastl::vector<TourismLocation>{Location(8, 1, 1)}
        && reports == std::vector{Report::completed, Report::completed_notification,
            Report::consider_government, Report::fill_civic_slot, Report::my_dominant_culture,
            Report::other_dominant_culture, Report::my_victory_soon, Report::other_victory_soon,
            Report::policy_obsoleted, Report::consider_government, Report::fill_civic_slot,
            Report::choose_civic, Report::culture_turn},
        "completion, major tourism, policy removal and final prompts");
    a.DoEndTurn();
    CultureTurn age;
    age.turn = 15;
    age.era_start_turn = 16;
    age.dark = true;
    a.DoCulture(game, age);
    Check(!a.completed_this_turn && a.GetLastTurnStaycationers() == 9, "nonmajor outside age start");
    age.turn = 16;
    a.DoCulture(game, age);
    Check(a.completed_this_turn, "dark age start");
    a.DoEndTurn();
    age.dark = false;
    age.golden = true;
    a.DoCulture(game, age);
    Check(a.completed_this_turn, "golden age start");
    b.DoCulture(game, CultureTurn{.yield = {.tokens_q8 = 77}});
    Check(b.completed_this_turn && b.overflow_q8 == 77, "no queue banks yield");
    const auto before = b;
    CheckInvalid([&] { b.DoCulture(game, turn); }, "wrong player context");
    Check(b == before, "reject mismatch before resetting turn state");
}

void CheckProgress() {
    auto graph = Example();
    auto& game = *graph;
    GameCore::Player::Culture player{game};
    player.government_change_considered = true;
    player.DoCulture(game, 300);
    Check(player.CivicCompletedThisTurn() && player.GetCivicCompletedThisTurn() == no_civic
        && !player.GovernmentChangeConsidered() && player.overflow_q8 == 300
        && player.GetLifetimeCulture() == 0, "no selection stores yield and sets flag");
    player.DoEndTurn();
    Check(!player.ChangeCurrentCulturalProgress(game, -1) && player.overflow_q8 == 299,
        "unassigned delta");
    player.queue = {0, 1, 3, 2, 0};
    player.SetCivic(game, 1, true);
    player.SetCivic(game, 3, true);
    player.DoCulture(game, -300);
    Check(player.GetCulturalProgress(game, 0) == -1 && player.GetLifetimeCulture() == 0
        && !player.CivicCompletedThisTurn() && player.overflow_q8 == 0, "negative progress");
    player.overflow_q8 = 7;
    player.total_tourists_from_my_civ = 2;
    player.lifetime_culture_q8 = 80 * 256 - 1;
    Check(player.ChangeCurrentCulturalProgress(game, 5121), "exact threshold");
    Check(player.GetLifetimeCulture() == 25600 && player.GetStaycationers() == -1
        && player.queue == std::vector<CivicId>{2, 0} && player.overflow_q8 == 7,
        "positive delta from negative progress, signed citizen count and acquired prefix");
    player.DoEndTurn();
    Check(!player.CivicCompletedThisTurn() && player.GetCivicCompletedThisTurn() == 0,
        "end turn clears flag only");
    player.DoCulture(game, 0, true);
    Check(player.CivicCompletedThisTurn() && player.GetCivicCompletedThisTurn() == no_civic,
        "anarchy ended");
    player.DoEndTurn();
    player.DoCulture(game, 0, false, true);
    Check(player.CivicCompletedThisTurn() && player.progress_q8[2] == 7, "age start");
    player.DoCulture(game, 0);
    Check(player.CivicCompletedThisTurn(), "culture phase preserves prior flag");
    Check(!player.ChangeCulturalProgress(game, 0, 9) && !player.ChangeCulturalProgress(game, 4, 4)
        && player.overflow_q8 == 13, "owned and inactive add to overflow");
    const auto prior = player;
    Check(!player.SetCulturalProgress(game, 4, 999) && player == prior, "inactive setter rejected");
    game.culture_per_citizen = 0;
    Check(player.ChangeCulturalProgress(game, 3, 70 * 256 + 1) && player.repeated == 1
        && player.overflow_q8 == 1 && player.GetStaycationers() == 0
        && player.GetCivicCompletedThisTurn() == 3
        && player.GetLifetimeCulture() == prior.lifetime_culture_q8 + 70 * 256,
        "off-queue excess replaces overflow and stays out of lifetime");
    Check(player.SetCulturalProgress(game, 0, 6000) && player.overflow_q8 == 1,
        "absolute setter completes owned and discards excess");
    player.DoCulture(game, 30000);
    Check(player.queue.empty() && player.overflow_q8 == 17208, "one completion per turn");
    player.overflow_q8 = std::numeric_limits<std::int32_t>::max();
    player.DoCulture(game, 1);
    Check(player.overflow_q8 == std::numeric_limits<std::int32_t>::min(), "signed Q8 wraps");
    player.progress_q8.clear();
    const auto broken = player;
    CheckInvalid([&] { player.DoCulture(game, 1); }, "malformed storage");
    Check(player == broken, "invalid storage rejected before writes");
}

void CheckTeamCulture() {
    using enum CivicStep;
    auto graph = Example();
    auto& game = *graph;
    GameCore::Player::Culture owner{game}, ally{game}, rival{game}, second{game};
    owner.owner = 0;
    ally.owner = 1;
    second.owner = 2;
    const Major majors[]{{0, 3, owner}, {5, 1, rival}, {2, 3, second}, {1, 3, ally}};
    CivicEffects source{.team = 3, .alive_majors = majors}, partner, other;
    owner.effects = &source;
    ally.effects = &partner;
    second.effects = &other;
    std::vector<CivicStep> steps;
    std::vector<BoostReport> boosts;
    std::vector<Report> reports;
    source.dispatch = [&](CivicStep step, CivicId id) {
        Check(id == 1 && owner.acquired[id], "signal sees ownership");
        if (step == game_acquired) Check(ally.boost_triggered[id], "team before global signal");
        steps.push_back(step);
    };
    partner.boost = [&](BoostReport event, CivicId id, int progress, int cause) {
        Check(id == 1 && progress == 39 && cause == 6 && ally.boost_triggered[id]
            && second.progress_q8[id] == 15 * 256, "team payload and roster order");
        boosts.push_back(event);
        if (event == BoostReport::triggered) ally.progress_q8[id] = 100;
    };
    partner.dispatch = [&](CivicStep step, CivicId) { steps.push_back(step); };
    partner.report = [&](Report event, int) { reports.push_back(event); };
    other.game_present = false;
    other.dispatch = [&](CivicStep, CivicId) { throw std::runtime_error("unexpected game signal"); };
    ally.progress_q8[1] = 40 * 256 - 7;
    owner.SetCivic(game, 1, true);
    Check(steps == std::vector{player_acquired, ai_gain_civic, unit_costs, district_costs,
        game_boosted, game_acquired}, "acquisition, team boost and game signal order");
    Check(boosts == std::vector{BoostReport::triggered, BoostReport::notification}
        && reports == std::vector{Report::progress_changed, Report::consider_government,
            Report::fill_civic_slot} && ally.progress_q8[1] == 107 && ally.lifetime_culture_q8 == 7
        && !owner.boost_triggered[1] && !rival.boost_triggered[1], "saved cap and live progress");
    steps.clear();
    owner.SetCivic(game, 1, true);
    Check(steps.size() == 5 && boosts.size() == 2, "reacquisition skips duplicate team grants");
    steps.clear();
    owner.SetCivic(game, 1, false);
    owner.SetCivic(game, 4, true);
    ally.TriggerBoost(game, 0);
    Check(steps.empty() && ally.boost_triggered[0] && boosts.size() == 2,
        "no signals for revocation, inactivity or missing boost definition");
}

void CheckCatchUp() {
    auto graph = Example();
    const auto& game = *graph;
    std::array majors{GameCore::Player::Culture{game}, GameCore::Player::Culture{game}, GameCore::Player::Culture{game}};
    GameCore::Player::Culture minor{game};
    const auto catch_up = [&](std::span<const GameCore::Player::Culture> roster) {
        minor.OnPlayerCivicCulturevated(game, 0, PlayerKind::Major, PlayerKind::Other, roster);
    };
    catch_up({});
    majors[0].SetCivic(game, 0, true);
    catch_up(majors);
    Check(minor == GameCore::Player::Culture{game}, "minimum one and odd majority threshold");
    minor.SetCulturalProgress(game, 0, 20 * 256 - 1);
    majors[1].SetCivic(game, 0, true);
    catch_up(majors);
    Check(minor.progress_q8[0] == 19 * 256 && minor.lifetime_culture_q8 == 20 * 256 - 1,
        "catch-up is an absolute write and can reduce current progress");
    minor.SetCivic(game, 0, true);
    minor.progress_q8[0] = 0;
    catch_up(majors);
    Check(minor.progress_q8[0] == 0, "owned civic skips catch-up");
}

void CheckBoosts() {
    auto graph = Example();
    auto& game = *graph;
    GameCore::Player::Culture player{game};
    GameCore::Game::Techs techs;
    techs.definitions = {{25}, {50}};
    Simulation::Test::SetResearchNodes(techs, {{0}, {1, true, -256, {0}}});
    GameCore::Player::Techs researcher{techs};
    const auto direct = [&](const Boost& boost) {
        return player.CanTriggerThisBoost(game, boost, techs, researcher, 2);
    };
    Check(direct({1, 50}) && !direct({1, 50, {{}, {}, {}, {}, {0}}})
        && !direct({1, 50, {{-1, 0}}}), "ordered resolved object prerequisites");
    Check(!direct({1, 50, {}, 1}) && direct({1, 50, {}, 0, 33, 3})
        && !direct({1, 50, {}, -1, 33, 3}) && direct({1, 50, {}, -1, 33, 2}),
        "boosting technology bypasses district threshold");
    Check(game.GetBoostValue({no_civic, 100}) == 0, "missing civic reference");
    player.ChangeModifiedBoost(std::numeric_limits<int>::max());
    player.ChangeModifiedBoost(1);
    Check(player.GetModifiedBoost() == std::numeric_limits<int>::min(), "modifier wraps");
    player.ChangeModifiedBoost(std::numeric_limits<int>::min());
    const auto eligible = [&](CivicId id) {
        return player.CanTriggerBoost(game, id, techs, researcher, 2);
    };
    Check(!eligible(0) && !eligible(4) && eligible(1), "active inspiration definition");
    game.boosts[0].requirements = {{0, 0}};
    Check(!eligible(1), "missing technology prerequisite");
    researcher.SetTech(techs, 0, true);
    Check(!eligible(1), "missing civic prerequisite");
    player.SetCivic(game, 0, true);
    Check(eligible(1), "referenced prerequisites met");
    game.boosts[0].boost_kind = 33;
    game.boosts[0].num_items = 3;
    Check(!eligible(1), "district availability threshold");
    GameCore::Player::Instance owner;
    Simulation::ZoningDefinition definitions[3]{};
    for (auto& definition : definitions) definition.requires_population = true;
    GameCore::Player::Districts districts{};
    districts.definitions = definitions;
    owner.districts = &districts;
    player.parent = &owner;
    Check(eligible(1), "bound districts replace the supplied count");
    definitions[2].requires_population = false;
    Check(!eligible(1), "availability only counts specialty districts");
    game.boosts[0].boosting_tech = 1;
    Check(eligible(1), "boosting technology takes precedence over district count");
    researcher.SetTech(techs, 0, false);
    game.boosts[0].requirements.clear();
    Check(!eligible(1), "boosting technology requires its own prerequisites");
    researcher.SetTech(techs, 0, true);
    researcher.SetTech(techs, 1, true);
    Check(!eligible(1), "already completed boosting technology");

    player.parent = nullptr;
    Check(game.GetBoostValue(game.boosts[0]) == 16, "nominal whole award");
    player.TriggerBoost(game, 1);
    Check(player.HasBoostBeenTriggered(game, 1) && player.progress_q8[1] == 15 * 256
        && player.lifetime_culture_q8 == 15 * 256, "direct award uses first match and Q8 ratio");
    auto prior = player;
    player.TriggerBoost(game, 0);
    player.TriggerBoost(game, 1);
    player.TriggerBoost(game, 4);
    player.TriggerBoost(game, -1);
    Check(player == prior, "owned, duplicate, inactive and invalid inspirations rejected");
    player.ChangeCulturalProgress(game, 1, 99);
    player.ReverseBoost(game, 1);
    Check(!player.HasBoostBeenTriggered(game, 1) && player.progress_q8[1] == 0
        && player.lifetime_culture_q8 == 15 * 256 + 99, "reversal loses investment but keeps lifetime");
    CheckInvalid([&] { player.ReverseBoost(game, -1); }, "invalid reverse");
    player.modified_boost = 10;
    player.TriggerBoost(game, 1);
    Check(player.progress_q8[1] == 19 * 256, "modifier added to truncated ratio");
    player.SetCivic(game, 0, false);
    player.TriggerBoost(game, 0);
    Check(player.boost_triggered[0] && player.progress_q8[0] == 0, "flag precedes definition lookup");
    player.queue = {2, 3};
    player.SetCulturalProgress(game, 2, 50 * 256 - 3);
    player.overflow_q8 = 8;
    prior = player;
    player.TriggerBoost(game, 2);
    Check(player.HasCivic(game, 2) && player.IsProgressingCivic(3) && player.overflow_q8 == 8
        && player.lifetime_culture_q8 == prior.lifetime_culture_q8 + 3, "fractional completion cap");
}

void CheckGrantEffects() {
    auto graph = Example();
    auto& game = *graph;
    GameCore::Player::Culture player{game};
    GameCore::Random gameplay;
    gameplay.Initialize(1);
    CivicEffects effects;
    player.effects = &effects;
    std::vector<int> sources;
    effects.boost = [&](BoostReport event, CivicId, int, int source) {
        if (event == BoostReport::triggered) sources.push_back(source);
    };
    game.definitions[2].boost_refs = std::vector{-1};
    game.definitions[3].boost_refs = std::vector<int>{};
    Check(!game.HasBoost(-1) && !game.HasBoost(2) && !game.HasBoost(3) && game.HasBoost(1),
        "null and empty reference collections");
    player.GrantRandomBoostGoodyHut(game, 2, gameplay);
    Check(gameplay.calls == 0, "first era counts null references but pool excludes them");
    game.definitions[2].boost_refs = std::vector{-1, 1};
    Check(game.HasBoost(2), "live reference following null");
    player.GrantRandomBoostGoodyHut(game, 2, gameplay, 7);
    player.GrantRandomBoostsByEra(game, 1, 0, 0, gameplay);
    Check(sources == std::vector{7, 2} && gameplay.calls == 2, "village and era sources");

    namespace policy = Simulation::Policies;
    game.iteration = {GameCore::CivicTypes{0}, GameCore::CivicTypes{1}, GameCore::CivicTypes{3}};
    game.definitions[3].present = false;
    policy::Rules rules;
    rules.policies = {{0}, {0, 0}};
    rules.obsolete = {{0, 1}};
    policy::PlayerPolicies state{rules};
    GameCore::Game::Techs techs;
    GameCore::Player::Techs research{techs};
    policy::Context context{rules, game, player, techs, research, 7};
    CultureTurn turn{.policies = &state, .context = &context};
    std::vector<int> order;
    turn.report = [&](Report event, int id) {
        if (event == Report::completed) order.push_back(id);
        if (event == Report::policy_obsoleted) order.push_back(9);
    };
    turn.policy_signal = [&](const auto&, policy::Signal event, int id) {
        Check(event == policy::Signal::PolicyObsoleted && id == 0 && !state.IsPolicyActive(0),
            "policy signal after removal");
        order.push_back(8);
    };
    const auto activate = [&] {
        state.slots = {{0, 0}};
        state.SetPolicyActive(0, true);
    };
    activate();
    player.GrantRandomCivics(game, 3, gameplay, turn);
    Check(order == std::vector{0, 1, 8, 9} && gameplay.calls == 4 && !player.acquired[3],
        "policy cleanup follows entire grant batch and skips absent definitions");
    activate();
    order.clear();
    player.GrantRandomCivics(game, 0, gameplay, turn);
    Check(order == std::vector{8, 9} && gameplay.calls == 4, "zero grants still check policies");
    turn.context = nullptr;
    CheckInvalid([&] { player.GrantRandomCivics(game, 1, gameplay, turn); },
        "reject unpaired policy context");
}

void CheckDraws() {
    auto graph = Example();
    const auto& game = *graph;
    GameCore::Player::Culture player{game};
    GameCore::Random gameplay;
    gameplay.Initialize(1);
    player.GrantRandomBoostsByEra(game, 1, 0, 1, gameplay);
    player.GrantRandomBoostsByEra(game, 0, 1, 0, gameplay);
    player.GrantRandomBoostsByEra(game, 1, -1, 0, gameplay);
    Check(gameplay.calls == 0 && player == GameCore::Player::Culture{game}, "empty pool and zero count");
    player.GrantRandomBoostsByEra(game, 2, 1, 0, gameplay);
    Check(gameplay.calls == 2 && gameplay.seed == 2524885223u
        && player.boost_triggered == std::vector<bool>{false, true, false, true, false},
        "reference order, stable removal and one draw per grant");
    player.GrantRandomBoostGoodyHut(game, 3, gameplay);
    Check(gameplay.calls == 3 && gameplay.seed == 662824084 && player.boost_triggered[2],
        "single candidate consumes one draw");
    player = GameCore::Player::Culture{game};
    player.GrantRandomBoostGoodyHut(game, 3, gameplay);
    Check(gameplay.calls == 5 && player.boost_triggered[2] && player.boost_triggered[3]
        && !player.boost_triggered[1], "village stays in earliest era");
    player.SetNumFreeCivicBoostOnNewEra(game, 3, false, 0, gameplay);
    player.SetNumFreeCivicBoostOnNewEra(game, -1, true, 0, gameplay);
    Check(player.free_boosts_on_new_era == 2 && gameplay.calls == 5, "additive delayed grants");
    player.SetNumFreeCivicBoostOnNewEra(game, 1, true, 0, gameplay);
    Check(player.free_boosts_on_new_era == 3 && gameplay.calls == 6 && player.boost_triggered[1],
        "immediate grant in player era");
    player = GameCore::Player::Culture{game};
    player.GrantRandomCivics(game, 8, gameplay);
    Check(gameplay.calls == 9 && player.CanProgress(game, 2) && !player.HasCivic(game, 2)
        && player.lifetime_culture_q8 == 130 * 256, "free civic pool built once");
    player.GrantRandomCivics(game, 8, gameplay);
    Check(gameplay.calls == 10 && player.completed_civic == 2 && player.repeated == 0,
        "newly eligible civic on second call, owned repeatable excluded");
}

void CheckCapturedCases() {
    // Native civic batch 28119, player 0's two ChangeCulturalProgress calls.
    GameCore::Game::Culture game;
    game.definitions.resize(61);
    game.definitions[0] = {20, 0};
    Simulation::Test::SetResearchNodes(game, {{0}});
    std::array majors{GameCore::Player::Culture{game}, GameCore::Player::Culture{game}};
    auto& player = majors[0];
    player.culture_rate_change_q8 = 2560;
    player.SetProgressingCivic(game, 0, InsertMode::Replace);
    Check(!player.ChangeCulturalProgress(game, 0, 2560), "Code of Laws progress");
    GameCore::Player::Culture expected{game};
    expected.culture_rate_change_q8 = 2560;
    expected.queue = {0};
    expected.lifetime_culture_q8 = expected.progress_q8[0] = 2560;
    Check(player == expected, "progress-after");
    player.SetCulturalProgress(game, 0, 3840);
    Check(player.ChangeCulturalProgress(game, 0, 2560), "Code of Laws completion");
    expected.queue.clear();
    expected.progress_q8[0] = 0;
    expected.lifetime_culture_q8 = 5120;
    expected.overflow_q8 = 1280;
    expected.completed_this_turn = expected.acquired[0] = true;
    expected.completed_civic = 0;
    Check(player == expected, "completion after");
    GameCore::Player::Culture other{game};
    other.OnPlayerCivicCulturevated(game, 0, PlayerKind::Other, PlayerKind::Other, majors);
    other.OnPlayerCivicCulturevated(game, 0, PlayerKind::Major, PlayerKind::Barbarian, majors);
    other.OnPlayerCivicCulturevated(game, 0, PlayerKind::Major, PlayerKind::Major, majors);
    Check(other == GameCore::Player::Culture{game}, "catch-up guards");
    other.OnPlayerCivicCulturevated(game, 0, PlayerKind::Major, PlayerKind::Other, majors);
    expected = GameCore::Player::Culture{game};
    expected.progress_q8[0] = expected.lifetime_culture_q8 = 4864;
    Check(other == expected, "Free Cities catch-up");

    // Village native-3, State Workforce. The final draw is conditional.
    game.eras = {{0, {0, 1, 2, 3, 4, 5, 6}}};
    game.current_era = 0;
    for (auto id : game.eras[0].civics) game.iteration.push_back(GameCore::CivicTypes{id});
    for (CivicId i = 1; i <= 6; ++i) {
        game.definitions[i] = {i < 3 ? 40 : (i == 3 || i == 6 ? 50 : 70), 0};
        game.nodes.emplace_back(GameCore::CivicTypes{i}, true, -1);
        game.boosts.push_back({i, 40});
    }
    player = GameCore::Player::Culture{game};
    player.queue = {0};
    expected = player;
    expected.boost_triggered[4] = true;
    expected.lifetime_culture_q8 = expected.progress_q8[4] = 6912;
    auto direct = player;
    direct.TriggerBoost(game, 4);
    Check(direct == expected, "State Workforce inspiration");
    GameCore::Random gameplay;
    gameplay.Initialize(0x882344df);
    gameplay.calls = 616;
    player.GrantRandomBoostGoodyHut(game, 1, gameplay);
    Check(player == expected && gameplay.calls == 617 && gameplay.seed == 0x997a752c,
        "last village draw and culture result");
}

}  // namespace

int main() {
    try {
        CheckCivicConstruction();
        CheckCivic();
        CheckCivicCollection();
        CheckPlayerReset();
        CheckCultureInitialization();
        CheckCatalogRequirements();
        CheckCivicRequirements();
        CheckCultureBombTriggers();
        CheckCultureModifiers();
        CheckGraph();
        CheckOwnership();
        CheckQueueReports();
        CheckRemoval();
        CheckQueueAndForecast();
        CheckStateQueries();
        CheckCultureYield();
        CheckTourismYield();
        CheckTouristFlows();
        CheckCultureRows();
        CheckLocationOrder();
        CheckLocations();
        CheckDominance();
        CheckActivation();
        CheckProgress();
        CheckTeamCulture();
        CheckCatchUp();
        CheckGrantEffects();
        CheckBoosts();
        CheckDraws();
        CheckCapturedCases();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}

// XP2 test 0x2977500 CivicNode::toString


// XP2 test 0x2a718a0 Culture::operator=
// XP2 test 0x2a76420 Culture::GetTypeName
// XP2 test 0x2a76450 Culture::GetTypeName
// XP2 test 0x2a76480 Culture::GetTypeName
// XP2 test 0x2a79ed0 Culture::GetTourismTooltipAt
// XP2 test 0x2a7b700 Culture::GetTouristsFromTooltip

// XP2 test 0x2a81ca0 GreatWorkObjectTourismModifier::toString
