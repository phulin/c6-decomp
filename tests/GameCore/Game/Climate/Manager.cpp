#include "GameCore/Congress/Manager.hpp"
#include "GameComponentFixture.hpp"
#include "Simulation/Movement/Plot.hpp"
#include "MapComponentFixture.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/Game/Climate/Manager.hpp"

#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"

#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>

namespace {

using namespace Simulation;

void check(bool value, const char* what) {
    if (!value) throw std::runtime_error(what);
}

struct Fixture {
    GameCore::Map::IInstance grid{4, 3, true, false};
    GameCore::AI::ValueManager definitions{};
    GameCore::Map::Improvement::Yields map{grid, definitions};
    std::array<Simulation::Movement::Plot, 12> roads{};
    ResourceClimate resources{};
    GameCore::Map::Terrain::Manager coast{&grid};
    GameCore::Game::Climate::Manager climate{resources, &map, roads};
    PlotYield::DistrictState center{0}, district{1};

    Fixture() {
        climate.BindTerrain(coast);
        definitions.districts = {{PlotYield::city_center}, {13}};
        climate.EditValues().ever_alive_majors = {2, 4, 7};
        climate.ever_alive = {2, 4, 7, 11};
        resources.definitions[1] = {4, 500};
    }
};

void climate_storage() {
    const GameCore::Game::Climate::ResourceConsumed row{2, 3, -1, 512, 401, -259};
    ResourceClimate fuel;
    fuel.consumed.push_back(row);
    {
        GameCore::Game::Climate::ClimateData data{fuel};
        check(&data.resources == &fuel && data.sequestered.empty() && data.storms.empty() &&
              data.droughts.empty() && data.one_offs.empty() && data.pending.empty() &&
              data.active_storms.empty() && data.active_droughts.empty() && data.active_one_offs.empty(),
              "new climate data owns empty histories");
        data.storms.emplace_back();
        data.droughts.emplace_back();
        data.one_offs.emplace_back();
        data.pending.push_back({5, 6});
    }
    check(fuel.consumed.size() == 1 && fuel.consumed.front() == row,
          "climate destruction leaves borrowed fuel intact");
    GameCore::Game::Climate::ClimateDataModel standalone;
    check(!standalone.HaveActiveStorm() && !standalone.HaveActiveDrought() &&
          !standalone.GetOneOffByID(0) && !standalone.GetClimateChangeLevel(),
          "standalone model constructs one empty virtual data base");
    FAutoArchive archive{&fuel, "climate"};
    GameCore::Game::Climate::ClimateDataHandler handler{archive, fuel};
    const GameCore::Game::Climate::ClimateDataModel& model = handler;
    check(&handler.EditValues() == &model.GetValues() && handler.EditValues().storms.empty() && archive.variables.empty() &&
          &handler.EditValues().resources == &fuel, "handler owns one fresh data set");
    handler.SetSeverityForLastSeaLevelEvent(9);
    check(model.GetValues().last_severity == 9, "model observes subsequent handler writes");
}

void climate_archive() {
    struct Trace : ArchiveSync {
        std::array<std::string_view, 24> released{};
        std::size_t count = 0;
        bool fail = false;
        void Register(FAutoArchive&, const FAutoArchive::Variable& v) override {
            if (fail && v.name == "m_aDroughts") throw std::runtime_error("drought registration");
        }
        void Release(FAutoArchive&, const FAutoArchive::Variable& v) noexcept override {
            if (count < released.size()) released[count++] = v.name;
        }
    } trace;
    ResourceClimate fuel;
    FAutoArchive parent{&fuel, "parent", &trace};
    parent.Register("before", &fuel);
    {
        GameCore::Game::Climate::ClimateData data{fuel, parent};
        const auto& rows = parent.variables;
        check(rows.size() == 25 && rows[1].value == &fuel.consumed &&
              rows[2].value == &fuel.co2_by_usage && rows[10].value == &data.cumulative_points &&
              rows[18].value == &data.this_co2 && rows[22].value == &data.storms &&
              rows[23].value == &data.droughts && rows[24].value == &data.one_offs,
              "archive points to the shared fuel, values and histories");
        check(!data.forested_tiles && !data.first_resource_turn && !data.deforestation_type &&
              !data.next_ice_loss_turns && !data.next_sea_level_turns && !data.last_sea_level_points &&
              data.pending.empty() && data.active_storms.empty() && data.active_droughts.empty() &&
              data.active_one_offs.empty(), "registered defaults precede gameplay initialization");
        data.Initialize(nullptr);
        check(data.forested_tiles == -1 && data.next_ice_loss_turns == -1 && rows.size() == 25,
              "initialize sets sentinels without rebinding the archive");
        parent.Register("after", &trace);
    }
    check(trace.count == 24 && trace.released.front() == "m_aOneOffs" &&
          trace.released.back() == "m_aResourcesExpended" && parent.variables.size() == 2 &&
          parent.variables.front().name == "before" && parent.variables.back().name == "after",
          "reverse release preserves adjacent parent fields");
    trace.fail = true;
    trace.count = 0;
    try {
        GameCore::Game::Climate::ClimateData failed{fuel, parent};
    } catch (const std::runtime_error&) {
        check(trace.count == 22 && trace.released.front() == "m_aStorms" &&
              trace.released[21] == "m_aResourcesExpended" && parent.variables.size() == 2,
              "failed registration unwinds the completed fields only");
        return;
    }
    check(false, "registration failure did not propagate");
}

void lifecycle() {
    ResourceClimate resources;
    std::weak_ptr<int> listener;
    {
        GameCore::Game::Climate::Manager standalone{resources};
        check(!standalone.parent && standalone.m_syncArchive.GetID() == 0x4fffff &&
              standalone.GetValues().sequestered.empty(), "global climate archive and unbound game");
        auto state = std::make_shared<int>();
        listener = state;
        standalone.report_sequestered = [state](int, int) {};
        state.reset();
        check(!listener.expired(), "climate owns subscribers");
    }
    check(listener.expired(), "ordinary destruction releases manager state");

    Components::Context context;
    GameCore::XP2::Game::Instance game{context, [](auto, auto) -> Components::Factory {
        return [] { return std::make_unique<Components::Component>(); };
    }};
    check(!GameCore::Game::Climate::Manager::Get(game) && !GameCore::Game::Climate::Manager::Edit(game), "no climate before registration");
    game.resolve_game = Simulation::Test::GameFactory;
    game.RegisterComponents();
    check(game.climate_index == 27 && game.climate_hash == GameCore::Utilities::MakeHash("GameClimate") &&
          !GameCore::Game::Climate::Manager::Get(game), "XP2 climate slot registered before creation");
    GameCore::Game::Climate::Manager::RegisterComponent(game, "GameClimate", [&] {
        return GameCore::Game::Climate::Manager::CreateComponent(resources).release();
    });
    game.resolve_map = Simulation::Test::MapFactory;
    game.CreateComponents();
    auto* c = GameCore::Game::Climate::Manager::Edit(game);
    check(c && c == GameCore::Game::Climate::Manager::Get(game) && c == game.GetComponentByIndex(27) &&
          c->m_syncArchive.GetID() == 0x4fffff && &c->EditValues().resources == &resources && game.GetComponentCount() == 34,
          "replacement factory retains the XP2 slot and binds shared resources");
    c->EditValues().last_severity = 5;
    c->Initialize(&game);
    check(c->parent == &game && c->EditValues().last_severity == 0, "registry initializes climate values");
    auto& values = c->EditValues();
    values.last_severity = 7;
    c->SequesterCarbon(3, 8, true);
    c->Uninitialize();
    check(&values == &GameCore::Game::Climate::Manager::Get(game)->GetValues() && c->GetSeverityForLastSeaLevelEvent() == 7 &&
          c->GetValues().GetPlayerCarbonSequestered(3) == 8 && c->parent == &game && c->m_syncArchive.GetID() == 0x4fffff,
          "uninitialize leaves values, parent and identity intact");
    Components::Game other{context, {}};
    c->Initialize(&other);
    check(c->parent == &other && !values.last_severity && values.sequestered.empty(),
          "initialize replaces parent and clears climate state");
    values.last_severity = 8;
    c->Reset();
    check(c->parent == &other && !values.last_severity, "reset reuses the new parent");

    auto state = std::make_shared<int>();
    listener = state;
    c->report_sequestered = [state](int, int) {};
    state.reset();
    check(!listener.expired(), "heap manager holds its listener");
    game.live.at(27).instance.reset();
    check(listener.expired() && !GameCore::Game::Climate::Manager::Get(game) && !GameCore::Game::Climate::Manager::Edit(game),
          "deleting through component pointer destroys the live manager");
}

void models() {
    Fixture f;
    auto& c = f.climate;
    const auto& climate = c.GetClimateModel();
    const auto& air = c.GetAtmosphereModel();
    const auto& sea = c.GetSeaLevelModel();
    const auto& fuel = c.GetResourceModel();
    GameCore::Game::Climate::ClimateDataHandler& handler = c.m_kValues;
    auto& data = handler.EditValues();
    check(&climate == &handler && &air == &static_cast<const GameCore::Game::Climate::AtmosphereModel&>(handler) &&
          &sea == &static_cast<const GameCore::Game::Climate::SeaLevelModel&>(handler) &&
          &fuel == &static_cast<const GameCore::Game::Climate::ResourceModel&>(handler),
          "manager returns its handler and virtual model bases");
    check(&data == &c.GetValues() && &data == &climate.GetValues() &&
          &fuel.GetCO2ByUsageTypeList() == &f.resources.co2_by_usage &&
          &data.GetCO2ByUsageTypeList() == &fuel.GetCO2ByUsageTypeList(), "model storage identity");

    f.resources.ConsumeResource(2, 1, 3, 0, true);
    f.resources.ResetPlayerTurnResourceConsumption(2);
    f.resources.ConsumeResource(2, 1, 1, 0, true);
    check(air.GetPlayerCO2Footprint(2, false) == 8 && air.GetPlayerCO2Footprint(2, true) == 2 &&
          data.GetPlayerCO2Footprint(2, true) == 2 && c.GetPlayerCO2Footprint(2, false) == 8 &&
          c.GetPlayerCO2Footprint(7, true) == 0, "player and turn argument forwarding");
    data.co2_modifier = 25;
    data.co2_per_degree = 20000;
    data.realism = 2;
    data.realism_points[2] = 3;
    check(data.GetCO2FootprintModifier() == 25 && air.GetCO2FootprintModifier() == 25 &&
          c.GetCO2FootprintModifier() == 25 && data.GetTotalCO2Footprint() == 10 &&
          air.GetTotalCO2Footprint() == 10 && c.GetTotalCO2Footprint() == 10, "modified emissions");
    check(data.GetTemperatureChange() == 0.5f && air.GetTemperatureChange() == 0.5f &&
          c.GetTemperatureChange() == 0.5f && climate.GetClimateChangeFromRealism() == 3 &&
          data.GetClimateChangeFromRealism() == 3 && c.GetClimateChangeFromRealism() == 3 &&
          climate.GetClimateChangeLevel() == 4 && data.GetClimateChangeLevel() == 4 &&
          c.GetClimateChangeLevel() == 4, "realism and temperature read through live models");

    data.first_resource_turn = 3;
    data.this_co2[63] = -7;
    data.last_co2[63] = 12;
    data.worst_last_co2 = 16;
    data.average_last_co2 = -2;
    check(air.GetTurnFirstResourceConsumed() == 3 && data.GetTurnFirstResourceConsumed() == 3 &&
          c.GetPlayerThisTurnCO2(63) == -7 && air.GetPlayerThisTurnCO2(63) == -7 &&
          data.GetPlayerThisTurnCO2(63) == -7 && c.GetPlayerLastTurnCO2(63) == 12 &&
          air.GetPlayerLastTurnCO2(63) == 12 && data.GetPlayerLastTurnCO2(63) == 12,
          "last player slot and independent snapshots");
    check(c.GetLastTurnWorstCO2() == 16 && air.GetLastTurnWorstCO2() == 16 &&
          data.GetLastTurnWorstCO2() == 16 && c.GetLastTurnAverageCO2() == -2 &&
          air.GetLastTurnAverageCO2() == -2 && data.GetLastTurnAverageCO2() == -2,
          "signed summary values");

    handler.SetClimateChangeForLastSeaLevelEvent(5);
    handler.SetSeverityForLastSeaLevelEvent(1);
    check(data.GetClimateChangeForLastSeaLevelEvent() == 5 &&
          data.GetSeverityForLastSeaLevelEvent() == 1, "handler writes");
    c.SetClimateChangeForLastSeaLevelEvent(7);
    c.SetSeverityForLastSeaLevelEvent(2);
    check(sea.GetClimateChangeForLastSeaLevelEvent() == 7 &&
          c.GetClimateChangeForLastSeaLevelEvent() == 7 &&
          sea.GetSeverityForLastSeaLevelEvent() == 2 && c.GetSeverityForLastSeaLevelEvent() == 2,
          "sea level reads after manager writes");
    handler.ChangeTilesFlooded(std::numeric_limits<int>::max());
    handler.ChangeTilesSubmerged(6);
    c.ChangeTilesFlooded(1);
    c.ChangeTilesSubmerged(-2);
    check(data.GetTilesFlooded() == std::numeric_limits<int>::min() &&
          sea.GetTilesFlooded() == data.GetTilesFlooded() && data.GetTilesSubmerged() == 4 &&
          sea.GetTilesSubmerged() == 4, "tile counters wrap independently");
    data.halt_storm_fertility = true;
    data.fertility_removal_chance = 135;
    check(!air.HaltFloodFertility() && !data.HaltFloodFertility() && air.HaltStormFertility() &&
          data.HaltStormFertility() && c.HaltStormFertility() && c.GetFertilityRemovalChance() == 135 &&
          air.GetFertilityRemovalChance() == 135 && data.GetFertilityRemovalChance() == 135,
          "independent fertility flags and unclamped chance");
}

void initialize() {
    Fixture f;
    auto& c = f.climate;
    auto& data = c.EditValues();
    f.coast.EditCoastalLowlands().EditList().push_back({3, 1, true, true});
    c.AddIce(0, 2);
    data.this_co2.fill(7);
    data.last_co2.fill(1);
    data.worst_last_co2 = data.average_last_co2 = 4;
    data.first_resource_turn = data.forested_tiles = data.cumulative_points = data.co2_modifier = 2;
    data.deforestation_type = data.next_ice_loss_turns = data.next_sea_level_turns = 6;
    data.last_sea_level_points = data.last_severity = data.fertility_removal_chance = 3;
    data.halt_flood_fertility = data.halt_storm_fertility = true;
    data.tiles_flooded = data.tiles_submerged = 1;
    f.resources.ConsumeResource(2, 1, 3, 0, true);
    c.SequesterCarbon(2, 1, true);
    data.Initialize(nullptr);
    check(data.this_co2 == std::array<int, 64>{} && data.last_co2 == data.this_co2 &&
          !data.worst_last_co2 && !data.average_last_co2 && f.resources.consumed.empty() &&
          f.resources.co2_by_usage == std::array<int, 4>{} && data.sequestered.empty(),
          "clear both snapshots, usage and accounting");
    check(data.first_resource_turn == -1 && data.forested_tiles == -1 && !data.cumulative_points &&
          !data.co2_modifier && data.deforestation_type == -1 && data.next_ice_loss_turns == -1 &&
          data.next_sea_level_turns == -1 && data.last_sea_level_points == -1 && !data.last_severity &&
          !data.halt_flood_fertility && !data.halt_storm_fertility && !data.fertility_removal_chance &&
          !data.tiles_flooded && !data.tiles_submerged, "fresh climate fields");
    check(f.coast.IsFlooded(1) && f.coast.IsSubmerged(1) && c.GetIceLossEvent(0) == 2 &&
          f.resources.definitions.size() == 1 && data.ever_alive_majors.size() == 3,
          "map, rules and roster survive climate initialization");
    f.resources.co2_by_usage.fill(1);
    data.this_co2[2] = 1;
    data.InitializeLists(nullptr, 6);
    check(f.resources.co2_by_usage == std::array<int, 4>{} && data.this_co2[2] == 1,
          "list rebuild leaves emissions snapshots intact");
    data.storms.resize(3);
    data.storms[0].active = data.storms[2].active = true;
    data.storms[1].active = false;
    data.active_storms = {1};
    data.active_one_offs = {99};
    f.resources.co2_by_usage.fill(4);
    c.PostUnserialize(6);
    check(data.active_storms == std::vector<GameCore::StormID>{0, 2} && data.active_one_offs.empty() &&
          f.resources.co2_by_usage == std::array<int, 4>{} && data.this_co2[2] == 1 &&
          f.coast.IsFlooded(1), "post-load rebuilds active lists without resetting loaded records");
}

void consumption() {
    ResourceClimate r{};
    GameCore::Game::Climate::Manager c{r};
    auto& data = c.EditValues();
    r.speed_percent = 150;
    r.definitions = {{1, {4, 280}}, {2, {2, 400}}};
    r.ConsumeResource(3, 1, 1, 0, true);
    r.ConsumeResource(2, 1, 3, 3, true);
    r.ResetPlayerTurnResourceConsumption(2);
    r.ConsumeResource(2, 1, 1, 3, true);
    r.ConsumeResource(2, 2, 1, 0, true);
    check(c.GetValues().GetPlayerResourceConsumption(2, 1, false) == 2 &&
          c.GetValues().GetPlayerResourceConsumption(2, 1, true) == 0 &&
          c.GetValues().GetPlayerResourceConsumption(1, 2, false) == 0, "whole weighted Q8 by owner and turn");
    check(c.GetValues().GetPlayerRawResourceConsumption(2, 1, false) == 4 &&
          c.GetValues().GetPlayerRawResourceConsumption(2, 1, true) == 1 &&
          c.GetValues().GetPlayerRawResourceConsumption(2, 8, false) == 0, "whole unweighted consumption");
    check(c.GetValues().GetPlayerResourceCO2Footprint(2, 1, false) == 1 &&
          c.GetValues().GetPlayerResourceCO2Footprint(2, 2, false) == 0 &&
          c.GetValues().GetPlayerResourceCO2Footprint(2, 3, true) == 0, "individual resource speed scaling");
    check(c.GetPlayerCO2Footprint(2, false) == 2 && c.GetPlayerCO2Footprint(2, true) == 0,
          "sum fuel emissions before rounding");
    int reports = 0;
    c.report_sequestered = [&](int owner, int amount) {
        check(owner == 2 && amount == 1 && c.GetResourceModel().GetPlayerCarbonSequestered(GameCore::PlayerTypes(owner)) == 1,
              "sequestration report follows write");
        ++reports;
    };
    c.SequesterCarbon(7, 1, false);
    check(!c.GetValues().GetPlayerCarbonSequestered(7) && data.sequestered.empty(), "minor sequestration rejected");
    c.SequesterCarbon(2, 1, true);
    check(c.GetPlayerCO2Footprint(2, false) == 1, "divide by speed before multiplying by 100");
    r.generating = true;
    c.SequesterCarbon(2, 2000, true);
    check(c.GetPlayerCO2Footprint(2, false) == 0 && c.GetPlayerCO2Footprint(2, true) == -1 &&
          c.GetValues().GetPlayerResourceCO2Footprint(2, 1, false) == 1, "negative net truncates toward zero");
    c.SequesterCarbon(2, -2001, true);
    check(data.sequestered.size() == 1 && !c.GetValues().GetPlayerCarbonSequestered(2) && reports == 1,
          "signed changes merge and generation suppresses reports");
    r.speed_percent = 0;
    check(c.GetPlayerCO2Footprint(2, false) == 3, "nonpositive speed skips adjustment");
    r.consumed[1].weighted_q8 = -1;
    check(c.GetValues().GetPlayerResourceConsumption(2, 1, false) == -1 &&
          c.GetValues().GetPlayerResourceCO2Footprint(2, 1, false) == 0, "negative Q8 and nonpositive power");
    r.definitions[1] = {2000000, 2000000};
    r.consumed[1].weighted_q8 = 256;
    data.ever_alive_majors = {2, 3};
    constexpr auto cap = std::numeric_limits<int>::max();
    check(c.GetPlayerCO2Footprint(2, false) == cap &&
          c.GetValues().GetPlayerResourceCO2Footprint(2, 1, false) == cap &&
          c.GetTotalCO2Footprint() == cap, "64-bit products saturate at each return");
}

void temperature() {
    Fixture f;
    auto& c = f.climate;
    auto& data = c.EditValues();
    f.resources.ConsumeResource(2, 1, 2, 0, true);
    f.resources.ConsumeResource(7, 1, 3, 0, true);
    f.resources.ConsumeResource(9, 1, 1, 0, true);
    data.co2_modifier = 25;
    check(c.GetCO2FootprintModifier() == 25 && c.GetTotalCO2Footprint() == 12,
          "all ever-alive majors and one global modifier");
    check(c.GetTemperatureChange() == 0 && c.GetClimateChangeFromRealism() == 0,
          "missing map and realism rows");
    data.co2_per_degree = 999;
    check(c.GetTemperatureChange() == 0, "zero whole divisor");
    data.co2_per_degree = 16999;
    data.realism = 3;
    data.realism_points[3] = 2;
    check(c.GetTemperatureChange() == 0.75f && c.GetValues().GetClimateChangeFromTemperature() == 1 &&
          c.GetClimateChangeFromRealism() == 2 && c.GetClimateChangeLevel() == 3,
          "whole map scale, half degrees and realism");
    c.SequesterCarbon(2, 11000, true);
    check(c.GetTemperatureChange() == -0.0625f && c.GetValues().GetClimateChangeFromTemperature() == -1 &&
          c.GetClimateChangeLevel() == 1, "floor below zero");
}

void deforestation() {
    Fixture f;
    auto& c = f.climate;
    auto& data = c.EditValues();
    GameCore::Player::Treasury treasury{63};
    GameCore::Player::Congress player{};
    GameCore::Player::Stats observer{treasury, player}, other{treasury, player};
    c.alive_barbarians = {nullptr, &observer, &other};
    auto& seen = observer.history.observations;
    seen.removed[7] = 2;
    seen.removed[11] = 3;
    seen.forests[4] = 1;
    seen.removed[19] = 10;
    other.history.observations.removed[2] = 7;
    c.levels = {{1, 0, -3}, {2, 33, 2}, {4, 34, 5}};
    check(c.GetCurrentTurnDeforestationPoints() == 0 && data.deforestation_type == -1,
          "absent forest baseline");
    data.forested_tiles = 12;
    check(c.GetCurrentTurnDeforestationPoints() == 5 && data.deforestation_type == 4,
          "first live observer, all ever-alive IDs, strict percentage comparison");
    seen.removed[2] = 2;
    check(c.GetCurrentTurnDeforestationPoints() == 0 && data.deforestation_type == 4,
          "unmatched level keeps old type");
    seen.forests[2] = 7;
    check(c.GetCurrentTurnDeforestationPoints() == -3 && data.deforestation_type == 1,
          "reforestation can produce a negative percentage");
    c.alive_barbarians.clear();
    check(c.GetCurrentTurnDeforestationPoints() == 2 && data.deforestation_type == 2,
          "no observations mean zero percent");
}

void turns() {
    Fixture f;
    auto& c = f.climate;
    auto& data = c.EditValues();
    auto& r = f.resources;
    const std::array alive{2, 4};
    f.map.plots[0].feature = f.map.plots[11].feature = 7;
    f.map.plots[4].feature = 3;
    c.removable_features = {7};
    c.levels = {{9, 20, 2}};
    c.deforestation_effects = {{2.0f, -25}, {2.1f, 50}};
    data.realism_points[3] = 1;
    data.co2_per_degree = 32999;
    data.last_sea_level_points = 1;
    c.events = {{0, 90, 8, 90, 0, 0, false, false, 42}, {1, 10, 1, 10},
                {2, 20, 2, 12}, {3, 30, 3, 10}, {4, 40, 4, 20}, {5, 50, 5, 30}};
    c.coastal_types = {{0, 70, 30}, {1, 40, 50}};
    data.this_co2[7] = 99;
    c.DoTurn(4, alive, 3);
    check(c.GetValues().GetTotalForestedTiles() == 2 && c.GetValues().GetTurnFirstResourceConsumed() == -1 &&
          !data.cumulative_points && data.next_ice_loss_turns == -1, "baseline before first consumption");
    f.map.plots[0].feature = -1;
    r.ConsumeResource(2, 1, 5, 3, true);
    r.ConsumeResource(4, 1, 1, 0, true);
    r.ConsumeResource(7, 1, 3, 0, true);
    c.DoTurn(5, alive, 3);
    check(data.first_resource_turn == 4 && data.forested_tiles == 2 && data.cumulative_points == 2 &&
          data.co2_modifier == 50 && data.deforestation_type == 9, "previous turn starts the strict average");
    check(c.GetPlayerThisTurnCO2(2) == 4 && data.this_co2[4] == 2 && data.this_co2[7] == 99 &&
          c.GetPlayerLastTurnCO2(2) == 0 && c.GetLastTurnAverageCO2() == 3 &&
          c.GetLastTurnWorstCO2() == 4,
          "alive player changes preserve eliminated player snapshot");
    // Global 18 / 32 degrees, level 2, adjusted alive delta 9.
    check(c.GetClimateChangeLevel() == 2 && data.next_ice_loss_turns == 4 &&
          data.next_sea_level_turns == 2 && c.GetClimateChangeForLastSeaLevelEvent() == 1,
          "skip current level and repeated ice loss, use first coastal match independently");
    r.ResetPlayerTurnResourceConsumption(2);
    c.SequesterCarbon(2, 3000, true);
    c.DoTurn(6, alive, 3);
    check(c.GetPlayerLastTurnCO2(2) == 4 && c.GetPlayerThisTurnCO2(2) == 1 && data.worst_last_co2 == 0 &&
          data.average_last_co2 == -1 && data.cumulative_points == 4 && data.first_resource_turn == 4 &&
          data.next_ice_loss_turns == 4 && data.next_sea_level_turns == 2,
          "negative delta and stale forecasts, independent of per-turn consumption");
    c.deforestation_effects.clear();
    data.co2_per_degree.reset();
    r.ConsumeResource(4, 1, 1, 0, true);
    c.DoTurn(7, alive, 3);
    check(data.co2_modifier == 50 && data.next_sea_level_turns == 2 && data.next_ice_loss_turns == 4,
          "missing rows preserve previous estimates and modifier");
    data.co2_per_degree = 16000;
    c.events = {{1, 40, 6, 0}};
    r.ConsumeResource(4, 1, 1, 0, true);
    c.DoTurn(8, alive, 3);
    check(data.next_ice_loss_turns == 4 && data.next_sea_level_turns == 8,
          "coast only, exact division still adds one");
    c.DoTurn(9, {}, 3);
    check(data.average_last_co2 == 0 && data.worst_last_co2 == 0 && data.cumulative_points == 10,
          "empty alive list still advances deforestation");
}

void forecast_gates() {
    ResourceClimate resources;
    GameCore::Game::Climate::Manager c{resources};
    auto& data = c.EditValues();
    resources.definitions[0] = {1, 1000};
    c.events = {{1, 2, 1, 10}};
    data.ever_alive_majors = {4};
    data.co2_per_degree = 16000;
    data.co2_modifier = -1;
    const std::array alive{4};
    resources.ConsumeResource(4, 0, 1, 0, true);
    c.DoTurn(0, alive, 0);
    check(data.first_resource_turn == -1 && data.this_co2[4] == 1 && data.next_ice_loss_turns == -1,
          "turn zero retains sentinel after snapshot");
    resources.ConsumeResource(4, 0, 1, 0, true);
    c.DoTurn(1, alive, 0);
    check(data.first_resource_turn == 0 && data.next_ice_loss_turns == -1,
          "positive adjusted rate under one cannot advance a forecast");
    data.co2_modifier = 0;
    resources.ConsumeResource(4, 0, 1, 0, true);
    c.DoTurn(2, alive, 0);
    check(data.next_ice_loss_turns == 6 && data.next_sea_level_turns == -1,
          "one whole unit enables the ice-only forecast");
    c.events.clear();
    resources.ConsumeResource(4, 0, 1, 0, true);
    c.DoTurn(3, alive, 0);
    check(data.next_ice_loss_turns == 6, "no events keeps previous estimate");
}

void ice_and_flags() {
    Fixture f;
    auto& c = f.climate;
    auto& data = c.EditValues();
    f.map.plots[1].feature = f.map.plots[3].feature = 4;
    c.AddIce(1, 5);
    c.AddIce(1, 7);
    c.AddIce(3, -1);
    c.AddIce(80, 9);
    check(c.ice.size() == 4 && c.volatile_features == std::set{1} &&
          c.GetIceLossEvent(1) == 5 && c.GetIceLossEvent(4) == -1, "ice registration and first match");
    int melts = 0;
    c.effects.report_melt = [&](int plot) {
        check(plot == 1 && f.map.plots[1].feature == -1, "ice cleared before report");
        ++melts;
    };
    c.MeltIce(7);
    check(melts == 1 && c.ice.size() == 4 && f.map.plots[3].feature == 4, "melt retains registry");
    auto& handler = f.coast.EditCoastalLowlands();
    handler.EditList() = {{2, 0}, {3, 1}, {7, 0}};
    check(handler.GetCoastalLowLand(0) == &handler.GetList()[0] && handler.EditCoastalLowLand(0) == &handler.GetList()[0] &&
          int(f.coast.GetCoastalLowlandType(0)) == 2 && int(f.coast.GetCoastalLowlandType(4)) == -1 &&
          !handler.GetCoastalLowLand(4) && !handler.EditCoastalLowLand(4) && !f.coast.IsFlooded(4) && !f.coast.IsSubmerged(4),
          "first lowland and absent lookups");
    c.ChangeTilesFlooded(2);
    c.ChangeTilesSubmerged(3);
    check(data.tiles_flooded == 2 && data.tiles_submerged == 3, "direct counter changes");
    std::string log;
    c.effects.report_change = [&](int plot, bool submerged, bool value) {
        check(plot == 0 && value && (submerged ? f.coast.IsSubmerged(0) : f.coast.IsFlooded(0)) &&
              (submerged ? data.tiles_submerged == 3 : data.tiles_flooded == 2), "flag precedes counter");
        log += submerged ? 's' : 'f';
    };
    c.effects.set_valid_domains = [&](int plot) {
        check(plot == 0 && data.tiles_flooded == 2 + f.coast.IsFlooded(plot) &&
              data.tiles_submerged == 3 + f.coast.IsSubmerged(plot), "domain refresh follows counter");
        log += 'd';
    };
    c.SetFlooded(4, true);
    c.SetSubmerged(4, true);
    c.SetFlooded(0, true);
    c.SetFlooded(0, true);
    c.SetSubmerged(0, true);
    c.SetSubmerged(0, true);
    f.resources.generating = true;
    c.SetFlooded(0, false);
    c.SetSubmerged(0, false);
    check(log == "fdsddd" && data.tiles_flooded == 2 && data.tiles_submerged == 3,
          "unchanged and missing ignored, generating suppresses reports alone");
}

void register_lowland() {
    Fixture f;
    auto& c = f.climate;
    c.coastal_types = {{0, 10, 20, 0x800u}, {1, 30, 40, 0xff001122u}};
    check(Climate::CoastalLowlandTypeIndex(c.coastal_types, 0) == 0 &&
          Climate::CoastalLowlandTypeIndex(c.coastal_types, 0x7ff) == -1 &&
          Climate::CoastalLowlandTypeIndex(c.coastal_types, 0x800) == 0 &&
          c.GetCoastalLowlandIndex(1) == 1 && c.GetCoastalLowlandIndex(0xff001122u) == 1 &&
          c.GetCoastalLowlandIndex(0x8001) == -1, "lowland dense indices and hash threshold");
    std::vector<Climate::LowlandChange> changes;
    c.effects.report_lowland = [&](PlotCoord location, int type, Climate::LowlandChange change) {
        check(location == f.grid.GetPlotXY(3) && int(f.coast.GetCoastalLowlandType(3)) == type,
              "lowland report follows map change");
        changes.push_back(change);
    };
    const auto& lowlands = f.coast.GetCoastalLowlands().GetList();
    f.map.plots[3].terrain = 5;
    c.AddCoastalLowland(3, 0xff001122u);
    check(lowlands.size() == 1 && int(lowlands[0].type) == 1 && !lowlands[0].flooded &&
          !lowlands[0].submerged && !lowlands[0].protected_from_flooding, "fresh lowland");
    c.SetFlooded(3, true);
    c.SetProtected(3, true);
    c.AddCoastalLowland(3, 1);
    f.map.plots[3].terrain = 2;
    c.AddCoastalLowland(3, 0);
    check(lowlands.size() == 1 && int(lowlands[0].original_terrain) == 5 &&
          lowlands[0].protected_from_flooding && f.coast.IsFlooded(3), "retyping retains flags and terrain");
    c.AddCoastalLowland(3, 2);
    c.AddCoastalLowland(3, -1);
    using enum Simulation::Climate::LowlandChange;
    check(changes == std::vector{added, updated, removed} && lowlands.empty() && c.EditValues().tiles_flooded == 1,
          "unresolved type erases without adjusting counters and repeated erasure is silent");
    f.resources.generating = true;
    c.AddCoastalLowland(80, 0);
    c.AddCoastalLowland(3, 0);
    f.coast.EditCoastalLowlands().EditList().push_back({1, 3});
    c.AddCoastalLowland(3, -1);
    check(changes.size() == 3 && lowlands.size() == 2 && int(lowlands[0].original_terrain) == -1 &&
          int(lowlands[1].type) == 1, "generation skips reports, missing plot and first-match removal");
}

void flood_entries() {
    using Entry = Climate::BestPlotEntry;
    Entry rows[4];
    check(rows[0].plot == -1 && !rows[0].priority, "empty flood candidate");
    auto reset = [&] {
        for (int i = 0; i < 4; ++i) {
            rows[i].plot = 9 + i;
            rows[i].priority = i;
        }
    };
    for (auto move : {Entry::Move, Entry::MoveGeneric, Entry::MoveChooser, Entry::MoveImpl}) {
        reset();
        check(move(rows + 1, rows + 4, rows) == rows + 3 && rows[0].plot == 10 && rows[1].priority == 2 &&
              rows[2].plot == 12 && move(rows, rows, rows + 1) == rows + 1, "overlapping forward move");
    }
    for (auto move : {Entry::MoveBackward, Entry::MoveBackwardGeneric,
                      Entry::MoveBackwardChooser, Entry::MoveBackwardImpl}) {
        reset();
        check(move(rows, rows + 3, rows + 4) == rows + 1 && rows[1].plot == 9 && rows[2].priority == 1 &&
              rows[3].plot == 11 && move(rows, rows, rows + 3) == rows + 3, "overlapping backward move");
    }
    alignas(Entry) std::byte storage[sizeof(rows)];
    auto* output = reinterpret_cast<Entry*>(storage);
    check(Entry::UninitializedMove(rows, rows + 4, output) == output + 4 &&
          output[1].plot == 9 && output[3].priority == 2, "construct entire flood range");
}

void terrain_lowlands() {
    Fixture f;
    auto& m = f.coast;
    const auto& model = m.GetCoastalLowlands();
    check(&f.climate.GetTerrain() == &m && &m.EditCoastalLowlands() == &model &&
          m.m_syncArchive.variables.size() == 6 &&
          m.m_syncArchive.variables.front().value == &model.GetList(), "one archived lowland component");
    m.EditCoastalLowlands().EditList() = {{3, 0}, {2, 1}};
    m.FloodCoast(2, 7);
    check(model.IsFlooded(1) && !model.IsFlooded(0) && f.climate.GetSeaLevelModel().GetTilesFlooded() == 1, "flood by type");
    m.SubmergeCoast(2, 8);
    check(!model.IsFlooded(1) && model.IsSubmerged(1) && !model.IsSubmerged(0) &&
          f.climate.GetSeaLevelModel().GetTilesFlooded() == 0 && f.climate.GetSeaLevelModel().GetTilesSubmerged() == 1, "submerge the same lowland");
}

void coastline() {
    Fixture f;
    auto& c = f.climate;
    auto& data = c.EditValues();
    auto& tiles = f.map.plots;
    f.coast.EditCoastalLowlands().EditList() = {{0, 1}, {0, 2}, {0, 3}, {1, 4}, {0, 5}, {0, 6}, {0, 7}};
    for (int i : {1, 2, 3, 4, 5, 7}) {
        tiles[i].owner = 2;
        tiles[i].city_id = i == 2 ? 1 : 9;
    }
    tiles[5].district = &f.center;
    tiles[6].improvement = 3;
    tiles[7].city_id = 4;
    tiles[7].district = &f.district;
    tiles[7].improvement = 2;
    f.roads[6].route.emplace();
    c.FloodTile(6);
    check(f.coast.IsFlooded(6) && !tiles[6].pillaged && f.roads[6].route->pillaged,
          "unowned route pillaged independently");
    std::vector<int> protected_ids;
    int queries = 0;
    c.effects.has_flood_protection = [&](WorkerCityID city) {
        ++queries;
        return city.id != 4;
    };
    c.effects.protected_city = [&](WorkerCityID city, int type) {
        check(type == 0 && city.owner == 2 && f.coast.IsFlooded(7), "protection signal after all tiles");
        protected_ids.push_back(city.id);
    };
    c.effects.pillage_district = [&](int plot) {
        check(plot == 7, "district pillage target");
        f.district.pillaged = true;
    };
    c.FloodCoast(0);
    check(queries == 3 && protected_ids == std::vector{1, 9} && data.tiles_flooded == 2 &&
          tiles[7].pillaged && !f.district.pillaged, "cache protected cities and prefer improvement");
    tiles[7].improvement = -1;
    c.FloodTile(7);
    check(f.district.pillaged && data.tiles_flooded == 2, "repeat flood still pillages");
    c.effects.remove_district = [&](int plot) { tiles[plot].district = nullptr; };
    tiles[6].resource = 3;
    tiles[7].resource = 8;
    c.SubmergeCoast(0);
    check(queries == 7 && data.tiles_submerged == 2 && data.tiles_flooded == 0 &&
          f.coast.IsSubmerged(7) && !tiles[7].district && tiles[6].improvement == -1 &&
          tiles[6].resource == -1 && tiles[7].resource == -1 && !f.roads[6].route &&
          !f.coast.IsSubmerged(4) && !f.coast.IsSubmerged(5), "submerge rechecks every owned noncity tile");
}

void sea_level() {
    Fixture f;
    auto& c = f.climate;
    auto& data = c.EditValues();
    auto& tile = f.map.plots[3];
    f.coast.EditCoastalLowlands().EditList() = {{1, 3}};
    c.sea_resources = {7};
    tile.improvement = 1;
    tile.resource = 7;
    tile.feature = 2;
    tile.terrain = 6;
    f.roads[3].route.emplace();
    c.FloodTile(3);
    std::string log;
    c.effects.submerge_signal = [&](int plot, bool before) {
        check(plot == 3 && f.coast.IsFlooded(plot) == before && f.coast.IsSubmerged(plot) != before,
              "submergence signal boundaries");
        log += before ? '<' : '>';
    };
    c.effects.report_change = [&](int plot, bool submerged, bool value) {
        check(plot == 3 && submerged == value, "submerged on before flooded off");
        log += submerged ? 'S' : 'F';
    };
    c.effects.remove_portals = [&](int plot) {
        check(plot == 3 && tile.improvement == -1 && !f.roads[plot].route, "portal removal order");
        log += 'P';
    };
    c.effects.displace_units = [&](int plot, int layer) {
        check(plot == 3 && tile.feature == 2 && tile.terrain == 6, "displace before terrain conversion");
        log += std::to_string(layer);
    };
    c.effects.resource_changed = [&](int plot, int type, int amount) {
        check(plot == 3 && type == tile.resource && amount == (type == 7) &&
              tile.IsWater(f.definitions) && tile.feature == -1, "resource after terrain");
        log += type == -1 ? '-' : '+';
    };
    c.SubmergeTile(3);
    check(log == "<SFP0123-+>" && tile.resource == 7 && f.roads[3].water &&
          f.roads[3].terrain == 15, "sea resource restored as singleton after four layers");
    c.effects = {};
    f.coast.EditCoastalLowlands().EditList().push_back({2, 4});
    c.coastal_types = {{2, 71, 71}};
    c.events = {{6, 71, 4, 20, 3, 85, true, false}, {7, 72, 5, 40, 0, 0, false, false, 42}};
    c.AddIce(0, 6);
    f.map.plots[0].feature = 10;
    log.clear();
    c.effects.report_change = [&](int plot, bool submerged, bool value) {
        check(plot == 4 && data.last_sea_level_points == -1, "coast before climate event state");
        log += submerged ? 'S' : (value ? 'F' : 'C');
    };
    c.effects.report_melt = [&](int plot) {
        check(plot == 0 && data.last_sea_level_points == 4 && data.last_severity == 3 &&
              data.halt_flood_fertility && !data.halt_storm_fertility && data.fertility_removal_chance == 85,
              "climate state before melt");
        log += 'I';
    };
    c.effects.sea_level_signal = [&](int id) { check(id == 6, "event signal"); log += 'E'; };
    c.effects.report_event = [&](const auto& event) { check(event.hash == 71, "event hash"); log += 'R'; };
    check(!c.TriggerEvent({7}) && !c.TriggerEvent({8}) && log.empty(), "unhandled operators");
    check(c.TriggerEvent({6}) && log == "FSCIER" && f.coast.IsSubmerged(4) && !f.coast.IsFlooded(4) &&
          f.map.plots[0].feature == -1, "independent flood and submerge matches then melt and signal");
}

} // namespace

int main() {
    try {
        climate_storage();
        climate_archive();
        lifecycle();
        models();
        initialize();
        consumption();
        temperature();
        deforestation();
        turns();
        forecast_gates();
        ice_and_flags();
        register_lowland();
        flood_entries();
        terrain_lowlands();
        coastline();
        sea_level();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}




// XP2 test 0x296b120 Manager::RestoreVisualState
// XP2 test 0x29719e0 Manager::GetDirectionString
