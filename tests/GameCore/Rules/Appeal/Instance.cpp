#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/Rules/Version.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "ResearchFixture.hpp"
#include "GovernorEffectFixture.hpp"
#include "GameEffects/Effects/Appeal.hpp"
#include "GameEffects/Effects/Governors.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"

#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameCore/District/Pillage.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "AmountEffectFixture.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::Appeal;
namespace req = Simulation::Requirements;
namespace py = Simulation::PlotYield;
constexpr int maximum = std::numeric_limits<int>::max();
constexpr int minimum = std::numeric_limits<int>::min();

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Fixture : Test::ConstructionFixture {
    GameCore::Map::Player::Visibility::Manager sight{game};
    Harvest::World harvest{builder, sight};
    GameCore::Map::Terrain::Builder terrain{harvest, world};
    Builder::Planting planting{terrain};
    GameCore::Rules::Appeal::Instance rules{planting};
    GameCore::Player::CulturalIdentity player{0};
    Identity::Context context{.map = &map};
    Governors::Rules governor_defs;
    GameCore::Player::Governors governors{player, context, governor_defs};

    Fixture() {
        rules.governors_by_owner[0] = &governors;
        rules.BindMap();
        defs.terrains[2].water = false;
        defs.improvements = {{303}};
        terrain.features.resize(defs.features.size());
        culture.definitions.resize(2);
        Simulation::Test::SetResearchNodes(culture, {{0}, {1}});
        grants.State(0).culture.acquired = {false, false};
        game.visibility_disabled = false;
    }
};

void loaded_buildings() {
    Fixture f;
    auto& buildings = f.city.EditBuildings();
    check(&buildings == &f.city.GetBuildings(), "edit the live building component");
    Relics::Buildings slots{f.city.identity, buildings};
    slots.works = {{2, {{4, -1}}}, {3, {}}};
    buildings.InitializePostLoad(slots, nullptr);
    Relics::Rules rules;
    Relics::Culture culture{f.gameplay, rules};
    culture.works.emplace_back(-1, 0, "Removed", 5);
    culture.works.emplace_back(42, -1, "Valid", 5);
    slots.works.front().slots.push_back({5, 0});
    slots.works.push_back({8, {{6, 1}, {7, 0}}});
    f.city.identity.great_works = 3;
    buildings.InitializePostLoad(slots, &culture);
    check(slots.works[0].slots == std::vector<Relics::Slot>{{4}, {5}} &&
          slots.works[1].slots.empty() &&
          slots.works[2].slots == std::vector<Relics::Slot>{{6, 1}, {7}} &&
          f.city.identity.great_works == 3 && culture.works.size() == 2 && !f.gameplay.calls,
          "clear only references to missing work types, preserving metadata and counters");
}

void find_closest_city_plot() {
    using Hex = FoundCity::CityHexspace;
    Fixture f;
    f.city.identity.location = {0, 0};
    const auto* center = f.map.GetPlot(0, 0);
    const auto* east = f.map.GetPlot(1, 0);
    const auto* west = f.map.GetPlot(15, 0);
    f.grants.State(1);
    f.cities.BindPlotYields(f.yields);
    f.cities.SetOwner(*center, 1, f.city.GetID());
    check(!Hex::FindClosestCityPlot(f.yields, f.city, {0, 0}), "no eligible plots in the clipped rings");
    f.cities.SetOwner(*east, 0, f.city.GetID());
    f.cities.SetOwner(*west, 0, 99);
    check(!Hex::FindClosestCityPlot(f.yields, f.city, Initialization::invalid) &&
          Hex::FindClosestCityPlot(f.yields, f.city, {0, 0}) == east,
          "invalid target rejected and foreign center skipped, keeping the first tie");
    check(Hex::FindClosestCityPlot(f.yields, f.city, {14, 0}) == west,
          "wrapped distance to another city's plot with the same player");
    f.cities.SetOwner(*center, 0, f.city.GetID());
    check(Hex::FindClosestCityPlot(f.yields, f.city, {16, 0}) == center,
          "a valid coordinate need not resolve to a plot");
    f.cities.SetOwner(*f.map.GetPlot(4, 0), 0, f.city.GetID());
    const auto* edge = f.map.GetPlot(3, 0);
    f.cities.SetOwner(*edge, 0, f.city.GetID());
    check(Hex::FindClosestCityPlot(f.yields, f.city, {4, 0}) == edge,
          "third ring is the last candidate even with an owned fourth-ring target");
    f.city.identity.location = Initialization::invalid;
    check(!Hex::FindClosestCityPlot(f.yields, f.city, {0, 0}) &&
          !f.gameplay.calls && !f.map_rng.calls && f.yields.plots.at(center->index).owner == 0 &&
          f.yields.plots.at(west->index).city_id == 99,
          "missing center gives no result and searches preserve ownership and RNG");
}

