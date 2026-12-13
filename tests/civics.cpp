#include "c6/civics.hpp"
#include "c6/policies.hpp"
#include "c6/production.hpp"
#include "c6/starting_grants.hpp"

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

void CheckPlayerReset() {
    auto game = Example();
    c6::policies::Rules rules;
    rules.governments.resize(3);
    rules.policies.resize(4);
    c6::policies::PlayerPolicies p(rules);
    PlayerCulture player(game);
    CivicEffects effects;
    player.effects = &effects;
    player.owner = 14;
    player.completed_civic = 3;
    int events = 0;
    for (bool value : {true, true, false}) {
        player.SetCivicCompletedThisTurn(value, [&](Report type, int id) {
            Check(type == Report::civic_completion_changed && id == -1
                && player.completed_this_turn == value && player.completed_civic == 3,
                "completion write reports even on repeat and leaves ID alone");
            ++events;
        });
    }
    Check(events == 3, "one event per setter");
    player.acquired[1] = player.boost_triggered[1] = true;
    player.queue = {1};
    player.progress_q8[1] = player.overflow_q8 = player.lifetime_culture_q8 = 7;
    player.completed_this_turn = player.government_change_considered = true;
    player.staycationers = player.tourism_on_q8[63] = player.turns_until_dominant[63] = 30;
    player.tourists_from[0] = player.alliance_culture_q8 = player.modified_boost = 10;
    player.dominant_over[63] = true;
    player.locations.push_back({0, 1});
    player.culture_bomb_triggers.push_back({0});
    player.feature_unlocks.emplace_back(1, 2);
    player.building_favor.emplace_back(3, 4);
    player.tourism_into_favor.emplace_back(5, 6);
    player.other_government_intolerance_multiplier_q8 = player.auto_themed_building_slots = 7;
    player.auto_themed_wonder_slots = player.auto_themed_building = 0;
    p.current = p.pending = p.adopted = p.policy_change_turn = p.anarchy_end = 1;
    p.government_grants[1] = p.grants[0] = p.enacted[0] = p.active[0] = p.purchased[0] = true;
    p.banned = {false, true, true, true};
    p.usage[1] = 3;
    p.by_tier = {0};
    p.slots = p.previous = {{0, 1}};
    p.removals = p.additions = {0};
    p.replacements = {{1, 2, true}};
    p.modifiers = {{1, 2, 1}};
    p.policy_favor = {{1, 3}};

    GreatWorkObjectTourismModifier initial;
    Check(initial.type == -1 && initial.modifier == 0 && !initial.no_tourism, "great work defaults");
    game.great_work_object_types = {5, 2, 9};
    game.definitions.resize(2);
    rules.governments.resize(2);
    rules.governments_by_tier = {{1}, {}, {0}};
    rules.policies.resize(2);
    player.Reset(game, p, rules);
    PlayerCulture expected(game);
    expected.effects = &effects;
    expected.owner = 14;
    Check(player == expected && player.progress_q8.size() == 2 && player.turns_until_dominant[63] == -1
        && player.other_government_intolerance_multiplier_q8 == 256 && player.auto_themed_building == -1
        && player.auto_themed_wonder_slots == std::numeric_limits<int>::max()
        && player.auto_themed_building_slots == std::numeric_limits<int>::max(), "full culture reset");
    Check(player.great_work_tourism.size() == 3 && player.great_work_tourism[0].type == 5
        && player.great_work_tourism[1].type == 2 && player.great_work_tourism[2].type == 9,
        "great works use definition order");
    Check(p.current == -1 && p.pending == -1 && p.adopted == 0 && p.anarchy_end == -1
        && p.policy_change_turn == -1 && p.government_grants == std::vector<bool>(2)
        && p.usage == std::vector<int>(2) && p.by_tier == std::vector<int>(3, -1),
        "reset government and all tiers including unused");
    const std::vector<bool> clear(2);
    Check(p.grants == clear && p.purchased == clear && p.enacted == clear && p.active == clear
        && p.banned == std::vector<bool>{false, true} && p.slots.empty() && p.previous.empty()
        && p.additions.empty() && p.removals.empty() && p.replacements.empty() && p.modifiers.empty()
        && p.policy_favor.empty(), "policy flags, history and modifiers");
    player.great_work_tourism[1].no_tourism = true;
    rules.policies.resize(4);
    player.Reset(game, p, rules);
    Check(player == expected && p.banned == std::vector<bool>{false, true, false, false},
        "reset rebuilds great works and preserves only the surviving ban prefix");
}

