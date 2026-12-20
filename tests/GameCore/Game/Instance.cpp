#include "GameCore/Game/Instance/ComponentEntry.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/Score/Player.hpp"
#include "Simulation/GameCommand.hpp"
#include "Simulation/SyncRandomVariable.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Research.hpp"
#include "Simulation/Hotseat.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/MoveList.hpp"
#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/Operations/XP2/Pillage.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/City/BuildQueue.hpp"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace GameCore::AI {
struct MilitaryTest {
    static const auto& Losses(const Military& military) { return military.m_turnsCitiesTaken; }
};
}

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
    Simulation::game_command(input, output, game);
    return output.str();
}

void reject(GameCore::Game::Instance& game, const std::string& line) {
    const bool initialized = game.initialized;
    const auto before = initialized ? run(game, "snapshot") : std::string{};
    std::istringstream input(line);
    std::ostringstream output;
    try {
        Simulation::game_command(input, output, game);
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

bool same_random(const GameCore::Random& a, const GameCore::Random& b) {
    return a.seed == b.seed && a.calls == b.calls && a.resets == b.resets &&
           a.locks == b.locks && a.sync == b.sync;
}

void test_sync_access() {
    GameCore::Game::Instance game;
    const auto& view = game;
    bool changed = false;
    Simulation::SyncRandomVariable tracked{game.gameplay, &changed};
    Simulation::SyncRandomVariable detached{game.map, nullptr};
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
    const GameCore::Game::Instance game;
    GameCore::Phase::Processor processor;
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
    GameCore::Game::Instance game;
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
    GameCore::Game::Instance copied(game);
    check(same_random(copied.gameplay, game.gameplay), "copy lost gameplay state");
    GameCore::Game::Instance restored;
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
    constexpr Simulation::Economic standard{100};
    GameCore::Game::Instance game;
    run(game, "setup 11 22 33");
    run(game, "city 9 1 3839");
    auto& city = game.cities.at(9);
    constexpr int monument = 0, palace = 1, granary = 3;
    constexpr int center = 502;
    constexpr Simulation::ProductionRules granary_rules{.cost = 65, .type_hash = 0xd26a83b4u};
    GameCore::City::Buildings buildings;
    buildings.entries.resize(4);
    buildings.SetBuildingLocation(palace, center);
    buildings.SetEraCreatedToGameEra(palace, 0);
    const Simulation::BuildingCompletion completion{.buildings = buildings, .game_era = 0};
    GameCore::City::BuildQueue queue;
    queue.buildings_q8.resize(4);
    queue.construction_plots.resize(4, -1);
    queue.SetConstructionPlot(granary, center);
    queue.entries.push_back({{Simulation::ProductionKind::building, granary}});
    check(!queue.AddProgress(granary_rules, 16639, &completion) &&
              queue.GetConstructionPlot(granary) == center && !buildings.HasBuilding(granary) &&
              buildings.GetEraCreated(granary) == -1, "Granary state before completion");
    GameCore::Definition::Building_XP2 rows[4]{};
    rows[palace] = {1, 2, false};
    rows[granary] = {2, 0, false};
    rows[granary].food.base = 1;
    constexpr std::int32_t plot_food[] = {2, 2, 2};
    Simulation::GrowthSources sources{rows};
    sources.housing.fresh_water = true;
    sources.food.plot_food = plot_food;
    sources.food.current_era = completion.game_era;
    GameCore::City::Citizens citizens;
    const auto resolve_inputs = [&] {
        for (const auto index : {palace, granary}) {
            rows[index].present = buildings.HasBuilding(index);
            rows[index].pillaged = buildings.IsPillaged(index);
            rows[index].food.era_created = buildings.GetEraCreated(index);
        }
        return GameCore::City::Growth::ResolveInputs(city, sources, citizens, standard);
    };
    citizens.plots.resize(3);
    citizens.AssignCitizenToWorkPlot(0, 0, false);
    citizens.unassigned = city.population;
    citizens.AssignCitizenToWorkPlot(1, 1);
    const auto before = resolve_inputs();
    check(before.food_yield_q8 == 1024 && before.housing == 6 && before.amenities == 2 &&
              GameCore::City::Growth::GetHousingFromBuildings(sources) == 1 &&
              GameCore::City::Growth::GetFoodSurplus(city, before.food_yield_q8, standard) == 512,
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
              GameCore::City::Growth::GetHousingFromBuildings(sources) == 3, "Granary completion yields");
    const auto old_population = city.population;
    GameCore::City::Growth::DoCityGrowth(city, first, standard);
    check(city.population == 2 && city.growth.GetFood() == 767, "first Granary activation");

    // Supply the next plot choice and order. The production rate is a test input.
    citizens.unassigned += city.population - old_population;
    citizens.AssignCitizenToWorkPlot(2, 1);
    const auto assigned = resolve_inputs();
    check(assigned.food_yield_q8 == 1792 && assigned.housing == 8 &&
              GameCore::City::Growth::GetFoodSurplus(city, assigned.food_yield_q8, standard) == 768,
          "food after population change");
    queue.SetConstructionPlot(monument, center);
    queue.entries.push_back({{Simulation::ProductionKind::building, monument}});
    check(!queue.DoTurnActivate({.cost = 60}, 1280, 1280, &completion), "unexpected Monument completion");
    check(queue.entries.size() == 1 && queue.overflow_q8 == 0 &&
              queue.GetCurrentBuildProgress() == 2303 && queue.GetConstructionPlot(monument) == center &&
              !buildings.HasBuilding(monument), "Monument did not consume overflow once");
    const auto second = resolve_inputs();
    GameCore::City::Growth::DoCityGrowth(city, second, standard);
    check(city.population == 2 && city.growth.GetFood() == 1535 &&
              second.food_yield_q8 == 1792 && second.housing == 8, "second Granary activation");
}

void test_validation() {
    GameCore::Game::Instance game;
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
    Simulation::GameSession session;
    for (auto line : {"setup 11 22 33", "city 9 1 0", "city 6 1 0"}) run(session, line);
    // Batch 8258 inferred entry to Culture, followed by Technologies.
    session.game.gameplay.calls = 30;
    session.game.gameplay.seed = 899892879;
    run(session, std::string("hotseat-rules 9 6 \"") + path + "\"");
    const auto& indices = session.game.GetGlobalAi().indices;
    using namespace GameCore::AI;
    check(indices.tactics.MOVE_FIRST_TURN_SETTLER == MoveType{0} && indices.tactics.MOVE_TO_SAFETY == MoveType{1} &&
          indices.tactics.MOVE_PROMOTE_UNIT == MoveType{17} && indices.tactics.MOVE_PLUNDER_TRADER == MoveType{23} &&
          indices.tactics.MOVE_AIR_REBASE == MoveType{28} && indices.tactics.MOVE_AIR_ASSAULT == MoveType{29} &&
          indices.tactics.MOVE_BARBARIAN_RAMPAGE == MoveType{32} && indices.tactics.MOVE_RELIGIOUS_HEAL == MoveType{33} &&
          indices.tactics.MOVE_ATTACK_SUPPORT_FORMATION == MoveType{34} && indices.tactics.MOVE_ROCKBAND == MoveType{35} &&
          indices.tactics.MOVE_ZOMBIE_HORDE == MoveType{-1}, "stock moves use row order including late expansion rows");
    check(indices.tactics.TARGET_MY_CITY == AiTargetType{0} && indices.tactics.TARGET_NEUTRAL_CIVILIAN == AiTargetType{5} &&
          indices.tactics.TARGET_CIVILIAN == AiTargetType{6} && indices.tactics.TARGET_RELIGIOUS_UNIT == AiTargetType{7} &&
          indices.tactics.TARGET_SCRIPT_SUPPLIED == AiTargetType{18} && indices.tactics.TARGET_DISASTER_CAPABLE == AiTargetType{-1},
          "stock target literals and missing disaster target");
    check(indices.pseudo_yields.PSEUDOYIELD_UNIT_EXPLORER == GameCore::PseudoYieldTypes{17} &&
          indices.events.AI_EVENT_MANAGE_GREAT_PERSON == AiEvent{5} && indices.events.AI_EVENT_GAIN_CIVIC == AiEvent{-1} &&
          indices.settlement.YIELD_INNER == CitySiteConditions{3} &&
          indices.settlement.SETTLEMENT_DECAY_AMOUNT == CitySettlementPreferences{3} &&
          indices.tactics.DEFAULT_NAVAL_SCOUTS == AiScoutUseType{1} && indices.ROUTE_RAILROAD == GameCore::RouteTypes{4},
          "stock AI indices from the active rules catalog");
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
    // Copy from the session's actual factory after the temporary SQL binding
    // has gone away. Keep the test manager off the hotseat turn scheduler.
    namespace BT = GameCore::AI::BehaviorTree;
    const BT::Factory* factory{};
    auto disconnect = session.units().game.GetSignals().unit_created.Subscribe([&](auto*, const auto*) {
        check(!GameCore::Context::Globals::GetGameplayDatabase(), "catalog binding escaped tree setup");
        factory = &BT::Factory::Get();
    });
    run(session, "builders");
    disconnect();
    check(factory && factory == session.game.components->GetComponentByName("BehaviorTreeFactory"),
          "builder callback resolved the catalog session's factory");
    {
        GameCore::Player::Instance owner;
        GameCore::AI::Control::Manager control;
        owner.id = 62;
        owner.ai_control = &control;
        owner.player_signals = std::make_unique<GameCore::Player::Signals>();
        BT::Manager manager;
        manager.Initialize(&owner);
        BT::BehaviorTree copy;
        factory->CopyBehaviorTree(copy, "Free Cities Assault", "Free Cities", manager);
        check(copy.nodeCount() == 16 && copy.editDecisions().at(0).Jump == 16 &&
              copy.editDefinitions().at(4).NodeType == BT::NODE_TYPE::NT_CITY_THREATENED,
              "catalog supplied the complete Free Cities Assault sequence");
        auto& move = copy.editDefinitions().at(8).Data.get<BT::OperationMoveData>();
        check(move.NearestUnit.Get() && *move.NearestUnit.Get() == 2 &&
              move.InterUnitDistance.Get() && *move.InterUnitDistance.Get() == 2,
              "catalog movement defaults survive copying into the local blackboard");
    }
    for (auto line : {"step", "step"}) run(session, line);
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
    for (auto line : {"end 0", "step", "end 1", "step", "step"}) run(session, line);
    const auto& barb = session.player(63);
    for (int i = 0; i < std::ssize(barb.tech_rules.definitions); ++i)
        check(barb.techs.HasTech(barb.tech_rules, i) ==
              (barb.tech_rules.HasTech(i) && barb.tech_rules.definitions[i].IsBarbarianFree()),
              "first barbarian turn uses catalog technology grants");
    for (int i = 0; i < std::ssize(barb.civic_rules.definitions); ++i)
        check(barb.culture.HasCivic(barb.civic_rules, i) ==
              (barb.civic_rules.HasCivic(i) && barb.civic_rules.definitions[i].IsBarbarianFree()),
              "first barbarian turn uses catalog civic grants");
    for (int i = 0; i < 3; ++i) run(session, "step");
    const auto wait_for_tech = [&](int tech) {
        for (int round = 0; round < 14 && !player.techs.HasTech(player.tech_rules, tech); ++round)
            for (auto line : {"end 0", "step", "end 1", "step", "step", "step", "step", "step"})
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

void test_barbarian_knowledge() {
    const auto play = [](bool research) {
        Simulation::GameSession session;
        for (auto line : {"setup 11 22 33", "city 9 1 3839", "city 6 1 0", "hotseat 9 6", "step", "step"})
            run(session, line);
        if (research) run(session, "research 0 0");
        run(session, "civic 0 0");
        const auto& barb = session.player(63);
        const auto owns = [&](int id) { return session.player(id).techs.HasTech(barb.tech_rules, 0); };
        for (int turn = 1; turn <= 3; ++turn) {
            for (auto line : {"end 0", "step", "end 1"}) run(session, line);
            const auto before = session.game.gameplay;
            run(session, "step");
            check(session.turns().ActivePlayer() == 63 && !owns(1) && !owns(62) &&
                  owns(0) == (turn >= 2 && research) && owns(63) == (turn > 2 && research) &&
                  !barb.culture.HasCivic(barb.civic_rules, 0), "knowledge before barbarian activation");
            run(session, "step");
            check(owns(63) == owns(0) && !barb.techs.HasTech(barb.tech_rules, 1) &&
                  barb.culture.HasCivic(barb.civic_rules, 0) == (turn == 3) &&
                  barb.techs.GetResearchQueue().empty() && barb.culture.GetCivicQueue().empty() &&
                  same_random(before, session.game.gameplay), "barbarian knowledge follows live major ownership");
            if (turn < 3) for (int i = 0; i < 3; ++i) run(session, "step");
        }
        return session.game.gameplay;
    };
    const auto learned = play(true);
    check(learned.calls == 6 && same_random(learned, play(false)), "research choice changed gameplay draws");
}

void test_hotseat_centers() {
    const auto start = [](Simulation::GameSession& session) {
        for (auto line : {"setup 11 22 33", "city 65545 1 0", "city 131078 2 0",
                          "hotseat-camps 65545 131078 1 3 units 1 15"})
            run(session, line);
        const auto& build = *session.barbarians().build;
        const auto& game = session.units().game;
        for (int owner : {0, 1}) {
            const auto& city = session.capital(owner);
            const auto* district = city.GetDistrict();
            const auto* roster = game.players.at(owner).GetDistricts();
            const auto index = city.plot_state.center;
            const auto& plot = build.game.plots.at(index);
            const auto key = plot.GetDistrict();
            check(district && roster && roster->sites && roster->GetCount() == 1 &&
                  &roster->sites->terrain.builder == &build && roster->sites->EditDistrict(key) == district &&
                  key.IsValid() && key == district->GetComponentID(build.yields) && int(key.GetOwner()) == owner &&
                  city.GetDistricts().GetList() == std::vector<unsigned>{key.GetID()} &&
                  city.GetDistricts().Find(key.GetID()) == district && district->GetCity(*roster->sites) == &city,
                  "player, city and map resolve the same district and full city ID");
            const auto* view = build.yields.FindCity(owner, city.GetID());
            check(plot.city && plot.district == district->GetType() && district->IsComplete() &&
                  district->IsCityCenter(*roster->sites) && build.yields.plots.at(index).district == &district->state &&
                  view && view->key == city.key && view->districts.size() == 1 && view->districts[0] == &district->state,
                  "completed center is shared by the yield and spotting views");
        }
        const auto& free = game.players.at(62);
        check(free.GetTargets().boundTo(free) && free.GetTargets().GetReleaseTurn() == 0 &&
              !free.GetTargets().GetKnowledgeBase().NumKnownCities() &&
              game.visibility->GetVisibility(62).IsRevealed(session.capital(0).GetLocation()) &&
              !game.visibility->GetVisibility(62).IsVisible(session.capital(0).GetLocation()),
              "Free Cities starts with revealed terrain and no observations before activation");
        check(game.players.at(63).GetTargets().GetKnowledgeBase().NumKnownCities() == 0,
              "registration alone does not reveal cities");
    };
    const auto discover = [](Simulation::GameSession& session) {
        for (auto line : {"step", "step", "end 0", "step", "end 1", "step", "step"}) run(session, line);
        const auto& units = session.units();
        const auto& manager = session.barbarians();
        const auto& knowledge = units.game.players.at(63).GetTargets().GetKnowledgeBase();
        const auto& sight = units.game.visibility->GetVisibility(63);
        auto& scout = *manager.player->units.at(0)->record;
        const auto distance = [&](int owner) {
            return units.game.map->GetPlotDistance(scout.GetLocation(), session.capital(owner).GetLocation());
        };
        const int owner = distance(0) < distance(1) ? 0 : 1;
        const auto& city = session.capital(owner);
        const auto key = manager.build->game.plots.at(city.plot_state.center).GetDistrict();
        check(scout.ai_type == 2 && !sight.IsRevealed(city.GetLocation()) && knowledge.NumKnownCities() == 0,
              "first scout starts outside capital sight");
        const auto before = session.game.gameplay;
        const auto delta = distance(owner) - scout.GetSightRange();
        units.unit_sight->ChangeSightRange(scout, delta);
        check(sight.IsVisible(city.GetLocation()) && knowledge.NumKnownCities() == 1 &&
              scout.GetBarbarianTargetPlayer() == GameCore::PlayerTypes{owner} && manager.allowed_raid_turn.at(owner) > manager.current_turn,
              "scout sight updates both targets and the affiliated tribe");
        const auto& known = knowledge.GetKnownCity(0u);
        check(known.GetId() == city.GetComponentID() && known.m_location == city.GetLocation() &&
              known.GetPopulation() == city.city.GetPopulation() && known.IsCapitalCity() &&
              known.IsOriginalCapitalCity() && known.m_cityDistricts.at(city.GetDistrict()->GetType()) &&
              known.m_hasBuildings.at(1) && known.m_cityDefenses.size() == 1 &&
              known.m_cityDefenses.front().DistrictId == key && known.TimeSinceSeen() == 0,
              "first observation reads the live capital, Palace and district defenses");
        units.unit_sight->ChangeSightRange(scout, -delta);
        check(!sight.IsVisible(city.GetLocation()) && sight.IsRevealed(city.GetLocation()) &&
              knowledge.NumKnownCities() == 1, "fog retains city knowledge");
        units.unit_sight->ChangeSightRange(scout, delta);
        check(knowledge.NumKnownCities() == 1 && knowledge.GetKnownCity(0u).m_cityDefenses.size() == 1 &&
              same_random(before, session.game.gameplay), "repeat sight reuses both records without draws");
    };
    Simulation::GameSession first;
    start(first);
    const auto* center = first.capital(0).GetDistrict();
    int releases[2]{};
    {
        Simulation::GameSession other;
        start(other);
        check(center != other.capital(0).GetDistrict(), "concurrent sessions have distinct center storage");
        discover(other);
        auto* sites = other.units().game.players.at(0).GetDistricts()->sites;
        sites->unregister_district = [sites, &releases](int owner, const auto& district) {
            const auto& build = sites->terrain.builder;
            const auto& city = build.game.players.at(owner).cities.at(district.GetCityID());
            if (district.IsMarkedForDelete() && city.GetDistricts().GetList().empty() &&
                !sites->EditDistrict(owner, district.GetID()) && !build.yields.plots.at(district.plot).district &&
                !build.game.plots.at(district.plot).GetDistrict().IsValid())
                ++releases[owner];
        };
    }
    check(releases[0] == 1 && releases[1] == 1, "shutdown unlinks each center before releasing its storage");
    check(first.capital(0).GetDistrict() == center &&
          first.units().game.players.at(63).GetTargets().GetKnowledgeBase().NumKnownCities() == 0,
          "teardown preserves the independent district roster and observer");
    discover(first);
    Simulation::GameSession fresh;
    start(fresh);
    check(fresh.capital(0).GetDistrict()->GetID() == center->GetID(),
          "a new district roster starts its own generation sequence");
}

void test_hotseat_camps() {
    const auto start = [](Simulation::GameSession& session, const char* command) {
        for (auto line : {"setup 11 22 33", "city 9 1 0", "city 6 1 0", command, "step", "step",
                          "end 0", "step", "end 1", "step"})
            run(session, line);
        const auto& manager = session.barbarians();
        check(session.turns().ActivePlayer() == 63 && manager.build && manager.desired_camps == 6 &&
              manager.regions.size() == 1 && !manager.regions.front().complete && run(session, "camps") == "0\n",
              "camp evaluation waits for barbarian activation");
    };
    {
        namespace orders = GameCore::Unit::Operations;
        Simulation::GameSession session;
        const auto* command = "hotseat-camps 9 6 1 3 units -1 1";
        start(session, command);
        auto& game = session.units().game;
        const auto* worlds = game.operation_worlds;
        auto& minor = game.players.at(62);
        auto* governors = GameCore::AI::Governors::Find(minor);
        check(minor.owned_ai_systems && minor.GetAiControlManager().IsInitialized() &&
              minor.EditUnitPlanning().IsInitialized() && minor.GetInfluenceMap().generatesFor(minor) &&
              minor.GetCityManager()->IsInitialized() && minor.GetCultureAI().boundTo(minor) &&
              minor.GetDiplomaticAI().GetPlayer() == &minor && minor.GetEconomicAI().IsInitialized() &&
              governors && governors->boundTo(minor) && minor.GetGrandStrategicAI().boundTo(minor) &&
              minor.GetHomelandAI().boundTo(minor) && minor.GetMilitaryAI().boundTo(minor) &&
              minor.GetResearchAI().IsInitialized() && minor.GetTacticalAI().boundTo(minor) &&
              minor.GetTargets().boundTo(minor) && minor.GetBehaviorTreeManager().GetOwner() == &minor,
              "all fifteen Free Cities AI systems share the live camp player");
        const auto& losses = GameCore::AI::MilitaryTest::Losses(minor.GetMilitaryAI());
        const auto previous = losses.size();
        game.GetSignals().city_conquered.Emit(62, &session.capital(0));
        check(losses.size() == previous + 1 && losses.back() == game.GetCurrentGameTurn(),
              "one conquest updates the visible Free Cities military manager exactly once");
        auto& owner = game.players.at(63);
        auto& build = *session.barbarians().build;
        check(worlds && game.operations && game.commands && game.commands->worlds.formation &&
              worlds->pillage && worlds->coastal_raid, "camp operation services before first activation");
        const auto* pillage = dynamic_cast<const orders::XP2::Pillage*>(
            game.operations->GetHandlerFromHash(orders::Pillage::GetOperationHash()));
        const auto* raid = dynamic_cast<const orders::XP2::CoastalRaid*>(
            game.operations->GetHandlerFromHash(orders::CoastalRaid::GetOperationHash()));
        const auto* stats = owner.GetStats();
        check(pillage && raid && &pillage->world == worlds->pillage && &raid->world == worlds->coastal_raid &&
              &raid->world.pillage == &pillage->world && game.GetSignals().pillage == &pillage->world &&
              &raid->world.entry.build == &build && &pillage->world.build == &build &&
              &raid->world.capture.lifetime == &game.commands->worlds.formation->lifetime &&
              stats && stats->score && !stats->score->tiles_pillaged &&
              stats == pillage->world.players.at(63).stats && stats == raid->world.entry.stats.at(63),
              "XP2 replacements share the game builder, unit manager and player statistics");
        run(session, "step");
        auto& patrol = *session.barbarians().player->units.at(2)->record;
        const auto location = patrol.GetLocation();
        const auto* plot = game.map->GetPlot(location);
        const auto& tile = build.yields.plots.at(plot->index);
        const auto before = session.game.gameplay;
        const auto map_rng = session.game.map;
        {
            Simulation::GameSession other;
            start(other, command);
            const auto& second = other.units().game;
            check(second.operation_worlds != worlds && second.operation_worlds->pillage != worlds->pillage &&
                  second.operation_worlds->coastal_raid != worlds->coastal_raid &&
                  second.players.at(63).GetStats() != stats, "concurrent camp worlds are disjoint");
        }
        // Supply a hostile farm under the existing patrol. Target collection and
        // Tactical choose the order from the next activation's live sight.
        build.game.SetPurchasedByCity(location, 0, session.capital(0).key.id);
        build.SetImprovementType(plot, 0, 0, -1, false);
        patrol.health.damage = 30;
        check(tile.owner == 0 && !tile.pillaged && tile.improvement == 0 && same_random(before, session.game.gameplay),
              "farm placement and separate game teardown consume no gameplay draws");
        bool ready = false, fired = false;
        auto tactical_rng = before;
        auto activation = owner.GetSignals().turn_activate.SubscribeHandle([&](int priority, bool first) {
            if (priority != 1 || !first) return;
            auto& actor = game.commands->worlds.formation->operations(patrol);
            Simulation::SkipTurn::Request request;
            check(actor.context.registry == game.operations && &actor.operations == &patrol.operations &&
                  actor.CanStart(orders::Pillage::MakeRequest(actor.context)) &&
                  orders::CoastalRaid::MakeRequest(*game.operations, location, request) &&
                  &raid->world.capture.Effects(patrol) == &patrol.health.raid &&
                  !raid->world.capture.Effects(patrol).CanConductRaid() && !actor.CanStart(request),
                  "restored land patrol can pillage and cannot conduct a coastal raid");
            const auto beforeScore = session.game.gameplay;
            GameCore::AI::WarKnowledge war;
            war.KilledEnemyUnit(&patrol);
            constexpr int costs[] = {65, 30, 40, 35};
            const auto cost = costs[patrol.GetType()];
            const auto level = session.units().GetExperience(patrol).GetLevel();
            check(war.CurrentWarScore().raw == 256 * (cost / 4 + (level - 1) * (cost / 16)) &&
                  same_random(beforeScore, session.game.gameplay),
                  "camp patrol scoring uses the live experience and production definition");
            tactical_rng = session.game.gameplay;
            ready = true;
        });
        auto observer = game.GetSignals().improvement_pillaged.SubscribeHandle([&](const auto* site, int type) {
            check(ready && !fired && site == plot && type == 0 && tile.pillaged && stats->score->tiles_pillaged == 1 &&
                  same_random(tactical_rng, session.game.gameplay), "Tactical pillage signal follows score without a draw");
            fired = true;
        });
        for (auto line : {"step", "step", "step", "end 0", "step", "end 1", "step", "step"})
            run(session, line);
        check(fired && !patrol.health.damage && patrol.GetLocation() == location && patrol.HasProcessedTurn() &&
              !session.units().players.at(63).movement.units.at(patrol.id).CanMove() &&
              patrol.GetAiController() == UINT32_MAX && !patrol.GetAiPlanner() &&
              stats->score->tiles_pillaged == 1 && same_random(map_rng, session.game.map),
              "autonomous farm pillage heals the patrol, spends movement and releases its controller");
        auto* rival = game.players.at(0).EditUnits()->CreateAt(patrol.GetID());
        check(rival && rival->GetID() == patrol.GetID() && rival->GetOwner() == 0 &&
              &session.units().GetExperience(*rival).unit == rival &&
              &session.units().GetExperience(patrol).unit == &patrol,
              "per-player unit IDs cannot alias the other side's experience");

        using Upgrades = GameCore::Unit::Upgrade::Manager;
        auto* upgrades = Upgrades::Edit(*game.components);
        check(upgrades && upgrades == session.game.GetComponentByName("UnitUpgrade") &&
              &upgrades->grants == &session.units() && &upgrades->experience(patrol) == &session.units().GetExperience(patrol) &&
              upgrades->GetUpgradeUnitType(&patrol) == -1, "cityless patrol uses the game upgrade component");
        auto* freeUnit = minor.EditUnits()->CreateAt(patrol.GetID());
        check(freeUnit && freeUnit->GetOwner() == 62, "Free Cities unit slot");
        freeUnit->type = patrol.GetType();
        auto& grants = *game.grants;
        const auto random = session.game.gameplay;
        // Give both units the same synthetic edge and only Free Cities a replacement.
        const int target = patrol.GetType() == 2 ? 1 : 2;
        grants.types.at(patrol.GetType()).upgrades = {target};
        grants.players.at(62).build_units.at(target) = 3;
        check(upgrades->GetUpgradeUnitType(&patrol) == target && upgrades->GetUpgradeUnitType(freeUnit) == 3 &&
              !upgrades->CanUpgrade(&patrol, true) && upgrades->CanUpgrade(freeUnit, true) &&
              !upgrades->CanUpgrade(freeUnit, false) && !upgrades->StartXP2(*freeUnit) &&
              !freeUnit->operations.IsDelayedDeath(), "owner replacements never authorize an unsupported upgrade");
        grants.types.at(3).tech = 0;
        check(upgrades->GetUpgradeUnitType(freeUnit) == -1 && upgrades->GetUpgradeUnitType(&patrol) == target &&
              same_random(random, session.game.gameplay), "live prerequisite blocks only the replacement without RNG");
    }
    // Use the same terrain, sight and seed with and without a trainable defender.
    unsigned scoutReveals = 0;
    const auto spawn = [&](const char* command, bool defender, int interval) {
        Simulation::GameSession game;
        start(game, command);
        const auto& manager = game.barbarians();
        const auto& units = game.units();
        const auto& map = manager.build->yields.map;
        const auto& player = *manager.player;
        const auto& roster = units.players.at(63);
        check(roster.units.empty() && player.units.empty() && run(game, "camp-units") == "0\n" &&
              manager.IsDefender(0) && player.definitions.size() == 4, "unit catalog precedes activation");

        auto expected = game.game.gameplay;
        const auto map_rng = game.game.map;
        std::vector<int> ties;
        for (int i = 0; i < static_cast<int>(map.GetPlotCount()); ++i) {
            const auto at = map.GetPlotXY(i);
            if (map.GetPlotDistance(at, game.capital(0).GetLocation()) == manager.min_camp ||
                map.GetPlotDistance(at, game.capital(1).GetLocation()) == manager.min_camp)
                ties.push_back(i);
        }
        expected.Get(ties.size());
        const auto index = ties.at(expected.Get(ties.size()));
        expected.Get(1);
        const auto camp = map.GetPlotXY(index);
        const auto troop = interval == 1 ? (expected.Get(100) < 25 ? 3 : 2) : -1;
        std::vector<int> placed;
        std::vector<Simulation::PlotCoord> origins;
        auto& owner = units.game.players.at(63);
        auto& religion = game.game.GetGlobalAi().GetReligiousManager().GetReligiousAi(GameCore::PlayerTypes{63});
        check(religion.GetOwner() == GameCore::PlayerTypes{63} && owner.unit_planning && owner.external_targets && owner.influence_map &&
              manager.control->IsInitialized() && manager.control->owner == &owner &&
              manager.control->controllers.size() == 2 && owner.roster && owner.m_pkHomelandAI && owner.m_pkTacticalAI &&
              owner.GetHomelandAI().IsInitialized() && owner.GetTacticalAI().IsInitialized() &&
              owner.GetSignals().do_turn.size() == 3 && units.barbarians == &manager,
              "camp scenario binds both unit controllers and the live tribe manager");
        const auto& targets = owner.GetTargets();
        // Scouts already have their role when placement grants sight, before priority 4 collects targets.
        int unseen = targets.NumUnrevealedTiles(), fog = targets.NumNotVisibleTiles();
        bool collected = false;
        const auto& visibility = units.game.visibility->GetVisibility(63);
        unsigned patrol = UINT32_MAX;
        Simulation::PlotCoord departure, destination;
        auto patrol_rng = expected;
        int orders = 0;
        auto activation = owner.GetSignals().turn_activate.SubscribeHandle([&](int priority, bool first) {
            if (priority == 1 && first && interval == 1) {
                // The first patrol acts after the stationary defender, before other patrols or Scouts.
                if (patrol == UINT32_MAX) patrol = player.units.at(2)->record->id;
                const auto& unit = roster.units.at(patrol);
                if (unit.HasProcessedTurn()) {
                    check(!orders && !roster.movement.units.at(patrol).GetMovesRemaining(),
                          "new patrol remains exhausted at Tactical activation");
                    return;
                }
                departure = unit.GetLocation();
                check(unit.ai_type == 3 && unit.GetAiPlanner() && !unit.HasProcessedTurn() &&
                      unit.GetAiController() == UINT32_MAX, "tribal combat unit is available for recruitment");
                std::vector<Simulation::PlotCoord> open;
                for (const auto& move : *unit.GetAiPlanner()) {
                    const auto pos = move.ReachablePosition;
                    if (move.NumTurns == 1 && map.GetPlotDistance(camp, pos) <= 5 &&
                        !units.occupants.GetUnitCount(pos, 0)) open.push_back(pos);
                }
                check(!open.empty(), "live planner has an open first-turn destination");
                patrol_rng = game.game.gameplay;
                destination = open.at(patrol_rng.Get(open.size()));
            }
            if (priority != 4 || !first) return;
            collected = true;
            unseen = fog = 0;
            for (unsigned i = 0; i < map.GetPlotCount(); ++i) {
                unseen += !visibility.IsRevealed(i);
                fog += !visibility.IsVisible(i);
            }
            check(targets.IsInitialized() && unseen == targets.NumUnrevealedTiles() &&
                  fog == targets.NumNotVisibleTiles(), "target counters match the activation sight snapshot");
        });
        auto revealed = units.game.GetSignals().plot_revealed.SubscribeHandle([&](const auto* unit, const auto* plot) {
            if (unit->GetOwner() != 63 || unit->ai_type != 2) return;
            check(visibility.IsVisible(plot->index) && targets.NumUnrevealedTiles() == unseen &&
                  targets.NumNotVisibleTiles() == fog, "scout sight precedes the next collection");
            if (unit->GetAiController() == manager.control->controllers.at(0).GetID()) ++scoutReveals;
        });
        unsigned processed = 0;
        std::string creation;
        auto created = units.game.GetSignals().unit_created.SubscribeHandle([&](auto* unit, const auto* city) {
            check(!city && unit->GetOwner() == 63 && !unit->GetLocation().IsValid() &&
                  !unit->HasProcessedTurn() && units.game.turn_state(63).IsTurnActive() &&
                  manager.control->controllers.at(0).GetRecruitPriority() == GameCore::AI::Control::ControlPriority{0},
                  "active barbarian creation precedes its Homeland processing");
            creation += 'G';
        });
        auto onPlayer = owner.GetSignals().unit_created.SubscribeHandle([&](auto* unit) {
            check(!unit->GetLocation().IsValid() && unit->HasProcessedTurn() &&
                  !roster.movement.units.at(unit->GetID()).GetMovesRemaining(),
                  "control exhausts the new unit before placement");
            creation += 'P';
        });
        owner.roster->processed = [&](unsigned id) {
            const auto& unit = roster.units.at(id);
            if (!unit.GetLocation().IsValid()) {
                check(unit.HasProcessedTurn() && roster.movement.units.at(id).GetMovesRemaining() > 0 &&
                      manager.control->priority == 4, "camp processing precedes exhaustion");
                creation += 'R';
                return;
            }
            const auto* planner = unit.GetAiPlanner();
            const int priority = unit.ai_type == 2 ? 0 : 1;
            const auto controller = manager.control->controllers.at(priority).GetID();
            check(planner && planner->GetUnit() == &unit && planner->size() &&
                  unit.GetAiController() == controller && manager.control->findUnit(id)->controller == controller &&
                  manager.control->priority == priority && unit.HasProcessedTurn(),
                  "Tactical finishes combat units before Homeland explores with Scouts");
            if (id == patrol) {
                const auto& moving = roster.movement.units.at(id);
                check(unit.GetLocation() == destination && departure != destination && moving.HasMoved() &&
                      !moving.GetMovesRemaining() && !units.occupants.GetUnitCount(departure, 0) &&
                      units.occupants.GetUnitCount(destination, 0) == 1 && visibility.IsVisible(destination) &&
                      std::ranges::any_of(unit.vision.plots, [&](const auto& tile) {
                          return tile.plot == unsigned(map.GetPlotIndex(destination)) && tile.distance == 0;
                      }) && same_random(patrol_rng, game.game.gameplay),
                      "Wander Near Camp consumes one uniform draw, moves the formation and transfers sight");
                ++orders;
            }
            ++processed;
        };
        auto disconnect = units.game.GetSignals().unit_initialized.Subscribe([&](auto* unit, const auto* city) {
            creation += 'I';
            check(!city && unit->owner == 63 && unit->GetBarbarianTribeIndex() == 0 &&
                  units.occupants.GetUnitCount(unit->GetLocation(), 0) == 1 &&
                  unit->ai_type == (unit->type == 1 ? 2 : 3),
                  "post-placement signal sees the default role before the defender override");
            if (placed.empty()) {
                using Factory = GameCore::AI::BehaviorTree::Factory;
                check(&Factory::Get() == &Factory::Edit() &&
                      &Factory::Get() == game.game.components->GetComponentByName("BehaviorTreeFactory"),
                      "active game resolves its own behavior tree factory");
                const auto& ids = GameCore::AI::GlobalAi::Get().indices;
                check(ids.tactics.MOVE_TO_SAFETY == GameCore::AI::MoveType{0} &&
                      ids.tactics.MOVE_EXPLORE == GameCore::AI::MoveType{1} &&
                      ids.tactics.MOVE_BARBARIAN_RAMPAGE == GameCore::AI::MoveType{14} &&
                      ids.tactics.MOVE_PROMOTE_UNIT == GameCore::AI::MoveType{-1} &&
                      ids.tactics.TARGET_MY_CITY == GameCore::AI::AiTargetType{10} &&
                      ids.pseudo_yields.PSEUDOYIELD_UNIT_EXPLORER == GameCore::PseudoYieldTypes{0},
                      "camp indices survive the temporary behavior tree database switch");
                if (interval == 1) {
                    const auto before = game.game.gameplay;
                    {
                        Simulation::GameSession nested;
                        for (auto line : {"setup 11 22 33", "city 9 1 0", "city 6 1 0", "hotseat 9 6", "step"})
                            run(nested, line);
                        const auto& empty = nested.game.GetGlobalAi().indices;
                        check(&empty != &ids && empty.tactics.MOVE_EXPLORE == GameCore::AI::MoveType{-1} &&
                              empty.tactics.TARGET_MY_CITY == GameCore::AI::AiTargetType{-1} &&
                              &GameCore::AI::GlobalAi::Get().indices == &ids,
                              "nested game has no camp definitions and restores the active game after its step");
                    }
                    check(&GameCore::AI::GlobalAi::Get() == &game.game.GetGlobalAi() &&
                          ids.tactics.MOVE_EXPLORE == GameCore::AI::MoveType{1} &&
                          ids.tactics.MOVE_WANDER_NEAR_CAMP == GameCore::AI::MoveType{11} &&
                          &owner.GetReligiousAI() == &religion && owner.GetSignals().do_turn.size() == 3 &&
                          same_random(before, game.game.gameplay),
                          "nested teardown preserves the spawning game's move bindings, signals and random stream");
                }
                check(GameCore::AI::GlobalAi::GetLeaderType(&owner) == GameCore::LeaderTypes{0},
                      "barbarian leader resolved from scenario catalog");
                // GameSession installs the active catalog during a step.
                // Restore both receivers before either can take a unit order.
                auto& control = owner.GetAiControlManager();
                const auto home = control.controllers.at(0).GetID();
                const auto tactical = control.controllers.at(1).GetID();
                GameCore::AI::ValueManager values{};
                std::stringstream moves;
                Serialization::OStream out{moves, values, {}};
                const auto random = game.game.gameplay;
                out << control.controllers << owner.GetInfluenceMap() << owner.EditUnitPlanning()
                    << owner.GetHomelandAI() << owner.GetTacticalAI();
                control.controllers.Clear();
                Serialization::IStream in{moves, values, {}};
                in >> control.controllers >> *owner.influence_map >> owner.EditUnitPlanning()
                   >> owner.GetHomelandAI() >> owner.GetTacticalAI();
                check(owner.influence_map->generatesFor(owner) && owner.EditUnitPlanning().boundTo(owner) &&
                      same_random(random, game.game.gameplay), "camp reload retains planning services without a draw");
                check(moves.peek() == EOF && control.Find(home) && control.Find(tactical) &&
                      control.Find(home)->callbacks && control.Find(tactical)->callbacks &&
                      owner.GetSignals().do_turn.size() == 3, "restore both camp receivers without duplicating polls");
                const auto& names = GameCore::Definitions::GetAllowedMoveDefinitions();
                const auto moveNames = [&](const GameCore::AI::MoveList& priorities) {
                    std::vector<std::string> order;
                    // MoveList::Update sorts unused catalog slots after the selected moves.
                    bool unused = false;
                    for (const auto& move : priorities) {
                        if (move.GetType() == GameCore::AI::MoveType{-1}) {
                            unused = true;
                            continue;
                        }
                        const auto* definition = names.At(unsigned(move.GetType()));
                        check(!unused && definition, "selected moves precede unused catalog slots");
                        order.emplace_back(definition->GetTypeName());
                    }
                    return order;
                };
                check(moveNames(owner.GetHomelandAI().priorities()) == std::vector<std::string>{"Plunder Trader", "Move to Safety", "Explore Land", "End Turn"},
                      "scenario loads all Default Barbarian HL priorities in favored-item order");
                check(moveNames(owner.GetTacticalAI().priorities()) == std::vector<std::string>{"Barbarian Rampage", "Attack High Priority", "Defend Camps",
                      "Attack Civilians", "Plunder Trader", "Coastal Raid", "Pillage District", "Pillage Improvement",
                      "Attack Medium Priority", "Move to Safety", "Attack Low Priority", "Chase Target", "Wander Near Camp"},
                      "Tactical loads the complete Default Barbarian list in stock order");
            }
            placed.push_back(unit->type);
            origins.push_back(unit->GetLocation());
        });
        run(game, "step");
        disconnect();
        const auto& tribe = manager.tribes.at(0);
        check(tribe.camp == camp && tribe.scouts == 1 && !tribe.turns_since_scout_death &&
              tribe.interval == interval && tribe.turns_since_spawn == (interval == 1 ? 0 : 1) &&
              tribe.military == (interval == 1) && game.has_pending_messages() && !game.processing(),
              "same-turn scout and military timers");
        std::vector<int> types;
        if (defender) types.push_back(0);
        types.push_back(1);
        if (troop >= 0) types.push_back(troop);
        check(placed == types && player.units.size() == types.size() && roster.units.size() == types.size() &&
              manager.control->units == player.units && manager.CanTribeTrainUnitNow(0, 0) == defender,
              "trainable units enter the live rosters in spawn order");
        std::string sequence;
        for (std::size_t i = 0; i < types.size(); ++i) sequence += "GRPI";
        check(creation == sequence && !processed && manager.control->IsDoneTurn() &&
              owner.GetInfluenceMap().NumCells() == map.GetPlotCount() &&
              owner.GetTargets().GetReleaseTurn() == 1 && owner.GetTargets().GetTargetList().size(),
              "each birth has separate game creation, processing, owner and game initialization events");
        check(collected && targets.NumUnrevealedTiles() == unseen && targets.NumNotVisibleTiles() == fog,
              "deactivation preserves the activation counters");
        std::ostringstream listing;
        listing << types.size();
        for (std::size_t i = 0; i < types.size(); ++i) {
            const auto* view = player.units.at(i);
            const auto& record = *view->record;
            const int role = types[i] == 0 ? 4 : types[i] == 1 ? 2 : 3;
            const auto origin = origins.at(i);
            check(origin == (i == 0 ? camp : map.GetAdjacentPlot(camp, i == 1 ? 0 : 4)->location),
                  "spawn uses the first eligible open hex");
            const auto at = record.GetLocation();
            const auto& moving = roster.movement.units.at(record.id);
            check(at == origin && !moving.GetMovesRemaining() && !record.operations.fortify_turns &&
                  !record.health.fortify_turns, "new camp units wait on their spawn hex until the next activation");
            check(!record.GetAiPlanner() && record.GetAiController() == UINT32_MAX &&
                  view->controller == UINT32_MAX && record.HasProcessedTurn(),
                  "deactivation releases planners and both controllers");
            const auto& occupants = units.occupants.GetUnits(at);
            check(record.owner == 63 && record.type == types[i] && &roster.units.at(record.id) == &record &&
                  record.GetBarbarianTribeIndex() == 0 && record.ai_type == role && view->GetAIType() == role &&
                  view->location == at && !record.operations.IsDelayedDeath() && !record.vision.plots.empty() &&
                  occupants.size() == 1 && occupants.front() == GameCore::Player::ComponentID{GameCore::PlayerTypes(63), record.id, GameCore::Player::ComponentID::UNIT} &&
                  units.game.visibility->GetVisibility(63).IsVisible(at), "live role, legal open hex and sight");
            listing << ' ' << record.id << ' ' << player.definitions.at(record.type).name
                    << " 0 " << role << ' ' << map.GetPlotIndex(at);
        }
        check(run(game, "camp-units") == listing.str() + "\n" &&
              same_random(expected, game.game.gameplay) && same_random(map_rng, game.game.map),
              "the military spawn draws once and newly created units consume no patrol draws");
        if (interval == 1) {
            const auto before = roster.units.at(patrol).GetLocation();
            const auto opening = run(game, "camp-units");
            Simulation::GameSession replay;
            start(replay, command);
            run(replay, "step");
            check(run(replay, "camp-units") == opening && same_random(replay.game.gameplay, expected),
                  "a second session reproduces the initial placements");
            auto previous = before;
            for (int turn = 1; turn <= 2; ++turn) {
                for (auto line : {"step", "step", "step", "end 0", "step", "end 1", "step", "step"}) {
                    run(game, line);
                    run(replay, line);
                }
                const auto& unit = roster.units.at(patrol);
                check(orders == turn && departure == previous && unit.GetLocation() == destination &&
                      unit.GetAiController() == UINT32_MAX && !unit.GetAiPlanner() &&
                      manager.control->findUnit(patrol)->controller == UINT32_MAX &&
                      run(game, "camp-units") == run(replay, "camp-units") &&
                      same_random(replay.game.gameplay, game.game.gameplay) && same_random(map_rng, game.game.map) &&
                      same_random(map_rng, replay.game.map), "next-turn patrol reacquires control and replays across sessions");
                previous = unit.GetLocation();
            }
        }
        owner.roster->processed = {};
        if (!defender || interval != 2) return;
        const auto first = player.units.front()->record->id;
        const auto scout = player.units.at(1)->record->id;
        const auto last = roster.units.at(scout).GetLocation();
        for (auto line : {"step", "step", "step", "end 0", "step", "end 1", "step", "step"})
            run(game, line);
        const auto& original = manager.tribes.at(0);
        const auto& explorer = roster.units.at(scout);
        check(explorer.GetLocation() != last && map.GetPlotDistance(last, explorer.GetLocation()) <= 3 &&
              explorer.HasProcessedTurn() && !explorer.GetAiPlanner() && explorer.GetAiController() == UINT32_MAX,
              "existing scout regains movement and explores on the next activation");
        const auto& defenderUnit = roster.units.at(first);
        check(defenderUnit.operations.fortify_turns == 1 && defenderUnit.health.fortify_turns == 1 &&
              !roster.movement.units.at(first).GetMovesRemaining(), "defender fortifies on first available turn");
        check(original.military == 1 && !original.turns_since_spawn && original.scouts == 1 &&
              roster.units.at(first).GetLocation() == camp && units.occupants.GetUnitCount(camp, 0) == 1 &&
              std::ranges::count_if(player.units, [](const auto* u) {
                  return u->tribe == 0 && u->GetAIType() == 4;
              }) == 1, "second activation spawns military without repeating the defender");
    };
    spawn("hotseat-camps 9 6 1 3 units -1 2", true, 2);
    spawn("hotseat-camps 9 6 1 3 units 1 15", false, 15);
    spawn("hotseat-camps 9 6 1 3 units -1 1", true, 1);
    check(scoutReveals > 0, "moving scouts bring plots into sight");

    Simulation::GameSession session;
    start(session, "hotseat-camps 9 6 1 3");
    const auto& manager = session.barbarians();
    const auto& build = *manager.build;
    const auto& map = build.yields.map;
    auto& sight = *session.units().game.visibility;
    const auto first = session.capital(0).GetLocation();
    const auto second = session.capital(1).GetLocation();
    check(sight.GetVisibility(0).IsVisible(first) && sight.GetVisibility(1).IsVisible(second),
          "starting territory grants sight");

    const auto* factory = session.game.components->GetComponentByName("BehaviorTreeFactory");
    {
        Simulation::GameSession blocked;
        start(blocked, "hotseat-camps 9 6 0 0");
        const auto* inner = blocked.game.components->GetComponentByName("BehaviorTreeFactory");
        check(factory && inner && factory != inner, "nested hotseat games own separate factories");
        const auto before = blocked.game.gameplay;
        run(blocked, "step");
        const auto& other = blocked.barbarians();
        check(other.regions.front().complete && !other.regions.front().has_location && other.tribes.empty() &&
              other.previous_camps.empty() && run(blocked, "camps") == "0\n" &&
              same_random(before, blocked.game.gameplay), "only occupied centers match the terrain rule");
    }

    check(session.game.components->GetComponentByName("BehaviorTreeFactory") == factory,
          "destroying the nested game preserves the outer factory");

    // The first camp's best score is the outer ring of the city search.
    // Give one capital sight over that whole ring just before the update.
    const auto radius = session.game.parameters.BARBARIAN_CAMP_MINIMUM_DISTANCE_ANOTHER_CAMP();
    sight.ChangeRadiusVisibilityCount(0, map.GetPlotIndex(first), radius, 1);
    std::vector<int> ties;
    for (int i = 0; i < static_cast<int>(map.GetPlotCount()); ++i)
        if (map.GetPlotDistance(map.GetPlotXY(i), second) == radius && !sight.IsVisibleToAnyPlayer(i))
            ties.push_back(i);
    check(!ties.empty() && manager.tribes.empty(), "second capital has hidden sites");
    auto expected = session.game.gameplay;
    const auto map_random = session.game.map;
    expected.Get(ties.size());
    const auto index = ties.at(expected.Get(ties.size()));
    expected.Get(1);
    run(session, "step");
    check(manager.num_camps == 1 && manager.total_camps_placed == 1 && manager.tribes.size() == 1 &&
          manager.previous_camps.at(0).GetPlotIndex() == index &&
          run(session, "camps") == "1 " + std::to_string(index) + "\n" &&
          same_random(expected, session.game.gameplay) && same_random(map_random, session.game.map),
          "weighted region, hidden site and tribe name use gameplay RNG");
    const auto& tribe = manager.tribes.front();
    const auto& tile = build.game.plots.at(index);
    check(tribe.IsAlive() && tribe.camp == map.GetPlotXY(index) && tribe.turns_since_spawn == 1 &&
          tribe.boldness == session.game.parameters.BARBARIAN_BOLDNESS_PER_TURN() && tribe.local_food > 0 &&
          tile.owner == -1 && tile.improvement == manager.improvement && tile.improvement_owner == 63 &&
          build.yields.plots.at(index).GetImprovementType() == manager.improvement &&
          build.players.at(63).OwnsImprovementAtPlot(index) && sight.GetVisibility(63).IsVisible(index) &&
          !sight.GetVisibility(1).IsVisible(index), "builder ownership, sight and same-turn tribe activation");

    // Low difficulty increases the exclusion distance even beyond current sight.
    Simulation::GameSession easy;
    start(easy, "hotseat-camps 9 6 1 0");
    run(easy, "step");
    const auto& region = easy.barbarians().regions.front();
    bool compared = false;
    for (const auto& site : region.sites) {
        if (map.GetPlotDistance(site.Location, second) != manager.min_city) continue;
        const auto& ordinary = manager.regions.front().sites;
        const auto match = std::ranges::find(ordinary, site.Location, &GameCore::Barbarian::CampLocationEvaluation::Location);
        check(site.Score < 0 && match != ordinary.end() && match->Score > 0, "human city exclusion distance");
        compared = true;
    }
    check(compared && easy.barbarians().num_camps == 1, "low difficulty leaves distant sites available");
}

void test_hotseat() {
    Simulation::GameSession session;
    run(session, "setup 11 22 33");
    run(session, "city 9 1 3839");
    run(session, "city 6 1 0");
    const auto unchanged = run(session, "snapshot");
    for (auto line : {"hotseat 9 9", "hotseat 9 7", "hotseat 6 9 extra", "hotseat-camps 9 6 3 0",
                      "hotseat-camps 9 6 1 -1", "hotseat-camps 9 6 1 3 units 2 1",
                      "hotseat-camps 9 6 1 3 units -1 0", "hotseat-camps 9 6 1 3 units -1 8388608",
                      "hotseat-camps 9 6 1 3 units 0", "hotseat-rules 9 6", "hotseat-rules 9 6 \"\""}) {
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
        const auto pending = session.has_pending_messages();
        const auto first = run(session, "inspect 0"), second = run(session, "inspect 1");
        std::istringstream fields(line);
        std::ostringstream result;
        try {
            Simulation::game_command(fields, result, session);
            throw std::runtime_error(std::string("accepted invalid order ") + line);
        } catch (const std::invalid_argument&) {}
        check(result.str().empty() && turns == before && pending == session.has_pending_messages() &&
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
            check(turns.ActivePlayer() == id && !session.has_pending_messages(), "missing NPC activation");
            reject_order(id == 62 ? "end 62" : "end 63");
            reject_order(id == 62 ? "force 62" : "force 63");
            run(session, "step");
            const auto& npc = turns.players[id];
            check(!npc.active && !npc.turn_complete && npc.ai_updates == 1 && !session.processing() &&
                  session.game.GetGlobalAi().work_count == 0 && session.has_pending_messages() == (id == 63),
                  "autonomous priority drain and handoff");
        }
        run(session, "step"); // Deliver the round broadcast.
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
    Simulation::GameSession session;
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
    for (auto line : {"research 0 0", "end 0", "step", "end 1", "step", "step", "step",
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
    GameCore::Game::Instance game;
    std::istringstream input("setup 1 2 3\ndraw map 0\n");
    std::ostringstream output;
    Simulation::game_command(input, output, game);
    check(output.str() == "ok\n" && game.map.calls == 0, "command read the next line");
    Simulation::game_command(input, output, game);
    check(output.str() == "ok\n0\n" && game.map.calls == 1, "next command could not resume");
}

void test_deleting_destructors() {
    Simulation::Components::Context context;
    for (bool expansion : {false, true}) {
        using Game = GameCore::Game::Instance;
        std::unique_ptr<Game> game;
        if (expansion)
            game = std::make_unique<GameCore::XP2::Game::Instance>(context, Simulation::Components::Resolve{});
        else
            game = std::make_unique<Game>();

        std::vector<int> order;
        struct Registration {
            std::vector<int>& order;
            int id;
            ~Registration() { order.push_back(id); }
        };
        for (const auto* name : {"first", "second"}) {
            auto token = std::make_shared<Registration>(order, int(game->m_kComponentRegistry.size()));
            game->RegisterComponent(name, [token]() -> GameCore::Game::Component::IInstance* { return nullptr; });
        }
        check(order.empty(), "registry retains both creators");
        std::unique_ptr<GameCore::Game::IInstance> owner = std::move(game);
        owner.reset();
        check(order == std::vector<int>{1, 0}, "virtual delete releases game creators in reverse order");
    }
}

void test_phase_time_limits() {
    GameCore::Game::Instance unbound;
    check(unbound.GetBasePhaseTimeLimit() == 0 &&
          unbound.GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes(0), false) == 0 &&
          unbound.CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes(0), false) == 0,
          "unbound game returns zero phase time limits");

    struct MinimalInitEffects final : Simulation::Initialization::Effects {
        void Run(Simulation::Initialization::Step, Simulation::Initialization::Id,
                 Simulation::Initialization::Id) override {}
        bool AIActive() const override { return false; }
        std::uint32_t ComponentCount() const override { return 0; }
        Simulation::Initialization::Id EngineLocalPlayer() const override { return 0; }
        Simulation::Initialization::Id HistoricalAgenda(Simulation::Initialization::Id) const override { return -1; }
        void SelectRandomAgendas(const Simulation::Initialization::RandomAgenda&,
                                 Simulation::Initialization::Id) override {}
        Simulation::Initialization::Script ResolveScriptPath() override {
            return Simulation::Initialization::Script::lua;
        }
        bool GenerateRandomMap() override { return true; }
        bool AssignStartingPositions() override { return false; }
        void ReportError(Simulation::Initialization::Error, Simulation::Initialization::Hash) override {}
    };
    Simulation::Components::Context context;
    GameCore::Configuration::Game::Instance config;
    GameCore::Random map_rng;
    MinimalInitEffects init_effects;
    GameCore::XP2::Game::Instance bound{context, {}, config, map_rng, init_effects};
    auto& processor = bound.state->processor;
    processor.phase = 0;
    processor.phase_time_limit = 45;
    processor.turn_order = {0, 1, 2};
    processor.alive_order = {2, 1, 0};
    for (int id : {0, 1, 2}) {
        processor.players[id].valid = true;
        processor.players[id].alive = true;
        processor.players[id].human = true;
        processor.players[id].needs_activation = true;
        processor.players[id].simultaneous = false;
    }
    processor.players[1].needs_activation = false;

    check(bound.GetBasePhaseTimeLimit() == 45, "GetBasePhaseTimeLimit delegates to processor");
    check(bound.CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes(2), false) == 2 &&
          bound.CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes(2), true) == 1,
          "CountSeqHumanTurnsUntilPlayerTurn delegates to processor");
    check(bound.GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes(2), false) == 45 &&
          bound.GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes(2), true) == 90,
          "GetPhaseTimeLimitForPlayer delegates to processor");
}

}  // namespace

int main() {
    try {
        GameCore::Game::Instance game;
        check(&game.GetParameters() == &game.parameters && game.GetParameters().CITY_MAX_BUY_PLOT_RANGE() == 3,
              "game owns global parameters");
        test_sync_access();
        test_phase_access();
        test_resume();
        test_granary_activation();
        test_validation();
        test_hotseat();
        test_barbarian_knowledge();
        test_hotseat_centers();
        test_hotseat_camps();
        if (const auto* path = std::getenv("C6_XP2_RESEARCH_DB")) test_hotseat_rules(path);
        test_hotseat_purchases();
        test_one_line();
        test_deleting_destructors();
        test_phase_time_limits();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}

// XP2 test 0x2661690 Instance::RestoreVisualState
// XP2 test 0x26617c0 Instance::InitializeVisualState