void edit_closest_city_plot() {
    using Hex = FoundCity::CityHexspace;
    Fixture f;
    int edits = 0;
    f.rules.track_plot_edit = [&] { ++edits; };
    check(!Hex::EditClosestCityPlot(f.rules, f.city, {0, -9999}) && !edits,
          "invalid target skips the edit loop");
    const auto* center = f.map.GetPlot(f.city.GetLocation());
    auto& tile = f.yields.plots.at(center->index);
    tile.owner = 1;
    check(Hex::EditClosestCityPlot(f.rules, f.city, center->location) == center &&
          edits == 37 && tile.owner == 1, "edit includes foreign plots and continues after distance zero");
    f.city.identity.location = {0, 0};
    edits = 0;
    check(Hex::EditClosestCityPlot(f.rules, f.city, {15, 0}) == f.map.GetPlot(15, 0) &&
          edits == 22, "all resolved edits through the seam including unowned plots");
    edits = 0;
    check(Hex::EditClosestCityPlot(f.rules, f.city, {3, 2}) == f.map.GetPlot(2, 2) &&
          edits == 22, "equal third-ring distances retain the earlier city index");
    f.city.identity.location = Initialization::invalid;
    check(!Hex::EditClosestCityPlot(f.rules, f.city, {0, 0}) && edits == 22 &&
          !f.gameplay.calls && !f.map_rng.calls, "missing center has no edits and searches consume no RNG");
}

void loaded_citizens() {
    using Hex = FoundCity::CityHexspace;
    Fixture f;
    auto& citizens = f.city.EditCitizens();
    check(&citizens == &f.city.GetCitizens(), "edit the live citizen component");
    int edits = 0;
    f.rules.track_plot_edit = [&] {
        check(!citizens.pending_post_load, "clear the pending flag before editing");
        ++edits;
    };
    f.city.identity.location = {0, 0};
    check(!Hex::EditPlotFromCenterLocation(f.rules, Initialization::invalid, 0) &&
          !Hex::EditPlotFromCityIndex(f.rules, f.city, -1) &&
          !Hex::EditPlotFromCityIndex(f.rules, f.city, 37) && !edits, "invalid city or offset");
    for (int i = 0; i < 37; ++i) {
        const auto* expected = Hex::GetPlotFromCityIndex(f.map, f.city, i);
        check(Hex::EditPlotFromCityIndex(f.rules, f.city, i) == expected &&
              Hex::EditPlotFromCenterLocation(f.rules, {0, 0}, i) == expected,
              "preserve wrapped and clipped city indices");
    }
    check(edits == 44, "22 valid plots at the southern edge");
    f.city.identity.location = {5, 6};
    citizens.InitializePostLoad(nullptr);
    edits = 0;
    citizens.pending_post_load = true;
    citizens.assigned = 3;
    f.plot.appeal = 20;
    citizens.InitializePostLoad(&f.rules);
    check(edits == 37 * 7 && f.plot.appeal == f.rules.GetAppeal(*f.p) && citizens.assigned == 3,
          "all 37 plots update appeal with their six neighbors without changing workers");
    citizens.InitializePostLoad(&f.rules);
    check(edits == 37 * 7 && !citizens.pending_post_load, "appeal restoration runs once");
}

void lifecycle() {
    namespace appeal = GameCore::Rules::Appeal;
    Fixture first, second;
    GameCore::Rules::Manager registry;
    registry.world.planting = &first.planting;
    registry.Register("APPEAL", {});
    registry.CreateRules();
    auto* live = appeal::Instance::Get(first.cities);
    auto slot = std::make_shared<Components::RuleSlot>();
    auto* other = appeal::Create(slot, second.planting);
    check(live && live == registry.entries.front().GetInstance() && live != other &&
          other == appeal::Instance::Get(second.cities) && !live->last_read_version &&
          live->IsKindOf(0) && !live->IsFinalKindOf(0) && live->IsKindOf(0x997e7b28) &&
          live->IsFinalKindOf(0x997e7b28) && !live->IsKindOf(1) && !live->IsFinalKindOf(1),
          "game-local appeal factory and type");
    Simulation::Test::CheckRuleVersion(*live, live->last_read_version);
    live->last_read_version = 9;
    registry.CreateRules();
    registry.InitializePostLoad();
    check(live == appeal::Instance::Get(first.cities) && live->last_read_version == 9 &&
          other == appeal::Create(slot, first.planting) && first.yields.unowned_appeal(*first.p) == live->GetAppeal(*first.p),
          "repeated creation preserves live services and map queries");
    registry.InitializeRules();
    check(!live->last_read_version, "fresh appeal version");
    first.harvest.update_appeal = [](const Plot&) {};
    live->Uninitialize();
    check(!registry.entries.front().GetInstance() && !appeal::Instance::Get(first.cities) &&
          !first.yields.unowned_appeal && first.harvest.update_appeal && appeal::Instance::Get(second.cities) == other,
          "appeal release preserves a replacement hook and other game");
    registry.CreateRules();
    registry.Uninitialize();
    other->Uninitialize();
    check(!appeal::Instance::Get(first.cities) && !first.harvest.update_appeal && !second.yields.unowned_appeal &&
          !second.harvest.update_appeal && !slot->instance, "recreated appeal hooks disconnect on shutdown");
}

