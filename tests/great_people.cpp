#include "c6/great_people.hpp"
#include "c6/score.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {
using namespace c6::great_people;
using c6::Happiness;
constexpr Int max_cost = std::numeric_limits<Int>::max();

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

Player player(Int id) {
    return {.id = id, .alive = true, .can_earn_great_people = true,
            .has_spawn_location = [](Int) { return true; }};
}

void balances() {
    GreatPeople game;
    game.classes.resize(2);
    Player owner{.id = 4, .alive = true};
    GreatPeoplePoints p(game, &owner);
    check(!GreatPeoplePoints(game, nullptr).CanEarnPoints() && !p.CanEarnPoints(),
          "unbound and missing level");
    owner.can_earn_great_people = false;
    check(!p.CanEarnPoints(), "disabled level");
    owner.can_earn_great_people = true;
    check(p.CanEarnPoints() && p.GetPlayer() == &owner, "eligible owner");
    std::string events;
    game.report_points = [&](Int id) {
        check(id == 4, "report owner");
        events += "R";
    };
    p.ChangeFreeGreatPersonPoints(2);
    p.ChangeFreeGreatPersonPoints(0);
    check(events == "RR" && p.GetFreeGreatPersonPoints() == 2 && p.GetPointsTotal(1) == 512 &&
          p.GetPointsTotal(none) == 0 && p.GetPointsTotal(2) == 0, "free points and bounds");
    std::vector<Q8> deltas;
    game.points_changed = [&](Int id, Int type, Q8 total, Q8 delta) {
        check(id == 4 && type == 0 && p.GetPointsTotal(0) == 512 + total, "stored before dispatch");
        events += "S";
        deltas.push_back(delta);
    };
    p.SetPointsTotal(0, 93);
    p.ChangePointsTotal(0, 7);
    p.SetPointsTotal(0, 100);
    p.ChangePointsTotal(-1, 8);
    p.SetPointsTotal(2, 9);
    owner.alive = false;
    p.SetPointsTotal(0, 101);
    p.ChangePointsTotal(0, 1);
    p.SetPointsTotal(0, 90);
    p.ChangePointsTotal(0, -300);
    p.SetPointsTotal(0, -1);
    check(!p.CanEarnPoints() && p.GetPointsTotal(0) == 512 &&
          deltas == std::vector<Q8>{93, 7, -10, -90} && events == "RRSRSRSRSR",
          "ineligible player can lose points and zero clamp suppresses redundant reports");
    p.ChangeFreeGreatPersonPoints(-3);
    check(p.GetPointsTotal(0) == -256, "unclamped free points");
    p.ChangePointsRefundPercent(200);
    check(p.GetPointsRefundPercent() == 100, "refund maximum");
    p.ChangePointsRefundPercent(-150);
    check(p.GetPointsRefundPercent() == 0, "refund minimum");
    p.SetBonusPointsPerTurn(0, 257);
    p.ChangeBonusPointsPerTurn(0, -258);
    p.ChangeBonusPointsPerTurn(2, 300);
    p.SetBonusPointsPerTurn(-1, 300);
    check(p.GetBonusPointsPerTurn(0) == 0 && p.GetBonusPointsPerTurn(2) == 0, "bonus minimum");
    owner.government_percent = -12;
    p.ChangeBonusPointsPerTurnPercent(0, -100);
    p.ChangeBonusPointsPerTurnPercent(0, 4);
    p.ChangeBonusPointsPerTurnPercent(-1, 1);
    check(p.GetBonusPointsPerTurnPercent(0) == -8 && p.GetBonusPointsPerTurnPercent(2) == 0,
          "government percent added after local clamp");
}

