#include "c6/game.hpp"
#include "c6/hotseat.hpp"
#include "c6/found_city.hpp"
#include "c6/upkeep.hpp"
#include "c6/score.hpp"
#include "c6/turn.hpp"
#include "c6/production.hpp"

#include <cstdlib>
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

std::string run(auto& game, const std::string& line) {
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

void test_hotseat_rules(const char* path) {
    c6::GameSession session;
    for (auto line : {"setup 11 22 33", "city 9 1 0", "city 6 1 0"}) run(session, line);
    // Batch 8258 inferred entry to Culture, followed by Technologies.
    session.game.gameplay.calls = 30;
    session.game.gameplay.seed = 899892879;
    run(session, std::string("hotseat-rules 9 6 \"") + path + "\"");
    const auto& params = session.game.GetParameters();
    const auto* world = session.capital(0).districts.world;
    check(world && world->plot_influence.max_distance == params.PLOT_INFLUENCE_MAX_ACQUIRE_DISTANCE() &&
          world->plot_influence.resource_cost == -105 && params.CULTURE_COST_LATER_PLOT_MULTIPLIER() == 6,
          "catalog parameters feed live border expansion");
    const auto& player = session.player(0);
    check(session.game.gameplay.calls == 75 && session.game.gameplay.seed == 2369312128u,
          "both XP2 graphs consumed gameplay draws in order");
    check(player.tech_rules.GetTechCost(0) == 25 && player.civic_rules.GetCivicCost(0) == 20 &&
          player.tech_rules.definitions.at(2).type_name == "TECH_MINING" &&
          player.civic_rules.definitions.at(8).type_name == "CIVIC_POLITICAL_PHILOSOPHY",
          "stock research costs and IDs");
    for (auto line : {"builders", "step", "step"}) run(session, line);
    const auto before = session.game.gameplay;
    check(run(session, "technologies 0").find(" 2 TECH_MINING 25") != std::string::npos &&
          run(session, "civics 0") == "1 0 CIVIC_CODE_OF_LAWS 20\n", "initial XP2 choices");
    for (auto line : {"research 0 5", "civic 0 8", "build 0 9 2"}) {
        try {
            run(session, line);
            throw std::runtime_error(std::string("missing prerequisite accepted for ") + line);
        } catch (const std::invalid_argument&) {}
    }
    run(session, "research 0 2");
    run(session, "civic 0 0");
    check(player.techs.GetResearchingTech() == 2 && player.culture.GetProgressingCivic() == 0 &&
          session.player(1).techs.GetResearchQueue().empty() && session.game.gameplay == before,
          "catalog choices apply to the active player without gameplay draws");
    run(session, "move 0 65536 501");
    const auto wait_for_tech = [&](int tech) {
        for (int round = 0; round < 14 && !player.techs.HasTech(player.tech_rules, tech); ++round)
            for (auto line : {"end 0", "step", "end 1", "end 62", "step", "end 63", "step", "step", "step"})
                run(session, line);
    };
    wait_for_tech(2);
    check(player.techs.HasTech(player.tech_rules, 2) && !player.techs.HasTech(player.tech_rules, 0),
          "Mining completed independently of Pottery");
    run(session, "improve 0 65536 1");
    try {
        run(session, "build 0 9 2");
        throw std::runtime_error("Mining unlocked the Granary");
    } catch (const std::invalid_argument&) {}
    run(session, "research 0 0");
    wait_for_tech(0);
    check(player.techs.HasTech(player.tech_rules, 0) && player.culture.HasCivic(player.civic_rules, 0),
          "Pottery and Code of Laws completed at stock costs");
    run(session, "build 0 9 2");
}

void test_hotseat() {
    c6::GameSession session;
    run(session, "setup 11 22 33");
    run(session, "city 9 1 3839");
    run(session, "city 6 1 0");
    const auto unchanged = run(session, "snapshot");
    for (auto line : {"hotseat 9 9", "hotseat 9 7", "hotseat 6 9 extra", "hotseat-rules 9 6", "hotseat-rules 9 6 \"\""}) {
        try {
            run(session, line);
            throw std::runtime_error("accepted invalid hotseat setup");
        } catch (const std::invalid_argument&) {}
        check(run(session, "snapshot") == unchanged, "setup rejection lost starting cities");
    }
    check(run(session, "hotseat 9 6") == "1 -1 -1 0 0\n", "start before first world update");
    check(run(session, "technologies 0") == "1 0 - 5\n" && run(session, "civics 1") == "1 0 - 3\n",
          "short graph choices");
    const auto& game = session.game;
    const auto& turns = session.turns();
    const auto& owner = session.player(0);
    const auto& city = session.capital(0);
    const auto& other = session.capital(1);
    const auto& research = owner.techs.GetResearchQueue();
    const auto& civics = owner.culture.GetCivicQueue();
    check(&research == &owner.techs.queue && &civics == &owner.culture.queue &&
          research.empty() && civics.empty() && !game.gameplay.calls, "live empty queue references");
    const auto reject_order = [&](const char* line) {
        const auto before = turns;
        const auto random = game.gameplay;
        const auto pending = session.pending();
        const auto first = run(session, "inspect 0"), second = run(session, "inspect 1");
        std::istringstream fields(line);
        std::ostringstream result;
        try {
            c6::game_command(fields, result, session);
            throw std::runtime_error(std::string("accepted invalid order ") + line);
        } catch (const std::invalid_argument&) {}
        check(result.str().empty() && turns == before && pending == session.pending() &&
              first == run(session, "inspect 0") && second == run(session, "inspect 1") &&
              same_random(game.gameplay, random), std::string("rejected order changed state ") + line);
    };

    reject_order("end 0");
    check(run(session, "step") == "1 0 0 0 0\n" && !game.gameplay.calls && city.city.population == 1,
          "selection precedes first upkeep");
    reject_order("research 0 0");
    reject_order("citizen 0 9 501");
    reject_order("focus 0 9 1 0 1");
    check(run(session, "step") == "1 0 0 1 0\n" && session.ready(0) &&
          run(session, "inspect 0") == "9 2 511 -1 0 1280 1 0 0\n" &&
          city.citizens.assigned == 2 && city.turn.culture.GetCurrentCityCulture() == 409 &&
          city.turn.culture.GetNextPlot() >= 0 && game.gameplay.seed == 3548745448u,
          "first activation earns gold, grows, reassigns and chooses a border plot");
    check(static_cast<unsigned>(turns.players[0].blocking_state) == 0xe162694fu,
          "empty queue is the first automatic blocker");
    const auto unforced = run(session, "plots 0");
    const auto initial_random = game.gameplay;
    check(unforced == "3 502 1 0 0 503 1 1 0 501 1 1 0\n", "managed plots in city order");
    for (auto line : {"citizen 1 6 523", "citizen 0 6 501", "citizen 0 9 -1", "citizen 0 9 1144",
                      "citizen 0 9 502", "citizen 0 9 547", "citizen 0 9 523", "citizen 0 9 501 extra",
                      "focus 0 9 6 0 1", "focus 0 9 1 2 1", "focus 0 9 1 1 2", "plots 62"})
        reject_order(line);
    check(run(session, "plots 0") == unforced && !city.citizens.focus.at(1).favored,
          "rejected orders preserve workers and focus");
    run(session, "citizen 0 9 501");
    run(session, "focus 0 9 1 0 1");
    run(session, "focus 0 9 2 1 1");
    check(city.citizens.focus[1].favored && city.citizens.focus[2].disfavored &&
          !other.citizens.focus.at(1).favored && !other.citizens.focus.at(2).disfavored &&
          run(session, "plots 0") == "3 502 1 0 0 503 1 1 0 501 1 1 1\n",
          "worker locks survive independent focus changes");
    run(session, "citizen 0 9 501");
    run(session, "focus 0 9 1 0 0");
    run(session, "focus 0 9 2 1 0");
    check(run(session, "plots 0") == unforced && !city.citizens.focus[1].favored &&
          !city.citizens.focus[2].disfavored && same_random(initial_random, game.gameplay) &&
          session.ready(0) && !session.processing(), "unlock, clear focus and drain orders without draws");
    check(owner.techs.overflow_q8 == 640 && owner.culture.overflow_q8 == 332 &&
          owner.scoring->cached_score == 7 && owner.faith->inputs.world.players[0].faith_q8 == 128 &&
          owner.techs.GetScienceYield(owner.science) == 768 && !other.city.growth.GetFood() &&
          session.player(1).treasury.GetGoldBalance() == 0, "upkeep reads population before growth");
    for (auto line : {"step", "end 1", "end 64", "end -1", "build 0 6 0", "build 0 9 1",
                      "build 0 9 2", "build 0 9 4", "civic 0 1", "research 1 0", "research 0 1",
                      "research 0 -1", "research 0 0 extra", "civic 0 10", "snapshot", "growth 9 1"})
        reject_order(line);
    run(session, "research 0 0");
    run(session, "civic 0 0");
    run(session, "build 0 9 0");
    check(turns.players[0].blocking_state == 0 && research == std::vector{0} && civics == std::vector{0} &&
          game.gameplay.calls == 1 && run(session, "inspect 0") == "9 2 511 0 0 1280 1 1 0 1 0\n",
          "orders reach the actual research, culture and capital queues");
    check(run(session, "end 0") == "1 0 1 0 0\n" && game.gameplay.calls == 1, "human handoff");
    reject_order("end 0");
    reject_order("end 1");
    run(session, "step");
    run(session, "research 1 0");
    check(run(session, "inspect 1") == "6 1 512 -1 0 1280 2 1 0 0\n" &&
          game.gameplay.seed == 819509505u && session.ready(1), "second owner independent upkeep");

    const auto finish_round = [&] {
        run(session, "end 1");
        const auto random = game.gameplay;
        for (auto id : {62, 63}) {
            check(turns.ActivePlayer() == id && session.pending() == -1, "missing NPC decision boundary");
            reject_order("step");
            reject_order("force 62");
            run(session, "end " + std::to_string(id));
            check(session.pending() == id && session.processing() && turns.players[id].ai_updates == 100 &&
                  !turns.players[id].turn_complete, "queued external choice before delivery");
            reject_order(id == 62 ? "end 62" : "end 63");
            run(session, "step");
            check(session.pending() == -1 && !session.processing() && turns.players[id].turn_complete,
                  "drain NPC completion");
        }
        check(turns.IsNewTurn() && turns.phase == -1 && !owner.culture.completed_this_turn &&
              same_random(random, game.gameplay), "round end before next activation");
        run(session, "step");
        check(!session.ready(0) && same_random(random, game.gameplay), "selection without repeated upkeep");
        run(session, "step");
    };
    finish_round();
    check(run(session, "inspect 0") == "9 2 1023 0 2304 2560 3 0 1 0\n" &&
          research.empty() && owner.techs.HasTech(owner.tech_rules, 0) &&
          owner.culture.progress_q8[0] == 741 && owner.scoring->cached_score == 8 &&
          owner.turn == 2 && game.gameplay.seed == 745227174u,
          "round two includes stored science and production in live queues");
    reject_order("research 0 0");
    run(session, "research 0 1");
    run(session, "end 0");
    run(session, "step");
    check(other.queue.overflow_q8 == 2048, "second owner retained idle production");
    run(session, "build 1 6 2");
    finish_round();
    check(civics.empty() && owner.culture.HasCivic(owner.civic_rules, 0) &&
          research == std::vector{1}, "tech and civic queues advance independently");
    run(session, "civic 0 1");
    for (int round = 3; round <= 15; ++round) {
        run(session, "end 0");
        run(session, "step");
        if (round == 6) check(game.gameplay.calls == 12 && game.gameplay.seed == 65001183,
                              "six rounds of border RNG");
        if (round < 15) finish_round();
    }
    for (const auto* capital : {&city, &other}) {
        const auto& culture = capital->turn.culture;
        const auto& tiles = capital->yields->rules.plots;
        int owned = 0;
        for (const auto index : capital->plot_state.plots) {
            const auto& tile = tiles.at(index);
            if (tile.owner != capital->key.owner) continue;
            check(tile.city_id == capital->key.id && tile.effects, "owned plots retain city yield effects");
            ++owned;
        }
        check(owned == 3 + culture.plots_from_culture && capital->citizens.plots.size() == 37 && culture.plots_from_culture > 0 &&
              culture.plots_from_culture == culture.plots_acquired,
              "each culture expansion annexes one plot in the live city radius");
    }
    check(city.buildings.HasBuilding(0) &&
          other.buildings.HasBuilding(2) && other.queue.entries.empty() &&
          other.city.growth.GetFood() == 4096 && other.queue.overflow_q8 > 0 &&
          game.gameplay.calls == 30 && game.gameplay.seed == 4105219685u,
          "both orders complete, Granary changes food on its completion turn");
    const auto& acquired = other.yields->rules.plots;
    const auto before_order = game.gameplay;
    bool locked = false;
    for (std::size_t i = 1; i < other.plot_state.plots.size(); ++i) {
        const auto plot = other.plot_state.plots[i];
        if (plot == 523 || plot == 525 || acquired.at(plot).owner != 1) continue;
        run(session, "citizen 1 6 " + std::to_string(plot));
        locked = other.citizens.GetPlotForcedWorkers(i) == 1 && other.citizens.GetPlotIndexWorkers(i) == 1;
        break;
    }
    check(locked && same_random(before_order, game.gameplay), "second player can work a culture acquisition");
    run(session, "force 1");
    check(!other.queue.overflow_q8 && game.map.calls == 0 && game.policy.calls == 0 &&
          game.gameplay.calls == 30 && game.map.seed == 22 && game.policy.seed == 33,
          "forced completion clears idle overflow without additional randomness");
}

void test_hotseat_purchases() {
    c6::GameSession session;
    for (auto line : {"setup 11 22 33", "city 9 1 0", "city 6 1 0", "hotseat 9 6", "step", "step"})
        run(session, line);
    const auto& city = session.capital(0);
    auto& treasury = session.player(0).treasury;
    const auto random = session.game.gameplay;
    const auto land = run(session, "land 0");
    const auto reject = [&](const char* line) {
        const auto before = run(session, "inspect 0");
        const auto offers = run(session, "land 0");
        try {
            run(session, line);
            throw std::runtime_error(std::string("accepted purchase ") + line);
        } catch (const std::invalid_argument&) {}
        check(before == run(session, "inspect 0") && offers == run(session, "land 0") &&
              same_random(random, session.game.gameplay) && session.ready(0), "purchase rejection mutated state");
    };
    check(land.find(" 547 25 ") != std::string::npos, "first ring quote");
    treasury.SetGoldBalance(25 * 256 - 1);
    reject("buy-plot 0 9 547");
    treasury.SetGoldBalance(25 * 256);
    for (auto line : {"buy-plot 0 6 547", "buy-plot 1 6 569", "buy-plot 0 9 502", "buy-plot 0 9 524",
                      "buy-plot 0 9 591", "buy-plot 0 9 -1", "buy-plot 0 9 1144", "land 63"})
        reject(line);
    run(session, "buy-plot 0 9 547");
    check(!treasury.GetGoldBalance() && city.turn.culture.plots_acquired == 1 &&
          !city.turn.culture.plots_from_culture && city.turn.culture.GetNextPlot() == -1 &&
          city.yields->rules.plots.at(547).city_id == 9 && run(session, "land 0") != land,
          "debit and annex once without raising the next culture threshold");
    run(session, "citizen 0 9 547");
    const auto& map = city.yields->rules.map;
    const auto* bought = map.GetPlot(547);
    check(city.citizens.IsPlotForceWorked(map, bought) &&
          city.citizens.IsPlotWorked(map, bought->location) && city.yields->GetPlotWorkers(*bought) == 1 &&
          !session.capital(1).citizens.IsPlotWorked(map, bought),
          "citizen assignment and yield queries agree on the purchased plot and its owner");
    treasury.SetGoldBalance(240 * 256 - 1);
    reject("buy-building 0 9 0");
    treasury.SetGoldBalance(500 * 256);
    for (auto line : {"buy-plot 0 9 547", "buy-building 0 9 2", "buy-building 0 9 1", "buy-building 0 9 3",
                      "buy-building 0 6 0", "buy-building 1 6 0"})
        reject(line);
    run(session, "buy-building 0 9 0");
    check(city.buildings.HasBuilding(0) && treasury.GetGoldBalance() == 260 * 256 &&
          !session.capital(1).buildings.HasBuilding(0) && !session.player(1).treasury.GetGoldBalance() &&
          same_random(random, session.game.gameplay), "Monument payment and creation are local to the active city");
    reject("buy-building 0 9 0");
    for (auto line : {"research 0 0", "end 0", "step", "end 1", "end 62", "step", "end 63", "step",
                      "step", "step"})
        run(session, line);
    check(run(session, "land 0").find(" 591 150 ") != std::string::npos,
          "new adjacency and half the technology graph raise the ring two quote to 150");
    const auto after_research = session.game.gameplay;
    const auto balance = treasury.GetGoldBalance();
    run(session, "buy-building 0 9 2");
    check(city.buildings.HasBuilding(2) && treasury.GetGoldBalance() == balance - 260 * 256 &&
          same_random(after_research, session.game.gameplay), "research enables the Granary at its own price");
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
        c6::Game game;
        check(&game.GetParameters() == &game.parameters && game.GetParameters().CITY_MAX_BUY_PLOT_RANGE() == 3,
              "game owns global parameters");
        test_sync_access();
        test_phase_access();
        test_resume();
        test_granary_activation();
        test_validation();
        test_hotseat();
        if (const auto* path = std::getenv("C6_XP2_RESEARCH_DB")) test_hotseat_rules(path);
        test_hotseat_purchases();
        test_one_line();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}

#if 0 // XP2 scaffold
// GameCore::Game::Instance
// XP2 test 0x2660bf0
void test_0x2660bf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2660bf0";
}
// XP2 test 0x2667a40
void test_0x2667a40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2667a40";
}
// XP2 test 0x2667a50
void test_0x2667a50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2667a50";
}
// XP2 test 0x2cb3d90
void test_0x2cb3d90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2cb3d90";
}
// XP2 test 0x2661690
void test_0x2661690() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2661690";
}
// XP2 test 0x26617c0
void test_0x26617c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26617c0";
}
// XP2 test 0x2667800
void test_0x2667800() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2667800";
}
// XP2 test 0x290d950
void test_0x290d950() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290d950";
}
// XP2 test 0x2d7b500
void test_0x2d7b500() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d7b500";
}
// XP2 test 0x21043e0
void test_0x21043e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21043e0";
}
// XP2 test 0x1fcc330
void test_0x1fcc330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcc330";
}
// XP2 test 0x21043d0
void test_0x21043d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21043d0";
}
// XP2 test 0x21043f0
void test_0x21043f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21043f0";
}
// XP2 test 0x27a1060
void test_0x27a1060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27a1060";
}
// XP2 test 0x2667830
void test_0x2667830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2667830";
}
// XP2 test 0x2661d00
void test_0x2661d00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2661d00";
}
// XP2 test 0x2661d20
void test_0x2661d20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2661d20";
}
// XP2 test 0x2661dc0
void test_0x2661dc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2661dc0";
}
// XP2 test 0x2661dd0
void test_0x2661dd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2661dd0";
}
// XP2 test 0x2661de0
void test_0x2661de0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2661de0";
}
// XP2 test 0x2660620
void test_0x2660620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2660620";
}
// XP2 test 0x2660630
void test_0x2660630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2660630";
}
#endif // XP2 scaffold