void loaded_player() {
    using Step = Initialization::PlayerPostLoad;
    Fixture f;
    f.game.InitializePlayerManager();
    auto& player = *f.game.ManagerInitializePlayer(0, -1);
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, 0};
    CityTransfer::Roster roster{owner};
    check(GameCore::Rules::Appeal::Instance::Get(f.cities) == &f.rules, "map binding exposes this game's appeal instance");
    Relics::Rules rules;
    Relics::Culture culture{f.gameplay, rules};
    culture.works.emplace_back(-1, 0, "Removed", 1);
    transfers.culture = &culture;
    auto& first = f.cities.players.at(0).cities.try_emplace(0x20002, WorkerCityID{0, 0x20002},
        roster.grants.religion).first->second;
    first.identity.location = {8, 6};
    auto& first_slots = transfers.GreatWorks(first);
    auto& next_slots = transfers.GreatWorks(f.city);
    first_slots.works = next_slots.works = {{2, {{6, 0}}}};
    first.citizens.pending_post_load = f.city.citizens.pending_post_load = true;
    GameCore::Unit::Sight::Manager sight{f.grants, f.yields, f.sight};
    f.grants.unit_sight = &sight;
    auto add = [&](std::uint32_t id) -> GameCore::Unit::Instance& {
        auto& unit = roster.grants.units.try_emplace(id, 0, 1, id).first->second;
        unit.operations.location = {5, 6};
        unit.sight = 1;
        return unit;
    };
    auto& living = add(1);
    auto& dead = add(2);
    dead.health.damage = dead.health.max_damage;
    auto& missing = add(3);
    missing.operations.location = Initialization::invalid;
    auto& saved = add(4);
    saved.vision.plots.emplace_back(42, 9);
    auto& delayed = add(5);
    delayed.operations.delayed_death = true;
    std::vector<Step> steps;
    f.game.player_lifecycle.post_load = [&](Step step, int id) {
        check(!id && living.GetSightPlots().empty() && first.citizens.pending_post_load,
              "external lifecycle callbacks precede both roster walks");
        steps.push_back(step);
    };
    int edits = 0;
    f.rules.track_plot_edit = [&] {
        check(living.GetSightPlots().size() == 7 && delayed.GetSightPlots().size() == 7 &&
              first_slots.works[0].slots[0].work == -1 && !first.citizens.pending_post_load,
              "unit sight precedes building and citizen callbacks in recycled slot order");
        if (!edits) check(next_slots.works[0].slots[0].work == 0 && f.city.citizens.pending_post_load,
                          "complete one city before the next");
        ++edits;
    };
    player.InitializePostLoad();
    check(steps == std::vector<Step>{Step::targets, Step::behavior_trees, Step::culture, Step::diplomatic,
              Step::economic, Step::grand_strategic, Step::religious, Step::research, Step::control} &&
          dead.GetSightPlots().empty() && missing.GetSightPlots().empty() &&
          saved.GetSightPlots() == std::vector<GameCore::Unit::Sight::PlotEntry>{{42, 9}} &&
          !f.city.citizens.pending_post_load && next_slots.works[0].slots[0].work == -1 &&
          edits == 2 * 37 * 7 && !f.gameplay.calls, "post-load skips dead, unplaced and cached units");
    f.game.player_lifecycle.post_load = {};
    f.grants.unit_sight = nullptr;
    GameCore::AI::Control::Manager control;
    player.ai_control = &control;
    control.Initialize(&player);
    struct Request : GameCore::AI::Control::Contract {
        unsigned calls{};
        void InitializePostLoad() override { ++calls; }
    };
    auto* request = new Request;
    control.DirectlyAddContract(request);
    player.InitializePostLoad();
    check(request->calls == 1 && edits == 2 * 37 * 7 && !f.gameplay.calls,
          "the live control restores its requests even when no other callbacks are supplied");
}

