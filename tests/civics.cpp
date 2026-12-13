#include "c6/civics.hpp"
#include "c6/policies.hpp"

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
    game.nodes[1].prerequisites = {3, 4};
    Check(game.GetCivicPrerequisites(1).data() == game.nodes[1].prerequisites.data()
        && game.GetCivicPrerequisites(1).size() == 2, "inactive node retains prerequisites");
    Check(game.GetCivicPrerequisites(5).empty() && game.GetCivicPrerequisites(no_civic).empty(),
        "missing node returns empty prerequisites");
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
    Check(!player.IsRemainingCivic(game, no_civic) && player.IsRemainingCivic(game, 0),
        "missing definition and unowned choice");
    game.definitions[3].present = false;
    game.iteration = {3};
    Check(!player.IsRemainingCivic(game, 3) && !player.MoreCivics(game), "absent repeatable");
    game.definitions[3].present = true;
    game.iteration = {0, 1, 2, 3};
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
    Check(!player.IsRemainingCivic(game, 1) && player.IsRemainingCivic(game, 3),
        "only repeatables remain after acquisition");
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
    Check(player.GetProgressingCivic() == 0, "selected civic at front");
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
    const std::array cities{3 * 256, 5 * 256};
    CultureInputs input{.cities_q8 = cities, .beliefs_q8 = 2 * 256};
    Check(player.GetTurnsLeftOnCurrentCivic(game, input) == -1, "no current target");
    player.queue = {0, 1};
    player.overflow_q8 = -1;
    const auto prior = player;
    Check(player.GetTurnsLeft(game, 1, input) == 5 && player.GetTurnsLeft(game, no_civic, input) == -1,
        "specific target uses full yield independent of the queue");
    Check(player.GetTurnsLeftOnCurrentCivic(game, input) == 3,
        "current target uses front and overflow");
    input.in_anarchy = true;
    Check(player.GetTurnsLeftOnCurrentCivic(game, input) == -1 && player == prior,
        "zero yield and forecasts preserve player state");
    player.queue.clear();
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

void CheckCultureYield() {
    PlayerCulture player{Example()};
    int changes = 0;
    const Observer rate = [&](Report report, int id) {
        Check(report == Report::culture_changed && id == -1, "rate event type");
        ++changes;
    };
    player.SetCultureRateChange(-1, rate);
    player.SetCultureRateChange(-1, rate);
    player.ChangeCultureRateChange(0, rate);
    player.ChangeCultureRateChange(17, rate);
    Check(changes == 2 && player.GetCultureRateChange() == 16, "rate changes only");
    const std::array cities{1025, 511};
    CultureInputs input{false, cities, 256, -16, 512, -1, 2, 30 * 256, -5 * 256, 257};
    const auto value = player.CalculateCultureYield(input);
    Check(value.base.Value() == 2560 && value.modifier.Value() == 8456
        && player.GetCultureYield(input) == 3405, "alliance ratio uses modified culture");
    input.in_anarchy = true;
    Check(player.GetCultureYield(input) == 0, "anarchy blocks every source including rate");
    input.in_anarchy = false;
    input.great_people_percent_q8 = -130 * 256;
    Check(player.CalculateCultureYield(input).modifier.Value() == -25600
        && player.GetCultureYield(input) == 0, "zero modified yield skips alliance division");
    player.SetCultureRateChange(0);
    input = {};
    input.alliances_q8 = 256;
    Check(player.GetCultureYield(input) == 0, "alliances require culture before their contribution");
    input.beliefs_q8 = -777;
    Check(player.CalculateCultureYield(input).modifier.Value() == -8434
        && player.GetCultureYield(input) == -522, "negative alliance ratio truncates toward zero");
    player.SetCultureRateChange(std::numeric_limits<int>::max());
    player.ChangeCultureRateChange(1);
    Check(player.GetCultureRateChange() == std::numeric_limits<int>::min(), "rate wraps at 32 bits");
}