void CheckCultureInitialization() {
    auto game = Example();
    game.great_work_object_types = {4, 3};
    c6::policies::Rules rules;
    rules.policies.resize(2);
    c6::policies::PlayerPolicies policies{rules};
    PlayerCulture player{game};
    c6::initialization::Player participant, observer;
    participant.id = 9;
    participant.ever_alive = true;
    observer.id = 14;
    player.EditCivicQueue().push_back(3);
    Check(player.GetProgressingCivic() == 3, "editable civic queue is live");
    policies.adopted = 5;
    policies.banned[1] = true;
    Check(PlayerCulture::GetTurnAdopted(policies) == 5, "read adoption turn from policy state");
    player.Initialize(participant, game, policies, rules);
    Check(&player.GetPlayer() == &participant && player.owner == 9 && player.archive_id == 0x170009u
        && player.queue.empty() && policies.banned[1] && !PlayerCulture::GetTurnAdopted(policies),
        "participant binding and full culture reset");
    player.EditPlayer().score = 41;
    player.Reset(game, policies, rules);
    Check(participant.score == 41 && &player.GetPlayer() == &participant && player.archive_id == 0x170009u,
        "live parent and archive survive reset");
    player.EditCivicQueue() = {2};
    player.Uninitialize();
    Check(player.archive_id == UINT32_MAX && &player.GetPlayer() == &participant
        && player.GetProgressingCivic() == 2, "only release archive ID");
    player.Initialize(observer, game, policies, rules);
    Check(player.owner == 14 && &player.EditPlayer() == &observer && player.archive_id == UINT32_MAX
        && player.queue.empty(), "nonparticipant gets a new parent and reset without an archive");
}

void CheckCivicRequirements() {
    auto game = Example();
    auto& row = game.definitions[1];
    row.hash = c6::initialization::MakeHash("CIVIC_TEST");
    game.definitions[2].hash = row.hash;
    game.unit_civics = {std::nullopt, "CIVIC_TEST", "CIVIC_UNKNOWN"};
    game.improvement_civics = {"CIVIC_TEST", "CIVIC_UNKNOWN", std::nullopt};
    PlayerCulture player{game};
    Check(detail::UnitCivicMatches(row, row.hash) && !detail::UnitCivicMatches(row, 0)
        && detail::ImprovementCivicMatches(row, row.hash) && !detail::ImprovementCivicMatches(row, 0),
        "definition type hash predicates");
    Check(!player.HasCivicsForUnit(game, -1) && !player.HasCivicsForImprovement(game, 3)
        && player.HasCivicsForUnit(game, 0) && player.HasCivicsForImprovement(game, 2)
        && player.HasCivicsForUnit(game, 2) && player.HasCivicsForImprovement(game, 1),
        "missing definition fails, null or unknown prerequisite succeeds");
    player.acquired[2] = true;
    Check(!player.HasCivicsForUnit(game, 1) && !player.HasCivicsForImprovement(game, 0),
        "first duplicate governs");
    player.acquired[1] = true;
    Check(player.HasCivicsForUnit(game, 1) && player.HasCivicsForImprovement(game, 0), "acquired");
    game.nodes[1].active = false;
    Check(!player.HasCivicsForUnit(game, 1) && !player.HasCivicsForImprovement(game, 0), "inactive civic");
}

void CheckCultureBombTriggers() {
    PlayerCulture player{Example()};
    Check(CultureBombTrigger{} == CultureBombTrigger{-1, -1, -1, true}, "trigger defaults");
    std::array<c6::ZoningDefinition, 3> defs{};
    defs[0].hash = 0x4321;
    const std::array replacements{2, 1, 2};
    c6::PlayerDistrictProduction districts{defs, {}};
    districts.build_districts = replacements;
    bool capture = true;
    Check(!player.IsBuildingCultureBombTrigger(2, &capture) && capture
        && !player.IsDistrictCultureBombTrigger(districts, 2, &capture) && capture,
        "missing trigger leaves output untouched");
    player.SetCultureBombConvertsCity(true);
    Check(player.DoesCultureBombConvertsCity(), "conversion enabled");
    player.SetCultureBombConvertsCity(false);
    player.AddBuildingCultureBombTrigger(2, false);
    player.AddDistrictCultureBombTrigger(0x4321, false);
    player.AddImprovementCultureBombTrigger(2, true);
    player.AddDistrictCultureBombTrigger(0, true);
    player.AddDistrictCultureBombTrigger(0, true);
    player.AddBuildingCultureBombTrigger(2, true);
    player.AddImprovementCultureBombTrigger(2, true);
    Check(!player.DoesCultureBombConvertsCity() && player.culture_bomb_triggers ==
        std::vector<CultureBombTrigger>{{2,-1,-1,false}, {-1,0x4321,-1,false}, {-1,-1,2,true},
            {-1,0,-1,true}, {-1,0,-1,true}, {2,-1,-1,true}, {-1,-1,2,true}},
        "trigger fields and duplicates in insertion order");
    capture = false;
    Check(player.IsBuildingCultureBombTrigger(2, &capture) && capture && player.IsBuildingCultureBombTrigger(2),
        "capture wins over earlier building trigger");
    player.RemoveBuildingCultureBombTrigger(2, true);
    Check(player.IsBuildingCultureBombTrigger(2, &capture) && !capture, "building removal matches flag");
    player.RemoveDistrictCultureBombTrigger(2, true);
    player.RemoveDistrictCultureBombTrigger(0, true);
    Check(player.IsDistrictCultureBombTrigger(districts, 2, &capture) && capture
        && player.IsDistrictCultureBombTrigger(districts, 2)
        && !player.IsDistrictCultureBombTrigger(districts, 0), "resolve district only when querying");
    player.RemoveDistrictCultureBombTrigger(0, true);
    Check(player.IsDistrictCultureBombTrigger(districts, 2, &capture) && !capture,
        "hashed district maps to replacement");
    player.RemoveImprovementCultureBombTrigger(2, false);
    player.RemoveImprovementCultureBombTrigger(2, true);
    Check(player.culture_bomb_triggers == std::vector<CultureBombTrigger>{
        {2,-1,-1,false}, {-1,0x4321,-1,false}, {-1,-1,2,true}}, "remove one exact trigger");
}