void growth() {
    Test::CityProductionFixture live;
    auto& city = live.city.city;
    auto& g = city.growth;
    g.ChangeExtraAppeal(maximum);
    g.ChangeExtraAppeal(1);
    check(g.GetExtraAppeal() == minimum, "city extra appeal wraps");
    g.ChangeExtraAppeal(minimum);
    check(g.FindFeatureAppealModifier(2) == g.feature_appeal.end() &&
          g.FindUpdateFeatureAppealModifier(2) == g.feature_appeal.end() &&
          !g.GetFeatureAppealModifier(2), "missing feature lookup");
    g.ChangeFeatureAppealModifier(2, 0);
    g.ChangeFeatureAppealModifier(3, -2);
    g.ChangeFeatureAppealModifier(4, maximum);
    check(g.feature_appeal.size() == 3 && g.FindFeatureAppealModifier(2) == g.feature_appeal.begin(),
          "append even zero change to a missing key");
    g.ChangeFeatureAppealModifier(4, 1);
    check(g.GetFeatureAppealModifier(4) == minimum, "feature modifier wraps");
    g.ChangeFeatureAppealModifier(2, 0);
    check(g.feature_appeal.size() == 2 && g.feature_appeal.front().feature == 4,
          "cancelling moves last element to hole");
    g.RemoveFeatureAppealModifier(3);
    check(g.feature_appeal.size() == 1, "remove last");
    g.RemoveFeatureAppealModifier(4);
    check(g.feature_appeal.empty(), "single-entry clear");
    g.feature_appeal = {{4, 5}, {4, 6}};
    check(g.FindFeatureAppealModifier(4)->amount == 5 &&
          g.FindUpdateFeatureAppealModifier(4)->amount == 5, "first duplicate wins");

    auto bonus = Test::CreateAmount<GameEffects::Effects::AdjustCityAppeal>(live, "-1.00390625");
    check(Test::ApplyAmount(live, bonus, "m_kGrowth") && g.GetExtraAppeal() == -2 &&
          Test::RemoveAmount(live, bonus, "m_kGrowth") && !g.GetExtraAppeal(), "negative appeal and removal");
    auto feature = Test::CreateAmount<GameEffects::Effects::AdjustFeatureAppealModifier>(live, "2.99609375");
    auto row = std::make_unique<GameCore::Definition::Feature>();
    row->SetFeatureType("FEATURE_FOREST");
    row->SetCollectionIndex(4);
    const_cast<GameCore::Definition::FeatureCollection&>(GameCore::Definitions::GetFeatureDefinitions()).push_back(std::move(row));
    live.definition->arguments.emplace_back("FeatureType", "FEATURE_FOREST");
    check(feature->Initialize(live.params) && Test::ApplyAmount(live, feature, "m_kGrowth") &&
          g.GetFeatureAppealModifier(4) == 7 && Test::RemoveAmount(live, feature, "m_kGrowth") &&
          g.GetFeatureAppealModifier(4) == 5, "resolved feature changes the archived growth component");
}

void adjacent() {
    Fixture f;
    auto& tile = f.other(0);
    auto& city = f.city;
    auto& def = f.defs;
    tile.owner = 0;
    tile.city_id = 0x1002a;
    py::DistrictState district{1, false, true};
    tile.district = &district;
    tile.terrain = 0;
    tile.feature = 0;
    tile.improvement = 0;
    tile.pillaged = true;
    def.districts[1].appeal = 6;
    def.features[0].appeal = -3;
    def.terrains[0].appeal = 4;
    def.improvements[0].appeal = -2;
    check(def.districts[1].GetAppeal() == 6 && def.features[0].GetAppeal() == -3 &&
          def.terrains[0].GetAppeal() == 4 && def.improvements[0].GetAppeal() == -2,
          "definition contributions");
    city.city.growth.ChangeFeatureAppealModifier(0, 5);
    const auto contribution = [&] {
        int total = 8;
        f.rules.AccumulateAdjacent(*f.neighbor(0), total);
        return total;
    };
    check(contribution() == 11, "incomplete district ignored, pillaged improvement still contributes");
    district.complete = true;
    check(contribution() == 16, "district plus independent penalty");
    tile.wonder = 0;
    check(contribution() == 11, "unbuilt wonder suppresses district");
    city.buildings.entries[0] = {10, 0, true};
    district.complete = false;
    check(contribution() == 17, "built wonder ignores district and building condition");
    tile.city_id = 43;
    check(contribution() == 6, "absent city skips district and feature modifier");
    tile.city_id = 42;
    tile.wonder = -1;
    district.complete = true;
    district.type = 80;
    tile.improvement = 80;
    tile.terrain = -2;
    def.features[0].appeal = 0;
    check(contribution() == 12, "present zero feature still applies modifier, absent rows skip");
    tile.feature = 90;
    city.city.growth.ChangeFeatureAppealModifier(90, 8);
    check(contribution() == 7, "absent feature definition suppresses growth adjustment");
    tile.feature = 0;
    tile.pillaged = false;
    def.features[0].appeal = maximum;
    check(contribution() == minimum + 12, "neighbor sum wraps");
}