void generation() {
    GreatPeople game;
    game.classes = {{1}, {0}};
    game.district_rules = {{3, 0, 3}, {none, 0, 77}, {3, none, 77}, {2, 0, 77}};
    game.citizen_rules = {{3, 0, 1}, {3, none, 10}};
    game.building_rules = {{0, 0, 1}, {1, 0, 77}, {2, 0, 77}, {none, 0, 77}};
    District districts[]{{3, true, false, 1, {0, 35}}, {3, false}, {3, true, true}};
    auto& d = districts[0];
    d.ChangeGreatPersonPointAdjuster(511);
    d.ChangeGreatPersonPointMultiplier(51 * 256);
    d.ChangeGreatPersonPointMultiplier(-1);
    d.ChangeGreatPersonPointChange(0, 127);
    d.ChangeGreatPersonPointChange(2, 99);
    check(d.GetGreatPersonPointAdjuster() == 1 && d.GetGreatPersonPointMultiplier() == 50 &&
          d.GetGreatPersonPointChange(0) == 127 && d.GetGreatPersonPointChange(-1) == 0,
          "whole adjuster and multiplier, fractional class change");
    c6::CityCitizens citizens{{{}, {1, 1}}};
    c6::CityBuildings buildings{{{3}, {3, 0, true}, {}}};
    HappinessBonus happiness[]{{Happiness::Happy, 0, 3}, {Happiness::Happy, 0, -1},
                               {Happiness::Ecstatic, 0, 77}};
    std::vector<Q8> cache(2);
    CityView city{districts, &citizens, &buildings, 0, Happiness::Happy, happiness, &cache};
    city.ChangeGreatPersonPointBonusPercent(33);
    check(city.GetGreatPersonPointBonusPercent() == 33 &&
          city.GetCityHappinessGreatPersonModifier(Happiness::Happy, 0) == 512,
          "city percent and happiness");
    auto owner = player(0);
    owner.cities = {&city, 1};
    owner.government_percent = 3;
    GreatPeoplePoints p(game, &owner);
    p.SetBonusPointsPerTurn(0, 511);
    p.ChangeBonusPointsPerTurnPercent(0, 30);
    // (1 adjuster + 4 district + 3 workers + 1 building)*256 + 127.
    // City percent gives 3233, then happiness +512, player +256 and +84/256.
    check(p.CalculatePointsPerTurn(0) == 5313 && cache[1] == 3233 &&
          p.GetCachedPointsPerTurn(0) == 5313, "independent city and player rounding");
    std::vector<Int> order;
    game.points_changed = [&](Int, Int type, Q8 total, Q8) {
        check(p.GetPointsEarnedThisTurn(type) == total, "earnings visible to subscriber");
        order.push_back(type);
    };
    p.DoTurn();
    check(order == std::vector<Int>{0, 1} && p.GetPointsTotal(0) == 5313 &&
          p.GetPointsTotal(1) == 47 && cache[0] == 46, "separate change without district rule");
    game.points_changed = {};
    owner.alive = false;
    p.DoTurn();
    check(p.GetPointsEarnedThisTurn(0) == 5313 && p.GetCachedPointsPerTurn(0) == 0 &&
          p.CalculatePointsPerTurn(0) == 0, "ineligible activation leaves last earnings");
    owner.alive = true;
    p.SetGreatPersonClassNoPoints(none, true);
    p.SetGreatPersonClassNoPoints(0, true);
    p.SetGreatPersonClassNoPoints(0, true);
    p.SetGreatPersonClassNoPoints(0, false);
    d.pillaged = true;
    p.DoTurn();
    check(!p.IsGreatPersonClassNoPoints(none) && p.IsGreatPersonClassNoPoints(0) &&
          p.GetPointsEarnedThisTurn(0) == 0 && p.GetPointsTotal(0) == 5313 &&
          p.GetCachedPointsPerTurn(0) == 5313, "stacked exclusions leave stale AI cache");
    p.SetGreatPersonClassNoPoints(0, false);
    owner.government_percent = -50;
    check(p.CalculatePointsPerTurn(0) == 1108 && cache[1] == 340, "negative player bonus ignored");
    city.pseudo_yields = nullptr;
    check(p.GetCachedPointsPerTurn(0) == 768, "no AI still adds happiness and player bonuses");
    d.pillaged = false;
    d.plot_index = none;
    d.ChangeGreatPersonPointChange(1, -80);
    p.DoTurn();
    check(p.GetPointsEarnedThisTurn(1) == -59 && p.GetPointsTotal(1) == 0,
          "negative city rate truncates toward zero, activation can spend points");
}

