#include "c6/game.hpp"
#include "c6/turn.hpp"
#include "c6/production.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

constexpr char combat[] = "combat 256 256 100 0 0 0 256 1 24 0 0 0";

void check(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

std::string run(c6::Game& game, const std::string& line) {
    std::istringstream input(line);
    std::ostringstream output;
    c6::game_command(input, output, game);
    return output.str();
}

void reject(c6::Game& game, const std::string& line) {
    const bool initialized = game.initialized;
    const auto before = initialized ? run(game, "snapshot") : std::string{};
    std::istringstream input(line);
    std::ostringstream output;
    try {
        c6::game_command(input, output, game);
    } catch (const std::invalid_argument&) {
        check(output.str().empty(), "rejected command wrote output: " + line);
        check(game.initialized == initialized, "command changed setup state: " + line);
        if (initialized) {
            check(run(game, "snapshot") == before, "rejected command mutated game: " + line);
        }
        return;
    }
    throw std::runtime_error("accepted invalid command: " + line);
}

bool same_random(const c6::Random& a, const c6::Random& b) {
    return a.seed == b.seed && a.calls == b.calls && a.resets == b.resets &&
           a.locks == b.locks && a.sync == b.sync;
}

void test_sync_access() {
    c6::Game game;
    const auto& view = game;
    bool changed = false;
    c6::SyncRandomVariable tracked{game.gameplay, &changed};
    c6::SyncRandomVariable detached{game.map, nullptr};
    check(&detached.edit() == &game.map && !changed, "unattached random edit");
    check(&tracked.edit() == &game.gameplay && changed, "attached random edit");
    run(game, "setup 15 43 77");
    const auto snapshot = run(game, "snapshot");
    check(&view.GetSyncRandom() == &game.gameplay && !game.gameplay_changed,
          "read-only access touched the archive");
    reject(game, "draw gameplay 19 extra");
    run(game, "draw map 23");
    check(!game.gameplay_changed, "unrelated or rejected draw marked gameplay");
    check(&game.GetSyncRandom() == &game.gameplay && game.gameplay_changed &&
          !game.gameplay.calls, "mutable getter must mark even without a draw");
    check(&game.EditSyncRandom() == &game.gameplay && game.gameplay_changed, "repeat edit");
    game.gameplay_changed = false;
    game.EditSyncRandom().Lock();
    check(game.gameplay_changed && view.GetSyncRandom().locks == 1, "edit returns the actual stream");
    game.gameplay_changed = false;
    run(game, "restore " + snapshot);
    check(game.gameplay_changed && run(game, "snapshot") == snapshot, "restore must edit gameplay");
    game.gameplay_changed = false;
    run(game, "draw gameplay 0");
    check(game.gameplay_changed && view.GetSyncRandom().calls == 1, "CLI gameplay draw tracking");
}

void test_phase_access() {
    const c6::Game game;
    c6::Processor processor;
    check(!game.IsTurnProcessing(processor) && !game.IsHumanFirstActivated(processor) &&
          game.GetCurrentTurnPhase(processor) == -1 &&
          game.GetCurrentTurnSegment(processor) == 0xffffffffu &&
          game.IsAllowStrategicCommands(processor, 5) && game.IsAllowTacticalCommands(processor, 6),
          "no active phase");
    processor.turn_complete = true;
    processor.human_first_activated = true;
    processor.phases.emplace_back();
    processor.phase = 1;
    auto& segment = *processor.phases[1].segment;
    segment.hash = 0xe1a1d109;
    segment.strategic = false;
    check(game.IsTurnProcessing(processor) && game.IsHumanFirstActivated(processor) &&
          game.GetCurrentTurnPhase(processor) == 1 &&
          game.GetCurrentTurnSegment(processor) == segment.hash &&
          !game.IsAllowStrategicCommands(processor, 5) && game.IsAllowTacticalCommands(processor, 6),
          "phase forwarding");
    segment.strategic = true;
    segment.tactical = false;
    check(game.IsAllowStrategicCommands(processor, 5) && !game.IsAllowTacticalCommands(processor, 6),
          "live command allowances");
}

void test_resume() {
    c6::Game game;
    check(run(game, "setup 11 22 33") == "ok\n", "setup failed");
    check(run(game, "city 9 1 3839") == "ok\n", "city registration failed");
    check(run(game, "city 2 2 1024") == "ok\n", "second city registration failed");
    check(run(game, "growth 9 1") == "2 0\n", "growth did not consume threshold");
    check(run(game, "draw map 0") == "0\n", "zero-bound draw failed");
    check(game.map.calls == 1 && game.gameplay.calls == 0 && game.policy.calls == 0,
          "map draw advanced another stream");
    (void)run(game, combat);
    check(game.gameplay.calls == 1 && game.map.calls == 1 && game.policy.calls == 0,
          "combat did not use the gameplay stream exactly once");

    game.gameplay.Lock();
    game.map.sync = 255;
    game.policy.Reset(56);
    const auto snapshot = run(game, "snapshot");
    check(snapshot.ends_with(" 2 2 2 1024 9 2 0\n"), "snapshot cities are not sorted by ID");
    c6::Game copied(game);
    check(same_random(copied.gameplay, game.gameplay), "copy lost gameplay state");
    c6::Game restored;
    check(run(restored, "restore " + snapshot) == "ok\n", "restore failed");
    check(restored.initialized && same_random(restored.gameplay, game.gameplay) &&
              same_random(restored.map, game.map) && same_random(restored.policy, game.policy),
          "restore lost random state");
    check(restored.cities.size() == 2 && restored.cities.at(2).population == 2 &&
              restored.cities.at(2).growth.GetFood() == 1024 && restored.cities.at(9).population == 2 &&
              restored.cities.at(9).growth.GetFood() == 0,
          "restore lost city state");
    check(run(restored, "snapshot") == snapshot, "snapshot round trip lost state");

    for (const auto* line : {"draw policy 65535", "growth 2 -1025", "draw map 17",
                            combat, "draw gameplay 127", "growth 9 7000"}) {
        check(run(game, line) == run(restored, line), std::string("resume diverged at ") + line);
    }
    check(run(game, "snapshot") == run(restored, "snapshot"), "resumed final state diverged");
    check(run(game, "restore " + snapshot) == "ok\n", "restore into existing game failed");
    check(run(game, "snapshot") == snapshot, "restore did not replace existing state");
}

// Linux granary-growth/native-1, after the external Pottery and build choices.
// Plot values and worker choices are fixture assumptions. City food, housing
// and amenities are queried again after each change to buildings or workers.
void test_granary_activation() {
    constexpr c6::Economic standard{100};
    c6::Game game;
    run(game, "setup 11 22 33");
    run(game, "city 9 1 3839");
    auto& city = game.cities.at(9);
    constexpr int monument = 0, palace = 1, granary = 3;
    constexpr int center = 502;
    constexpr c6::ProductionRules granary_rules{.cost = 65, .type_hash = 0xd26a83b4u};
    c6::CityBuildings buildings;
    buildings.entries.resize(4);
    buildings.SetBuildingLocation(palace, center);
    buildings.SetEraCreatedToGameEra(palace, 0);
    const c6::BuildingCompletion completion{.buildings = buildings, .game_era = 0};
    c6::CityBuildQueue queue;
    queue.buildings_q8.resize(4);
    queue.construction_plots.resize(4, -1);
    queue.SetConstructionPlot(granary, center);
    queue.entries.push_back({{c6::ProductionKind::building, granary}});
    check(!queue.AddProgress(granary_rules, 16639, &completion) &&
              queue.GetConstructionPlot(granary) == center && !buildings.HasBuilding(granary) &&
              buildings.GetEraCreated(granary) == -1, "Granary state before completion");
    c6::GrowthBuilding rows[4]{};
    rows[palace] = {.housing = 1, .entertainment = 2};
    rows[granary] = {.housing = 2, .food = {.base = 1}};
    constexpr std::int32_t plot_food[] = {2, 2, 2};
    c6::GrowthSources sources{rows};
    sources.housing.fresh_water = true;
    sources.food.plot_food = plot_food;
    sources.food.current_era = completion.game_era;
    c6::CityCitizens citizens;
    const auto resolve_inputs = [&] {
        for (const auto index : {palace, granary}) {
            rows[index].present = buildings.HasBuilding(index);
            rows[index].pillaged = buildings.IsPillaged(index);
            rows[index].food.era_created = buildings.GetEraCreated(index);
        }
        return c6::CityGrowth::ResolveInputs(city, sources, citizens, standard);
    };
    citizens.plots.resize(3);
    citizens.AssignCitizenToWorkPlot(0, 0, false);
    citizens.unassigned = city.population;
    citizens.AssignCitizenToWorkPlot(1, 1);
    const auto before = resolve_inputs();
    check(before.food_yield_q8 == 1024 && before.housing == 6 && before.amenities == 2 &&
              c6::CityGrowth::GetHousingFromBuildings(sources) == 1 &&
              c6::CityGrowth::GetFoodSurplus(city, before.food_yield_q8, standard) == 512,
          "Granary initial yields");

    // The building finishes before growth, so its food applies this turn.
    check(queue.DoTurnActivate(granary_rules, 1024, 1024, &completion), "Granary did not complete");
    check(buildings.HasBuilding(granary) && buildings.GetBuildingLocation(granary) == center &&
              !buildings.IsPillaged(granary) && buildings.GetEraCreated(granary) == 0,
          "Granary state after completion");
    check(queue.entries.empty() && queue.GetConstructionPlot(granary) == -1 &&
              queue.overflow_q8 == 1023, "Granary queue after completion");
    const auto first = resolve_inputs();
    check(first.food_yield_q8 == 1280 && first.housing == 8 &&
              c6::CityGrowth::GetHousingFromBuildings(sources) == 3, "Granary completion yields");
    const auto old_population = city.population;
    c6::CityGrowth::DoCityGrowth(city, first, standard);
    check(city.population == 2 && city.growth.GetFood() == 767, "first Granary activation");

    // Supply the next plot choice and order. The production rate is a test input.
    citizens.unassigned += city.population - old_population;
    citizens.AssignCitizenToWorkPlot(2, 1);
    const auto assigned = resolve_inputs();
    check(assigned.food_yield_q8 == 1792 && assigned.housing == 8 &&
              c6::CityGrowth::GetFoodSurplus(city, assigned.food_yield_q8, standard) == 768,
          "food after population change");
    queue.SetConstructionPlot(monument, center);
    queue.entries.push_back({{c6::ProductionKind::building, monument}});
    check(!queue.DoTurnActivate({.cost = 60}, 1280, 1280, &completion), "unexpected Monument completion");
    check(queue.entries.size() == 1 && queue.overflow_q8 == 0 &&
              queue.GetCurrentBuildProgress() == 2303 && queue.GetConstructionPlot(monument) == center &&
              !buildings.HasBuilding(monument), "Monument did not consume overflow once");
    const auto second = resolve_inputs();
    c6::CityGrowth::DoCityGrowth(city, second, standard);
    check(city.population == 2 && city.growth.GetFood() == 1535 &&
              second.food_yield_q8 == 1792 && second.housing == 8, "second Granary activation");
}

void test_validation() {
    c6::Game game;
    reject(game, "draw gameplay 8");
    reject(game, "city 1 1 0");
    reject(game, "snapshot");
    reject(game, "setup 1 2 3 extra");
    reject(game, "setup 1 2 -3");
    reject(game, "restore c6-game-v1 0 0 0");
    (void)run(game, "setup 1 2 3");
    (void)run(game, "city 5 1 2147483647");
    for (const auto* line : {"", "turn", "setup 1 2 3", "draw unknown 9", "draw map 65536",
                            "draw gameplay 1 extra", "draw policy 1.2", "city -1 1 0",
                            "city 5 1 0", "city 7 0 0", "city 7 1 -1", "city 7 1 0 extra",
                            "growth 9 20", "growth 5 1", "growth 5 0 extra",
                            "combat 256", "combat 256 256 100 0 0 0 256 1 24 0 0 7",
                            "combat 256 256 100 -1 16777216 1587009065 256 1 24 0 0 0",
                            "snapshot extra", "restore c6-game-v2"}) {
        reject(game, line);
    }
    reject(game, std::string(combat) + " extra");
    const auto snapshot = run(game, "snapshot");
    reject(game, "restore " + snapshot.substr(0, snapshot.size() - 1) + " extra");
    reject(game, "restore c6-game-v1 1 0 0 0 256 2 0 0 0 0 3 0 0 0 0 0");
    reject(game, "restore c6-game-v1 1 0 0 0 1 2 0 0 0 0 3 0 0 0 0 2 5 1 0 5 1 0");
}

void test_one_line() {
    c6::Game game;
    std::istringstream input("setup 1 2 3\ndraw map 0\n");
    std::ostringstream output;
    c6::game_command(input, output, game);
    check(output.str() == "ok\n" && game.map.calls == 0, "command read the next line");
    c6::game_command(input, output, game);
    check(output.str() == "ok\n0\n" && game.map.calls == 1, "next command could not resume");
}

}  // namespace

int main() {
    try {
        test_sync_access();
        test_phase_access();
        test_resume();
        test_granary_activation();
        test_validation();
        test_one_line();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