void governor() {
    Fixture f;
    auto& governor = *f.governors.Add();
    governor.owner = 0;
    auto& other = f.other(4);
    other.owner = 0;
    other.city_id = 42;
    other.feature = 0;
    governor.assigned = f.city.key;
    governor.ChangeFeatureNoImprovementAppealModifier(-1);
    check(governor.GetFeatureNoImprovementAppealModifier() == -1, "signed governor change");
    Test::GovernorEffectFixture effects(f.governors, governor);
    auto effect = effects.Create<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor>("3.99609375");
    check(effect->Apply(effects.subject, 1) && governor.GetFeatureNoImprovementAppealModifier() == 2,
          "initialized governor amount");
    check(!f.rules.GetAppeal(*f.p), "governor in transit");
    governor.established = true;
    check(f.rules.GetAppeal(*f.p) == 2, "neighbor's established governor");
    other.improvement = 0;
    check(!f.rules.GetAppeal(*f.p), "any improvement blocks");
    other.improvement = -1;
    other.feature = -1;
    check(!f.rules.GetAppeal(*f.p), "no feature");
    other.feature = 90;
    check(f.rules.GetAppeal(*f.p) == 2, "governor checks raw ID");
    check(effect->Remove(effects.subject, 1) && !f.rules.GetAppeal(*f.p), "negative ignored");
    f.governor_defs.modifiers.push_back({0, effect});
    check(Governors::ApplyGovernorRow(f.governors, governor, nullptr, 0, false) &&
          f.rules.GetAppeal(*f.p) == 2 && Governors::ApplyGovernorRow(f.governors, governor, nullptr, 0, true)
          && !f.rules.GetAppeal(*f.p), "row dispatch and removal");
}

void calculation() {
    Fixture f;
    auto& rules = f.rules;
    auto& tile = f.plot;
    auto& g = f.city.city.growth;
    rules.last_read_version = 91;
    rules.Initialize();
    check(!rules.last_read_version && rules.GetID() == 0x997e7b28, "initialization");
    g.ChangeExtraAppeal(6);
    tile.terrain = 2;
    tile.feature = 1;
    tile.river = tile.pillaged = true;
    f.defs.terrains[2].water = true;
    f.other(5).feature = 0;
    f.defs.features[0].appeal = 8;
    check(rules.GetAppeal(*f.p) == 11, "natural wonder wins even over water");
    tile.feature = -1;
    check(!rules.GetAppeal(*f.p), "water discards city bonus");
    f.defs.terrains[2].water = false;
    check(rules.GetAppeal(*f.p) == 10, "mountain excludes ring and penalties");
    tile.terrain = 0;
    py::DistrictState district{1, true, true};
    tile.district = &district;
    check(rules.GetAppeal(*f.p) == 13, "river and both pillage penalties");
    district.complete = false;
    check(rules.GetAppeal(*f.p) == 14, "incomplete district excludes penalty");
    district.complete = true;
    tile.city_id = 43;
    check(rules.GetAppeal(*f.p) == 8, "missing city excludes district");
    tile.feature = 2;
    auto& acquired = f.grants.State(0).culture.acquired;
    acquired[0] = true;
    check(!rules.HasFeatureBeenAdded(*f.p) && rules.GetAddCivicReference(2) == -1 &&
          rules.GetAppeal(*f.p) == 8, "missing add civic");
    f.planting.add_civic[2] = 0;
    check(rules.GetAddCivicReference(2) == 0 && rules.GetAppeal(*f.p) == 9, "ordinary civic");
    acquired[0] = false;
    f.planting.unlocks[0] = {{2, 1}};
    check(rules.GetAppeal(*f.p) == 8, "unlock still locked");
    acquired[1] = true;
    check(rules.GetAppeal(*f.p) == 9, "modified unlock");
    f.planting.SetFeatureHasBeenAdded(*f.p, true);
    check(rules.HasFeatureBeenAdded(*f.p) && rules.GetAppeal(*f.p) == 8, "added flag suppresses");
    f.planting.SetFeatureHasBeenAdded(*f.p, false);
    tile.owner = -1;
    tile.appeal = 80;
    check(f.yields.GetAppeal(*f.p) == 8 && tile.appeal == 80, "unowned query bypasses cache and civic");
}

