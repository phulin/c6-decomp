#include "construction_fixture.hpp"
#include "c6/game_instance.hpp"
#include "c6/game_stats.hpp"
#include "c6/npc.hpp"
#include "c6/player_events.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using stats::GameStats;

void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}

void game_components() {
    GameStats fresh;
    check(!fresh.EditParent() && fresh.archive_id == UINT32_MAX && fresh.constructed.empty() &&
          fresh.buildings.counts.empty() && !fresh.alliances && !fresh.emergency_alliances &&
          !fresh.free_cities && !fresh.smallest && !fresh.largest && !fresh.average && !fresh.killed,
          "game statistics start detached and empty");

    test::ConstructionFixture fixture;
    components::XP2Context context;
    auto resolve = [](components::Group, std::string_view name) -> components::Factory {
        if (name == "GameStats") return [] { return std::make_unique<GameStats>(); };
        if (name == "FreeCitiesManager") return [] { return std::make_unique<FreeCitiesManager>(); };
        return [] { return std::make_unique<components::Component>(); };
    };
    components::XP2Game game(context, resolve, fixture.config, fixture.map_rng, fixture);
    game.RegisterComponents();
    check(!GameStats::Get(game) && !GameStats::Edit(game), "no records before construction");
    game.CreateComponents();
    auto* stats = GameStats::Edit(game);
    auto& state = *game.state;
    check(stats && stats == GameStats::Get(game) && stats->EditParent() == &game &&
          state.game.capability_manager == &capabilities::Get(&context) &&
          FreeCitiesManager::Edit(game) && FreeCitiesManager::Edit(game) == FreeCitiesManager::Get(game),
          "registered slots and context belong to the same live game");
    stats->unit_count = 2;
    stats->building_count = 1;
    state.game.signals = initialization::make_signals();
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
    CityBuildings second;
    second.entries.resize(1);
    BuildingCompletion another{.buildings = second, .game_era = 1, .work = &work};
    row.completion = &another;
    production.city = nullptr;
    CityBuildQueue queue;
    queue.effects.buildings = &production;
    check(GameStats::Get(game)->buildings.GetNumBuildingsBuilt(0) == 1 &&
          !queue.CanConstruct(0, result) && result.blocked && !result.already_built, "live world limit blocks another city");
    game.UninitializeComponents();
    check(built.Empty() && stats->archive_id == UINT32_MAX && !state.gameplay.calls,
          "component teardown disconnects construction without RNG");
    const auto index = game.stats_index;
    game.stats_index = game.free_cities_index;
    check(!GameStats::Get(game) && !GameStats::Edit(game), "wrong component type rejected");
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

#if 0 // XP2 scaffold
// GameCore::Game::Stats
// XP2 test 0x2a1b770
void test_0x2a1b770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a1b770";
}
// XP2 test 0x2a1b7f0
void test_0x2a1b7f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a1b7f0";
}
// XP2 test 0x2a1bc40
void test_0x2a1bc40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a1bc40";
}
// XP2 test 0x2a1bd80
void test_0x2a1bd80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a1bd80";
}
#endif // XP2 scaffold