void CheckTourismYield() {
    auto game = Example();
    PlayerCulture owner{game}, other{game};
    std::array majors{Major{2, 0, owner}, Major{4, 1, other}};
    auto& target = majors[1];
    std::array cities{TourismCity{11, 2, 0, 50}, TourismCity{0, 1, 1, 25}, TourismCity{-5, 1}};
    TourismWorld world{majors[0], majors, 2, cities};
    owner.alliance_tourism_q8 = 17;
    owner.extra_trade_route_modifier = 5;
    world.religion_created = 1;
    target.majority_religion = 2;
    target.era = 1;
    other.religious_tourism_reduction = 30;
    // 11 -> 7 -> 3, plus two nonreligious and one in the second city.
    Check(owner.ComputeTourismOn(game, world, target) == 6 * 256 + 17, "two religious reductions");
    owner.always_full_religious_tourism = true;
    Check(owner.ComputeTourismOn(game, world, target) == 8 * 256 + 17,
        "full religious bypass leaves different-religion penalty");
    target.majority_religion = -1;
    target.era = 0;
    Check(owner.ComputeTourismOn(game, world, target) == 20 * 256 + 17,
        "era enhancement uses target chronology and truncates per city");
    target.trade_route = target.open_borders_from = true;
    majors[0].government = 4;
    majors[0].intolerance = -4;
    target.government = 2;
    target.intolerance = -6;
    world.monopoly_bonus = 3;
    other.overall_tourism_reduction = 13;
    Check(owner.ComputeTourismOn(game, world, target) == 27 * 256 + 17,
        "trade, borders, different government, monopoly and overall modifier");
    target.government = 4;
    world.monopoly_bonus = -50;
    Check(owner.ComputeTourismOn(game, world, target) == 7287,
        "same government and negative monopoly ignored, fractional tourism retained");
    other.overall_tourism_reduction = 250;
    Check(owner.ComputeTourismOn(game, world, target) == 17, "alliance after floor");
    world.cities = {};
    Check(owner.ComputeTourismOn(game, world, target) == 17, "alliance with no city");
    owner.ChangeTourismOn(21, 7);
    owner.ChangeTourismOn(21, -8);
    owner.ChangeTourismOn(22, 100);
    owner.ChangeTourismOn(-1, 200);
    Check(owner.GetTourismOn(21) == -1 && owner.GetTourismOn(22) == 0 && owner.GetTourismOn(-1) == 0
        && owner.tourism_on_q8[22] == 0, "tourism only changes for IDs zero through 21");
}

void CheckTouristFlows() {
    auto game = Example();
    PlayerCulture a{game}, b{game}, c{game};
    std::array majors{Major{4, 0, a}, Major{1, 0, b}, Major{6, 1, c}};
    TourismWorld world{majors[0], majors, 4};
    majors[0].met.set(1).set(6);
    majors[1].met.set(4).set(6);
    majors[2].met.set(4);
    a.lifetime_culture_q8 = 300 * 256;
    b.ChangeTourismOn(4, 4 * 800 * 256 - 1);
    c.ChangeTourismOn(4, 2 * 800 * 256);
    Check(b.GetTheoreticalTouristsFrom(game, world, majors[0]) == 5
        && b.ComputeTouristsFrom(game, world, majors[0]) == 1
        && c.ComputeTouristsFrom(game, world, majors[0]) == 1, "scarce citizens truncate per destination");
    Check(a.GetTotalTouristsFromMyCiv(game, world) == 2, "recompute outflows from tourism");
    a.total_tourists_from_my_civ = 99;
    a.SetCulturalProgress(game, 0, 1, &world);
    Check(a.staycationers == 1, "positive progress uses current outflows instead of injected count");
    a.lifetime_culture_q8 = 500 * 256;
    Check(a.GetTotalTouristsFromMyCiv(game, world) == 5, "supply equal to demand");
    majors[0].met.reset(6);
    Check(a.GetTotalTouristsFromMyCiv(game, world) == 3, "unmet destination excluded");
    game.tourism_to_move_citizen = 0;
    Check(b.ComputeTouristsFrom(game, world, majors[0]) == 0, "invalid tourism divisor");
    CheckInvalid([&] { (void)b.GetTheoreticalTouristsFrom(game, world, majors[0]); },
        "direct zero divisor rejected");
    game.tourism_to_move_citizen = 200;
    world.ever_alive_majors = 0;
    Check(b.ComputeTouristsFrom(game, world, majors[0]) == 0
        && b.GetTheoreticalTouristsFrom(game, world, majors[0]) == 0, "invalid major count");
    world.ever_alive_majors = 4;
    b.lifetime_culture_q8 = 200 * 256;
    b.ChangeStaycationers(2);
    a.ChangeTourismOn(1, 800 * 256 - 17);
    world.alliances_q8 = 17;
    a.ApplyTourism(game, world);
    Check(a.alliance_tourism_q8 == 17 && a.GetTourismOn(1) == 800 * 256 && a.GetTourismOn(6) == 0
        && a.GetTouristsFrom(1) == 1 && b.staycationers == 1, "met teammate receives alliance tourism");
    a.ChangeTourismOn(1, -1);
    a.RecomputeTourismOn(game, world, majors[1]);
    Check(b.staycationers == 2 && a.GetTouristsFrom(1) == 0, "lost tourist returns immediately");
    majors[0].met.reset();
    world.alliances_q8 = 42;
    a.ApplyTourism(game, world);
    Check(a.alliance_tourism_q8 == 17, "no contacts leave alliance amount untouched");
}

