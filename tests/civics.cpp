#include "c6/civics.hpp"

#include <array>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {

using namespace c6::civics;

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

GameCulture Example() {
    GameCulture game;
    game.definitions = {{20, 1}, {40, 0}, {50, 1, false, true}, {70, 1, true}, {30, 0}};
    game.nodes = {{0}, {1}, {2, true, -256, {0, 1}}, {3}, {4, false}};
    game.iteration = {0, 1, 2, 3};
    game.eras = {{1, {1, 4}}, {0, {0, 2, 3}}};
    game.boosts = {{1, 40}, {2, 40}, {1, 100}, {3, 40}, {4, 50}};
    return game;
}

void CheckGraph() {
    GameCulture game{67};
    game.definitions = {{20, 0}, {40, 1}, {50, 2}, {1, 0}, {70, 3}, {25}};
    game.nodes = {{1}, {1, false, 51 * 256 + 255}, {0, true, -1}, {3}, {4}, {2}, {2}};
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
    game.nodes[3].cost_q8 = 0;
    Check(game.GetCivicCost(3) == 1, "nonpositive result clamped");
    CheckInvalid([] { GameCulture bad{80}; }, "unsupported speed");
}

void CheckOwnership() {
    auto game = Example();
    PlayerCulture player{game};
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
    Check(player.CanProgress(game, 3) && player.MoreCivics(game), "repeatable remains");
    game.iteration = {0, 1};
    Check(!player.MoreCivics(game) && player.GetPercentCompleteAllCivics(game) == 40, "iteration");
    game.nodes[4].active = true;
    Check(player.HasCivic(game, 4), "reactivation exposes bit");
    player.SetCivic(game, 4, false);
    Check(!player.HasCivic(game, 4), "explicit revocation");
    const GameCulture empty;
    Check(PlayerCulture{empty}.GetPercentCompleteAllCivics(empty) == 100, "empty tree");
}

void CheckQueueAndForecast() {
    auto game = Example();
    PlayerCulture player{game};
    Check(player.GetProgressingCivic() == no_civic && !player.IsProgressingCivic(no_civic), "empty");
    player.SetProgressingCivic(game, 0, InsertMode::Replace);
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
    player.overflow_q8 = -1;
    Check(player.GetTurnsLeft(game, 0, 2560) == 3, "negative overflow extends forecast");
    player.overflow_q8 = 2560;
    Check(player.GetTurnsLeft(game, 0, 2560) == 1, "positive overflow");
    player.overflow_q8 = 0;
    game.nodes[1].prerequisites = {0};
    Check(player.EstimateTurnsTo(game, 2, 2560) == 13, "common ancestor counted twice");
    player.SetCivic(game, 0, true);
    Check(player.EstimateTurnsTo(game, 2, 0) == 900, "ten times cost fallback omits owned nodes");
    game.nodes[1].prerequisites = {2};
    CheckInvalid([&] { (void)player.EstimateTurnsTo(game, 2, 1); }, "cyclic graph");
}