void cache() {
    Fixture f;
    auto& tile = f.plot;
    auto& rules = f.rules;
    tile.SetAppeal(0xfffe);
    check(tile.GetCachedAppeal() == -2, "signed low 16 bits");
    tile.SetAppeal(0);
    int edits = 0;
    rules.track_plot_edit = [&] { ++edits; };
    check(!rules.EditPlot(PlotCoord::Default()) && !rules.EditPlot({1, -1}) &&
          rules.EditPlot({22, 6}) == f.p && edits == 1, "edit tracking only after successful lookup");
    std::vector<int> events;
    rules.changed.Subscribe([&](const Plot& plot, int value) {
        check(&plot == f.p && tile.GetCachedAppeal() == -32768 && value == 32768,
              "signal sees narrowed cache and full value");
        events.push_back(1);
    });
    rules.report = [&](Hash type, PlotCoord location) {
        check(type == 0x359703a2 && location == f.p->location, "report payload");
        events.push_back(2);
    };
    rules.UpdateOnly(nullptr);
    rules.UpdateOnly(f.p);
    check(events.empty(), "null and unchanged updates");
    f.city.city.growth.ChangeExtraAppeal(32768);
    rules.UpdateOnly(f.p);
    rules.UpdateOnly(f.p);
    check(events == std::vector{1, 2, 1, 2}, "compare before narrowing on every update");
}

void propagation() {
    Fixture f;
    auto& rules = f.rules;
    for (auto& tile : f.yields.plots) tile.appeal = 99;
    std::vector<int> order;
    int edits = 0;
    rules.track_plot_edit = [&] { ++edits; };
    rules.changed.Subscribe([&](const Plot& plot, int) { order.push_back(plot.index); });
    rules.Update(nullptr);
    rules.Update(PlotCoord::Default());
    rules.Update({-10000, 1});
    rules.Update({5, -1});
    check(order.empty() && !edits, "null, invalid and off-grid");
    rules.Update(f.p->location);
    std::vector<int> expected{f.p->index};
    for (int d = 0; d < 6; ++d) expected.push_back(f.neighbor(d)->index);
    check(order == expected && edits == 7, "coordinate update edits center then directions");
    order.clear();
    f.other(1).appeal = 99;
    rules.Update(f.p);
    check(order == std::vector{f.neighbor(1)->index} && edits == 13,
          "pointer updates neighbors even if center unchanged");
    order.clear();
    const auto* edge = f.map.GetPlot(0, 0);
    rules.Update(edge);
    check(order.size() == 5 && edits == 17, "horizontal seam and clipped south edge");
    order.clear();
    f.plot.appeal = 91;
    int tests = 0;
    rules.UpdateAndTestAdjacent(nullptr, {});
    rules.UpdateAndTestAdjacent(f.p, [&](const Plot& plot) {
        check(&plot == f.neighbor(tests) && !f.other(tests).appeal, "predicate after first update");
        f.other(tests).appeal = 44;
        return tests++ % 2 == 0;
    });
    check(tests == 6 && f.plot.appeal == 91 &&
          order == std::vector{f.neighbor(0)->index, f.neighbor(2)->index, f.neighbor(4)->index},
          "true repeats same neighbor, false leaves predicate mutation");
    order.clear();
    rules.UpdateAndTestAdjacent(edge, [&](const Plot&) { ++tests; return false; });
    check(tests == 10 && order.empty(), "clipped neighbors skipped");
}