void CheckLocationOrder() {
    Check(TourismLocation::HigherTourism({1, 2}, {2, 1})
        && !TourismLocation::HigherTourism({1, 2}, {2, 2}), "strict descending tourism");
    TourismLocation::Sort({});
    std::vector<TourismLocation> plots;
    for (int i = 0; i < 28; ++i) plots.push_back({i, 1});
    TourismLocation::Sort(plots);
    Check(plots.front().plot == 0 && plots.back().plot == 27, "small equal range stays stable");
    // The mirrored input reaches the heap fallback after 16 partitions.
    plots.clear();
    for (int i = 0; i < 256; ++i) plots.push_back({i, i < 128 ? i : 255 - i});
    TourismLocation::Sort(plots);
    for (int i = 0; i < 256; ++i) {
        Check(plots[i].tourism == 127 - i / 2 && plots[i].plot + plots[i ^ 1].plot == 255,
            "large symmetric range preserves both plots for each value");
    }
}

void CheckLocations() {
    const auto game = Example();
    PlayerCulture a{game}, b{game}, c{game};
    std::array majors{Major{0, 0, a}, Major{3, 1, b}, Major{1, 2, c}};
    majors[0].met.set(3);
    std::array<TourismCity, 2> cities{};
    cities[0].record = [](PlayerCulture& p) { p.AddTourismAtPlot(8, 3); };
    cities[1].record = [](PlayerCulture& p) { p.AddTourismAtPlot(4, 3); };
    TourismWorld world{majors[0], majors, 3, cities};
    world.record_parks = [](PlayerCulture& p) { p.AddTourismAtPlot(7, 3); };
    a.ChangeTourismModifier(-125);
    Check(a.GetTourismModifier() == -100, "plot rate lower limit");
    a.ChangeTourismModifier(175);
    Check(a.GetTourismModifier() == 50, "plot rate retains raw value");
    a.RecordTourism(world);
    Check(a.locations == std::vector<TourismLocation>{{8, 4}, {4, 4}, {7, 4}},
        "city order then parks and whole amounts");
    a.tourists_from[0] = 100;
    a.tourists_from[3] = 2;
    a.tourists_from[1] = 2;
    Check(a.GetTouristsTo(world) == 2, "victory counts only met foreign players");
    a.DistributeTourists(world);
    Check(a.locations == std::vector<TourismLocation>{{8, 4, 2}, {4, 4, 1}, {7, 4, 1}},
        "distribution includes unmet foreign tourists, remainder goes to first");
    a.AddTourismAtPlot(7, 40);
    Check(a.locations.back() == TourismLocation{7, 64, 1}, "accumulate without clearing previous count");
    a.tourists_from[1] = 0;
    a.DistributeTourists(world);
    Check(a.locations == std::vector<TourismLocation>{{7, 64, 2}, {8, 4}, {4, 4}},
        "largest receives both tourists, old counts cleared");
    a.tourists_from[3] = 10;
    a.locations = {{0, 100}, {1, 1}, {2, 5}};
    a.DistributeTourists(world);
    Check(a.locations == std::vector<TourismLocation>{{0, 100, 9}, {2, 5, 1}, {1, 1}},
        "positive minimum allocation for a rounded zero");
    a.locations = {{1, 0, 2}};
    a.DistributeTourists(world);
    Check(!a.locations[0].visitors, "clear on zero tourism");
    a.locations.clear();
    for (int i = 0; i < 29; ++i) a.locations.push_back({i, 1});
    a.DistributeTourists(world);
    Check(a.locations.front() == TourismLocation{28, 1, 1} && a.locations.back().plot == 0
        && !a.locations[10].visitors, "native partition reverses an equal 29-plot range");
}