void CheckStateQueries() {
    PlayerCulture player{Example()};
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

void CheckProgress() {
    auto game = Example();
    PlayerCulture player{game};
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

void CheckBoosts() {
    auto game = Example();
    PlayerCulture player{game};
    c6::research::GameTechs techs;
    techs.definitions = {{25}, {50}};
    techs.nodes = {{0}, {1, true, -256, {0}}};
    c6::research::PlayerTechs researcher{techs};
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
    game.boosts[0].boosting_tech = 1;
    Check(eligible(1), "boosting technology takes precedence over district count");
    researcher.SetTech(techs, 0, false);
    game.boosts[0].requirements.clear();
    Check(!eligible(1), "boosting technology requires its own prerequisites");
    researcher.SetTech(techs, 0, true);
    researcher.SetTech(techs, 1, true);
    Check(!eligible(1), "already completed boosting technology");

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

void CheckDraws() {
    const auto game = Example();
    PlayerCulture player{game};
    c6::Random gameplay;
    gameplay.Initialize(1);
    player.GrantRandomBoostsByEra(game, 1, 0, 1, gameplay);
    player.GrantRandomBoostsByEra(game, 0, 1, 0, gameplay);
    player.GrantRandomBoostsByEra(game, 1, -1, 0, gameplay);
    Check(gameplay.calls == 0 && player == PlayerCulture{game}, "empty pool and zero count");
    player.GrantRandomBoostsByEra(game, 2, 1, 0, gameplay);
    Check(gameplay.calls == 2 && gameplay.seed == 2524885223u
        && player.boost_triggered == std::vector<bool>{false, true, false, true, false},
        "reference order, stable removal and one draw per grant");
    player.GrantRandomBoostGoodyHut(game, 3, gameplay);
    Check(gameplay.calls == 3 && gameplay.seed == 662824084 && player.boost_triggered[2],
        "single candidate consumes one draw");
    player = PlayerCulture{game};
    player.GrantRandomBoostGoodyHut(game, 3, gameplay);
    Check(gameplay.calls == 5 && player.boost_triggered[2] && player.boost_triggered[3]
        && !player.boost_triggered[1], "village stays in earliest era");
    player.SetNumFreeCivicBoostOnNewEra(game, 3, false, 0, gameplay);
    player.SetNumFreeCivicBoostOnNewEra(game, -1, true, 0, gameplay);
    Check(player.free_boosts_on_new_era == 2 && gameplay.calls == 5, "additive delayed grants");
    player.SetNumFreeCivicBoostOnNewEra(game, 1, true, 0, gameplay);
    Check(player.free_boosts_on_new_era == 3 && gameplay.calls == 6 && player.boost_triggered[1],
        "immediate grant in player era");
    player = PlayerCulture{game};
    player.GrantRandomCivics(game, 8, gameplay);
    Check(gameplay.calls == 9 && player.CanProgress(game, 2) && !player.HasCivic(game, 2)
        && player.lifetime_culture_q8 == 130 * 256, "free civic pool built once");
    player.GrantRandomCivics(game, 8, gameplay);
    Check(gameplay.calls == 10 && player.completed_civic == 2 && player.repeated == 0,
        "newly eligible civic on second call, owned repeatable excluded");
}

void CheckCapturedCases() {
    // Native civic batch 28119, player 0's two ChangeCulturalProgress calls.
    GameCulture game;
    game.definitions.resize(61);
    game.definitions[0] = {20, 0};
    game.nodes = {{0}};
    std::array majors{PlayerCulture{game}, PlayerCulture{game}};
    auto& player = majors[0];
    player.culture_rate_change_q8 = 2560;
    player.SetProgressingCivic(game, 0, InsertMode::Replace);
    Check(!player.ChangeCulturalProgress(game, 0, 2560), "Code of Laws progress");
    PlayerCulture expected{game};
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
    PlayerCulture other{game};
    other.OnPlayerCivicCulturevated(game, 0, PlayerKind::Other, PlayerKind::Other, majors);
    other.OnPlayerCivicCulturevated(game, 0, PlayerKind::Major, PlayerKind::Barbarian, majors);
    other.OnPlayerCivicCulturevated(game, 0, PlayerKind::Major, PlayerKind::Major, majors);
    Check(other == PlayerCulture{game}, "catch-up guards");
    other.OnPlayerCivicCulturevated(game, 0, PlayerKind::Major, PlayerKind::Other, majors);
    expected = PlayerCulture{game};
    expected.progress_q8[0] = expected.lifetime_culture_q8 = 4864;
    Check(other == expected, "Free Cities catch-up");

    // Village native-3, State Workforce. The final draw is conditional.
    game.eras = {{0, {0, 1, 2, 3, 4, 5, 6}}};
    game.current_era = 0;
    game.iteration = game.eras[0].civics;
    for (CivicId i = 1; i <= 6; ++i) {
        game.definitions[i] = {i < 3 ? 40 : (i == 3 || i == 6 ? 50 : 70), 0};
        game.nodes.push_back({i});
        game.boosts.push_back({i, 40});
    }
    player = PlayerCulture{game};
    player.queue = {0};
    expected = player;
    expected.boost_triggered[4] = true;
    expected.lifetime_culture_q8 = expected.progress_q8[4] = 6912;
    auto direct = player;
    direct.TriggerBoost(game, 4);
    Check(direct == expected, "State Workforce inspiration");
    c6::Random gameplay;
    gameplay.Initialize(0x882344df);
    gameplay.calls = 616;
    player.GrantRandomBoostGoodyHut(game, 1, gameplay);
    Check(player == expected && gameplay.calls == 617 && gameplay.seed == 0x997a752c,
        "last village draw and culture result");
}

}  // namespace

int main() {
    try {
        CheckGraph();
        CheckOwnership();
        CheckQueueAndForecast();
        CheckStateQueries();
        CheckProgress();
        CheckBoosts();
        CheckDraws();
        CheckCapturedCases();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
