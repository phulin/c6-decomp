#include "c6/research.hpp"
#include "c6/civics.hpp"
#include "c6/starting_grants.hpp"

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
    game.nodes[1].prerequisites = {3, 4};
    Check(game.GetTechPrerequisites(1).data() == game.nodes[1].prerequisites.data()
        && game.GetTechPrerequisites(1).size() == 2, "inactive node retains prerequisites");
    Check(game.GetTechPrerequisites(5).empty() && game.GetTechPrerequisites(no_tech).empty(),
        "missing node returns empty prerequisites");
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

void CheckObjectPrerequisites() {
    auto game = Example();
    PlayerTechs player{game};
    const auto hash = c6::initialization::MakeHash("TECH_TEST");
    game.definitions[0].hash = game.definitions[1].hash = hash;
    game.definitions[4].hash = c6::initialization::MakeHash("TECH_INACTIVE");
    game.unit_techs = game.building_techs = game.improvement_techs = game.district_techs =
        {std::nullopt, "TECH_UNKNOWN", "TECH_TEST", "TECH_INACTIVE"};
    Check(game.definitions[0].GetTechnologyTypeHash() == hash && game.definitions[0].GetTypeHash() == hash &&
          game.definitions[0].GetCost() == 25 && game.TechCostPercentChangeAfterGameEra() == 20 &&
          game.TechCostPercentChangeBeforeGameEra() == -20, "type hashes, definition cost and global defaults");
    for (auto match : {detail::UnitTechMatches, detail::BuildingTechMatches,
                       detail::ImprovementTechMatches, detail::DistrictTechMatches}) {
        Check(match(game.definitions[0], hash) && !match(game.definitions[0], hash + 1),
              "prerequisite compares the full technology hash");
    }
    player.acquired[1] = player.acquired[4] = true;
    auto all = [&](bool expected) {
        for (auto check : {&PlayerTechs::HasTechForUnit, &PlayerTechs::HasTechForBuilding,
                           &PlayerTechs::HasTechForImprovement, &PlayerTechs::HasTechForDistrict}) {
            Check(!(player.*check)(game, -1) && !(player.*check)(game, 4),
                  "missing object rejects");
            Check((player.*check)(game, 0) && (player.*check)(game, 1),
                  "null or unresolved prerequisite passes");
            Check((player.*check)(game, 2) == expected && !(player.*check)(game, 3),
                  "first matching definition and active ownership");
        }
    };
    all(false);
    game.definitions[0].present = false;
    all(true);
    Check(!player.CanResearch(game, 0) && !player.IsTechRevealed(game, 0) && game.GetTechCost(0) == -1,
          "absent technology definition rejects even when the node survived");
    game.definitions[0].present = true;
    player.SetResearchingTech(game, 0, InsertMode::Replace);
    player.DoResearch(game, 25 * 256);
    all(true);
    game.district_techs.clear();
    Check(!player.HasTechForDistrict(game, 2) && player.HasTechForUnit(game, 2),
          "independent prerequisite tables");
}

void CheckCanTriggerBoost() {
    auto game = Example();
    PlayerTechs player{game};
    c6::civics::GameCulture civics;
    civics.definitions = {{20}};
    civics.nodes = {{0}};
    c6::civics::PlayerCulture culture{civics};
    auto can = [&](TechId id, int available = 0) {
        return player.CanTriggerBoost(game, id, civics, culture, available);
    };
    game.definitions[1].type_name = "TECH_B";
    game.boosts = {{-1, 100}, {1, 100}, {1, 50}, {1, 90}, {4, 40}};
    game.boosts[0].technology_name = "TECH_B";
    game.boosts[1].technology_name = "tech_b";
    auto& row = game.boosts[2];
    row.technology_name = "TECH_B";
    row.requirements = {{0, -1}, {-1, 0}};
    row.boost_kind = 33;
    row.num_items = 3;
    Check(!game.boosts.back().GetTechnologyType() &&
          std::string_view(row.GetTechnologyType()) == game.definitions[1].GetTechnologyType() &&
          game.FindBoost(1) == &row, "skip null references and mismatched names in boost order");
    Check(!can(no_tech) && !can(0) && !can(4) && !can(1, 3), "inactive, missing and unmet prerequisites");
    player.SetTech(game, 0, true);
    Check(!can(1, 3), "live civic remains required");
    culture.SetCivic(civics, 0, true);
    Check(!can(1, 2) && can(1, 3), "first matching boost determines the district threshold");
    player.TriggerBoost(game, 1);
    Check(player.progress_q8[1] == 25 * 256 && can(1, 3), "grant shares search, eligibility ignores prior flag");
    row.boosting_tech = 2;
    Check(!can(1, 3), "boosting technology prerequisites checked");
    player.SetTech(game, 1, true);
    Check(can(1), "boosting technology bypasses district count, ownership of target allowed");
    player.SetTech(game, 2, true);
    Check(!can(1, 3), "already owned boosting technology");
}

