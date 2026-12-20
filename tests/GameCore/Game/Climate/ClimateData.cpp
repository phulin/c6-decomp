#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "PlotRows.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/DroughtID.hpp"
#include "GameCore/Exports/GameClimateManager.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"

#include <algorithm>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

void storm_ids();

namespace {
using StormIDs = std::vector<GameCore::StormID>;

using namespace Simulation;
using namespace Simulation::Weather;
namespace re = Simulation::RandomEvents;
using Plots = std::vector<Id>;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture {
    Simulation::Map::LiveCityMap grid{5, 5, false, false};
    GameCore::AI::ValueManager defs{};
    GameCore::Map::Improvement::Yields map{grid, defs};
    ResourceClimate resources{};
    GameCore::Map::Terrain::Manager coast{&grid};
    GameCore::Game::Climate::Manager atmosphere{resources, &map};
    re::Manager events{atmosphere};
    Simulation::Weather::Context w{events};
    World::RandomEvents world{};
    GameCore::Random rng{};
    std::vector<std::pair<Id, Notice>> sent{};
    std::vector<Hash> reported{};

    Fixture() {
        atmosphere.BindTerrain(coast);
        defs.yields = {{1}, {2}, {3}};
        defs.features = PlotRows::features({{1}, {2}});
        for (auto& tile : map.plots) tile.terrain = 0;
        events.weather = &w;
        events.alive_players = {2, 4};
        events.definitions = {
            {.type=0, .effect_operator=re::storm, .severity=2, .duration=3, .hexes=3,
             .spacing=6, .movement=1, .terrains={0}},
            {.type=1, .effect_operator=re::drought, .duration=3, .hexes=3, .spacing=4, .terrains={0}},
            {.type=2, .effect_operator=re::one_off, .duration=2, .hexes=1}
        };
        w.effects.notify = [&](Id player, const Notice& message) { sent.emplace_back(player, message); };
        w.effects.report = [&](Hash hash, Id, Id, Id, std::span<const Id>) { reported.push_back(hash); };
    }
};

void weather_records() {
    GameCore::Game::Climate::Storm storm;
    check(storm.type == -1 && storm.start_turn == 0 && storm.severity == -1 && storm.active &&
          storm.endpoints.empty() && storm.affected.empty() && storm.name.empty(), "storm defaults");
    storm = {2, 4, 6, 8, 5, 1, {6, 8}, {5, 6}, "Gale", false};
    GameCore::Game::Climate::Storm second{storm};
    second.endpoints[1] = 9;
    second.affected[0] = 4;
    second.name[0] = 'D';
    check(storm.endpoints[1] == 8 && storm.affected[0] == 5 && storm.name == "Gale",
          "storm copy retains separate path, hits and name");
    GameCore::Game::Climate::Storm moved{std::move(second)};
    check(moved.type == 2 && moved.start_turn == 4 && moved.start_plot == 6 &&
          moved.current_plot == 8 && moved.direction == 5 && !moved.active && moved.severity == 1 &&
          moved.endpoints == Plots{6, 9} && moved.affected == Plots{4, 6} && moved.name == "Dale",
          "storm move retains direction and history");

    GameCore::Game::Climate::Drought drought;
    check(drought.type == -1 && drought.start_turn == 0 && drought.severity == -1 &&
          drought.active && drought.plots.empty() && drought.name.empty(), "drought defaults");
    drought = {3, 2, 7, 12, 8, 4, {7, 8}, "Delta", false, 5};
    GameCore::Game::Climate::Drought dry{drought};
    dry.plots[1] = 9;
    dry.name.clear();
    check(drought.plots[1] == 8 && drought.name == "Delta", "independent drought copy");
    GameCore::Game::Climate::Drought last{std::move(dry)};
    check(last.type == 3 && last.start_turn == 2 && last.start_plot == 7 && last.end_turn == 12 &&
          last.current_plot == 8 && last.severity == 4 && !last.active && last.plots == Plots{7, 9} &&
          last.name.empty() && last.yield_index == 5, "drought move retains duration and projection");

    GameCore::Game::Climate::OneOff event;
    check(event.type == -1 && event.start_turn == 0 && event.severity == -1 &&
          event.plots.empty() && event.name.empty(), "one-off defaults");
    event = {9, 5, 6, 3, {6, 6, 4}, "Fire"};
    GameCore::Game::Climate::OneOff copy{event};
    copy.plots.pop_back();
    copy.name[0] = 'W';
    check(event.plots.size() == 3 && event.name == "Fire", "independent one-off copy");
    GameCore::Game::Climate::OneOff final_event{std::move(copy)};
    check(final_event.type == 9 && final_event.start_turn == 5 && final_event.start_plot == 6 &&
          final_event.severity == 3 && final_event.plots == Plots{6, 6} && final_event.name == "Wire",
          "one-off move preserves duplicates");

    check(&(second = storm) == &second && &(moved = std::move(second)) == &moved &&
          moved.endpoints == storm.endpoints && moved.affected == storm.affected &&
          moved.direction == 5 && moved.name == "Gale" && !moved.active, "assign storm paths and state");
    moved.endpoints.clear();
    moved.affected.clear();
    check(storm.endpoints.size() == 2 && storm.affected.size() == 2, "assigned storm owns both paths");
    check(&(dry = drought) == &dry && &(last = std::move(dry)) == &last &&
          last.plots == drought.plots && last.name == "Delta" && last.end_turn == 12 &&
          last.yield_index == 5 && !last.active, "assign drought duration, plots and yield projection");
    event.name.assign(80, 'X');
    check(&(copy = event) == &copy && &(final_event = std::move(copy)) == &final_event &&
          final_event.GetName() == final_event.name.c_str() && final_event.name == event.name &&
          final_event.GetName() != event.GetName() && final_event.plots == event.plots,
          "assigned one-off borrows its own name and keeps duplicate plots");
    check(copy.name == event.name && copy.plots == event.plots && copy.name.data() != final_event.name.data(),
          "one-off rvalue assignment copies both members and preserves the source");
}

void edit_history() {
    Fixture f;
    auto& c = f.atmosphere;
    auto& w = f.w;
    const auto calls = f.rng.GetCallCount();
    check(!c.m_kValues.EditStormByID(0) && !c.m_kValues.EditDroughtByID(0) && !c.m_kValues.EditOneOffByID(0),
          "empty histories have no editable sites");
    w.storms = {{0, 1, 3, 3, 0, 1}, {0, 2, 7, 7, 1, 2}};
    w.droughts = {{1, 2, 8, 10, 8, 2}};
    w.one_offs = {{2, 4, 5, 0}};
    w.active_storms = {0};
    check(c.m_kValues.EditStormByID(1) == w.GetStormByID(1) && c.m_kValues.EditDroughtByID(0) == w.GetDroughtByID(0) &&
          c.m_kValues.EditOneOffByID(0) == w.GetOneOffByID(0), "edit addresses full histories without active filter");
    c.m_kValues.EditStormByID(1)->current_plot = 5;
    c.m_kValues.EditDroughtByID(0)->end_turn = 6;
    c.m_kValues.EditOneOffByID(0)->plots = {7};
    check(w.storms[1].current_plot == 5 && w.droughts[0].end_turn == 6 && w.one_offs[0].plots == Plots{7},
          "weather observes climate edits");
    for (Id id : {-1, std::numeric_limits<Id>::min(), 2})
        check(!c.m_kValues.EditStormByID(id) && !c.m_kValues.EditDroughtByID(id) && !c.m_kValues.EditOneOffByID(id),
              "out-of-range history edits rejected");
    check(!c.m_kValues.EditDroughtByID(1) && !c.m_kValues.EditOneOffByID(1) && w.active_storms == StormIDs{0} &&
          w.active_droughts.empty() && w.active_one_offs.empty() && calls == f.rng.GetCallCount(),
          "no active list or RNG changes");
    c.Reset();
    check(w.storms.empty() && w.droughts.empty() && w.one_offs.empty() && w.active_storms.empty(),
          "climate owns histories before binding weather services");
}

void climate_queries() {
    Fixture f;
    auto& w = f.w;
    auto& c = f.atmosphere;
    c.Initialize(&w);
    const auto& model = c.GetDroughtModel();
    using GameCore::Exports::GameClimateManager;
    const GameClimateManager live{&c}, cached{c}, empty{nullptr};
    constexpr auto type = static_cast<GameCore::RandomEventTypes>(1);
    constexpr auto severity = static_cast<GameCore::RandomEventSeverityTypes>(2);
    check(!empty.GetTotalForestedTiles() && !empty.GetCumulativeDeforestationPoints() &&
          !empty.GetNumDroughts() && !empty.GetNumDroughts(type, severity) &&
          !empty.GetNumActiveDroughts() && !empty.GetNumActiveDroughts(type, severity),
          "null climate export defaults");
    w.storms = {{0, 1, 3, 3, 0, 1}, {0, 2, 7, 7, 1, 2}};
    w.droughts = {{1, 1, 2, 5, 2, 2, {2, 2, 5, 6}}, {1, 2, 7, 8, 7, 2, {5}},
                  {1, 3, 8, 9, 8, 3}};
    w.one_offs = {{2, 1, 7, 1, {7, 5, 8}}, {2, 2, 8, 2}};
    w.active_storms = {1, GameCore::StormID{}};
    w.active_droughts = {2, 9, 0};
    check(c.m_kValues.EditStormByIndex(0) == &w.storms[0] && c.m_kValues.EditActiveStormByIndex(0) == &w.storms[1] &&
          c.m_kValues.EditDroughtByIndex(1) == &w.droughts[1] && c.m_kValues.EditActiveDroughtByIndex(2) == &w.droughts[0] &&
          !c.m_kValues.EditActiveStormByIndex(1) && !c.m_kValues.EditActiveDroughtByIndex(1),
          "active positions resolve through IDs, history positions are direct");
    for (Id bad : {-1, std::numeric_limits<Id>::min(), 3}) {
        check(!c.m_kValues.EditStormByIndex(bad) && !c.m_kValues.EditActiveStormByIndex(bad) &&
              !c.m_kValues.EditDroughtByIndex(bad) && !c.m_kValues.EditActiveDroughtByIndex(bad),
              "invalid history and list positions");
    }
    c.m_kValues.EditActiveStormByIndex(0)->current_plot = 9;
    c.m_kValues.EditDroughtByIndex(1)->active = false;
    c.EditValues().forested_tiles = 17;
    c.EditValues().cumulative_points = -4;
    check(w.GetStormByID(1)->current_plot == 9 && model.GetNumDroughts() == 3 &&
          model.GetNumDroughts(1, 2) == 2 && model.GetNumActiveDroughts(1, 2) == 1 &&
          !model.GetNumActiveDroughts(1, -1), "edits reach live counts");
    for (auto* api : {&live, &cached}) {
        check(api->GetTotalForestedTiles() == 17 && api->GetCumulativeDeforestationPoints() == -4 &&
              api->GetNumDroughts() == 3 && api->GetNumDroughts(type, severity) == 2 &&
              api->GetNumActiveDroughts() == 3 && api->GetNumActiveDroughts(type, severity) == 1,
              "export resolves borrowed atmosphere and drought models");
    }
    Plots visits;
    w.effects.revealed = [&](Id player, Id plot) {
        visits.push_back(plot);
        return player == 4 && plot == 5;
    };
    check(!w.IsDroughtRevealed(-1, 4) && !w.IsDroughtRevealed(1, 4) &&
          !w.IsDroughtRevealed(2, 4) && !w.IsOneOffRevealed(2, 4) &&
          !w.IsOneOffRevealed(1, 4) && visits.empty(), "no visibility reads for invalid or empty sites");
    check(w.IsDroughtRevealed(0, 4) && visits == Plots{2, 2, 5}, "drought reveal stops at first hit");
    visits.clear();
    check(w.IsOneOffRevealed(0, 4) && visits == Plots{7, 5}, "expired one-off still queries history");
    visits.clear();
    check(!w.IsOneOffRevealed(w.one_offs.front(), 2) && visits == Plots{7, 5, 8},
          "different player sees no footprint");
    PossibleEvent event{2};
    f.events.definitions[2].features = {1};
    check(w.IsFeatureValid(event, 1) && !w.IsFeatureValid(event, 0), "possible event feature join");
    event.type = 99;
    check(!w.IsFeatureValid(event, 1) && !f.rng.calls, "missing feature join and no RNG");
}

void rebuild() {
    Fixture f;
    auto& w = f.w;
    auto& c = f.atmosphere;
    w.active_storms = {1};
    w.storms.push_back({0, 0, 1, 1, 1, 1});
    c.Initialize(&w);
    check(c.weather == &w && w.storms.empty() && w.active_storms.empty(),
          "initialization binds and clears weather");
    const auto& storms = c.GetStormModel();
    const auto& droughts = c.GetDroughtModel();
    check(!storms.HaveActiveStorm() && !droughts.HaveActiveDrought() &&
          w.GetFirstActiveStorm() == GameCore::StormID{} && w.GetFirstActiveDrought() == -1,
          "empty model and component ID sentinels");
    w.storms = {{0, 1, 12, 12, 0, 1}, {0, 1, 1, 1, 0, 1}, {0, 2, 4, 4, 0, 2}};
    w.storms[1].active = false;
    w.droughts = {{1, 1, 1, 2, 1, 1, {1}}, {1, 2, 4, 7, 4, 2, {4}}};
    w.droughts[0].active = false;
    w.one_offs = {{2, 4, 1, 1}, {2, 5, 1, 1}, {99, 6, 1, 1}, {2, 6, 1, 1}};
    w.active_storms = {9};
    w.active_droughts = w.active_one_offs = {9};
    f.resources.definitions[1] = {4, 500};
    f.resources.ConsumeResource(2, 1, 3, 0, true);
    f.resources.co2_by_usage.fill(99);
    c.EditValues().last_co2[0] = 2;
    c.InitializeLists(5);
    check(w.active_storms == StormIDs{0, 2} && w.active_droughts == Plots{1} &&
          w.active_one_offs == Plots{1, 3}, "ordered active IDs, strict one-off cutoff and missing row");
    check(f.resources.co2_by_usage == std::array<int, 4>{} && !f.resources.consumed.empty() &&
          c.EditValues().last_co2[0] == 2, "rebuild clears usage alone");
    check(storms.HaveActiveStorm() && droughts.HaveActiveDrought() &&
          droughts.GetActiveDroughtTypeAtPlot(4) == 1 &&
          f.map.climate.GetActiveDroughtTypeAtPlot(4) == 1 &&
          f.map.climate.GetActiveDroughtTypeAtPlot(1) == -1, "rebuild refreshes yield projection");
    w.CheckForEndingDroughts(7);
    check(!droughts.HaveActiveDrought() && f.map.climate.GetActiveDroughtTypeAtPlot(4) == -1,
          "rebuilt yield index supports expiry");
    auto& data = c.EditValues();
    data.InitializeLists(&w, 6);
    check(w.active_one_offs == Plots{3} && w.active_droughts.empty(),
          "list-only initialization uses the supplied current turn");
    w.pending.push_back({1, 2});
    c.Reset();
    check(c.weather == &w && !storms.HaveActiveStorm() && !droughts.HaveActiveDrought() &&
          w.storms.empty() && w.droughts.empty() && w.one_offs.empty() && w.active_one_offs.empty() &&
          w.pending.size() == 1 && f.map.climate.droughts.empty() && f.resources.consumed.empty() &&
          !c.EditValues().last_co2[0] && !f.rng.calls, "reset retains bindings and pending notices");
}

void weather_queries() {
    Fixture f;
    auto& w = f.w;
    f.atmosphere.Initialize(&w);
    const auto& storms = f.atmosphere.GetStormModel();
    const auto& droughts = f.atmosphere.GetDroughtModel();
    w.effects.revealed = [](Id player, Id plot) { return player == 4 && plot == 12; };
    check(w.IsTerrainValid(PossibleEvent{0}, 0) && !w.IsTerrainValid(PossibleEvent{0}, 1),
          "possible event forwards type");
    w.storms = {{0, 1, 12, 12, 0, 3, {12}, {6}}, {0, 1, 12, 12, 0, 3}, {5, 3, 12, 12, 0, 1}};
    w.storms[1].active = false;
    w.active_storms = {99, 1, 2, 0};
    check(w.GetStormByID(0) == &w.storms[0] && !w.GetStormByID(-1) &&
          storms.GetStormByID(1) == &w.storms[1] && !storms.GetStormByID(3) &&
          w.GetStormByIndex(1) == &w.storms[1] && !w.GetStormByIndex(-1) &&
          w.GetActiveStormByIndex(2) == &w.storms[2] && !w.GetActiveStormByIndex(0) &&
          !w.GetActiveStormByIndex(4), "storm ID and active index are distinct");
    const auto type = GameCore::RandomEventTypes(0);
    const auto severity = GameCore::RandomEventSeverityTypes(3);
    check(storms.GetNumStorms(type, severity) == 2 && storms.GetNumActiveStorms(type, severity) == 2 &&
          storms.GetNextActiveStorm(1) == GameCore::StormID{2} &&
          storms.GetNextActiveStorm(8) == GameCore::StormID{}, "virtual storm base reads shared history and IDs");
    check(w.GetNumStorms() == 3 && w.GetNumStorms(0, 3) == 2 && !w.GetNumStorms(-1, -1) &&
          w.GetNumActiveStorms() == 4 && w.GetNumActiveStorms(0, 3) == 2 &&
          !w.GetNumActiveStorms(5, 3), "storm counts use exact type and severity and listed IDs");
    check(w.GetFirstActiveStorm() == GameCore::StormID{99} && w.GetNextActiveStorm(1) == GameCore::StormID{2} &&
          w.GetNextActiveStorm(0) == GameCore::StormID{} && w.GetNextActiveStorm(8) == GameCore::StormID{}, "ordered storm iterator");
    check(w.GetActiveStormAtPlot(12) == &w.storms[2] && w.GetActiveStormIDAtPlot(12) == 2 &&
          w.GetActiveStormTypeAtPlot(12) == 5 && storms.GetActiveStormAtPlot(17) == &w.storms[0] &&
          !storms.GetActiveStormAtPlot(3) && w.GetActiveStormIDAtPlot(3) == -1 &&
          w.GetActiveStormTypeAtPlot(3) == -1, "storm footprint order and missing matches");
    Plots out{99};
    check(w.GetStormPlots(0, out) == 3 && out == Plots{12, 17, 16} &&
          storms.GetStormPlots(w.storms[0]) == out && !w.GetStormPlots(9, out) && out.empty(),
          "storm footprint by ID clears on failure");
    check(storms.IsStormRevealed(w.storms[0], 4) && !storms.IsStormRevealed(w.storms[0], 3) &&
          storms.GetPreviousStormDistanceFromPlot(12) == 0 && storms.HasHexSufferedStorm(6) &&
          !storms.HasHexSufferedStorm(17), "storm model reads live visibility, endpoints and hits");

    w.droughts = {{1, 1, 12, 7, 11, 2, {12}}, {1, 1, 12, 7, 11, 2, {5, 12}},
                  {6, 3, 12, 9, 12, 1, {12, 4}}};
    w.droughts[1].active = false;
    w.active_droughts = {9, 1, 2, 0};
    const GameCore::DroughtID drought{1};
    const GameCore::DroughtID copy{drought};
    GameCore::Game::Climate::PlotIndexVector footprint{99};
    check(copy.GetID() == 1 && copy.GetOwner() == GameCore::PlayerTypes(-1) && copy.GetType() == GameCore::Player::ComponentID::GAME_DROUGHT &&
          droughts.GetDroughtPlots(copy, footprint) == 2 && footprint[0] == 5 && footprint[1] == 12 &&
          droughts.GetDroughtPlots(GameCore::DroughtID{UINT32_MAX}, footprint) == 0 && footprint.empty(),
          "typed drought lookup uses full history and clears output on a missing ID");
    check(w.GetDroughtByID(2) == &w.droughts[2] && !w.GetDroughtByID(-1) &&
          droughts.GetDroughtByID(1) == &w.droughts[1] && !droughts.GetDroughtByID(3) &&
          w.GetDroughtByIndex(1) == &w.droughts[1] && !w.GetDroughtByIndex(3) &&
          w.GetActiveDroughtByIndex(2) == &w.droughts[2] && !w.GetActiveDroughtByIndex(0) &&
          !w.GetActiveDroughtByIndex(-1), "drought ID and active index");
    check(w.GetNumDroughts() == 3 && w.GetNumDroughts(1, 2) == 2 && !w.GetNumDroughts(-1, -1) &&
          w.GetNumActiveDroughts() == 4 && w.GetNumActiveDroughts(1, 2) == 2 &&
          !w.GetNumActiveDroughts(6, 2), "drought counts include stale IDs only in unfiltered size");
    check(w.GetFirstActiveDrought() == 9 && w.GetNextActiveDrought(1) == 2 &&
          w.GetNextActiveDrought(0) == -1 && w.GetNextActiveDrought(8) == -1, "ordered drought iterator");
    check(w.droughts[0].IsActive() && w.droughts[0].GetCurrentPlot() == 11 &&
          w.droughts[0].GetEndTurn() == 7 && w.IsDroughtActive(0) && !w.IsDroughtActive(1) &&
          !w.IsDroughtActive(9), "drought component state");
    check(w.GetActiveDroughtAtPlot(12) == &w.droughts[2] && w.GetActiveDroughtIDAtPlot(12) == 2 &&
          w.GetActiveDroughtTypeAtPlot(12) == 6 && droughts.GetActiveDroughtTypeAtPlot(12) == 6 &&
          !w.GetActiveDroughtAtPlot(5) && w.GetActiveDroughtIDAtPlot(5) == -1 &&
          w.GetActiveDroughtTypeAtPlot(5) == -1, "drought type and ID skip inactive and missing sites");
    check(w.GetDroughtPlots(w.droughts[1], out) == 2 && out == Plots{5, 12} &&
          w.GetDroughtPlots(2, out) == 2 && out == Plots{12, 4} &&
          !w.GetDroughtPlots(-1, out) && out.empty(), "stored drought plots survive inactivity");
    check(droughts.IsDroughtRevealed(w.droughts[0], 4) &&
          !droughts.IsDroughtRevealed(w.droughts[1], 4) &&
          droughts.GetPreviousDroughtDistanceFromPlot(12) == 0, "drought model visibility and distance");

    w.one_offs = {{2, 1, 12, 3, {12, 11, 12}}};
    const auto& site = w.one_offs[0];
    check(site.GetType() == 2 && &site.GetPlots() == &site.plots && w.GetOneOffByID(0) == &site &&
          w.GetOneOffByIndex(0) == &site && !w.GetOneOffByID(-1) && !w.GetOneOffByIndex(1),
          "one-off references");
    check(w.GetOneOffPlots(site, out) == 3 && out == site.plots &&
          w.GetOneOffPlots(0, out) == 3 && out == site.plots && !w.GetOneOffPlots(1, out) &&
          out.empty() && !f.rng.calls, "one-off plots keep duplicates, failed ID clears output");
}

void tile_visitors() {
    Fixture f;
    auto& w = f.w;
    const StormCandidate storm{w, 0};
    const DroughtCandidate drought{w, 1};
    const OneOffCandidate one_off{w, 2};
    const GameCore::Game::Climate::Drought dry{1, 0, 1, 3, 1, 0};
    const GameCore::Game::Climate::OneOff fire{2, 0, 1, 1};
    const DroughtFootprint dry_tiles{w, dry};
    const OneOffFootprint fire_tiles{w, fire};
    check(storm(1) && drought(1) && one_off(1) && dry_tiles(1) && fire_tiles(1),
          "candidate predicates accept ordinary terrain");
    f.map.plots[1].river = true;
    f.map.plots[1].impassable = true;
    check(storm(1) && !drought(1) && !one_off(1) && !dry_tiles(1) && !fire_tiles(1),
          "river and passability checks by operator");
    f.map.plots[1].terrain = 4;
    check(!storm(1), "storm terrain filter");
    Plots calls, plots;
    std::vector<bool> eligible;
    const std::function<bool(Id)> valid = [&](Id plot) {
        calls.push_back(plot);
        return plot == 1;
    };
    const InnerDisk disk{eligible, plots, valid};
    disk(f.grid.GetPlot(0));
    disk(f.grid.GetPlot(1));
    check(calls == Plots{0, 1} && eligible == std::vector<bool>{false, true} && plots == Plots{1},
          "inner disk stores only accepted indices");
    const OuterRing ring{eligible, plots, valid};
    ring(f.grid.GetPlot(2));
    ring(f.grid.GetPlot(1));
    check(calls == Plots{0, 1, 2, 1} && eligible == std::vector<bool>{false, true, false, true} &&
          plots == Plots{1, 2, 1}, "ring keeps all indices and one result per call");
}

void footprints() {
    Fixture f;
    auto& w = f.w;
    Plots plots{35};
    const auto all = [](Id) { return true; };
    check(!w.FindRequiredTilesAroundPlot(12, 0, all, plots) && plots.empty(), "empty count");
    check(w.FindRequiredTilesAroundPlot(12, 1, all, plots) && plots == Plots{12}, "just center");
    check(!w.FindRequiredTilesAroundPlot(0, 2, all, plots) && plots.empty(), "clipped outer ring");
    check(w.FindRequiredTilesAroundPlot(12, 3, all, plots) && plots == Plots{12, 17, 16},
          "first clockwise run");
    check(w.FindRequiredTilesAroundPlot(12, 7, all, plots) &&
          plots == Plots{12, 17, 11, 7, 6, 13, 16}, "complete inner disk order");
    check(w.FindRequiredTilesAroundPlot(12, 19, all, plots) && plots.size() == 19, "second disk");
    check(!w.FindRequiredTilesAroundPlot(12, 8, [](Id p){ return p != 6; }, plots) &&
          plots.empty(), "hole in inner disk");
    check(!w.FindRequiredTilesAroundPlot(12, 3, [](Id p) { return p == 12 || p == 17 || p == 13; },
          plots) && plots.empty(), "wrap branch compares size including center");
    check(w.FindRequiredTilesAroundPlot(12, 5, [](Id p) { return p != 11 && p != 6; }, plots)
          && plots == Plots{12, 7, 13, 17}, "wrap appends only first prefix tile");

    GameCore::Game::Climate::Storm site{0, 1, 12, 12, 2, 1};
    check(site.GetTurnEndPlot() == -1 && w.GetStormPlots(site) == Plots{12, 17, 16},
          "three-hex footprint independent of wind");
    f.events.definitions[0].hexes = 7;
    check(w.GetStormPlots(site) == Plots{12, 17, 13, 7, 6, 11, 16}, "all adjacent storm tiles");
    f.events.definitions[0].hexes = 19;
    const auto large = w.GetStormPlots(site);
    check(large.size() == 20 && std::ranges::count(large, 12) == 2, "axial revisit");
    site.active = false;
    check(w.GetStormPlots(site).empty(), "inactive footprint");
}

void selection() {
    Fixture f;
    auto& w = f.w;
    auto& rows = f.events.definitions;
    check(!w.IsTerrainValid(19, 1) && w.IsTerrainValid(0, 0) && !w.IsTerrainValid(0, 1) &&
          w.IsTerrainValid(2, 1), "terrain join");
    rows[2].features = {-1, 1};
    check(w.IsFeatureValid(2, 1) && !w.IsFeatureValid(2, -1) && !w.IsFeatureValid(9, 1),
          "unresolved feature join");
    auto& tile = f.map.plots[12];
    tile.feature = 1;
    check(!w.IsValidDroughtTile(1, 12) && w.IsValidOneOffTile(2, 12), "feature filter");
    rows[2].avoid_territory = true;
    tile.owner = 3;
    check(!w.IsValidOneOffTile(2, 12), "avoid territory");
    rows[2].avoid_territory = false;
    rows[2].target_cities = true;
    check(!w.IsValidOneOffTile(2, 12), "target city required");
    f.defs.districts = {{PlotYield::city_center}};
    PlotYield::DistrictState district{0};
    tile.district = &district;
    check(w.IsValidOneOffTile(2, 12) && w.ScoreOneOffPlot(2, 12, 1) == 1 &&
          w.ChooseOneOffStartPlot(2, f.rng) == 12 && f.rng.calls == 1, "single city draw");
    tile.impassable = true;
    check(w.ChooseOneOffStartPlot(2, f.rng) == -1 && f.rng.calls == 1, "no target");
    rows[2].global = true;
    const GameCore::Game::Climate::OneOff site{2, 1, -1, 1};
    check(w.ChooseOneOffStartPlot(2, f.rng) == 0 && f.rng.calls == 1 &&
          w.ComputeOneOffPlots(site, -1).size() == 25, "global skips selection");
    tile.feature = -1;
    tile.river = true;
    check(!w.IsValidDroughtTile(1, 12), "river");
    tile.river = false;
    w.coastal_land.insert(12);
    check(!w.IsValidDroughtTile(1, 12), "coast");
    w.coastal_land.clear();
    check(w.IsValidDroughtTile(1, 12) && w.ScoreDroughtPlot(1, 12, 3, 4) == 5 &&
          w.ScoreStormPlot(0, 12, 1, 6) == 7, "drought ignores passability");
    check(w.ChooseDroughtStartPlot(1, f.rng) == 17 && f.rng.seed == 0xd3dc167e, "interior scan");
    rows[0].hexes = 1;
    check(w.ChooseStormStartPlot(0, f.rng) == -1 && f.rng.calls == 2, "storm requires zero tiles");
    rows[0].hexes = 3;
    w.storms.push_back({0, 1, 10, 12, 3, 1, {10, 12}, {6, 12}});
    w.droughts.push_back({1, 1, 7, 4, 7, 1, {7, 13}});
    check(w.GetPreviousStormDistanceFromPlot(12) == 0 &&
          w.GetPreviousDroughtDistanceFromPlot(12) == 1 &&
          w.ScoreStormPlot(0, 12, 1, 6) == 1 && w.ScoreDroughtPlot(1, 13, 1, 4) == 1,
          "spacing uses turn end");
    check(w.ChooseStormStartPlot(0, f.rng) == 16 && f.rng.seed == 0xa70427df,
          "positive scores are sampled uniformly");
    check(w.HasHexSufferedStorm(12) && !w.IsValidDroughtTile(1, 12), "storm excludes drought");
}

void winds_and_names() {
    Fixture f;
    auto& w = f.w;
    check(w.GetPlotLatitude(12) == -18 && w.GetPlotLatitude(21) == 54, "latitude");
    w.vertical_wrap_only = true;
    check(w.GetPlotLatitude(21) == -54, "vertical cylinder");
    w.vertical_wrap_only = false;
    w.winds = {{0, -17, 90, 80}, {1, -18, -18, 1}, {4, -90, -18, 3}};
    check(w.GetStormDirection(12, f.rng) == 1 && w.GetStormDirection(12, f.rng) == 4,
          "latitude inclusive, ordered weighted selection");
    w.winds = {{1, -90, 90, 1}};
    f.map.plots[13].terrain = 1;
    Id moves = 1;
    check(w.GetNextStormPlot(0, 12, moves, f.rng) == -1 && moves == 1, "invalid costs two");
    moves = 2;
    check(w.GetNextStormPlot(0, 12, moves, f.rng) == 13 && moves == 0 &&
          w.GetNextStormPlot(0, 13, moves, f.rng) == -1 && f.rng.calls == 5,
          "candidate drawn even when exhausted");
    check(w.GetNextStormPlot(0, 14, moves, f.rng) == -1 && f.rng.calls == 5, "no neighbor");
    check(w.GetStormNearestPlayer(12) == -1 && w.GetStormName(12, f.rng).empty(), "no major");
    w.continent_names[12] = "West";
    check(w.GetDroughtName(12) == "West", "continent fallback");
    w.alive_majors = {4, 2};
    w.starts = {{4, 11}, {2, 13}};
    check(w.GetStormNearestPlayer(12) == 4, "start tie");
    f.map.cities = {{{2, 1}, 11}, {{4, 2}, 13}};
    w.city_names = {{11, "North"}, {13, "East"}};
    check(w.GetStormNearestPlayer(12) == 4 && w.GetDroughtName(12) == "North" &&
          w.GetOneOffName(12) == "North", "major vs all player tie");
    f.map.plots[12].owner = 2;
    w.effects.citizen_name = [&](Id player, GameCore::Random& rng) {
        check(&rng == &f.rng && player == 2, "owner and shared gameplay");
        rng.Get(1);
        return "Storm";
    };
    check(w.GetStormName(12, f.rng) == "Storm" && f.rng.calls == 6, "name selection");
}

void yield_drops() {
    Fixture f;
    auto& m = f.events;
    auto& values = f.map.features;
    values.fallback = {1, 0, -1};
    values.changes[12] = {3, 0, -1};
    check(!m.ComputePlotYieldDrop(-1, 0, 100, f.rng) &&
          !m.ComputePlotYieldDrop(12, 0, 0, f.rng) &&
          !m.ComputePlotYieldDrop(12, 2, 60, f.rng) && f.rng.calls == 0, "rejected drop");
    check(m.ComputePlotYieldDrop(12, 0, 50, f.rng) == 2 &&
          m.ComputePlotYieldDrop(12, 0, 50, f.rng) == 1, "stochastic rounding");
    m.effects.visible = [](Id) { return true; };
    std::vector<Id> reported;
    m.effects.report_yield = [&](Id plot, Id yield, Id delta) {
        reported.push_back(values.GetPlotYield(plot, yield));
        reported.push_back(delta);
    };
    m.RemovePlotYield(13, 0, 2);
    check(values.GetPlotYield(13, 0) == -1 && values.fallback[0] == 1, "sparse copy");
    check(m.DropAllYields(12, 120, f.rng) == 3 && f.rng.calls == 3 &&
          f.rng.seed == 0xa70427df && values.GetPlotYield(12, 0) == 0 &&
          values.GetPlotYield(12, 2) == -1 && reported == Plots{1, -2, 3, -3},
          "clamped chance still rolls and reports before subtraction");
}

void storm_effects() {
    Fixture f;
    auto& w = f.w;
    auto& row = f.events.definitions[0];
    row.damage = {{1, 0, 0, 1, 1, 100}, {2, 100, 0, 2}, {3, 100, 0, {}, 0}};
    row.yields = {{-1, -1, 100}, {0, -1, 200, false, 3}};
    f.map.plots[12].owner = 2;
    f.map.plots[17].terrain = 15;
    f.map.plots[16].impassable = true;
    f.coast.EditCoastalLowlands().EditList() = {{1, 12}};
    GameCore::Game::Climate::Storm site{0, 1, 12, 12, 0, 1};
    Id fertility = 2;
    Damage damage{1, 2, 3};
    f.events.effects.deal_damage = [&](Id id, Id plot, GameCore::Game::PlayerRandomDamageArray& players, GameCore::Random& rng) {
        check(id == 1 && plot == 12 && rng.calls == 1, "lowland override");
        players[2] = {1, 2, 3};
        players[19].tiles = 300;
    };
    Id signals = 0;
    f.events.effects.damage_signal = [&](Id type, const GameCore::Game::PlayerRandomDamageArray& players) {
        if (!signals++) check(type == 0 && players.at(2).fertility == 1, "owner fertility signal");
    };
    w.ApplyStormEffects(site, 50, 2, damage, fertility, f.rng);
    check(damage.tiles == 2 && damage.population == 4 && damage.units == 6 && fertility == 3 &&
          f.rng.calls == 4 && site.affected == Plots{12, 17, 16} &&
          f.map.features.GetPlotYield(12, 0) == 3, "damage window, land yields and roster sum");
    w.ApplyStormEffects(site, 100, 2, damage, fertility, f.rng);
    check(signals == 2 && f.rng.calls == 4, "no duplicate draws");
    row.damage.clear();
    f.atmosphere.EditValues().halt_storm_fertility = true;
    f.atmosphere.EditValues().fertility_removal_chance = 100;
    site.affected.clear();
    w.ApplyStormEffects(site, 100, 3, damage, fertility, f.rng);
    check(fertility == 0 && f.rng.calls == 5 && !f.map.features.GetPlotYield(12, 0), "loss branch");
}

void storms() {
    Fixture f;
    auto& w = f.w;
    w.winds = {{1, -90, 90, 10}};
    auto& row = f.events.definitions[0];
    row.hexes = 1;
    row.yields = {{0, -1, 100}};
    f.events.ApplyEvent(f.world, {0}, 4, f.rng);
    check(f.events.history.front().start_plot == -1 && f.events.history.front().end_turn == 7 &&
          !w.HaveActiveStorm() && f.rng.calls == 0, "rejected start still enters history");
    w.alive_majors = {4, 2};
    w.effects.revealed = [](Id player, Id p) { return player == 4 && p >= 11; };
    f.events.ApplyEvent(f.world, {.type=0, .plot=11}, 4, f.rng);
    check(w.HaveActiveStorm() && w.active_storms == StormIDs{0} && w.storms.front().affected.empty() &&
          f.events.history[1].direction == 1 && f.events.history[1].fertility_added == 1 &&
          f.rng.calls == 2 && f.sent.at(0).second.notification == 0xe90d955a,
          "trigger edits temporary and fills history");
    auto& site = w.storms.front();
    check(w.GetActiveStormAtPlot(11) == &site && !w.GetActiveStormAtPlot(12) &&
          w.IsStormRevealed(site, 4) && !w.IsStormRevealed(site, 2), "visibility");
    w.SendNotification(site, 5, {1, 2, 3}, -2);
    check(f.sent.size() == 2 && f.sent.back().second.notification == 0x64ef5109 &&
          f.sent.back().second.fertility == -2, "continuing storm notice");
    f.events.history.push_back(f.events.history[1]);
    site.direction = 4;
    w.MoveActiveStorms(5, f.rng);
    check(site.current_plot == 12 && site.direction == 1 && site.affected == Plots{12} &&
          f.events.history[1].current_plot == 12 && f.events.history[2].current_plot == 11 &&
          f.events.history[1].fertility_added == 2 && f.rng.calls == 6, "first matching history");
    w.MoveActiveStorms(6, f.rng);
    check(!site.active && !w.HaveActiveStorm() && w.HasHexSufferedStorm(13) &&
          site.endpoints == Plots{11, 12, 13} && f.sent.back().second.notification == 0x2e409db0 &&
          f.reported == std::vector<Hash>{0x13b135e4, 0xe869c8ff, 0x21e62149, 0x21e62149, 0xfee911d7} &&
          f.rng.calls == 10 && f.rng.seed == 0x20da7756 && f.events.history[1].fertility_added == 2 &&
          f.events.history[1].end_turn == 7, "half strength last move, original end turn preserved");
    w.active_storms = {0, 1};
    w.SetStormInactive(0);
    w.SetStormInactive(1);
    check(w.active_storms.empty(), "stale storm IDs also leave the active list");
}

void storm_iteration() {
    Fixture f;
    auto& w = f.w;
    f.atmosphere.Initialize(&w);
    const auto& model = f.atmosphere.GetStormModel();
    w.winds = {{1, -90, 90, 10}};
    auto& row = f.events.definitions[0];
    row.hexes = 1;
    row.yields = {{0, 1, 100}};
    f.events.ApplyEvent(f.world, {.type=0, .plot=11}, 4, f.rng);
    f.events.ApplyEvent(f.world, {.type=0, .plot=6}, 5, f.rng);
    const auto first = model.GetFirstActiveStorm();
    const auto next = w.GetNextActiveStorm(first);
    check(first == GameCore::StormID{0} && next == GameCore::StormID{1} &&
          w.GetNextActiveStorm(next) == GameCore::StormID{} && f.rng.calls == 4,
          "storm registration and traversal preserve order and consume only trigger draws");
    w.ContinueEvents(6, f.rng);
    check(model.GetFirstActiveStorm() == next && w.active_storms == StormIDs{1} &&
          !w.storms[0].active && w.storms[0].endpoints == Plots{11, 12} &&
          w.storms[1].active && w.storms[1].endpoints == Plots{6, 7} &&
          f.events.history[0].fertility_added == 1 && f.events.history[1].fertility_added == 2 &&
          f.rng.calls == 12 && f.rng.seed == 0x69acc4c4,
          "first storm expires at half strength without skipping the second storm in the snapshot");

    auto other = next;
    other.SetOwner(GameCore::PlayerTypes(2));
    w.active_storms = {other, first, next, other};
    check(w.GetStormByID(other) == &w.storms[1] && w.GetNextActiveStorm(next) == other &&
          w.GetNextActiveStorm(other) == first, "lookup uses index while iteration matches all fields");
    w.SetStormInactive(next);
    check(w.active_storms == StormIDs{other, first, other} && !w.storms[1].active,
          "removal compares the whole component ID");
    w.SetStormInactive(other);
    check(w.active_storms == StormIDs{first, other}, "only the first match is erased");
    w.active_droughts = {8, 7, 8};
    w.active_one_offs = {8, 7, 8};
    w.SetDroughtInactive(8);
    w.SetOneOffInactive(8);
    check(w.active_droughts == Plots{7, 8} && w.active_one_offs == Plots{8, 7, 8} &&
          f.rng.calls == 12, "only one-off removal requires a valid history record");
}

void droughts() {
    Fixture f;
    auto& w = f.w;
    f.events.economic = Economic{150};
    f.events.definitions[1].damage = {{4, 100, 0, 0, 0, 0}};
    f.events.effects.deal_damage = [&](Id, Id, GameCore::Game::PlayerRandomDamageArray& players, GameCore::Random&) {
        ++players[4].tiles;
    };
    f.coast.EditCoastalLowlands().EditList() = {{1, 12}};
    f.map.features.changes[12] = {4, 0, 0};
    f.atmosphere.EditValues().fertility_removal_chance = 100;
    w.alive_majors = {2, 4};
    w.effects.revealed = [](Id p, Id plot) { return p == 2 && plot == 17; };
    GameCore::Game::Climate::Drought example{1, 7, 12, 11, 12, 1};
    check(example.GetTurnEndPlot() == -1 &&
          w.ComputeDroughtPlots(example) == Plots{12, 17, 16}, "computed drought");
    example.plots = {12};
    Damage damage;
    Id fertility = 0;
    w.ApplyDroughtEffects(example, 7, damage, fertility, f.rng);
    check(damage.tiles == 1 && fertility == -4 && f.rng.calls == 2, "no lowland override");
    f.events.ApplyEvent(f.world, {.type=1, .plot=12}, 7, f.rng);
    const auto& site = w.droughts.at(0);
    check(w.HaveActiveDrought() && site.end_turn == 11 && f.events.history.front().end_turn == 11 &&
          site.GetTurnEndPlot() == 16 && site.current_plot == 12 &&
          f.map.climate.GetActiveDroughtTypeAtPlot(17) == 1 && f.events.history[0].damage.tiles == 3 &&
          f.sent.size() == 1 && f.sent.back().second.notification == 0xaaebfd2a, "shared drought");
    check(w.IsDroughtRevealed(site, 2) && !w.IsDroughtRevealed(site, 4), "any revealed plot");
    w.SendNotification(site, 8, {}, -1);
    check(f.sent.back().second.plot == 16 && f.sent.back().second.remaining == 3, "last tile notice");
    w.CheckForEndingDroughts(10);
    check(w.HaveActiveDrought() && f.rng.calls == 5, "no recurring damage");
    w.CheckForEndingDroughts(11);
    check(!w.HaveActiveDrought() && !site.active && !w.IsDroughtRevealed(site, 2) &&
          f.sent.back().second.notification == 0x14d54449 && f.reported.back() == 0xa5168c8e &&
          f.map.climate.GetActiveDroughtTypeAtPlot(17) == -1, "expiry updates plot queries");
    f.events.ApplyEvent(f.world, {.type=1, .plot=0}, 12, f.rng);
    w.CheckForEndingDroughts(20);
    check(w.active_droughts == Plots{1} && w.droughts[1].plots.empty(), "empty target cannot expire");
    w.SetDroughtInactive(1);
    check(!w.HaveActiveDrought(), "explicit drought removal");
}

void one_offs() {
    Fixture f;
    auto& w = f.w;
    auto& row = f.events.definitions[2];
    row.yields = {{0, 1, 0, true, 3, 0}, {1, -1, 100, false, 2, 1}};
    row.damage = {{1, 0, 0, 0, {}, 100}};
    row.improvements = {-1, 3, 4};
    f.coast.EditCoastalLowlands().EditList() = {{2, 12}};
    f.events.effects.deal_damage = [&](Id, Id plot, GameCore::Game::PlayerRandomDamageArray& players, GameCore::Random&) {
        check(f.map.plots[plot].feature == 1, "feature before damage");
        ++players[4].units;
    };
    GameCore::Game::Climate::OneOff site{2, 3, 12, 0, {12}};
    check(w.ComputeOneOffPlots(site, 12) == Plots{12}, "one-off footprint");
    Damage damage;
    Id fertility = 0;
    w.ApplyOneOffEffects(site, 3, damage, fertility, f.rng);
    check(fertility == 2 && f.map.features.GetPlotYield(12, 0) == 3 &&
          f.map.plots[12].improvement == 3 && damage.units == 1 && f.rng.calls == 2,
          "yield equality, feature replacement, lowland and first placement");
    w.notices = {{2, 50, 0, 1, 1}};
    w.nonreplaceable_features = {1};
    row.yields[0].percentage = 100;
    f.events.ApplyEvent(f.world, {.type=2, .plot=12}, 3, f.rng);
    check(w.active_one_offs == Plots{0} && w.pending.at(0).fertility == 1 &&
          f.events.history[0].fertility_added == 1 && f.events.history[0].damage.units == 1 &&
          f.reported == std::vector<Hash>{0xec289c5b, 0xd109a8fc, 0xd548fc58, 0xe869c8ff},
          "stored one-off, blocked replacement and report order");
    w.DoActiveOneOffs(4, f.rng);
    check(w.pending.front().fertility == 3 && w.pending.front().damage.units == 2 &&
          f.map.features.GetPlotYield(12, 1) == 2 && f.events.history[0].fertility_added == 1,
          "continuation leaves history unchanged");
    w.DoActiveOneOffs(5, f.rng);
    check(w.active_one_offs.empty() && f.rng.calls == 6 && f.rng.seed == 0xc21f1c8a, "expiry");
    w.active_one_offs = {0};
    w.SetOneOffInactive(0);
    check(w.active_one_offs.empty() && w.one_offs.size() == 1, "keep historical site");
}

void notifications() {
    Fixture f;
    auto& w = f.w;
    w.notices = {{2, 50, 1, 1, 1}, {3, 60}};
    f.events.definitions.push_back({.type=3, .effect_operator=re::solar_flare, .global=true});
    w.alive_majors = {4, 2};
    w.effects.revealed = [](Id player, Id plot) { return player == 2 && plot == 13; };
    w.SendNotification(GameCore::Game::Climate::OneOff{2, 3, 11, 0, {11}}, 3, {}, 5);
    check(w.pending.empty(), "minimum turn");
    for (Id plot : {11, 13, 12}) w.SendNotification(GameCore::Game::Climate::OneOff{2, 3, plot, 0, {plot}}, 4, {1, 2, 3}, 4);
    w.SendNotification(GameCore::Game::Climate::OneOff{2, 3, 13, 0, {13}}, 5, {}, 9);
    w.SendNotification(GameCore::Game::Climate::OneOff{3, 3, 11, 0, {0, 1}}, 3, {}, 9);
    check(w.pending.size() == 3 && w.pending[1].damage.tiles == 2 &&
          w.pending[1].damage.units == 6 && w.pending[2].plot == 0, "last matching group");
    w.pending.push_back({12, 99});
    w.continent_names[13] = "South";
    w.SendNotifications(4);
    check(w.pending.empty() && f.sent.size() == 3 && f.sent[0].first == 2 &&
          f.sent[0].second.fertility == 8 && f.sent[0].second.name == "South" &&
          f.sent[1].first == 4 && f.sent[2].first == 2 && f.sent[2].second.plot == -1 &&
          f.sent[1].second.notification == 60 && f.rng.calls == 0, "delivery and clear");
    w.SendNotifications(5);
    check(f.sent.size() == 3, "empty queue");
}

void continuation() {
    Fixture f;
    auto& w = f.w;
    GameCore::Game::HistoricalEvent record;
    record.start_turn = 5;
    f.atmosphere.events.push_back({3, 420, 13, 0});
    f.events.definitions.push_back({3, Climate::sea_level});
    w.TriggerEvent({3}, record, f.rng);
    check(f.atmosphere.EditValues().last_sea_level_points == 13 && f.rng.calls == 0, "shared sea dispatch");
    f.events.ApplyEvent(f.world, {3}, 5, f.rng);
    check(f.events.history.back().start_plot == -1, "sea event stays location free");
    w.TriggerEvent({.type=0, .plot=12}, record, f.rng);
    check(record.start_plot == 12 && record.direction == -1, "direct storm trigger");
    f.events.definitions[1].duration = 1;
    w.TriggerEvent({.type=1, .plot=12}, record, f.rng);
    w.continent_names[13] = "South";
    for (Hash op : {re::fire, re::meteor_shower, re::comet_strike, re::solar_flare, re::one_off}) {
        f.events.definitions[2].effect_operator = op;
        w.TriggerEvent({.type=2, .plot=13}, record, f.rng);
        check(record.name == "South" && record.name == w.one_offs.back().GetName(),
              "event history records the one-off site name");
    }
    check(w.active_one_offs.size() == 5 && w.active_droughts.size() == 1, "operator dispatch");
    Plots order;
    w.effects.report = [&](Hash hash, Id, Id, Id, std::span<const Id> path) {
        if (hash == 0xa5168c8e) order.push_back(1);
        if (hash == 0x21e62149 && path.empty()) order.push_back(2);
    };
    f.events.effects.damage_signal = [&](Id type, const GameCore::Game::PlayerRandomDamageArray&) { order.push_back(type+1); };
    w.ContinueEvents(6, f.rng);
    check(order == Plots{1, 2, 3, 3, 3, 3, 3} && f.rng.calls == 0, "ordered continuation");
    w.ContinueEvents(7, f.rng);
    check(!w.HaveActiveStorm() && w.active_one_offs.empty(), "snapshot expiry");
}

} // namespace

int main() {
    try {
        storm_ids();
        weather_records();
        edit_history();
        climate_queries();
        rebuild();
        weather_queries();
        tile_visitors();
        footprints();
        selection();
        winds_and_names();
        yield_drops();
        storm_effects();
        storms();
        storm_iteration();
        droughts();
        one_offs();
        notifications();
        continuation();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2975140 Drought::toString


// XP2 test 0x29751d0 OneOff::toString

// XP2 test 0x29750b0 Storm::toString
