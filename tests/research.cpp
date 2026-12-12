#include "c6/research.hpp"

#include <array>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {

using namespace c6::research;

void Check(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

template <typename Action>
void CheckInvalid(Action action, const char* message) {
    try {
        action();
    } catch (const std::invalid_argument&) {
        return;
    }
    throw std::runtime_error(message);
}

GameTechs Example() {
    GameTechs game;
    game.definitions = {{25}, {50}, {50, -1, false, true}, {100, -1, true}, {30}};
    game.nodes = {{0}, {1}, {2, true, -256, {0, 1}}, {3}, {4, false}};
    game.iteration = {0, 1, 2, 3};
    game.boosts = {{1, 40}, {2, 40}, {1, 100}, {3, 50}};
    return game;
}

void CheckGraphAndCosts() {
    GameTechs game{67};
    game.definitions = {{25, 1}, {50, 0}, {40, 2}, {1, 1}, {80, 3}, {90}};
    game.nodes = {{1}, {1, false, 51 * 256 + 255}, {0, true, -1}, {3}, {4}, {2}, {2}};
    game.eras = {{2}, {1}, {0}, {1}};
    game.current_era = 1;
    Check(game.GetTechNode(1) == &game.nodes[1], "matching position beats an earlier duplicate");
    Check(game.GetTechNode(2) == &game.nodes[5], "first match on fallback");
    Check(!game.GetTechNode(no_tech) && !game.GetTechNode(5), "absent graph nodes");
    Check(!game.HasTech(1) && game.HasTech(2), "availability follows the selected node");
    Check(game.GetTechCost(1, true) == 51, "whole node cost before scaling, even if inactive");
    Check(game.GetTechCost(1) == 41, "era increase retains fractions through Quick speed");
    Check(game.GetTechCost(2) == 21, "earlier technology by chronology gets discount");
    Check(game.GetTechCost(0) == 16, "negative fractional sentinel falls back to definition");
    Check(game.GetTechCost(4) == 64, "chronology tie favors technology for distinct eras");
    Check(game.GetTechCost(3) == 0, "positive sub-unit cost floors to zero");
    game.nodes[3].cost_q8 = 0;
    Check(game.GetTechCost(3) == 1, "nonpositive cost clamped before final conversion");
    Check(game.GetTechCost(5) == -1 && game.GetTechCost(-1) == -1, "absent cost sentinel");
    game.current_era = -1;
    Check(game.GetTechCost(1) == 34, "no game era skips era adjustment");
    CheckInvalid([] { GameTechs bad{75}; }, "reject unsupported speed");
}

void CheckEligibilityAndCounts() {
    auto game = Example();
    PlayerTechs player{game};
    Check(player.MoreToResearch(game), "new tree has research");
    Check(!player.CanResearch(game, -1) && !player.CanResearch(game, 9), "invalid target");
    Check(!player.IsTechRevealed(game, 2) && player.CanResearch(game, 0), "initial visibility");
    Check(player.IsTechRevealed(game, 4) && !player.CanResearch(game, 4), "visible inactive node");
    player.TriggerBoost(game, 2);
    Check(player.IsTechRevealed(game, 2) && !player.CanResearch(game, 2), "boost reveals only");
    player.ReverseBoost(game, 2);
    player.SetTech(game, 0, true);
    Check(player.IsTechRevealed(game, 2) && !player.CanResearch(game, 2), "one prereq reveals");
    player.SetTech(game, 1, true);
    Check(player.CanResearch(game, 2) && !player.CanResearch(game, 1), "all prereqs needed");
    player.SetTech(game, 2, true);
    player.SetTech(game, 3, true);
    player.SetTech(game, 3, true);
    player.SetTech(game, 1, true);
    player.SetTech(game, 4, true);
    player.SetTech(game, 100, true);
    Check(!player.HasTech(game, 4) && !player.acquired[4], "inactive acquisition ignored");
    Check(player.CanResearch(game, 3) && player.MoreToResearch(game), "repeatable still available");
    Check(player.GetNumTechsResearched(false) == 4 && player.GetNumTechsResearched(true) == 5,
        "only repeated acquisitions of repeatable technologies count twice");
    Check(player.GetPercentCompleteAllTechs(game) == 80, "iteration count over definition count");
    game.iteration = {0, 2, 1};
    Check(!player.MoreToResearch(game), "independent iteration order omits repeatable");
    player.SetTech(game, 1, false);
    Check(!player.HasTech(game, 1) && player.GetPercentCompleteAllTechs(game) == 40,
        "revocation updates ownership");
    game.nodes[0].active = false;
    Check(!player.HasTech(game, 0) && player.GetNumTechsResearched(false) == 3,
        "raw count includes acquired inactive nodes");
    const GameTechs empty;
    Check(PlayerTechs{empty}.GetPercentCompleteAllTechs(empty) == 100, "empty tree");
}

void CheckQueue() {
    const auto game = Example();
    PlayerTechs player{game};
    Check(player.GetResearchingTech() == no_tech && !player.IsResearchingTech(no_tech), "empty");
    player.SetResearchingTech(game, 0, InsertMode::Replace);
    player.SetResearchingTech(game, 2, InsertMode::Back);
    player.SetResearchingTech(game, 2, InsertMode::Back);
    Check(player.IsResearchingTech(0) && !player.IsResearchingTech(2)
        && player.queue.size() == 2, "low-level enqueue ignores prerequisites and skips duplicates");
    player.SetResearchingTech(game, 2, InsertMode::Front);
    Check(player.queue == std::vector<TechId>{2, 0}, "move to front");
    player.SetTech(game, 0, true);
    const auto prior = player;
    player.SetResearchingTech(game, 0, InsertMode::Replace);
    player.SetResearchingTech(game, 4, InsertMode::Front);
    player.SetResearchingTech(game, no_tech, InsertMode::Replace);
    Check(player == prior, "unavailable selections leave the queue unchanged");
    player.SetTech(game, 2, true);
    player.SetResearchingTech(game, 2, InsertMode::Replace);
    Check(player.queue == std::vector<TechId>{2}, "replacing same acquired front drops tail");
    player.SetResearchingTech({1, 2, 1, 3}, InsertMode::Replace);
    player.SetResearchingTech({3, 1, 1}, InsertMode::Front);
    Check(player.queue == std::vector<TechId>{3, 1, 1, 2}, "front removes all old matches");
    player.SetResearchingTech({0, 1, 0}, InsertMode::Back);
    Check(player.queue == std::vector<TechId>{3, 1, 1, 2, 0, 0}, "back retains new duplicates");
    player.SetResearchingTech({}, InsertMode::Replace);
    Check(player.queue.empty(), "empty replacement clears queue");
}

void CheckProgress() {
    const auto game = Example();
    PlayerTechs player{game};
    player.DoResearch(game, 321);
    Check(player.overflow_q8 == 321 && player.queue.empty(), "no automatic selection");
    Check(!player.ChangeCurrentResearchProgress(game, -22) && player.overflow_q8 == 299,
        "unassigned change goes to overflow");
    player.queue = {0, 1, 3, 2, 0};
    player.DoResearch(game, -300);
    Check(player.GetResearchProgress(game, 0) == -1 && player.overflow_q8 == 0,
        "turn consumes overflow and preserves negative fractions");
    player.SetTech(game, 1, true);
    player.SetTech(game, 3, true);
    player.overflow_q8 = 19;
    Check(player.ChangeCurrentResearchProgress(game, 6401), "exact threshold completes");
    Check(player.queue == std::vector<TechId>{2, 0} && player.overflow_q8 == 19,
        "direct change keeps existing overflow and trims only the acquired prefix");
    Check(!player.ChangeResearchProgress(game, 0, 7) && player.overflow_q8 == 26,
        "owned nonrepeatable delta redirected");
    Check(!player.ChangeResearchProgress(game, 4, 5) && player.overflow_q8 == 31,
        "inactive delta redirected");
    Check(!player.SetResearchProgress(game, 4, 100) && player.overflow_q8 == 31,
        "inactive absolute assignment ignored");
    Check(player.ChangeResearchProgress(game, 3, 25601) && player.overflow_q8 == 1
        && player.repeated == 1 && player.queue.size() == 2, "off-queue excess replaces overflow");
    Check(player.SetResearchProgress(game, 0, 9000) && player.overflow_q8 == 1,
        "absolute setter can complete owned tech without carrying excess");
    player.DoResearch(game, 50000);
    Check(player.overflow_q8 == 37201 && player.queue.empty(), "single completion per turn");
    player.overflow_q8 = std::numeric_limits<std::int32_t>::max();
    player.DoResearch(game, 1);
    Check(player.overflow_q8 == std::numeric_limits<std::int32_t>::min(), "signed Q8 wrap");
    player.progress_q8.clear();
    const auto broken = player;
    CheckInvalid([&] { player.DoResearch(game, 12); }, "array mismatch rejected");
    Check(player == broken, "rejection precedes overflow reset");
}

void CheckBoosts() {
    const auto game = Example();
    PlayerTechs player{game};
    Check(game.GetBoostValue(game.boosts[0]) == 20, "whole initial boost value");
    player.TriggerBoost(game, 1);
    Check(player.HasBoostBeenTriggered(game, 1) && player.GetResearchProgress(game, 1) == 19 * 256,
        "first matching definition and Q8 ratio reduce nominal 20 to 19");
    auto prior = player;
    player.TriggerBoost(game, 1);
    player.TriggerBoost(game, 4);
    player.TriggerBoost(game, no_tech);
    Check(player == prior, "blocked boosts leave all fields unchanged");
    player.ChangeResearchProgress(game, 1, 257);
    player.ReverseBoost(game, 1);
    Check(!player.HasBoostBeenTriggered(game, 1) && player.GetResearchProgress(game, 1) == 0,
        "reversal discards other invested science too");
    CheckInvalid([&] { player.ReverseBoost(game, -1); }, "invalid reversal index");
    player.modified_boost = 10;
    player.TriggerBoost(game, 1);
    Check(player.GetResearchProgress(game, 1) == 24 * 256, "modifier after ratio conversion");
    player.TriggerBoost(game, 0);
    Check(player.HasBoostBeenTriggered(game, 0) && player.GetResearchProgress(game, 0) == 0,
        "trigger flag precedes search for a matching definition");
    player.queue = {2, 3};
    player.overflow_q8 = 97;
    player.SetResearchProgress(game, 2, 50 * 256 - 17);
    player.TriggerBoost(game, 2);
    Check(player.HasTech(game, 2) && player.overflow_q8 == 97 && player.IsResearchingTech(3),
        "award capped to fractional remaining cost");
    player.SetTech(game, 3, true);
    prior = player;
    player.TriggerBoost(game, 3);
    Check(player == prior, "owned repeatable cannot be boosted");
}

void CheckTurnsLeft() {
    Check(ComputeTurnsLeft(25, 6400, 0) == -1, "yield guard before remaining cost");
    Check(ComputeTurnsLeft(25, 6401, 1) == 1, "at least one turn");
    Check(ComputeTurnsLeft(25, 1, 2133) == 3, "exact division");
    Check(ComputeTurnsLeft(25, 0, 2133) == 4, "one tick remainder");
    Check(ComputeTurnsLeft(65537, 255, 256) == 65536, "single precision remainder comparison");
    const auto game = Example();
    PlayerTechs player{game};
    Check(player.GetResearchCost(game, 0) == 25, "player cost");
    player.SetResearchProgress(game, 0, 5 * 256);
    player.overflow_q8 = -1;
    Check(player.GetTurnsLeft(game, 0, 10 * 256) == 2, "negative overflow ignored");
    player.overflow_q8 = 10 * 256;
    Check(player.GetTurnsLeft(game, 0, 10 * 256) == 1, "positive overflow counted");
    Check(player.GetTurnsLeft(game, no_tech, 10 * 256) == -1, "no technology");
}

void CheckCapturedPottery() {
    // Selected field values read from both cases of the original XP2 batch 8258.
    GameTechs game;
    game.definitions.resize(77);
    game.definitions[0] = {25, 0};
    game.nodes = {{0, true, 6400}};
    game.current_era = 0;
    std::array majors{PlayerTechs{game}, PlayerTechs{game}};
    auto& player = majors[0];
    player.science_rate_change_q8 = 2560;
    player.SetResearchingTech(game, 0, InsertMode::Replace);
    player.DoResearch(game, 2560);
    PlayerTechs expected{game};
    expected.science_rate_change_q8 = 2560;
    expected.queue = {0};
    expected.progress_q8[0] = 2560;
    Check(player == expected, "Pottery progress case");
    player.SetResearchProgress(game, 0, 5120);
    player.DoResearch(game, 2560);
    expected.queue.clear();
    expected.progress_q8[0] = 0;
    expected.acquired[0] = true;
    expected.overflow_q8 = 1280;
    Check(player == expected, "Pottery completion case");
    PlayerTechs free_cities{game};
    free_cities.OnPlayerTechResearched(game, 0, PlayerKind::Major, PlayerKind::Other, majors);
    expected = PlayerTechs{game};
    expected.progress_q8[0] = 6144;
    Check(free_cities == expected, "Free Cities catch-up after completion");
}

void CheckEraGrants() {
    auto game = Example();
    game.eras = {{1, {1, 4}}, {0, {0, 2, 3}}};
    game.definitions[1].era = 0;
    game.definitions[2].era = game.definitions[3].era = 1;
    PlayerTechs player{game};
    c6::Random gameplay;
    gameplay.Initialize(1);
    player.GrantRandomBoostsByEra(game, 0, 1, 0, gameplay);
    player.GrantRandomBoostsByEra(game, 1, 0, 1, gameplay);
    player.GrantRandomBoostsByEra(game, 1, -1, 1, gameplay);
    Check(gameplay.calls == 0 && player == PlayerTechs{game}, "no draw for empty pool or zero count");
    player.GrantRandomBoostsByEra(game, 2, 1, 0, gameplay);
    Check(gameplay.calls == 2 && gameplay.seed == 2524885223u, "one draw per grant");
    Check(player.boost_triggered[1] && player.boost_triggered[3] && !player.boost_triggered[2],
        "draws follow era reference order and stable removal");
    player.GrantRandomBoostsByEra(game, 5, 1, 0, gameplay);
    Check(gameplay.calls == 3 && gameplay.seed == 662824084 && player.boost_triggered[2],
        "last candidate consumes one draw and exhaustion stops the loop");
    player = PlayerTechs{game};
    player.SetTech(game, 3, true);
    player.GrantAllBoostsByEra(game, 1, 1);
    Check(player.boost_triggered == std::vector<bool>{false, false, true, false, false},
        "all boosts filters by era, ownership, and definition");
    player = PlayerTechs{game};
    player.GrantRandomBoostGoodyHut(game, 3, gameplay);
    Check(gameplay.calls == 5 && !player.boost_triggered[1]
        && player.boost_triggered[2] && player.boost_triggered[3],
        "village grants stay in the earliest matching era");
}

void CheckCapturedBoosts() {
    // Two stages from linux-village-research-boost/native-2.
    GameTechs game;
    game.definitions.resize(77);
    game.eras = {{0, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}}};
    game.current_era = 0;
    game.iteration = game.eras[0].technologies;
    for (const auto id : game.iteration) {
        game.definitions[id] = {id < 3 ? 25 : id < 8 ? 50 : 80, 0};
        game.nodes.push_back({id});
        if (id >= 3) {
            game.boosts.push_back({id, 40});
        }
    }
    PlayerTechs player{game};
    player.SetResearchingTech(game, 0, InsertMode::Replace);
    player.TriggerBoost(game, 4);
    PlayerTechs expected{game};
    expected.queue = {0};
    expected.boost_triggered[4] = true;
    expected.progress_q8[4] = 4864;
    Check(player == expected, "archived Astrology boost before village entry");

    auto direct = player;
    direct.TriggerBoost(game, 9);
    expected.boost_triggered[9] = true;
    expected.progress_q8[9] = 7936;
    Check(direct == expected, "archived Bronze Working boost from village entry");

    // Conditional replay of the last draw in a three-draw window.
    c6::Random gameplay;
    gameplay.Initialize(18982955);
    gameplay.calls = 614;
    player.GrantRandomBoostGoodyHut(game, 1, gameplay);
    Check(player == expected && gameplay.calls == 615 && gameplay.seed == 3100894344u,
        "archived Bronze Working progress and final gameplay RNG");
}