void yields() {
    GreatPeople game;
    game.classes.resize(2);
    game.present = {{0, none, 0, 0, 9}, {1}};
    auto owner = player(0);
    owner.has_spawn_location = [](Int) { return false; };
    GreatPeoplePoints p(game, &owner);
    p.SetBonusPointsPerTurn(0, 512);
    p.SetBonusPointsPerTurn(1, 768);
    game.faith_per_unused_point = 0.4f;
    check(p.GetFaithFromUnusedGreatPeoplePoints() == 0, "unused points read last activation");
    p.DoTurn();
    check(p.GetFaithFromUnusedGreatPeoplePoints() == 306, "faith ignores spawn eligibility");
    game.classes[0].max_player_instances = 1;
    game.past.timeline = {{0, 0, 2, 1}, {1, 4, 4, 1}, {1, 0, 5, 1}};
    check(p.GetFaithFromUnusedGreatPeoplePoints() == 510, "class cap converts both rates");
    p.SetYieldModifierPerEarnedGreatPerson(5, 200);
    p.ChangeYieldModifierPerEarnedGreatPerson(5, 56);
    p.SetYieldModifierPerEarnedGreatPerson(6, 7);
    check(p.GetYieldModifierPerEarnedGreatPerson(6) == 0 &&
          p.GetYieldModifierPerEarnedGreatPerson(5) == 256 &&
          c6::score::GetNumPeopleReceived(game.past, 0) == 2 &&
          p.GetYieldModifierFromEarnedGreatPeople(5) == 512, "score and yield use the same history");
    game.yield_modifier_cap = 1;
    check(p.GetYieldModifierFromEarnedGreatPeople(5) == 256, "yield cap");
    game.has_game = false;
    check(p.GetYieldModifierFromEarnedGreatPeople(5) == 0, "missing game");
    game.has_game = true;
    p.SetYieldModifierPerEarnedGreatPerson(5, -1);
    check(p.GetYieldModifierFromEarnedGreatPeople(5) == 0, "nonpositive modifier ignored");
}

void costs() {
    GreatPeople game;
    check(game.GetLastEra() == none && game.GetNextEra(none) == none, "no eras");
    game.eras = {{10, 100}, {40, 101}, {30, 89}, {20, 75}};
    game.start_era = game.current_era = 0;
    check(GetMaxEra(game.eras, 2, 1) == 1 && GetMaxEra(game.eras, 2, 3) == 2 &&
          GetMaxEra(game.eras, -1, 3) == none, "chronology order");
    check(game.GetLastEra() == 1 && game.GetNextEra(1) == 1 && game.GetNextEra(0) == 3 &&
          game.GetNextEra(9) == 9, "chronology traversal");
    check(game.CalculatePersonCost(0, 1) == 100, "no future surcharge at start");
    game.current_era = 3;
    check(game.CalculateNewPersonEra() == 3 && game.CalculatePersonCost(0, 3) == 75 &&
          game.CalculatePersonCost(0, 0) == 100 && game.CalculatePersonCost(0, 2) == 115 &&
          game.CalculatePersonCost(0, 1) == 255, "two steps compound 101 to 161 to 257");
    game.economic = c6::Economic(67);
    check(game.AdjustForGameSpeed(101) == 67 && game.CalculatePersonCost(1, 1) == 170,
          "apply speed before final divisor");
    game.has_game = false;
    check(game.CalculateNewPersonEra() == none && game.CalculatePersonCost(0, 1) == 65,
          "missing game skips surcharge");
    game.eras.push_back({40, 100});
    check(GetMaxEra(game.eras, 4, 1) == 4 && game.GetLastEra() == 1, "chronology ties");
}