void CheckDominance() {
    const auto game = Example();
    PlayerCulture a{game}, b{game}, c{game};
    std::array majors{Major{2, 0, a}, Major{5, 3, b}, Major{0, 0, c}};
    TourismWorld world{majors[0], majors, 3};
    majors[0].met.set(0).set(5);
    a.tourists_from[5] = 8;
    b.staycationers = 12;
    b.SetLastTurnStaycationers(11);
    Check(b.GetLastTurnStaycationers() == 11 && a.ComputeTurnsUntilDominant(world, majors[1]) == -1,
        "no previous visitors");
    a.SetLastTurnTouristsTo(6);
    Check(a.GetLastTurnTouristsTo() == 6 && a.ComputeTurnsUntilDominant(world, majors[1]) == 6,
        "distance plus one divided by net rate then one more turn");
    a.SetDominantOver(0, true);
    a.SetTurnsUntilDominant(0, 2);
    std::vector<std::pair<Report, int>> reports;
    const Observer report = [&](Report type, int id) { reports.emplace_back(type, id); };
    a.CheckForDominance(world, report);
    Check(!a.IsDominantOver(0) && a.GetTurnsUntilDominant(0) == -1 && a.GetTurnsUntilVictory(world) == 6
        && reports == decltype(reports){{Report::my_victory_soon, -1}, {Report::other_victory_soon, 5},
            {Report::other_victory_soon, 0}}, "victory excludes teammate but notifies all contacts");
    world.winning_team = true;
    b.staycationers = 7;
    reports.clear();
    a.CheckForDominance(world, report);
    a.CheckForDominance(world, report);
    Check(a.IsDominantOver(5) && a.GetTurnsUntilDominant(5) == 0 && reports == decltype(reports){
        {Report::my_dominant_culture, 5}, {Report::other_dominant_culture, 5}},
        "dominance transition reported once after victory");
    b.staycationers = 8;
    a.CheckForDominance(world, report);
    Check(a.IsDominantOver(5) && a.GetTurnsUntilDominant(5) == 0, "tie preserves both fields");
    b.staycationers = 15;
    a.CheckForDominance(world);
    Check(!a.IsDominantOver(5) && a.GetTurnsUntilVictory(world) == -1, "losing ground");
    majors[0].met.reset(5);
    a.SetTurnsUntilDominant(5, 7);
    a.CheckForDominance(world);
    Check(a.GetTurnsUntilDominant(5) == -1, "unmet player clears forecast");
}