void CheckCultureBombEffects() {
    PlayerCulture player{Example()};
    AddCultureBombTrigger effect;
    Check(effect.Initialize({4, 3, 2, false}) && effect.Apply(player) &&
          player.culture_bomb_triggers == std::vector<CultureBombTrigger>{{4,-1,-1,false}},
          "building wins over both other types");
    Check(!effect.SupportsRemove() && !effect.Remove(player) && player.IsBuildingCultureBombTrigger(4),
          "single triggers cannot be removed by the effect");
    Check(effect.Initialize({-1, 3, 2, false}) && effect.Apply(player) &&
          player.culture_bomb_triggers.back() == CultureBombTrigger{-1,3,-1,false},
          "district before improvement");
    Check(effect.Initialize({-1, -1, 2}) && effect.Apply(player) &&
          player.culture_bomb_triggers.back() == CultureBombTrigger{-1,-1,2,true},
          "improvement defaults to capture");
    Check(effect.Initialize() && effect.trigger == CultureBombTrigger{} &&
          effect.Apply(player) && player.culture_bomb_triggers.size() == 3,
          "absent definitions reset the effect and succeed without adding a row");

    std::array<c6::ZoningDefinition,5> rows{};
    rows[0].city_center = true;
    rows[2].internal = true;
    rows[4].present = false;
    AllDistrictsCultureBomb all;
    Check(all.Initialize() && all.Apply(player, {}) && all.Apply(player, rows) && all.Apply(player, rows),
          "apply all districts twice in collection order");
    const auto before = player.culture_bomb_triggers;
    Check(before.size() == 7 && before[3] == CultureBombTrigger{-1,1,-1,true} &&
          before[4] == CultureBombTrigger{-1,3,-1,true} && before[3] == before[5] && before[4] == before[6],
          "skip city center, internal and absent rows without filtering replacements");
    Check(all.Remove(player, rows) && player.culture_bomb_triggers ==
          std::vector<CultureBombTrigger>(before.begin(), before.begin() + 5),
          "one removal per eligible type leaves false capture and duplicates");
    rows[1].internal = true;
    Check(all.Remove(player, rows) && all.Remove(player, rows) && player.culture_bomb_triggers.size() == 4 &&
          player.culture_bomb_triggers.back() == before[3], "removal consults current definition flags");
}