void bindings() {
    Fixture f;
    const auto* center = f.p;
    const auto* neighbor = f.neighbor(1);
    auto& adjacent = f.other(1);
    adjacent.owner = 0;
    adjacent.city_id = 42;
    adjacent.terrain = 0;
    f.defs.features[2].appeal = 3;
    f.defs.terrains[2].appeal = 1;
    f.defs.improvements[0].appeal_yield = py::food;
    f.defs.improvements[0].appeal_percent = 100;
    adjacent.improvement = 0;
    f.terrain.SetTerrainType(center, 2);
    check(f.plot.appeal == 4 && adjacent.appeal == 1, "terrain setter propagates to ring");
    check(f.terrain.SetFeatureType(*center, 2, -1) && adjacent.appeal == 4 &&
          f.yields.GetYield(*neighbor, 0, 0) == 4, "feature setter updates improvement yield");
    check(f.harvest.ClearFeature(*center) && adjacent.appeal == 1, "clear feature through harvest");
    f.game.visibility_disabled = true;
    f.terrain.SetTerrainType(center, 0);
    check(f.plot.appeal == 4 && adjacent.appeal == 1 && f.rules.GetAppeal(*neighbor) == 0,
          "visibility gate suppresses setter update");
    f.game.visibility_disabled = false;
    f.terrain.SetTerrainType(center, 2);

    std::array<WorkerPlot, 3> plots{{{center->location}, {neighbor->location}, {{}, false}}};
    const WorkerYield food[] = {{0}};
    WorkerInputs workers{.city = f.city.key, .plots = plots, .yields = food};
    workers.food_surplus_q8 = [] { return 0; };
    workers.yield_rules = &f.yields;
    workers.appeal = &f.rules;
    adjacent.appeal = 0;
    auto& citizens = f.city.citizens;
    citizens.plots.resize(plots.size());
    citizens.unassigned = 1;
    check(citizens.TryAssignAllWorkers(false, workers) && adjacent.appeal == 1 &&
          citizens.GetPlotIndexWorkers(1) == 1, "worker refresh before yield capacity query");
    int repeat = 0;
    f.rules.changed.Subscribe([&](const Plot& plot, int) {
        if (&plot == neighbor) ++repeat;
    });
    f.city.city.growth.ChangeExtraAppeal(65536);
    f.rules.UpdateAndTestAdjacent(f.rules.EditPlot(center->location), [&](const Plot& adjacent_plot) {
        const auto& tile = f.yields.plots.at(adjacent_plot.index);
        return OtherOwningCity{f.city.key}({tile.owner, tile.city_id});
    });
    f.rules.UpdateAndTestAdjacent(f.rules.EditPlot(center->location), [&](const Plot& adjacent_plot) {
        const auto& tile = f.yields.plots.at(adjacent_plot.index);
        return OtherOwningCity{{1, 42}}({tile.owner, tile.city_id});
    });
    check(repeat == 3, "only another owning city triggers second comparison");
    check(!f.gameplay.GetCallCount() && !f.map_rng.GetCallCount(), "no RNG draws");
}

void completion() {
    Fixture f;
    BuildingStats stats{{0}};
    BuildingCompletion completion{f.city.buildings, 3, &stats};
    PillageEffects effects{f.map};
    GameCore::Player::Districts player{};
    GameCore::City::Districts districts{player, f.yields, {}};
    f.queue.effects.pillage = &effects;
    f.queue.effects.districts = &districts;
    f.queue.construction_plots = {-1};
    py::DistrictState district{1};
    f.plot.district = &district;
    f.plot.wonder = 0;
    f.defs.districts[1].appeal = 2;
    effects.update_appeal = f.rules.CityUpdater();
    int fallback = 0;
    districts.update_appeal = [&](int) { ++fallback; };
    f.rules.changed.Subscribe([&](const Plot&, int value) {
        check(value == 2 && !stats.GetNumBuildingsBuilt(0) &&
              f.city.buildings.GetEraCreated(0) == 3 && f.queue.GetConstructionPlot(0) == -1,
              "appeal after location and era, before construction stats");
    });
    f.game.visibility_disabled = true;
    f.rules.CityUpdater()(-1);
    check(!f.queue.PostCreateBuilding(0, -1, completion) && !f.other(2).appeal, "missing construction plot");
    f.queue.SetConstructionPlot(0, f.p->index);
    check(f.queue.PostCreateBuilding(0, -1, completion) && f.other(2).appeal == 2 &&
          stats.GetNumBuildingsBuilt(0) == 1 && !fallback, "building placement activates wonder appeal");
    effects.update_appeal = {};
    check(f.queue.PostCreateBuilding(0, f.p->index, completion) && fallback == 1,
          "district appeal callback is the fallback for building changes");
}

struct ConstantRequirement final : GameEffects::Requirements::PlotRequirement {
    using GameEffects::Requirements::PlotRequirement::PlotRequirement;
    GameEffects::RequirementState result = GameEffects::RequirementState::AlwaysMet;
    GameEffects::RequirementState TestPlot(const Plot*) override { return result; }
};