void CheckCatchUp() {
    const auto game = Example();
    std::array majors{PlayerTechs{game}, PlayerTechs{game}, PlayerTechs{game}};
    majors[0].SetTech(game, 0, true);
    PlayerTechs city_state{game};
    const auto initial = city_state;
    city_state.OnPlayerTechResearched(game, 0, PlayerKind::Major, PlayerKind::Other, majors);
    Check(city_state == initial, "odd major count rounds required count up");
    majors[1].SetTech(game, 0, true);
    city_state.OnPlayerTechResearched(game, 0, PlayerKind::Other, PlayerKind::Other, majors);
    city_state.OnPlayerTechResearched(game, 0, PlayerKind::Major, PlayerKind::Barbarian, majors);
    city_state.OnPlayerTechResearched(game, 0, PlayerKind::Major, PlayerKind::Major, majors);
    Check(city_state == initial, "catch-up source and recipient guards");
    city_state.SetResearchProgress(game, 0, 6399);
    city_state.OnPlayerTechResearched(game, 0, PlayerKind::Major, PlayerKind::Other, majors);
    Check(city_state.GetResearchProgress(game, 0) == 6144, "catch-up may reduce progress");
}

}  // namespace

int main() {
    try {
        CheckGraphAndCosts();
        CheckEligibilityAndCounts();
        CheckQueue();
        CheckProgress();
        CheckBoosts();
        CheckTurnsLeft();
        CheckCapturedPottery();
        CheckEraGrants();
        CheckCapturedBoosts();
        CheckCatchUp();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