void CheckEligibilityAndCounts() {
    auto game = Example();
    PlayerTechs player{game};
    Check(!player.IsRemainingTech(game, no_tech) && player.IsRemainingTech(game, 0),
        "missing definition and unowned choice");
    game.definitions[3].present = false;
    game.iteration = {3};
    Check(!player.IsRemainingTech(game, 3) && !player.MoreToResearch(game), "absent repeatable");
    game.definitions[3].present = true;
    game.iteration = {0, 1, 2, 3};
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
    Check(!player.IsRemainingTech(game, 1) && player.IsRemainingTech(game, 3),
        "only repeatables remain after acquisition");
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

void CheckQueueReports() {
    auto game = Example();
    PlayerTechs player{game};
    std::vector<TechId> items{0, 1, 1, 2, 1, 3};
    detail::RemoveByValue(items, 1);
    detail::RemoveByValue(items, 9);
    Check(items == std::vector<TechId>{0, 1, 2, 1, 3}, "first match only");
    detail::Remove(items, std::array{1, 1, 0});
    detail::Remove(items, {});
    Check(items == std::vector<TechId>{2, 3}, "all overlaps removed in place");

    using Events = std::vector<std::pair<Report, TechId>>;
    Events events;
    const Observer report = [&](Report event, TechId id) {
        if (event == Report::progress_changed) Check(player.GetResearchingTech() == id, "published front");
        events.emplace_back(event, id);
    };
    const auto both = [&](TechId id) {
        Check(events == Events{{Report::progress_changed, id}, {Report::queue_changed, -1}},
            "progress report precedes queue report");
        events.clear();
    };
    const auto only_queue = [&] {
        Check(events == Events{{Report::queue_changed, -1}}, "only the queue was reported");
        events.clear();
    };
    player.SetResearchingTech(game, 1, InsertMode::Back, report);
    both(1);
    player.SetResearchingTech(game, 1, InsertMode::Replace, report);
    player.SetResearchingTech(game, 1, InsertMode::Front, report);
    player.SetResearchingTech(game, 1, InsertMode::Back, report);
    game.definitions[3].present = false;
    player.SetResearchingTech(game, 3, InsertMode::Replace, report);
    player.SetResearchingTech(game, 4, InsertMode::Replace, report);
    Check(events.empty() && player.queue == std::vector<TechId>{1}, "silent rejection");
    player.SetResearchingTech(game, 0, InsertMode::Back, report);
    only_queue();
    player.SetTech(game, 1, true);
    player.SetResearchingTech(game, 1, InsertMode::Replace, report);
    only_queue();
    Check(player.queue.size() == 1, "replace acquired front discards tail");
    player.queue = {1, 0, 2, 0};
    player.SetResearchingTech(game, 0, InsertMode::Front, report);
    both(0);
    Check(player.queue == std::vector<TechId>{0, 1, 2, 0}, "front moves only first duplicate");
    player.SetResearchingTech(player.queue, InsertMode::Back, report);
    Check(events.empty(), "identical batch is silent");
    player.SetResearchingTech({0, 2}, InsertMode::Back, report);
    only_queue();
    player.SetResearchingTech({0, 0}, InsertMode::Front, report);
    only_queue();
    player.SetResearchingTech({2, 2}, InsertMode::Front, report);
    both(2);
    player.SetResearchingTech({2}, InsertMode::Replace, report);
    only_queue();
    player.SetResearchingTech({}, InsertMode::Replace, report);
    both(no_tech);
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

void CheckScienceYield() {
    const auto game = Example();
    PlayerTechs p{game};
    c6::TrackedValue value{10, 20, 4};
    Check(value.Value() == 20, "maximum applied before minimum");
    value.minimum_q8.reset();
    Check(value.Value() == 4, "tracked maximum");
    c6::GameAttribute attribute{{-513}, {50 * 256}};
    Check(attribute.Value() == -769, "negative percentage truncates toward zero");
    attribute.base.total_q8 = std::numeric_limits<std::int32_t>::max();
    attribute.modifier.total_q8 = 100 * 256;
    Check(attribute.Value() == -2, "attribute final add wraps");
    std::vector<int> changes;
    Observer observe = [&](Report type, TechId tech) {
        Check(type == Report::science_changed && tech == no_tech, "science report");
        changes.push_back(p.GetScienceRateChange());
    };
    p.SetScienceRateChange(100, observe);
    p.SetScienceRateChange(100, observe);
    p.ChangeScienceRateChange(12, observe);
    Check(changes == std::vector<int>{100, 112}, "changed rate reported after the write");
    constexpr int cities[] = {384, 128};
    ScienceInputs input{.cities_q8 = cities, .beliefs_q8 = -12, .tokens_q8 = 256,
        .tributaries_q8 = 50, .delegations = 2, .embassies = 1, .tributaries_percent_q8 = 2560,
        .great_people_percent_q8 = 1280, .alliances_percent_q8 = -128};
    const auto science = p.CalculateScienceYield(input);
    Check(science.base.Value() == 1686 && science.modifier.Value() == 3712 &&
          p.GetScienceYield(input) == 1930, "flat sources combine before percentage scaling");
    input.in_anarchy = true;
    Check(p.GetScienceYield(input) == 0, "anarchy suppresses the full science calculation");
    p.SetScienceRateChange(std::numeric_limits<int>::max());
    p.ChangeScienceRateChange(1);
    Check(p.GetScienceYield({}) == std::numeric_limits<int>::min(), "rate wraps with no cities");
}

void CheckReports() {
    const auto game = Example();
    PlayerTechs p{game};
    using enum Report;
    std::vector<Report> events;
    Observer observe = [&](Report event, TechId id) {
        events.push_back(event);
        if (event == choose_tech || event == science_changed) {
            Check(id == no_tech, "player-only report");
        } else if (event == progress_changed) {
            Check(id == 0 && p.progress_q8[0] == 128, "progress before report");
        } else {
            Check(id == 0 && p.progress_q8[0] == 0 && p.acquired[0] &&
                p.GetResearchingTech() == 0, "completion reports precede queue changes");
        }
    };
    p.NotifyIfTechChange(observe);
    Check(events == std::vector<Report>{choose_tech}, "notify unconditionally");
    events.clear();
    p.DoResearch(game, ScienceInputs{.beliefs_q8 = 100}, {observe});
    Check(p.overflow_q8 == 100 && events == std::vector<Report>{choose_tech}, "no queue");
    p.queue = {0, 1};
    p.DoResearch(game, ScienceInputs{.tokens_q8 = 28}, {observe});
    Check(events == std::vector<Report>{choose_tech, progress_changed, choose_tech}, "progress events");
    events.clear();
    p.DoResearch(game, 6400, {observe});
    Check(events == std::vector<Report>{completed, completed_notification, choose_tech} &&
          p.GetResearchingTech() == 1 && p.overflow_q8 == 128, "completion order");
    events.clear();
    Check(!p.ChangeResearchProgress(game, 0, 64, {observe}) && p.overflow_q8 == 192 &&
          events == std::vector<Report>{science_changed}, "invalid target overflow event");
    Check(p.SetResearchProgress(game, 1, 12800, {[&](Report type, TechId id) {
        Check(id == 1, "completed target");
        if (type == completed_notification) p.queue = {2, 1};
    }}) && p.queue == std::vector<TechId>{2, 1}, "reread selection after completion subscribers");
}

void CheckTeamResearch() {
    using enum ResearchStep;
    const auto game = Example();
    PlayerTechs owner{game}, ally{game}, rival{game};
    ResearchEffects source{.player = 0, .team = 3};
    ResearchEffects partner{.player = 1, .team = 3};
    ResearchEffects other{.player = 2, .team = 4};
    const Major majors[]{{owner, source}, {rival, other}, {ally, partner}};
    source.alive_majors = partner.alive_majors = majors;
    std::vector<ResearchStep> steps;
    std::vector<BoostReport> boosts;
    source.dispatch = [&](ResearchStep step, TechId id) {
        Check(id == 1 && owner.acquired[id], "signal sees owned tech");
        if (step == game_acquired) Check(ally.boost_triggered[id], "team before global signal");
        steps.push_back(step);
    };
    partner.boost = [&](BoostReport event, TechId id, int progress, int cause) {
        Check(id == 1 && progress == 3 && cause == 6 && ally.boost_triggered[id],
              "team boost payload");
        boosts.push_back(event);
    };
    partner.dispatch = [&](ResearchStep step, TechId) { steps.push_back(step); };
    ally.progress_q8[1] = 3 * 256 + 17;
    owner.SetTech(game, 1, true, source);
    Check(steps == std::vector<ResearchStep>{player_acquired, ai_gain_tech, unit_costs,
          unit_tech_updates, district_costs, early_research_agreement, game_boosted,
          early_research_agreement, game_acquired}, "player effects, sharing and game signal");
    Check(boosts == std::vector<BoostReport>{BoostReport::triggered, BoostReport::notification} &&
          ally.progress_q8[1] == 22 * 256 + 17 && !rival.boost_triggered[1] &&
          !owner.boost_triggered[1], "only other teammates get the rounded boost");
    steps.clear();
    owner.SetTech(game, 1, true, source);
    Check(steps.size() == 7 && boosts.size() == 2, "reacquisition dispatch without duplicate boost");
    steps.clear();
    owner.SetTech(game, 1, false, source);
    owner.SetTech(game, 4, true, source);
    Check(!owner.acquired[1] && !owner.acquired[4] && steps.empty(), "inactive or removed");

    ResearchEffects solo;
    solo.dispatch = [&](ResearchStep step, TechId) { steps.push_back(step); };
    rival.TriggerBoost(game, 0, 7, solo);
    rival.TriggerBoost(game, 0, 7, solo);
    Check(steps == std::vector<ResearchStep>{early_research_agreement} && rival.boost_triggered[0],
          "missing definition still checks diplomacy once");
    steps.clear();
    solo.game_present = false;
    rival.progress_q8[1] = 49 * 256;
    solo.boost = [&](BoostReport event, TechId, int progress, int cause) {
        Check(progress == 49 && cause == 5, "snapshot before callbacks");
        if (event == BoostReport::triggered) rival.progress_q8[1] = 0;
    };
    rival.TriggerBoost(game, 1, 5, solo);
    Check(rival.progress_q8[1] == 256 && steps == std::vector<ResearchStep>{early_research_agreement},
          "award cap uses saved progress and skips the absent game signal");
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
    const std::array cities{3 * 256, 5 * 256};
    ScienceInputs input{.cities_q8 = cities, .beliefs_q8 = 2 * 256};
    Check(player.GetTurnsLeft(game, input) == -1, "no current target");
    player.queue = {0, 1};
    player.overflow_q8 = -1;
    const auto prior = player;
    Check(player.GetTurnsLeft(game, 1, input) == 5 && player.GetTurnsLeft(game, no_tech, input) == -1,
        "specific target uses full yield independent of the queue");
    Check(player.GetTurnsLeft(game, input) == 2,
        "current target uses front and overflow");
    input.in_anarchy = true;
    Check(player.GetTurnsLeft(game, input) == -1 && player == prior,
        "zero yield and forecasts preserve player state");
    player.queue.clear();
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
    player.SetScienceRateChange(2560);
    player.SetResearchingTech(game, 0, InsertMode::Replace);
    player.DoResearch(game, ScienceInputs{});
    PlayerTechs expected{game};
    expected.science_rate_change_q8 = 2560;
    expected.queue = {0};
    expected.progress_q8[0] = 2560;
    Check(player == expected, "Pottery progress case");
    player.SetResearchProgress(game, 0, 5120);
    player.DoResearch(game, ScienceInputs{});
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

void CheckGrantEffects() {
    auto game = Example();
    game.eras = {{1, {1, 4}}, {0, {0, 2, 3}}};
    game.definitions[1].era = 0;
    game.definitions[2].era = game.definitions[3].era = 1;
    c6::civics::GameCulture culture;
    culture.definitions = {{75}};
    culture.nodes = {{0}};
    game.culture = &culture;
    Check(game.GetBoostValue({no_tech, 40}) == 0 && game.GetBoostValue({1, 40, 0}) == 30
        && game.GetBoostValue({no_tech, 40, 0}) == 30, "civic cost overrides technology reference");
    PlayerTechs player{game};
    player.ChangeModifiedBoost(std::numeric_limits<int>::max());
    player.ChangeModifiedBoost(1);
    Check(player.GetModifiedBoost() == std::numeric_limits<int>::min(), "modifier wraps");
    player.ChangeModifiedBoost(std::numeric_limits<int>::min());
    c6::Random gameplay;
    gameplay.Initialize(1);
    std::vector<int> sources;
    ResearchEffects effects;
    effects.boost = [&](BoostReport event, TechId, int, int source) {
        if (event == BoostReport::triggered) sources.push_back(source);
    };
    game.definitions[2].boost_refs = std::vector{-1};
    game.definitions[3].boost_refs = std::vector<int>{};
    Check(!game.HasBoost(-1) && !game.HasBoost(2) && !game.HasBoost(3) && game.HasBoost(1),
        "null and empty reference collections");
    player.GrantRandomBoostGoodyHut(game, 2, gameplay, 7, effects);
    Check(gameplay.calls == 0, "first era counts null references but pool excludes them");
    game.definitions[2].boost_refs = std::vector{-1, 1};
    Check(game.HasBoost(2), "live reference following null");
    player.GrantRandomBoostGoodyHut(game, 2, gameplay, 7, effects);
    player.SetNumFreeTechBoostOnNewEra(game, 2, false, 0, gameplay, effects);
    player.SetNumFreeTechBoostOnNewEra(game, -1, true, 0, gameplay, effects);
    player.SetNumFreeTechBoostOnNewEra(game, 1, true, -1, gameplay, effects);
    Check(player.free_boosts_on_new_era == 2 && gameplay.calls == 1,
        "counter changes even without immediate grants");
    player.SetNumFreeTechBoostOnNewEra(game, 1, true, 0, gameplay, effects);
    game.definitions[3].boost_refs.reset();
    player.GrantAllBoostsByEra(game, 1, 0, effects);
    Check(sources == std::vector{7, 3, 2} && gameplay.calls == 2
        && player.free_boosts_on_new_era == 3, "village, random era and all-era sources");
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
        CheckObjectPrerequisites();
        CheckCanTriggerBoost();
        CheckEligibilityAndCounts();
        CheckQueueReports();
        CheckRemoval();
        CheckQueue();
        CheckProgress();
        CheckScienceYield();
        CheckReports();
        CheckTeamResearch();
        CheckBoosts();
        CheckTurnsLeft();
        CheckCapturedPottery();
        CheckGrantEffects();
        CheckEraGrants();
        CheckCapturedBoosts();
        CheckCatchUp();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}

#if 0 // XP2 scaffold
// GameCore::Definition::Boost
// XP2 test 0x2223520
void test_0x2223520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2223520";
}
// XP2 test 0x2278cd0
void test_0x2278cd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2278cd0";
}
// XP2 test 0x2278da0
void test_0x2278da0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2278da0";
}
// XP2 test 0x2284260
void test_0x2284260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2284260";
}
// XP2 test 0x2223760
void test_0x2223760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2223760";
}
// XP2 test 0x22afba0
void test_0x22afba0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22afba0";
}
// XP2 test 0x2849bd0
void test_0x2849bd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2849bd0";
}
// XP2 test 0x2223770
void test_0x2223770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2223770";
}
// XP2 test 0x21eb5a0
void test_0x21eb5a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21eb5a0";
}
// XP2 test 0x2223780
void test_0x2223780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2223780";
}
// XP2 test 0x21eb5c0
void test_0x21eb5c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21eb5c0";
}
// XP2 test 0x21eb620
void test_0x21eb620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21eb620";
}
// XP2 test 0x21eb680
void test_0x21eb680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21eb680";
}
// XP2 test 0x2a81140
void test_0x2a81140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a81140";
}
// XP2 test 0x21eb6e0
void test_0x21eb6e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21eb6e0";
}
// XP2 test 0x21eb740
void test_0x21eb740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21eb740";
}
// XP2 test 0x2849c60
void test_0x2849c60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2849c60";
}
// XP2 test 0x21eb7a0
void test_0x21eb7a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21eb7a0";
}
// XP2 test 0x21eb810
void test_0x21eb810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21eb810";
}
// XP2 test 0x21eb880
void test_0x21eb880() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21eb880";
}
// XP2 test 0x1fcd100
void test_0x1fcd100() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcd100";
}
// XP2 test 0x2223790
void test_0x2223790() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2223790";
}
// XP2 test 0x28499a0
void test_0x28499a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28499a0";
}
// XP2 test 0x21eb8f0
void test_0x21eb8f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21eb8f0";
}
// XP2 test 0x1fcd180
void test_0x1fcd180() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcd180";
}
// XP2 test 0x22237a0
void test_0x22237a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22237a0";
}
// XP2 test 0x21eb960
void test_0x21eb960() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21eb960";
}
// XP2 test 0x21eb9d0
void test_0x21eb9d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21eb9d0";
}
// XP2 test 0x21eba40
void test_0x21eba40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21eba40";
}
// XP2 test 0x22237c0
void test_0x22237c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22237c0";
}
// XP2 test 0x21eba60
void test_0x21eba60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21eba60";
}
// XP2 test 0x21eba80
void test_0x21eba80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21eba80";
}
// XP2 test 0x21ebaf0
void test_0x21ebaf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ebaf0";
}
// XP2 test 0x2849c50
void test_0x2849c50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2849c50";
}
// XP2 test 0x2284280
void test_0x2284280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2284280";
}
// XP2 test 0x1fccd20
void test_0x1fccd20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fccd20";
}
// XP2 test 0x22842b0
void test_0x22842b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22842b0";
}
// XP2 test 0x1fccb90
void test_0x1fccb90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fccb90";
}
// XP2 test 0x2284340
void test_0x2284340() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2284340";
}
// XP2 test 0x1fccc50
void test_0x1fccc50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fccc50";
}
// XP2 test 0x2284370
void test_0x2284370() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2284370";
}
// XP2 test 0x1fccdc0
void test_0x1fccdc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fccdc0";
}
// XP2 test 0x22843a0
void test_0x22843a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22843a0";
}
// XP2 test 0x1fccce0
void test_0x1fccce0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fccce0";
}
// XP2 test 0x22843d0
void test_0x22843d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22843d0";
}
// XP2 test 0x2849ca0
void test_0x2849ca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2849ca0";
}
// XP2 test 0x2284460
void test_0x2284460() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2284460";
}
// XP2 test 0x1fccd00
void test_0x1fccd00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fccd00";
}
// XP2 test 0x2284490
void test_0x2284490() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2284490";
}
// XP2 test 0x1fcd1b0
void test_0x1fcd1b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcd1b0";
}
// XP2 test 0x22844c0
void test_0x22844c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22844c0";
}
// XP2 test 0x1fccd40
void test_0x1fccd40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fccd40";
}
// XP2 test 0x22844f0
void test_0x22844f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22844f0";
}
// XP2 test 0x1fccca0
void test_0x1fccca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fccca0";
}
// XP2 test 0x2284520
void test_0x2284520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2284520";
}
// XP2 test 0x1fcccc0
void test_0x1fcccc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcccc0";
}
// XP2 test 0x2284550
void test_0x2284550() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2284550";
}
// XP2 test 0x231af20
void test_0x231af20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231af20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>
// XP2 test 0x2247580
void test_0x2247580() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2247580";
}
// XP2 test 0x2247d10
void test_0x2247d10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2247d10";
}
// XP2 test 0x22a5610
void test_0x22a5610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22a5610";
}
// XP2 test 0x2309e40
void test_0x2309e40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2309e40";
}
// XP2 test 0x2309e80
void test_0x2309e80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2309e80";
}
// XP2 test 0x231e840
void test_0x231e840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231e840";
}
// XP2 test 0x20de430
void test_0x20de430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20de430";
}
// XP2 test 0x231e850
void test_0x231e850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231e850";
}
// XP2 test 0x20de440
void test_0x20de440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20de440";
}
// XP2 test 0x1fcca30
void test_0x1fcca30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcca30";
}
// XP2 test 0x210cdd0
void test_0x210cdd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x210cdd0";
}
// XP2 test 0x2016740
void test_0x2016740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2016740";
}
// XP2 test 0x2016730
void test_0x2016730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2016730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Technology
// XP2 test 0x22709c0
void test_0x22709c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22709c0";
}
// XP2 test 0x2280a80
void test_0x2280a80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2280a80";
}
// XP2 test 0x2280b60
void test_0x2280b60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2280b60";
}
// XP2 test 0x210ce20
void test_0x210ce20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x210ce20";
}
// XP2 test 0x2270b20
void test_0x2270b20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2270b20";
}
// XP2 test 0x1fccd30
void test_0x1fccd30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fccd30";
}
// XP2 test 0x2309e70
void test_0x2309e70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2309e70";
}
// XP2 test 0x231e890
void test_0x231e890() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231e890";
}
// XP2 test 0x22194c0
void test_0x22194c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22194c0";
}
// XP2 test 0x2832d30
void test_0x2832d30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2832d30";
}
// XP2 test 0x2270b30
void test_0x2270b30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2270b30";
}
// XP2 test 0x2270b40
void test_0x2270b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2270b40";
}
// XP2 test 0x263d620
void test_0x263d620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x263d620";
}
// XP2 test 0x2270b50
void test_0x2270b50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2270b50";
}
// XP2 test 0x2219520
void test_0x2219520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2219520";
}
// XP2 test 0x21d6240
void test_0x21d6240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d6240";
}
// XP2 test 0x2270b60
void test_0x2270b60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2270b60";
}
// XP2 test 0x2baaa60
void test_0x2baaa60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2baaa60";
}
// XP2 test 0x2219580
void test_0x2219580() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2219580";
}
// XP2 test 0x21e3a00
void test_0x21e3a00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21e3a00";
}
// XP2 test 0x22195e0
void test_0x22195e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22195e0";
}
// XP2 test 0x21e39f0
void test_0x21e39f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21e39f0";
}
// XP2 test 0x2219600
void test_0x2219600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2219600";
}
// XP2 test 0x2189420
void test_0x2189420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2189420";
}
// XP2 test 0x2270b70
void test_0x2270b70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2270b70";
}
// XP2 test 0x2270b80
void test_0x2270b80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2270b80";
}
// XP2 test 0x1fcca50
void test_0x1fcca50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcca50";
}
// XP2 test 0x2321ef0
void test_0x2321ef0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2321ef0";
}
// XP2 test 0x21d62a0
void test_0x21d62a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d62a0";
}
// XP2 test 0x2321f20
void test_0x2321f20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2321f20";
}
// XP2 test 0x21d62b0
void test_0x21d62b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d62b0";
}
// XP2 test 0x2321f50
void test_0x2321f50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2321f50";
}
// XP2 test 0x21d6230
void test_0x21d6230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d6230";
}
// XP2 test 0x2321f80
void test_0x2321f80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2321f80";
}
// XP2 test 0x20de450
void test_0x20de450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20de450";
}
// XP2 test 0x2321fb0
void test_0x2321fb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2321fb0";
}
// XP2 test 0x21d62d0
void test_0x21d62d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d62d0";
}
// XP2 test 0x2322240
void test_0x2322240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2322240";
}
// XP2 test 0x21d6280
void test_0x21d6280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d6280";
}
// XP2 test 0x2322300
void test_0x2322300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2322300";
}
// XP2 test 0x2322330
void test_0x2322330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2322330";
}
// XP2 test 0x2322360
void test_0x2322360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2322360";
}
// XP2 test 0x21d6300
void test_0x21d6300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d6300";
}
// XP2 test 0x2322390
void test_0x2322390() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2322390";
}
// XP2 test 0x252ad20
void test_0x252ad20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x252ad20";
}
// XP2 test 0x2322680
void test_0x2322680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2322680";
}
// XP2 test 0x21d62c0
void test_0x21d62c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d62c0";
}
// XP2 test 0x2322740
void test_0x2322740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2322740";
}
// XP2 test 0x21d6270
void test_0x21d6270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d6270";
}
// XP2 test 0x2322770
void test_0x2322770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2322770";
}
// XP2 test 0x231e860
void test_0x231e860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231e860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::TechNode
// XP2 test 0x2a2e620
void test_0x2a2e620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a2e620";
}
// XP2 test 0x2a2ed40
void test_0x2a2ed40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a2ed40";
}
// XP2 test 0x2a2eec0
void test_0x2a2eec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a2eec0";
}
// XP2 test 0x2a30b40
void test_0x2a30b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a30b40";
}
// XP2 test 0x2a30ca0
void test_0x2a30ca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a30ca0";
}
// XP2 test 0x2a2c630
void test_0x2a2c630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a2c630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Techs
// XP2 test 0x2a2c840
void test_0x2a2c840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a2c840";
}
// XP2 test 0x2a2c890
void test_0x2a2c890() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a2c890";
}
// XP2 test 0x276a2e0
void test_0x276a2e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x276a2e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Techs
// XP2 test 0x2b8a800
void test_0x2b8a800() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b8a800";
}
// XP2 test 0x2b8b9b0
void test_0x2b8b9b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b8b9b0";
}
// XP2 test 0x2b8e8e0
void test_0x2b8e8e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b8e8e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::Queue<GameCore::TechTypes, 4>
// XP2 test 0x21e5f80
void test_0x21e5f80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21e5f80";
}
// XP2 test 0x2b8f880
void test_0x2b8f880() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b8f880";
}
// XP2 test 0x21e5dc0
void test_0x21e5dc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21e5dc0";
}
// XP2 test 0x2b596c0
void test_0x2b596c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b596c0";
}
// XP2 test 0x2b8e300
void test_0x2b8e300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b8e300";
}
// XP2 test 0x2b925d0
void test_0x2b925d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b925d0";
}
// XP2 test 0x2b8e330
void test_0x2b8e330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b8e330";
}
// XP2 test 0x2189580
void test_0x2189580() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2189580";
}
// XP2 test 0x21e5e10
void test_0x21e5e10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21e5e10";
}
// XP2 test 0x27eccf0
void test_0x27eccf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27eccf0";
}
// XP2 test 0x21e5e00
void test_0x21e5e00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21e5e00";
}
// XP2 test 0x2b8f6f0
void test_0x2b8f6f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b8f6f0";
}
// XP2 test 0x2b8f700
void test_0x2b8f700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b8f700";
}
// XP2 test 0x2b8e2d0
void test_0x2b8e2d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b8e2d0";
}
// XP2 test 0x21e5e70
void test_0x21e5e70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21e5e70";
}
// XP2 test 0x21e5df0
void test_0x21e5df0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21e5df0";
}
// XP2 test 0x2b8e4c0
void test_0x2b8e4c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b8e4c0";
}
// XP2 test 0x2b8e3b0
void test_0x2b8e3b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b8e3b0";
}
// XP2 test 0x2b8e5b0
void test_0x2b8e5b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b8e5b0";
}
// XP2 test 0x2b8e440
void test_0x2b8e440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b8e440";
}
// XP2 test 0x2b8f7a0
void test_0x2b8f7a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b8f7a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>
// XP2 test 0x2a2e650
void test_0x2a2e650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a2e650";
}
// XP2 test 0x2a2e7f0
void test_0x2a2e7f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a2e7f0";
}
// XP2 test 0x2a2e7d0
void test_0x2a2e7d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a2e7d0";
}
// XP2 test 0x2a2e7e0
void test_0x2a2e7e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a2e7e0";
}
// XP2 test 0x2a316f0
void test_0x2a316f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a316f0";
}
// XP2 test 0x2a2e680
void test_0x2a2e680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a2e680";
}
// XP2 test 0x2c99df0
void test_0x2c99df0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c99df0";
}
// XP2 test 0x2a2e660
void test_0x2a2e660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a2e660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement
// XP2 test 0x2a31350
void test_0x2a31350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a31350";
}
// XP2 test 0x2a314d0
void test_0x2a314d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a314d0";
}
#endif // XP2 scaffold