void requirement() {
    Fixture f;
    req::Parameters params{std::make_shared<GameEffects::SimpleRequirementDefinition>()};
    params.subject = std::make_shared<req::ModifierObject>(4);
    const auto* current = f.p;
    req::Signal<> moved;
    bool mobile = false;
    int reads = 0;
    PlotQueries queries{
        [&](const auto& subject) {
            check(subject == params.subject, "current plot resolved for subject");
            ++reads;
            return current;
        },
        [&](const auto& subject) {
            check(subject == params.subject, "unit query for subject");
            return mobile ? &moved : nullptr;
        }};
    ConstantRequirement constant(queries);
    check(!constant.IsActive() && constant.GetInstanceId() == -1 && moved.Empty(),
          "base plot constructor leaves movement disconnected");
    check(constant.PlotRequirement_OnInitialize(params) && constant.Initialize(params) &&
          constant.IsFixedPlot() && constant.Test() == GameEffects::RequirementState::AlwaysMet, "fixed plot keeps always");
    constant.result = GameEffects::RequirementState::NeverMet;
    check(constant.Test() == GameEffects::RequirementState::NeverMet, "fixed plot keeps never");
    mobile = true;
    check(constant.OnInitialize(params) && !constant.IsFixedPlot() && constant.Test() == GameEffects::RequirementState::NotMet,
          "mobile never is not met");
    constant.result = GameEffects::RequirementState::AlwaysMet;
    check(constant.Test() == GameEffects::RequirementState::Met, "mobile always becomes met");
    constant.Deactivate();

    {
        GameEffects::Requirements::PlotIsAppealBetween leaf(queries, f.rules, -1, 2 * 256 + 255);
        check(!leaf.IsActive() && leaf.GetInstanceId() == -1 && f.rules.changed.Empty(),
              "appeal leaf starts disconnected and inherits simple requirement state");
        check(leaf.Initialize(params) && leaf.PlotRequirement_OnInitialize(params) && leaf.IsMet(),
              "reinitialize subscription");
        check(leaf.TestPlot(nullptr) == GameEffects::RequirementState::NotMet, "null plot");
        for (const int value : {-2, -1, 2, 3}) {
            f.plot.appeal = value;
            check((leaf.TestPlot(f.p) == GameEffects::RequirementState::Met) == (value >= -1 && value <= 2),
                  "inclusive signed Q8 thresholds");
        }
        leaf.OnPlotAppealChanged(*f.neighbor(0));
        check(leaf.IsMet(), "other plot ignored");
        leaf.OnPlotAppealChanged(*f.p);
        check(!leaf.IsMet(), "same plot invalidated");
        f.rules.changed.Emit(*f.p, 1);
        check(!leaf.IsMet(), "subscriber ignores signal payload");
        int state_changes = 0;
        leaf.GetOnStateChanged().Subscribe([&](auto*, auto, auto) { ++state_changes; });
        f.rules.report = [&](Hash, PlotCoord) {
            check(state_changes == 1 && leaf.IsMet(), "requirement changed before report");
        };
        f.rules.UpdateOnly(f.p);
        f.rules.report = {};
        current = nullptr;
        moved.Emit();
        check(!leaf.IsMet() && leaf.Test() == GameEffects::RequirementState::NotMet, "moving off map invalidates");
        current = f.neighbor(1);
        moved.Emit();
        check(leaf.IsMet(), "move to unowned plot uses live appeal");
    }
    reads = 0;
    f.rules.changed.Emit(*f.p, 1);
    moved.Emit();
    check(!reads, "listeners released");
    current = f.p;
    mobile = false;
    int subject_index = -1;
    queries.plot_index = [&](const auto&) { return subject_index; };
    GameEffects::Requirements::PlotIsAppealBetween defaults(queries, f.rules);
    check(defaults.Initialize(params), "default bounds");
    f.plot.appeal = 1001;
    defaults.OnPlotAppealChanged(*current);
    check(defaults.IsMet(), "independent subject index not resolved");
    subject_index = current->index;
    defaults.OnPlotAppealChanged(*current);
    check(!defaults.IsMet(), "subject index resolved");
    for (const int value : {-1001, -1000, 1000, 1001}) {
        f.plot.appeal = value;
        check((defaults.TestPlot(f.p) == GameEffects::RequirementState::Met) == (value >= -1000 && value <= 1000),
              "default minimum and maximum");
    }
}
} // namespace

int main() {
    try {
        lifecycle();
        loaded_buildings();
        find_closest_city_plot();
        edit_closest_city_plot();
        loaded_citizens();
        loaded_player();
        growth();
        adjacent();
        governor();
        calculation();
        cache();
        propagation();
        bindings();
        completion();
        requirement();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