void CheckActivation() {
    namespace policy = c6::policies;
    auto game = Example();
    PlayerCulture a{game}, b{game};
    policy::Rules rules;
    rules.governments.resize(1);
    rules.governments[0].slots = {{0, 1}};
    rules.policies = {{0}, {0, 0}};
    rules.obsolete = {{0, 1}};
    policy::PlayerPolicies state{rules};
    c6::research::GameTechs techs;
    c6::research::PlayerTechs player_techs{techs};
    policy::Context context{rules, game, a, techs, player_techs, 10};
    state.anarchy_end = 0;
    Check(a.IsInAnarchy(state), "turn zero still in anarchy");
    a.EndAnarchy(state);
    Check(!a.IsInAnarchy(state) && state.anarchy_end == -1, "end clears turn");
    std::vector<Report> reports;
    CultureTurn turn;
    turn.report = [&](Report type, int id) {
        if (type == Report::anarchy_ended) {
            Check(!a.IsInAnarchy(state) && !a.completed_this_turn && state.current == -1,
                "end report precedes flags and government");
        }
        if (type == Report::completed) {
            Check(id == 0 && a.HasCivic(game, id) && a.progress_q8[id] == 0
                && a.completed_civic == -1 && a.GetProgressingCivic() == id, "completion report order");
        }
        reports.push_back(type);
    };
    a.CheckGovernmentNotifications(turn.report);
    Check(reports == std::vector{Report::consider_government, Report::fill_civic_slot},
        "government prompts in order");
    reports.clear();
    Check(!a.ChangeCulturalProgress(game, 4, 8, nullptr, turn.report)
        && reports == std::vector{Report::culture_changed}, "unavailable target reports banked change");
    reports.clear();
    a.queue = {0, 1};
    state.anarchy_end = 11;
    state.pending = 0;
    turn.policies = &state;
    turn.context = &context;
    turn.yield.beliefs_q8 = 256;
    a.DoCulture(game, turn);
    Check(a.progress_q8[0] == 8 && !a.completed_this_turn && a.IsInAnarchy(state)
        && reports == std::vector{Report::progress_changed, Report::consider_government,
            Report::fill_civic_slot, Report::consider_government, Report::fill_civic_slot,
            Report::choose_civic, Report::culture_turn}, "ongoing anarchy spends overflow only");
    context.turn = 11;
    reports.clear();
    a.DoCulture(game, turn);
    Check(a.completed_this_turn && state.current == 0 && state.adopted == 11 && a.progress_q8[0] == 264
        && reports == std::vector{Report::anarchy_ended, Report::government_changed,
            Report::consider_government, Report::fill_civic_slot, Report::progress_changed,
            Report::consider_government, Report::fill_civic_slot, Report::consider_government,
            Report::fill_civic_slot, Report::choose_civic, Report::culture_turn},
        "pending government restored and yield resumes on expiration turn");
    a.DoEndTurn();
    reports.clear();
    context.turn = 12;
    state.slots[0].policy = 0;
    state.SetPolicyActive(0, true);
    a.staycationers = 9;
    a.lifetime_culture_q8 = 99 * 256;
    a.progress_q8[0] = 19 * 256;
    b.lifetime_culture_q8 = 100 * 256;
    b.staycationers = 1;
    a.ChangeTourismOn(1, 399 * 256);
    std::array majors{Major{0, 0, a}, Major{1, 1, b}};
    majors[0].met.set(1);
    majors[1].met.set(0);
    std::array<TourismCity, 1> cities{TourismCity{0, 1}};
    cities[0].record = [&](PlayerCulture& p) {
        Check(p.completed_civic == 0 && p.queue == std::vector{1} && p.staycationers == 1
            && p.GetLastTurnStaycationers() == 9 && state.IsPolicyActive(0), "before tourism");
        p.AddTourismAtPlot(8, 1);
    };
    const TourismWorld world{majors[0], majors, 2, cities};
    turn.tourism = &world;
    bool obsolete = false;
    turn.policy_signal = [&](const auto&, policy::Signal signal, int id) {
        obsolete = signal == policy::Signal::PolicyObsoleted && id == 0
            && a.GetLastTurnTouristsTo() == 1 && a.IsDominantOver(1);
    };
    a.DoCulture(game, turn);
    Check(obsolete && !state.IsPolicyActive(0) && b.staycationers == 0
        && a.locations == std::vector<TourismLocation>{{8, 1, 1}}
        && reports == std::vector{Report::completed, Report::completed_notification,
            Report::consider_government, Report::fill_civic_slot, Report::my_dominant_culture,
            Report::other_dominant_culture, Report::my_victory_soon, Report::other_victory_soon,
            Report::policy_obsoleted, Report::consider_government, Report::fill_civic_slot,
            Report::choose_civic, Report::culture_turn},
        "completion, major tourism, policy removal and final prompts");
    a.DoEndTurn();
    CultureTurn age;
    age.turn = 15;
    age.era_start_turn = 16;
    age.dark = true;
    a.DoCulture(game, age);
    Check(!a.completed_this_turn && a.GetLastTurnStaycationers() == 9, "nonmajor outside age start");
    age.turn = 16;
    a.DoCulture(game, age);
    Check(a.completed_this_turn, "dark age start");
    a.DoEndTurn();
    age.dark = false;
    age.golden = true;
    a.DoCulture(game, age);
    Check(a.completed_this_turn, "golden age start");
    b.DoCulture(game, CultureTurn{.yield = {.tokens_q8 = 77}});
    Check(b.completed_this_turn && b.overflow_q8 == 77, "no queue banks yield");
    const auto before = b;
    CheckInvalid([&] { b.DoCulture(game, turn); }, "wrong player context");
    Check(b == before, "reject mismatch before resetting turn state");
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
        CheckCultureYield();
        CheckTourismYield();
        CheckTouristFlows();
        CheckLocationOrder();
        CheckLocations();
        CheckDominance();
        CheckActivation();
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