void candidates() {
    GreatPeople game;
    game.classes.resize(3);
    game.eras = {{0, 50}, {1, 76}, {2, 100}};
    game.current_era = game.start_era = 0;
    game.individuals = {{0, 1}, {0, 1}, {0, 2}, {1, 0}, {2, 0}};
    game.classes[1].generate_duplicates = true;
    game.classes[2].found_religion = true;
    game.map_limits = {{2, 3}, {2, 1}, {0, {}}, {none, 0}};
    game.belief_classes = {none, 1, 1, 1, 2, 0};
    check(game.GetMaximumPeopleAllowedInTimeline(0, false) == max_cost &&
          game.GetMaximumPeopleAllowedInTimeline(2, false) == 1 &&
          game.GetMaximumPeopleAllowedInTimeline(2, true) == 2, "belief and map caps");
    game.has_map_definition = false;
    check(game.GetMaximumPeopleAllowedInTimeline(0, false) == 0 &&
          game.GetMaximumPeopleAllowedInTimeline(0, true) == max_cost, "map override");
    game.has_map_definition = true;
    game.present = {{0}, {1}, {2}};
    game.past.timeline = {{1, 7, 3, 0}};
    check(game.CountPeopleAnywhereInTimeline(none) == 1 && game.IsPersonAnywhereInTimeline(3)
          && game.IsPersonClaimedAnywhereInTimeline(3, 7) && !game.IsPersonClaimedAnywhereInTimeline(3, 8),
          "claimed history, invalid slots excluded from count");
    std::vector<Int> ids{99};
    game.FindNewPeopleCandidates(1, 0, true, 7, ids);
    check(ids.empty(), "no repeat for same recipient");
    game.FindNewPeopleCandidates(1, 0, true, 8, ids);
    check(ids == std::vector<Int>{3}, "duplicate permitted for another player");
    game.FindNewPeopleCandidates(0, 1, false, none, ids);
    check(ids == std::vector<Int>{0, 1}, "ordered matching definitions");
    c6::Random rng;
    rng.Initialize(3);
    check(ChooseAtRandom(ids, rng) == 1 && rng.seed == 0xc5531b80 && rng.calls == 1, "bound two");
    rng.Initialize(3);
    game.gameplay = &rng;
    Int reports = 0;
    game.report_timeline = [&] { ++reports; };
    game.InitializeTimeline(true);
    check(!reports && !rng.calls, "initialized guard");
    game.InitializeTimeline(false);
    check(reports == 1 && game.GetAvailablePersonByClass(0) == 1 &&
          game.GetAvailablePersonEraByClass(0) == 1 && game.present[0].cost == 75 &&
          !game.IsClassAvailable(1) && game.GetAvailablePersonByClass(2) == 4 &&
          rng.calls == 2 && rng.seed == 0x1bc3e5b9, "era fallback and singleton both draw");
    check(!game.RollNewPerson(2, 0, false, none).IsValid() && rng.calls == 2,
          "exhausted world cap uses no RNG");
    game.current_era = 2;
    game.present[0].player = 2;
    game.rejections = {{1, 3}, {4, 7}};
    check(game.rejections.front().MatchesIndividual(1) && !game.rejections.front().MatchesIndividual(3),
          "match individual independently of rejecting player");
    check(!game.RemoveAndReplacePerson(game.present[1]) && game.RemoveAndReplacePerson(game.present[0]),
          "invalid and valid replacements");
    check(game.present[0].individual == 2 && game.past.timeline.back().individual == 1 &&
          game.CountPeopleAnywhereInTimeline(0) == 2 && rng.calls == 3 && rng.seed == 0x287d5dfe,
          "replacement skips earlier era");
    check(game.rejections.size() == 2 && game.rejections[0].individual == 4 &&
          game.rejections[1].individual == 4, "compaction retains untrimmed tail");
    check(game.RemoveAndReplacePerson(game.present[0]) && !game.IsClassAvailable(0) &&
          game.present[0].person_class == 0 && rng.calls == 3, "empty replacement keeps class");
}

void eligibility() {
    GreatPeople game;
    game.classes.resize(1);
    game.individuals = {{none, 2}, {0, 2}};
    game.present = {{0, none, 1, 2, 17}, {1}};
    auto owner = player(3);
    GreatPeoplePoints p(game, &owner);
    const auto* row = game.GetAvailablePersonForClass(0);
    check(row && row->IsValid() && !game.present[1].IsValid() && !Entry{none, 0, 3, 0}.IsValid()
          && !Entry{0, 3, 4}.IsValid(), "validity needs class, individual, era");
    check(game.EditAvailablePersonForClass(0) == row && !game.GetAvailablePersonForClass(-1) &&
          !game.EditAvailablePersonForClass(2) && game.GetAvailablePerson(1) == row &&
          game.EditAvailablePerson(1) == row && !game.GetAvailablePerson(0) &&
          !game.EditAvailablePerson(0), "class and individual lookups");
    check(game.IsClassAvailable(0) && !game.IsClassAvailable(1) && !game.IsClassAvailable(2) &&
          game.GetAvailablePersonByClass(1) == none && game.GetAvailablePersonEraByClass(2) == none &&
          game.GetClassOfIndividual(1) == 0 && game.GetClassOfIndividual(0) == none &&
          game.GetClassOfIndividual(9) == none, "class and era sentinels");
    game.classes[0].exclusions = {none, 4, 8};
    owner.leader_traits = {8};
    check(game.CanEverEarnClass(p, 0, true), "missing civilization skips both traits");
    owner.civilization_traits = {1};
    check(!game.CanEverEarnClass(p, 0, true), "leader exclusion");
    owner.leader_traits = {2};
    owner.civilization_traits = {4};
    check(!game.CanEverEarnClass(p, 0, false), "civilization exclusion");
    owner.civilization_traits = {5};
    owner.has_spawn_location = [](Int) { return false; };
    check(game.CanEverEarnClass(p, 0, false) && !game.CanEverEarnIndividual(p, 1) &&
          game.GetRecruitCost(p, 1) == max_cost && game.GetRejectCost(p, 1) == max_cost,
          "spawn required for individual");
    owner.has_spawn_location = [](Int type) { return type == 0; };
    check(game.CanEverEarnIndividual(p, 1) && !game.CanEverEarnIndividual(p, 0) &&
          game.GetRecruitCost(p, 1) == 17 && game.GetRejectCost(p, 1) == 3,
          "cost truncates to a fifth");
    game.classes[0].max_player_instances = 1;
    game.past.timeline = {{0, 3, 2, 1}};
    check(!game.CanEverEarnClass(p, 0, true), "maximum player instances");
    game.past.timeline.clear();
    p.ChangeFreeGreatPersonPoints(2);
    p.SetPointsTotal(0, 15 * 256 - 1);
    check(!game.CanRecruitPerson(p, 1) && !game.CanClaimPerson(p, 1), "one Q8 tick below");
    p.ChangePointsTotal(0, 1);
    check(game.CanRecruitPerson(p, 1) && game.CanClaimPerson(p, 1) && !game.CanRejectPerson(p, 1),
          "exact threshold includes free points");
    game.ClaimPerson(p, 1);
    check(game.GetNumActiveClaims(3) == 1 && !game.CanClaimPerson(p, 1) &&
          game.CanRecruitPerson(p, 1) && game.CanRejectPerson(p, 1), "exclusive claim");
    game.present[0].cost = 0;
    check(!game.CanRejectPerson(p, 1), "no passing free recruits");
    game.present[0].player = 2;
    check(!game.CanEverEarnIndividual(p, 1) && !game.CanRejectPerson(p, 1), "different claimant");
}