void CheckCultureModifiers() {
    auto game = Example();
    PlayerCulture player{game};
    player.ChangeFreeCivicBoostWonderEra(INT32_MAX);
    player.ChangeFreeCivicBoostWonderEra(1);
    player.ChangeReligiousTourismReduction(50);
    player.ChangeReligiousTourismReduction(-50);
    player.ChangeOverallTourismReduction(INT32_MIN);
    player.ChangeOverallTourismReduction(-1);
    player.ChangeExtraTradeRouteTourismModifier(7);
    player.ChangeExtraTradeRouteTourismModifier(-8);
    player.SetAlwaysFullReligiousTourism(true);
    Check(player.GetFreeCivicBoostWonderEra() == INT32_MIN && !player.GetReligiousTourismReduction()
        && player.GetOverallTourismReduction() == INT32_MAX && player.GetExtraTradeRouteTourismModifier() == -1
        && player.IsAlwaysFullReligiousTourism(), "signed counters wrap and allow negative totals");
    player.SetAlwaysFullReligiousTourism(false);
    Check(!player.IsAlwaysFullReligiousTourism(), "religious bypass clears");
    c6::policies::Rules rules;
    rules.governments.resize(3);
    rules.governments[0].slots = {{1, 2}};
    rules.governments[1].slots = {{2, 5}};
    rules.governments[2].slots = {{1, 1}, {2, 1}};
    player.ChangeOtherGovernmentIntoleranceModifier(3);
    player.ChangeOtherGovernmentIntoleranceModifier(-7);
    Check(player.GetOtherGovernmentIntoleranceModifier(rules, 0, 1) == -4
        && !player.GetOtherGovernmentIntoleranceModifier(rules, 0, 2)
        && !player.GetOtherGovernmentIntoleranceModifier(rules, -1, -1),
        "distinct governments with equal slot row counts, regardless of slot totals");
    player.ChangeOtherGovernmentIntoleranceMultiplier(-2);
    Check(player.GetOtherGovernmentIntoleranceMultiplier() == -256, "whole change on Q8 multiplier");
    player.ChangeOtherGovernmentIntoleranceMultiplier(0x1000001);
    Check(player.GetOtherGovernmentIntoleranceMultiplier() == 0, "fixed point conversion wraps");
    player.locations = {{4, 8}, {4, 7, 2}, {1, 2, 3}};
    const auto& first = player.locations.front();
    Check(first.MatchesPlot(4) && first.MatchesVisitorPlot(4) && !first.MatchesPlot(8)
        && !first.MatchesVisitorPlot(8) && !player.GetTouristsAt(4) && player.GetTouristsAt(1) == 3
        && !player.GetTouristsAt(8), "first matching plot only, empty or absent gives zero visitors");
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

void CheckQueueReports() {
    auto game = Example();
    PlayerCulture player{game};
    std::vector<CivicId> items{0, 1, 1, 2, 1, 3};
    detail::RemoveByValue(items, 1);
    detail::RemoveByValue(items, 9);
    Check(items == std::vector<CivicId>{0, 1, 2, 1, 3}, "first match only");
    detail::Remove(items, std::array{1, 1, 0});
    detail::Remove(items, {});
    Check(items == std::vector<CivicId>{2, 3}, "all overlaps removed in place");

    using Events = std::vector<std::pair<Report, CivicId>>;
    Events events;
    const Observer report = [&](Report event, CivicId id) {
        if (event == Report::progress_changed) Check(player.GetProgressingCivic() == id, "published front");
        events.emplace_back(event, id);
    };
    const auto both = [&](CivicId id) {
        Check(events == Events{{Report::progress_changed, id}, {Report::queue_changed, -1}},
            "progress report precedes queue report");
        events.clear();
    };
    const auto only_queue = [&] {
        Check(events == Events{{Report::queue_changed, -1}}, "only the queue was reported");
        events.clear();
    };
    player.SetProgressingCivic(game, 1, InsertMode::Back, report);
    both(1);
    player.SetProgressingCivic(game, 1, InsertMode::Replace, report);
    player.SetProgressingCivic(game, 1, InsertMode::Front, report);
    player.SetProgressingCivic(game, 1, InsertMode::Back, report);
    game.definitions[3].present = false;
    player.SetProgressingCivic(game, 3, InsertMode::Replace, report);
    player.SetProgressingCivic(game, 4, InsertMode::Replace, report);
    Check(events.empty() && player.queue == std::vector<CivicId>{1}, "silent rejection");
    player.SetProgressingCivic(game, 0, InsertMode::Back, report);
    only_queue();
    player.SetCivic(game, 1, true);
    player.SetProgressingCivic(game, 1, InsertMode::Replace, report);
    only_queue();
    Check(player.queue.size() == 1, "replace acquired front discards tail");
    player.queue = {1, 0, 2, 0};
    player.SetProgressingCivic(game, 0, InsertMode::Front, report);
    both(0);
    Check(player.queue == std::vector<CivicId>{0, 1, 2, 0}, "front moves only first duplicate");
    player.SetProgressingCivic(player.queue, InsertMode::Back, report);
    Check(events.empty(), "identical batch is silent");
    player.SetProgressingCivic({0, 2}, InsertMode::Back, report);
    both(0);
    player.SetProgressingCivic({0, 0}, InsertMode::Front, report);
    only_queue();
    player.SetProgressingCivic({2, 2}, InsertMode::Front, report);
    both(2);
    player.SetProgressingCivic({2}, InsertMode::Replace, report);
    only_queue();
    player.SetProgressingCivic({}, InsertMode::Replace, report);
    both(no_civic);
}

void CheckRemoval() {
    detail::Pool pool{{4, -8}, {9, -1}, {7, 1}, {3, 5}};
    Check(detail::Erase(pool, 4) == pool.end() && pool.size() == 4, "out of range erase");
    const auto next = detail::Erase(pool, 1);
    Check(next == pool.begin() + 1 && *next == detail::WeightedElement{7, 1}
        && pool.back().weight == 5, "erase returns successor and moves whole entries");
    const auto last = detail::Erase(pool, 2);
    Check(last == pool.end(), "erase last returns new end");
    c6::Random gameplay;
    gameplay.Initialize(1);
    Check(detail::RemoveAtRandom(pool, gameplay) == 4 && pool.size() == 1
        && pool.front().weight == 1 && gameplay.calls == 1, "uniform draw ignores weights");
    Check(detail::RemoveAtRandom(pool, gameplay) == 7 && pool.empty() && gameplay.calls == 2
        && gameplay.seed == 2524885223u, "singleton still draws");
    CheckInvalid([&] { detail::RemoveAtRandom(pool, gameplay); }, "empty draw rejected locally");
    Check(gameplay.calls == 2, "rejected draw preserves RNG");
    pool.resize(65537, {10, 1});
    pool.front().id = 11;
    Check(detail::RemoveAtRandom(pool, gameplay) == 11 && gameplay.seed == 662824084
        && gameplay.calls == 3 && pool.size() == 65536, "bound narrows to sixteen bits");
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
    owner.ChangeExtraTradeRouteTourismModifier(5);
    world.religion_created = 1;
    target.majority_religion = 2;
    target.era = 1;
    other.ChangeReligiousTourismReduction(30);
    // 11 -> 7 -> 3, plus two nonreligious and one in the second city.
    Check(owner.ComputeTourismOn(game, world, target) == 6 * 256 + 17, "two religious reductions");
    owner.SetAlwaysFullReligiousTourism(true);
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
    other.ChangeOverallTourismReduction(13);
    Check(owner.ComputeTourismOn(game, world, target) == 27 * 256 + 17,
        "trade, borders, different government, monopoly and overall modifier");
    target.government = 4;
    world.monopoly_bonus = -50;
    Check(owner.ComputeTourismOn(game, world, target) == 7287,
        "same government and negative monopoly ignored, fractional tourism retained");
    other.ChangeOverallTourismReduction(237);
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

void CheckTeamCulture() {
    using enum CivicStep;
    auto game = Example();
    PlayerCulture owner{game}, ally{game}, rival{game}, second{game};
    owner.owner = 0;
    ally.owner = 1;
    second.owner = 2;
    const Major majors[]{{0, 3, owner}, {5, 1, rival}, {2, 3, second}, {1, 3, ally}};
    CivicEffects source{.team = 3, .alive_majors = majors}, partner, other;
    owner.effects = &source;
    ally.effects = &partner;
    second.effects = &other;
    std::vector<CivicStep> steps;
    std::vector<BoostReport> boosts;
    std::vector<Report> reports;
    source.dispatch = [&](CivicStep step, CivicId id) {
        Check(id == 1 && owner.acquired[id], "signal sees ownership");
        if (step == game_acquired) Check(ally.boost_triggered[id], "team before global signal");
        steps.push_back(step);
    };
    partner.boost = [&](BoostReport event, CivicId id, int progress, int cause) {
        Check(id == 1 && progress == 39 && cause == 6 && ally.boost_triggered[id]
            && second.progress_q8[id] == 15 * 256, "team payload and roster order");
        boosts.push_back(event);
        if (event == BoostReport::triggered) ally.progress_q8[id] = 100;
    };
    partner.dispatch = [&](CivicStep step, CivicId) { steps.push_back(step); };
    partner.report = [&](Report event, int) { reports.push_back(event); };
    other.game_present = false;
    other.dispatch = [&](CivicStep, CivicId) { throw std::runtime_error("unexpected game signal"); };
    ally.progress_q8[1] = 40 * 256 - 7;
    owner.SetCivic(game, 1, true);
    Check(steps == std::vector{player_acquired, ai_gain_civic, unit_costs, district_costs,
        game_boosted, game_acquired}, "acquisition, team boost and game signal order");
    Check(boosts == std::vector{BoostReport::triggered, BoostReport::notification}
        && reports == std::vector{Report::progress_changed, Report::consider_government,
            Report::fill_civic_slot} && ally.progress_q8[1] == 107 && ally.lifetime_culture_q8 == 7
        && !owner.boost_triggered[1] && !rival.boost_triggered[1], "saved cap and live progress");
    steps.clear();
    owner.SetCivic(game, 1, true);
    Check(steps.size() == 5 && boosts.size() == 2, "reacquisition skips duplicate team grants");
    steps.clear();
    owner.SetCivic(game, 1, false);
    owner.SetCivic(game, 4, true);
    ally.TriggerBoost(game, 0);
    Check(steps.empty() && ally.boost_triggered[0] && boosts.size() == 2,
        "no signals for revocation, inactivity or missing boost definition");
}

void CheckCatchUp() {
    const auto game = Example();
    std::array majors{PlayerCulture{game}, PlayerCulture{game}, PlayerCulture{game}};
    PlayerCulture minor{game};
    const auto catch_up = [&](std::span<const PlayerCulture> roster) {
        minor.OnPlayerCivicCulturevated(game, 0, PlayerKind::Major, PlayerKind::Other, roster);
    };
    catch_up({});
    majors[0].SetCivic(game, 0, true);
    catch_up(majors);
    Check(minor == PlayerCulture{game}, "minimum one and odd majority threshold");
    minor.SetCulturalProgress(game, 0, 20 * 256 - 1);
    majors[1].SetCivic(game, 0, true);
    catch_up(majors);
    Check(minor.progress_q8[0] == 19 * 256 && minor.lifetime_culture_q8 == 20 * 256 - 1,
        "catch-up is an absolute write and can reduce current progress");
    minor.SetCivic(game, 0, true);
    minor.progress_q8[0] = 0;
    catch_up(majors);
    Check(minor.progress_q8[0] == 0, "owned civic skips catch-up");
}

void CheckBoosts() {
    auto game = Example();
    PlayerCulture player{game};
    c6::research::GameTechs techs;
    techs.definitions = {{25}, {50}};
    techs.nodes = {{0}, {1, true, -256, {0}}};
    c6::research::PlayerTechs researcher{techs};
    const auto direct = [&](const Boost& boost) {
        return player.CanTriggerThisBoost(game, boost, techs, researcher, 2);
    };
    Check(direct({1, 50}) && !direct({1, 50, {{}, {}, {}, {}, {0}}})
        && !direct({1, 50, {{-1, 0}}}), "ordered resolved object prerequisites");
    Check(!direct({1, 50, {}, 1}) && direct({1, 50, {}, 0, 33, 3})
        && !direct({1, 50, {}, -1, 33, 3}) && direct({1, 50, {}, -1, 33, 2}),
        "boosting technology bypasses district threshold");
    Check(game.GetBoostValue({no_civic, 100}) == 0, "missing civic reference");
    player.ChangeModifiedBoost(std::numeric_limits<int>::max());
    player.ChangeModifiedBoost(1);
    Check(player.GetModifiedBoost() == std::numeric_limits<int>::min(), "modifier wraps");
    player.ChangeModifiedBoost(std::numeric_limits<int>::min());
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
    c6::initialization::Player owner;
    c6::ZoningDefinition definitions[3]{};
    for (auto& definition : definitions) definition.requires_population = true;
    c6::PlayerDistrictProduction districts{};
    districts.definitions = definitions;
    owner.districts = &districts;
    player.parent = &owner;
    Check(eligible(1), "bound districts replace the supplied count");
    definitions[2].requires_population = false;
    Check(!eligible(1), "availability only counts specialty districts");
    game.boosts[0].boosting_tech = 1;
    Check(eligible(1), "boosting technology takes precedence over district count");
    researcher.SetTech(techs, 0, false);
    game.boosts[0].requirements.clear();
    Check(!eligible(1), "boosting technology requires its own prerequisites");
    researcher.SetTech(techs, 0, true);
    researcher.SetTech(techs, 1, true);
    Check(!eligible(1), "already completed boosting technology");

    player.parent = nullptr;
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

void CheckGrantEffects() {
    auto game = Example();
    PlayerCulture player{game};
    c6::Random gameplay;
    gameplay.Initialize(1);
    CivicEffects effects;
    player.effects = &effects;
    std::vector<int> sources;
    effects.boost = [&](BoostReport event, CivicId, int, int source) {
        if (event == BoostReport::triggered) sources.push_back(source);
    };
    game.definitions[2].boost_refs = std::vector{-1};
    game.definitions[3].boost_refs = std::vector<int>{};
    Check(!game.HasBoost(-1) && !game.HasBoost(2) && !game.HasBoost(3) && game.HasBoost(1),
        "null and empty reference collections");
    player.GrantRandomBoostGoodyHut(game, 2, gameplay);
    Check(gameplay.calls == 0, "first era counts null references but pool excludes them");
    game.definitions[2].boost_refs = std::vector{-1, 1};
    Check(game.HasBoost(2), "live reference following null");
    player.GrantRandomBoostGoodyHut(game, 2, gameplay, 7);
    player.GrantRandomBoostsByEra(game, 1, 0, 0, gameplay);
    Check(sources == std::vector{7, 2} && gameplay.calls == 2, "village and era sources");

    namespace policy = c6::policies;
    game.iteration = {0, 1, 3};
    game.definitions[3].present = false;
    policy::Rules rules;
    rules.policies = {{0}, {0, 0}};
    rules.obsolete = {{0, 1}};
    policy::PlayerPolicies state{rules};
    c6::research::GameTechs techs;
    c6::research::PlayerTechs research{techs};
    policy::Context context{rules, game, player, techs, research, 7};
    CultureTurn turn{.policies = &state, .context = &context};
    std::vector<int> order;
    turn.report = [&](Report event, int id) {
        if (event == Report::completed) order.push_back(id);
        if (event == Report::policy_obsoleted) order.push_back(9);
    };
    turn.policy_signal = [&](const auto&, policy::Signal event, int id) {
        Check(event == policy::Signal::PolicyObsoleted && id == 0 && !state.IsPolicyActive(0),
            "policy signal after removal");
        order.push_back(8);
    };
    const auto activate = [&] {
        state.slots = {{0, 0}};
        state.SetPolicyActive(0, true);
    };
    activate();
    player.GrantRandomCivics(game, 3, gameplay, turn);
    Check(order == std::vector{0, 1, 8, 9} && gameplay.calls == 4 && !player.acquired[3],
        "policy cleanup follows entire grant batch and skips absent definitions");
    activate();
    order.clear();
    player.GrantRandomCivics(game, 0, gameplay, turn);
    Check(order == std::vector{8, 9} && gameplay.calls == 4, "zero grants still check policies");
    turn.context = nullptr;
    CheckInvalid([&] { player.GrantRandomCivics(game, 1, gameplay, turn); },
        "reject unpaired policy context");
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
        CheckPlayerReset();
        CheckCultureInitialization();
        CheckCivicRequirements();
        CheckCultureBombTriggers();
        CheckCultureBombEffects();
        CheckCultureModifiers();
        CheckGraph();
        CheckOwnership();
        CheckQueueReports();
        CheckRemoval();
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
        CheckTeamCulture();
        CheckCatchUp();
        CheckGrantEffects();
        CheckBoosts();
        CheckDraws();
        CheckCapturedCases();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}

#if 0 // XP2 scaffold
// GameCore::Definition::Civic
// XP2 test 0x2228540
void test_0x2228540() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2228540";
}
// XP2 test 0x22799e0
void test_0x22799e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22799e0";
}
// XP2 test 0x2279ac0
void test_0x2279ac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2279ac0";
}
// XP2 test 0x210bf90
void test_0x210bf90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x210bf90";
}
// XP2 test 0x22286a0
void test_0x22286a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22286a0";
}
// XP2 test 0x1fccdd0
void test_0x1fccdd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fccdd0";
}
// XP2 test 0x22b5ec0
void test_0x22b5ec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22b5ec0";
}
// XP2 test 0x20172a0
void test_0x20172a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20172a0";
}
// XP2 test 0x231b2a0
void test_0x231b2a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231b2a0";
}
// XP2 test 0x21ef140
void test_0x21ef140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ef140";
}
// XP2 test 0x2832d40
void test_0x2832d40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2832d40";
}
// XP2 test 0x22286b0
void test_0x22286b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22286b0";
}
// XP2 test 0x1fcebc0
void test_0x1fcebc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcebc0";
}
// XP2 test 0x297acd0
void test_0x297acd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297acd0";
}
// XP2 test 0x20a0e60
void test_0x20a0e60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a0e60";
}
// XP2 test 0x22286c0
void test_0x22286c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22286c0";
}
// XP2 test 0x21ef1e0
void test_0x21ef1e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ef1e0";
}
// XP2 test 0x2baaa90
void test_0x2baaa90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2baaa90";
}
// XP2 test 0x22286d0
void test_0x22286d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22286d0";
}
// XP2 test 0x2baaaa0
void test_0x2baaaa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2baaaa0";
}
// XP2 test 0x21ef240
void test_0x21ef240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ef240";
}
// XP2 test 0x21e3a60
void test_0x21e3a60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21e3a60";
}
// XP2 test 0x21ef2a0
void test_0x21ef2a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ef2a0";
}
// XP2 test 0x21e3a50
void test_0x21e3a50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21e3a50";
}
// XP2 test 0x21ef2c0
void test_0x21ef2c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ef2c0";
}
// XP2 test 0x2035480
void test_0x2035480() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2035480";
}
// XP2 test 0x22286e0
void test_0x22286e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22286e0";
}
// XP2 test 0x22286f0
void test_0x22286f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22286f0";
}
// XP2 test 0x1fcc9f0
void test_0x1fcc9f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcc9f0";
}
// XP2 test 0x2288020
void test_0x2288020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2288020";
}
// XP2 test 0x21d5620
void test_0x21d5620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5620";
}
// XP2 test 0x22880e0
void test_0x22880e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22880e0";
}
// XP2 test 0x21d5630
void test_0x21d5630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5630";
}
// XP2 test 0x2288370
void test_0x2288370() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2288370";
}
// XP2 test 0x20de400
void test_0x20de400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20de400";
}
// XP2 test 0x2288430
void test_0x2288430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2288430";
}
// XP2 test 0x20363d0
void test_0x20363d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20363d0";
}
// XP2 test 0x2288720
void test_0x2288720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2288720";
}
// XP2 test 0x2288aa0
void test_0x2288aa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2288aa0";
}
// XP2 test 0x2288b60
void test_0x2288b60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2288b60";
}
// XP2 test 0x2288b90
void test_0x2288b90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2288b90";
}
// XP2 test 0x2036490
void test_0x2036490() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2036490";
}
// XP2 test 0x2288e20
void test_0x2288e20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2288e20";
}
// XP2 test 0x25200d0
void test_0x25200d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25200d0";
}
// XP2 test 0x22891a0
void test_0x22891a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22891a0";
}
// XP2 test 0x2289520
void test_0x2289520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2289520";
}
// XP2 test 0x21d55d0
void test_0x21d55d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d55d0";
}
// XP2 test 0x22895e0
void test_0x22895e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22895e0";
}
// XP2 test 0x231b270
void test_0x231b270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231b270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>
// XP2 test 0x22466d0
void test_0x22466d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22466d0";
}
// XP2 test 0x2249a70
void test_0x2249a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2249a70";
}
// XP2 test 0x229ef40
void test_0x229ef40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x229ef40";
}
// XP2 test 0x22b5e90
void test_0x22b5e90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22b5e90";
}
// XP2 test 0x22b5ed0
void test_0x22b5ed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22b5ed0";
}
// XP2 test 0x2287d40
void test_0x2287d40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2287d40";
}
// XP2 test 0x203b150
void test_0x203b150() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x203b150";
}
// XP2 test 0x2287d50
void test_0x2287d50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2287d50";
}
// XP2 test 0x203b160
void test_0x203b160() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x203b160";
}
// XP2 test 0x1fcc9d0
void test_0x1fcc9d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcc9d0";
}
// XP2 test 0x210bf40
void test_0x210bf40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x210bf40";
}
// XP2 test 0x2017410
void test_0x2017410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2017410";
}
// XP2 test 0x2017400
void test_0x2017400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2017400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::CivicNode
// XP2 test 0x297ae50
void test_0x297ae50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297ae50";
}
// XP2 test 0x297b730
void test_0x297b730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297b730";
}
// XP2 test 0x297b860
void test_0x297b860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297b860";
}
// XP2 test 0x297bb80
void test_0x297bb80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297bb80";
}
// XP2 test 0x297bcf0
void test_0x297bcf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297bcf0";
}
// XP2 test 0x29773f0
void test_0x29773f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29773f0";
}
// XP2 test 0x2977420
void test_0x2977420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2977420";
}
// XP2 test 0x2977500
void test_0x2977500() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2977500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Culture
// XP2 test 0x29772c0
void test_0x29772c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29772c0";
}
// XP2 test 0x29772e0
void test_0x29772e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29772e0";
}
// XP2 test 0x2977300
void test_0x2977300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2977300";
}
// XP2 test 0x2977380
void test_0x2977380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2977380";
}
// XP2 test 0x2977680
void test_0x2977680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2977680";
}
// XP2 test 0x2977850
void test_0x2977850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2977850";
}
// XP2 test 0x29778b0
void test_0x29778b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29778b0";
}
// XP2 test 0x21dffe0
void test_0x21dffe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21dffe0";
}
// XP2 test 0x21dfff0
void test_0x21dfff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21dfff0";
}
// XP2 test 0x27467b0
void test_0x27467b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27467b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Culture
// XP2 test 0x2a6fdd0
void test_0x2a6fdd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a6fdd0";
}
// XP2 test 0x2a71590
void test_0x2a71590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a71590";
}
// XP2 test 0x2a718a0
void test_0x2a718a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a718a0";
}
// XP2 test 0x2a75ba0
void test_0x2a75ba0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a75ba0";
}
// XP2 test 0x2a75bb0
void test_0x2a75bb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a75bb0";
}
// XP2 test 0x2a76420
void test_0x2a76420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a76420";
}
// XP2 test 0x2a76450
void test_0x2a76450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a76450";
}
// XP2 test 0x2a76480
void test_0x2a76480() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a76480";
}
// XP2 test 0x2a78050
void test_0x2a78050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a78050";
}
// XP2 test 0x2a78250
void test_0x2a78250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a78250";
}
// XP2 test 0x2a783c0
void test_0x2a783c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a783c0";
}
// XP2 test 0x2a78410
void test_0x2a78410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a78410";
}
// XP2 test 0x2a7b700
void test_0x2a7b700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a7b700";
}
// XP2 test 0x2a79b40
void test_0x2a79b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a79b40";
}
// XP2 test 0x2a79ed0
void test_0x2a79ed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a79ed0";
}
// XP2 test 0x2a79f20
void test_0x2a79f20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a79f20";
}
// XP2 test 0x2a7bee0
void test_0x2a7bee0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a7bee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::GreatWorkObjectTourismModifier
// XP2 test 0x2a81ca0
void test_0x2a81ca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a81ca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::Queue<GameCore::CivicTypes, 4>
// XP2 test 0x21dffa0
void test_0x21dffa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21dffa0";
}
// XP2 test 0x2a8a9e0
void test_0x2a8a9e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a8a9e0";
}
// XP2 test 0x2a98820
void test_0x2a98820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a98820";
}
// XP2 test 0x21dfdf0
void test_0x21dfdf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21dfdf0";
}
// XP2 test 0x2b59710
void test_0x2b59710() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b59710";
}
// XP2 test 0x2a80500
void test_0x2a80500() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a80500";
}
// XP2 test 0x2a9a1e0
void test_0x2a9a1e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a9a1e0";
}
// XP2 test 0x2a80530
void test_0x2a80530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a80530";
}
// XP2 test 0x2036540
void test_0x2036540() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2036540";
}
// XP2 test 0x21dfe30
void test_0x21dfe30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21dfe30";
}
// XP2 test 0x27cb440
void test_0x27cb440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27cb440";
}
// XP2 test 0x21dfe20
void test_0x21dfe20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21dfe20";
}
// XP2 test 0x2a8a850
void test_0x2a8a850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a8a850";
}
// XP2 test 0x2a8a860
void test_0x2a8a860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a8a860";
}
// XP2 test 0x2a80190
void test_0x2a80190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a80190";
}
// XP2 test 0x21dfe90
void test_0x21dfe90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21dfe90";
}
// XP2 test 0x203b970
void test_0x203b970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x203b970";
}
// XP2 test 0x2a806c0
void test_0x2a806c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a806c0";
}
// XP2 test 0x2a805b0
void test_0x2a805b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a805b0";
}
// XP2 test 0x2a807b0
void test_0x2a807b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a807b0";
}
// XP2 test 0x2a80640
void test_0x2a80640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a80640";
}
// XP2 test 0x2a8a900
void test_0x2a8a900() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a8a900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>
// XP2 test 0x297ae90
void test_0x297ae90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297ae90";
}
// XP2 test 0x297b030
void test_0x297b030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297b030";
}
// XP2 test 0x297b010
void test_0x297b010() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297b010";
}
// XP2 test 0x297b020
void test_0x297b020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297b020";
}
// XP2 test 0x2980620
void test_0x2980620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2980620";
}
// XP2 test 0x297aec0
void test_0x297aec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297aec0";
}
// XP2 test 0x2c99490
void test_0x2c99490() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c99490";
}
// XP2 test 0x297aea0
void test_0x297aea0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x297aea0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement
// XP2 test 0x2980280
void test_0x2980280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2980280";
}
// XP2 test 0x2980400
void test_0x2980400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2980400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AddCultureBombTrigger
// XP2 test 0x2430e50
void test_0x2430e50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430e50";
}
// XP2 test 0x2468ff0
void test_0x2468ff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2468ff0";
}
// XP2 test 0x23439e0
void test_0x23439e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23439e0";
}
// XP2 test 0x23439f0
void test_0x23439f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23439f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AllDistrictsCultureBomb
// XP2 test 0x2438720
void test_0x2438720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438720";
}
// XP2 test 0x2616910
void test_0x2616910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2616910";
}
// XP2 test 0x23d8ac0
void test_0x23d8ac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d8ac0";
}
// XP2 test 0x23d8ad0
void test_0x23d8ad0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d8ad0";
}
#endif // XP2 scaffold
