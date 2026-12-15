#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Buildings.hpp"
#include "MapComponentFixture.hpp"
#include "GameCore/XP2/Context/Instance.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "ConstructionFixture.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Player/EventManager.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;

void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}

void game_components() {
    GameCore::Game::Stats fresh;
    check(!fresh.EditParent() && fresh.archive_id == UINT32_MAX && fresh.constructed.empty() &&
          fresh.buildings.counts.empty() && !fresh.alliances && !fresh.emergency_alliances &&
          !fresh.free_cities && !fresh.smallest && !fresh.largest && !fresh.average && !fresh.killed,
          "game statistics start detached and empty");

    Test::ConstructionFixture fixture;
    GameCore::XP2::Context::Instance context;
    auto resolve = [](Components::Group, std::string_view name) -> Components::Factory {
        if (name == "GameStats") return [] { return std::make_unique<GameCore::Game::Stats>(); };
        if (name == "FreeCitiesManager") return [] { return std::make_unique<GameCore::FreeCities::Manager>(); };
        return [] { return std::make_unique<Components::Component>(); };
    };
    GameCore::XP2::Game::Instance game(context, resolve, fixture.config, fixture.map_rng, fixture);
    game.RegisterComponents();
    check(!GameCore::Game::Stats::Get(game) && !GameCore::Game::Stats::Edit(game), "no records before construction");
    game.resolve_map = Simulation::Test::MapFactory;
    game.CreateComponents();
    auto* stats = GameCore::Game::Stats::Edit(game);
    auto& state = *game.state;
    check(stats && stats == GameCore::Game::Stats::Get(game) && stats->EditParent() == &game &&
          state.game.capability_manager == &Capabilities::Get(&context) &&
          GameCore::FreeCities::Manager::Edit(game) && GameCore::FreeCities::Manager::Edit(game) == GameCore::FreeCities::Manager::Get(game),
          "registered slots and context belong to the same live game");
    stats->unit_count = 2;
    stats->building_count = 1;
    state.game.signals = Initialization::make_signals();
    state.game.InitializeBaseComponents();
    auto& built = state.game.GetSignals().building_constructed;
    check(!built.Empty() && stats->constructed.size() == 2 && stats->buildings.counts.size() == 1,
          "base component pass subscribes to construction");

    fixture.game.components = &game;
    fixture.game.signals = state.game.signals;
    BuildingWork work{.center = 5};
    BuildingCompletion completion{.buildings = fixture.city.buildings, .game_era = 1, .work = &work};
    BuildingDefinition row{.rules = {5, 123}, .completion = &completion};
    row.max_world = 1;
    BuildingProduction production{{&row, 1}};
    production.game = &fixture.cities;
    fixture.queue.effects.buildings = &production;
    ConstructionResults result;
    built.Emit(nullptr, 0, 8, false);
    check(fixture.queue.CanConstruct(0, result), "repair leaves world limit available");
    fixture.city.districts.Initialize(fixture.city, fixture.cities);
    production.city = &fixture.city;
    completion.stats = &stats->buildings;
    check(fixture.queue.PostCreateBuilding(0, 8, completion), "live building completion");
    GameCore::City::Buildings second;
    second.entries.resize(1);
    BuildingCompletion another{.buildings = second, .game_era = 1, .work = &work};
    row.completion = &another;
    production.city = nullptr;
    GameCore::City::BuildQueue queue;
    queue.effects.buildings = &production;
    check(GameCore::Game::Stats::Get(game)->buildings.GetNumBuildingsBuilt(0) == 1 &&
          !queue.CanConstruct(0, result) && result.blocked && !result.already_built, "live world limit blocks another city");
    game.UninitializeComponents();
    check(built.Empty() && stats->archive_id == UINT32_MAX && !state.gameplay.calls,
          "component teardown disconnects construction without RNG");
    const auto index = game.stats_index;
    game.stats_index = game.free_cities_index;
    check(!GameCore::Game::Stats::Get(game) && !GameCore::Game::Stats::Edit(game), "wrong component type rejected");
    game.stats_index = index;
}
} // namespace

int main() try {
    game_components();
    return 0;
} catch (const std::exception& ex) {
    std::cerr << ex.what() << '\n';
    return 1;
}

// XP2 test 0x2a1b770 Stats::RegisterComponent
// XP2 test 0x2a1b7f0 Stats::CreateComponent
// XP2 test 0x2a1bc40 Stats::~Stats
// XP2 test 0x2a1bd80 Stats::~Stats