void claims() {
    GreatPeople game;
    game.classes.resize(1);
    game.present = {{0, none, 0, 0, 10}};
    game.individuals = {{0, 0}};
    auto first = player(7), second = player(3);
    GreatPeoplePoints a(game, &first), b(game, &second);
    a.SetPointsTotal(0, 10 * 256);
    b.SetPointsTotal(0, 10 * 256);
    game.alive = {&a, &b};
    std::string events;
    game.notify_claim = [&](Int id) {
        check(game.present[0].player == id, "notify after ownership");
        events += std::to_string(id);
    };
    game.report_timeline = [&] { events += "T"; };
    game.report_points = [&](Int) { events += "P"; };
    game.OnGreatPersonPointsChanged(nullptr, 0, 0, 0);
    game.OnGreatPersonPointsChanged(&b, 0, 9999, 9999);
    check(events.empty(), "tied losing player cannot claim on behalf of winner");
    game.OnGreatPersonPointsChanged(&a, 0, 0, 0);
    check(events == "7T" && game.present[0].player == 7, "tie favors first in manager order");
    game.present[0].player = none;
    events.clear();
    b.ChangePointsTotal(0, 1);
    check(events == "3TP" && game.present[0].player == 3, "fractional lead wins before points report");
    game.ClaimPerson(a, 0);
    game.RejectPerson(a, 0);
    check(events == "3TP" && game.rejections.empty(), "failed operations leave state untouched");
    a.SetPointsTotal(0, 8 * 256);
    events.clear();
    game.points_changed = [&](Int player_id, Int, Q8, Q8 delta) {
        check(player_id == 3 && delta == -512 && game.present[0].player == none &&
              game.present[0].cost == 10 && !game.CanEverEarnIndividual(b, 0),
              "debit follows rejection but precedes cost reduction");
    };
    game.RejectPerson(b, 0);
    check(events == "P7TT" && b.GetPointsTotal(0) == 8 * 256 + 1 &&
          game.present[0].player == 7 && game.present[0].cost == 8, "reduced cost reopens claim");
    game.points_changed = {};
    game.grant_person = [](Entry&, Int) { return false; };
    game.RecruitPerson(a, 0);
    check(a.GetPointsTotal(0) == 8 * 256 && game.present[0].player == 7, "failed grant no debit");
    game.grant_person = [&](Entry& row, Int id) {
        check(row.player == id && a.GetPointsTotal(0) == 8 * 256, "grant before spending");
        events += "G";
        return game.RemoveAndReplacePerson(row);
    };
    events.clear();
    a.ChangePointsRefundPercent(33);
    game.CheckLapsedClaims();
    check(events == "GP" && game.past.timeline.size() == 1 && a.GetPointsTotal(0) == 675,
          "lapsed recruitment applies fractional refund");
    game.present[0] = {0, none, 0, 0, 4};
    game.rejections.clear();
    a.ChangePointsRefundPercent(-33);
    first.human = false;
    game.alive = {&a};
    game.grant_person = [&](Entry& row, Int) {
        events += "G";
        return game.RemoveAndReplacePerson(row);
    };
    events.clear();
    a.SetBonusPointsPerTurn(0, 2 * 256);
    a.DoTurn();
    check(events == "7GPTP" && a.GetPointsTotal(0) == 163 && a.GetPointsEarnedThisTurn(0) == 512,
          "AI claims and spends inside the change signal");
    game.present[0] = {0, 7, 0, 0, 1};
    game.turn = 45;
    game.RejectPerson(a, 0);
    check(game.past.timeline.back().turn == 45 && game.past.timeline.back().player == none &&
          !game.IsClassAvailable(0), "last eligible player passes and retires candidate");
}
} // namespace

int main() {
    try {
        balances();
        generation();
        yields();
        costs();
        candidates();
        eligibility();
        claims();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>
// XP2 test 0x2246c80
void test_0x2246c80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2246c80";
}
// XP2 test 0x2248f10
void test_0x2248f10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2248f10";
}
// XP2 test 0x22a1710
void test_0x22a1710() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22a1710";
}
// XP2 test 0x22d7ff0
void test_0x22d7ff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22d7ff0";
}
// XP2 test 0x22d8030
void test_0x22d8030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22d8030";
}
// XP2 test 0x2295f70
void test_0x2295f70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2295f70";
}
// XP2 test 0x25c5b70
void test_0x25c5b70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25c5b70";
}
// XP2 test 0x2295f80
void test_0x2295f80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2295f80";
}
// XP2 test 0x25c5b80
void test_0x25c5b80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25c5b80";
}
// XP2 test 0x228cc80
void test_0x228cc80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x228cc80";
}
// XP2 test 0x205b740
void test_0x205b740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x205b740";
}
// XP2 test 0x205b730
void test_0x205b730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x205b730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::GreatPeople
// XP2 test 0x29ce530
void test_0x29ce530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ce530";
}
// XP2 test 0x29ce810
void test_0x29ce810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ce810";
}
// XP2 test 0x29ce8a0
void test_0x29ce8a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ce8a0";
}
// XP2 test 0x29d0d70
void test_0x29d0d70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29d0d70";
}
// XP2 test 0x29d0e10
void test_0x29d0e10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29d0e10";
}
// XP2 test 0x29d0fb0
void test_0x29d0fb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29d0fb0";
}
// XP2 test 0x29d1c90
void test_0x29d1c90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29d1c90";
}
// XP2 test 0x29d20e0
void test_0x29d20e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29d20e0";
}
// XP2 test 0x29d2240
void test_0x29d2240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29d2240";
}
// XP2 test 0x29ceaa0
void test_0x29ceaa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ceaa0";
}
// XP2 test 0x29d3040
void test_0x29d3040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29d3040";
}
// XP2 test 0x29d2e40
void test_0x29d2e40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29d2e40";
}
// XP2 test 0x29d32c0
void test_0x29d32c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29d32c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::GreatPeople::GuaranteeEntry
// XP2 test 0x29ce4d0
void test_0x29ce4d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ce4d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::GreatPeople::RejectionEntry
// XP2 test 0x29ce450
void test_0x29ce450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ce450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::GreatPeople::TimelineEntry
// XP2 test 0x29ce2d0
void test_0x29ce2d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ce2d0";
}
// XP2 test 0x29ce340
void test_0x29ce340() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ce340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::GreatPeoplePoints
// XP2 test 0x2b33f70
void test_0x2b33f70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b33f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Era::Shared::Instance
// XP2 test 0x26adc10
void test_0x26adc10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26adc10";
}
// XP2 test 0x26adfb0
void test_0x26adfb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26adfb0";
}
// XP2 test 0x26ae150
void test_0x26ae150() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26ae150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>
// XP2 test 0x29d4200
void test_0x29d4200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29d4200";
}
// XP2 test 0x29d4270
void test_0x29d4270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29d4270";
}
// XP2 test 0x29d41c0
void test_0x29d41c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29d41c0";
}
// XP2 test 0x29d4190
void test_0x29d4190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29d4190";
}
// XP2 test 0x29d4210
void test_0x29d4210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29d4210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement
// XP2 test 0x29d9330
void test_0x29d9330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29d9330";
}
// XP2 test 0x29d94b0
void test_0x29d94b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29d94b0";
}
#endif // XP2 scaffold
