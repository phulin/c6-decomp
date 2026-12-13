#include "c6/espionage.hpp"
#include "c6/elimination.hpp"

#include "c6/npc.hpp"
#include "c6/starting_grants.hpp"
#include "c6/turn.hpp"

#include <array>
#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
constexpr PlotCoord target{4, 7}, home{1, 1};
constexpr WorkerCityID city{3, 0x80000001u};

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

struct Fixture {
    Random rng;
    PromotionUnitType types[2]{{10, 2}, {11, 0}};
    PromotionType definitions[5]{{10}, {10, {3, 0}}, {10}, {10}, {11}};
    PlayerPromotions player{rng, 5, types, definitions, {}, {{0, 0}, {1, 0}, {4, 0}, {2, -1}, {3, 1}}};
    initialization::StartingUnit unit{2, 0, 0x80000008u};
    combat::MeleeUnit health;
    bool ready = false, notify = false;
    UnitExperience xp{unit, health, player, ready, notify};
    SpyUnit spy{xp};
    PlayerEspionage spies{2};
    Fixture() {
        rng.seed = 9;
        health.owner = unit.owner;
        health.id = unit.id;
    }
};

void constructors() {
    OffMapSpy blank;
    check(!blank.type_hash && blank.name == -1 && blank.level == 1 && !blank.experience &&
          !blank.return_turn && blank.controller == UINT32_MAX && blank.destination == PlotCoord{-9999, -9999} &&
          blank.destination_owner == -1 && blank.promotions.empty() && blank.previous_id == UINT32_MAX,
          "off-map spy defaults");
    const OffMapSpy original{0xabcd4321, 8, 3, 115, -1, 0xff001122, target, 34, {9, 2, 9}, 0x80001234};
    OffMapSpy duplicate(original);
    check(duplicate == original && duplicate.promotions.data() != original.promotions.data(),
          "off-map spy copy owns promotions");
    const auto* storage = duplicate.promotions.data();
    OffMapSpy moved(std::move(duplicate));
    check(moved == original && moved.promotions.data() == storage && duplicate.destination == target &&
          duplicate.previous_id == original.previous_id, "move transfers promotions and retains source IDs");
    Fixture f;
    elimination::Captivity captivity;
    captivity.spies.push_back({1, 20, 42, 1});
    auto spies = PlayerEspionage::Create(2, captivity);
    check(spies.owner == 2 && !spies.parent && spies.subscriptions.empty() && !spies.capacity &&
          !spies.global_offense && !spies.global_defense && !spies.extra_boosts &&
          spies.sources.empty() && spies.off_map.empty() && spies.history.empty() && captivity.spies.empty() &&
          spies.target_yields.empty() && spies.counter_yields.empty(), "new player espionage resets owned lists");
    f.unit.promotions = {1, 4};
    f.unit.citizen_name = 4;
    f.unit.veteran_name = "old";
    f.ready = f.notify = true;
    auto xp = UnitExperience::Create(f.unit, f.player, f.ready, f.notify);
    check(!f.ready && !f.notify && xp.level == 1 && !xp.points && xp.general_q8 == 256 &&
          !xp.attacking_q8 && f.unit.promotions.empty() && f.unit.citizen_name == -1 &&
          f.unit.veteran_name.empty(), "new experience calls reset");
    f.unit.promotions = {0, 3};
    f.unit.veteran_name = "veteran";
    f.unit.citizen_name = 7;
    f.unit.stored_promotions = 2;
    xp.level = 3;
    xp.points = 41;
    xp.general_q8 = 413;
    xp.attacking_q8 = -27;
    xp.no_finish_moves = 4;
    xp.at_threshold = f.ready = true;
    initialization::StartingUnit next{2, 0, 10};
    bool ready = false, notify = true;
    auto copy = UnitExperience::Copy(xp, next, ready, notify);
    check(ready && !notify && copy.at_threshold && copy.points == 41 && copy.level == 3 &&
          copy.general_q8 == 413 && copy.attacking_q8 == -27 && copy.no_finish_moves == 4 &&
          next.stored_promotions == 2 && next.veteran_name == "veteran" && next.citizen_name == 7 &&
          next.promotions == f.unit.promotions && &copy.health == &next.health, "experience copy");
    copy.Reset();
    check(f.unit.promotions.size() == 2 && f.ready && f.unit.veteran_name == "veteran" &&
          !f.rng.calls, "copy owns independent promotions and consumes no RNG");
}

void sources() {
    PlayerEspionage spies{2};
    spies.TurnStartExpireSources(1);
    check(!spies.IsCityWithSources(city) && !spies.GetSourceTurnsRemaining(nullptr, 1), "empty sources");
    spies.AddCityWithSources(city, 10, 3, 3, Economic{67});
    spies.AddCityWithSources({4, city.id}, 11, 3, 3, Economic{100});
    spies.AddCityWithSources(city, 12, 5, 2, Economic{150});
    WorkerCityID other{3, 1};
    check(spies.sources[0].expires == 16 && spies.IsCityWithSources(city) &&
          !spies.IsCityWithSources(other) && !spies.IsCityWithSources({5, city.id}) &&
          spies.GetSourceTurnsRemaining(&other, 17) == 0 &&
          spies.GetSourceTurnsRemaining(&city, 17) == -1, "whole speed scaling and first match");
    spies.TurnStartExpireSources(16);
    check(spies.sources == std::vector<CityWithSources>{{{4, city.id}, 20}, {city, 27}} &&
          spies.GetSourceTurnsRemaining(&city, 16) == 11, "expiry inclusive, duplicates retained");
    spies.TurnStartExpireSources(30);
    check(spies.sources.empty(), "overdue");
    spies.AddCityWithSources(city, INT32_MAX, 1, 1, Economic{100});
    check(spies.sources[0].expires == INT32_MIN &&
          spies.GetSourceTurnsRemaining(&city, INT32_MAX) == 1, "turn arithmetic wraps");
}

void promotion_choices() {
    Fixture f;
    auto& p = f.player;
    check(p.IsPromotionOfValidClass(0, 3) && !p.IsPromotionOfValidClass(0, 4) &&
          !p.IsPromotionOfValidClass(-1, 3) && !p.IsPromotionOfValidClass(0, -1), "class and indices");
    check(!p.UnitTypeReceievesUnlimitedPromotionChoices(0) && !p.HasProposedPromotions(7),
          "ordinary limited choices");
    auto pool = p.selections;
    Random sample;
    sample.seed = 9;
    check(PlayerPromotions::RemoveAtRandom(pool, sample) == RandomPromotionSelection{1, 0} &&
          pool == std::vector<RandomPromotionSelection>{{0, 0}, {4, 0}, {2, -1}, {3, 1}} &&
          sample.calls == 1, "erase at random preserves order");
    p.GenerateRandomPromotions(0, 7);
    // Seed 9 removes promotion indices 1, 3, 0, 2. The last has the smallest count.
    check(p.proposed == std::vector<ProposedPromotion>{{2, 7}, {1, 7}} &&
          f.rng.calls == 4 && f.rng.seed == 0x349f93c5, "full shuffle, signed count, stable ties");
    p.unlimited = {0};
    check(p.UnitTypeReceievesUnlimitedPromotionChoices(0), "unlimited list");
    p.GenerateRandomPromotions(0, 8);
    check(p.proposed == std::vector<ProposedPromotion>{{2, 7}, {1, 7}, {0, 8}, {1, 8}, {2, 8}, {3, 8}} &&
          f.rng.calls == 4, "unlimited ignores count and does not draw");
    p.SwapProposedPromotionUnitID(7, 9);
    check(!p.HasProposedPromotions(7) && p.HasProposedPromotions(9) &&
          p.IsProposedPromotion(9, 1) && p.IsProposedPromotion(9, 2) &&
          !p.IsProposedPromotion(9, 0) && !p.IsProposedPromotion(7, 1), "swap all matches");
    p.SetPromotionSelected(8, 3, false);
    p.SetPromotionSelected(8, 100, true);
    check(p.selections.back().count == 2 &&
          p.proposed == std::vector<ProposedPromotion>{{2, 9}, {1, 9}}, "increment and clear independent");
    p.unlimited.clear();
    const std::vector<PromotionType> expanded(29, PromotionType{10});
    p.definitions = expanded;
    p.selections.clear();
    for (int i = 0; i < 29; ++i) p.selections.push_back({i, 0});
    auto tied = p.selections;
    PlayerPromotions::SortByCount(std::span{tied}.first(28));
    check(tied == p.selections, "insertion pass keeps all 28 ties");
    PlayerPromotions::SortByCount(tied);
    for (int i = 0; i < 29; ++i) check(tied[i].promotion == 28 - i, "partition reverses 29 ties");
    p.proposed.clear();
    p.GenerateRandomPromotions(0, 3);
    check(f.rng.calls == 33 && f.rng.seed == 0x3c0a8f6e &&
          p.proposed == std::vector<ProposedPromotion>{{23, 3}, {0, 3}}, "large shuffled pool");
}

void promotion_predicates() {
    const RandomPromotionSelection low{11, INT32_MIN}, high{10, INT32_MAX};
    check(RandomPromotionSelection::LessByCount(low, high) &&
          !RandomPromotionSelection::LessByCount(high, low) &&
          !RandomPromotionSelection::LessByCount(low, {10, INT32_MIN}), "signed order without tie break");
    check(low.Matches(11) && !low.Matches(10), "selected promotion ignores count");
    const ProposedPromotion row{3, 0x80000001};
    check(row.Matches(0x80000001, 3) && !row.Matches(1, 3) && !row.Matches(0x80000001, 2),
          "match promotion and full recycled ID");

    Fixture f;
    auto& p = f.player;
    p.AddUnlimitedPromotionChoiceUnitType(0);
    p.AddUnlimitedPromotionChoiceUnitType(1);
    p.AddUnlimitedPromotionChoiceUnitType(0);
    check(p.unlimited == std::vector{0, 1}, "idempotent append");
    p.unlimited.push_back(0);
    p.RemoveUnlimitedPromotionChoiceUnitType(0);
    p.RemoveUnlimitedPromotionChoiceUnitType(0);
    check(p.unlimited == std::vector{1}, "remove every occurrence, including duplicate loaded data");
    GrantUnitTypeUnlimitedPromotionChoices effect;
    check(effect.Initialize({}) && effect.type == -1 && effect.Apply(p) && p.unlimited.back() == -1 &&
          effect.Remove(p) && p.unlimited == std::vector{1}, "unresolved unit type uses sentinel");
    check(effect.Initialize(0) && effect.Apply(p) && effect.Apply(p), "grant unlimited options");
    f.xp.ChangeExperience(15);
    check(effect.Remove(p) && !p.UnitTypeReceievesUnlimitedPromotionChoices(0) &&
          f.rng.calls == 0 && p.proposed.size() == 4 && f.xp.CanEarnPromotion(3, false),
          "one remove drops duplicate grants and preserves already generated choices");
}

void reset_experience() {
    Fixture f;
    auto& xp = f.xp;
    int reports = 0;
    xp.report = [&](auto, auto) { ++reports; };
    xp.SetLevelAndExperience(3, 90);
    xp.SetVeteranName(19);
    xp.SetPromotion(2);
    check(xp.GetVeteranName() == 19 && xp.GetExperienceForLevel(0) == 0 &&
          xp.GetExperienceForLevel(2) == 45 && xp.GetExperienceForLevel(3) == 90 &&
          xp.GetExperienceForLevel(-2) == 15, "name index and level thresholds");
    xp.ChangePromoteNoFinishMoves(-1);
    check(xp.no_finish_moves == 1, "negative argument increments");
    xp.no_finish_moves = INT32_MAX;
    xp.ChangePromoteNoFinishMoves(0);
    check(xp.no_finish_moves == INT32_MIN, "zero argument also increments and wraps");
    f.unit.stored_promotions = 4;
    xp.ChangeGeneralExperienceModifier(-15);
    xp.ChangeAttackingExperienceModifier(33);
    check(xp.GetExperienceModifier(false, 0) == 217 && xp.GetExperienceModifier(true, 0) == 301,
          "general and attacking modifiers store different scales");
    xp.Reset();
    check(!f.ready && !f.notify && !xp.at_threshold && !xp.points && xp.level == 1 &&
          xp.GetVeteranName() == -1 && !f.unit.stored_promotions && !xp.no_finish_moves &&
          xp.general_q8 == 256 && !xp.attacking_q8 && f.unit.promotions.empty() &&
          f.player.proposed.size() == 2 && f.rng.calls == 4 && reports == 3,
          "reset clears unit state only, without reports or new draws");
    xp.SetExperienceLocked(true);
    xp.ChangeExperience(10);
    check(!xp.points && !f.ready && !f.notify, "lock independently gates experience");
    xp.SetExperienceLocked(false);
    xp.ChangeExperience(10);
    check(xp.points == 10 && reports == 4, "unlock restores accrual");
    xp.Initialize();
    check(&xp.unit == &f.unit && xp.points == 0 && reports == 4 && f.player.proposed.size() == 2,
          "initialization resets the bound parent without touching choices");
}

void experience() {
    Fixture f;
    auto& xp = f.xp;
    std::vector<int> events;
    xp.report = [&](auto type, int value) {
        check(type == (value == -1 ? 0xa479f83f : 0x661109d9), "event type");
        events.push_back(value);
    };
    xp.SetVeteranName(22);
    check(events == std::vector<int>{-1} && f.unit.citizen_name == 22, "veteran name");
    xp.SetLevelAndExperience(2, 7);
    check(xp.GetLevel() == 2 && xp.GetExperienceForNextLevel() == 45 &&
          xp.GetExperiencePoints() == 7 && !f.ready && !f.notify, "below threshold");
    xp.ChangeExperience(0);
    xp.ChangeExperience(-1);
    f.health.damage = 100;
    xp.ChangeExperience(98);
    f.health.damage = 0;
    f.health.barbarian = true;
    xp.ChangeExperience(98);
    f.health.barbarian = false;
    check(events.size() == 2 && xp.points == 7 && f.rng.calls == 0, "rejected experience");
    xp.ChangeExperience(39);
    xp.ChangeExperience(1);
    check(events.size() == 3 && xp.points == 45 && f.ready && f.notify && xp.at_threshold &&
          f.rng.calls == 4 && f.player.IsProposedPromotion(f.unit.id, 1), "cap and generate once");
    xp.SetLevelAndExperience(1, -2);
    check(!f.ready && !f.notify && !xp.at_threshold && !xp.points && events.size() == 3, "reset flags");
    check(!xp.CanEarnPromotion(1, false) && !xp.CanEarnPromotion(1, true) &&
          !xp.CanEarnPromotion(0, false) && xp.CanEarnPromotion(0, true) &&
          !xp.CanEarnPromotion(-1, true) && !xp.CanEarnPromotion(4, true), "prerequisite, class, choices");
    xp.promoted = [&](int p) {
        check(xp.HasPromotion(p), "state before promotion signal");
        events.push_back(10 + p);
    };
    xp.SetPromotion(0);
    check(xp.CanEarnPromotion(1, false), "one matching prerequisite suffices");
    xp.GrantPromotion(1, false);
    xp.GrantPromotion(1, true);
    xp.GrantPromotion(3, false);
    xp.GrantPromotion(3, true);
    xp.GrantPromotion(4, true);
    check(events == std::vector<int>{-1, -1, -1, 10, 0, 11, 1, 13, 3} &&
          xp.GetPromotions() == std::vector<int>{0, 1, 3} && f.player.selections[1].count == 1 &&
          f.player.HasProposedPromotions(f.unit.id), "grant retains choices and rejects duplicates");
}

void transfer() {
    Fixture f;
    auto& m = f.spies;
    f.spy.SetAiController(11);
    f.unit.citizen_name = 5;
    f.unit.promotions = {3, 0};
    f.xp.points = 15;
    m.city_at = [](PlotCoord p) -> std::optional<WorkerCityID> {
        if (p == target) return city;
        return {};
    };
    int destroyed = 0;
    m.destroy = [&](SpyUnit& u, bool flag, int by) {
        ++destroyed;
        check(&u == &f.spy && flag && by == -1 && m.GetNumSpiesOffMap() == unsigned(destroyed),
              "destroy after snapshot");
    };
    m.MoveSpyOffMap(f.spy, 0x12345678, 12, target);
    m.MoveSpyOffMap(f.spy, 0x12345678, -1, home);
    auto saved = m.GetNthOffMapSpy(0);
    check(saved == OffMapSpy{0x12345678, 5, 1, 15, 12, 11, target, 3, {0, 3}, f.unit.id} &&
          destroyed == 2 && m.GetNthOffMapSpy(1).destination_owner == -1, "off-map fields");
    m.init_unit = [](int, PlotCoord, unsigned, bool) -> SpyUnit* { return nullptr; };
    check(!m.AddReturningSpy(saved), "creation failure");
    AIControl ai;
    ai.controllers.push_back({11});
    m.control = &ai;
    f.player.proposed = {{2, f.unit.id}};
    f.unit.id = f.health.id = 27;
    f.unit.promotions.clear();
    f.spy.controller = 4;
    f.unit.citizen_name = -1;
    std::vector<int> events;
    m.init_unit = [&](int owner, PlotCoord p, unsigned hash, bool flag) {
        check(owner == 2 && p == target && hash == saved.type_hash && flag, "init params");
        return &f.spy;
    };
    f.xp.report = [&](unsigned, int value) {
        if (events.empty()) check(f.unit.citizen_name == 5 &&
            f.player.HasProposedPromotions(saved.previous_id), "name before proposal swap");
        events.push_back(value);
    };
    m.unit_created = [&](SpyUnit& u) {
        check(u.controller == 11 && f.ready && f.notify && f.unit.promotions.size() == 2 &&
              f.player.IsProposedPromotion(27, 2), "restore before signal");
        events.push_back(8);
    };
    m.report = [&](SpyUnit& u, unsigned event, unsigned subtype) {
        check(&u == &f.spy && event == 0xb653d624 && subtype == 0x79f8c073, "spy added transfer");
        events.push_back(9);
    };
    check(m.AddReturningSpy(saved) == &f.spy && f.rng.calls == 0 &&
          events == std::vector<int>{-1, -1, 0, 3, 8, 9}, "proposal transfer prevents redraw");
    saved.previous_id = UINT32_MAX;
    f.player.proposed = {{2, UINT32_MAX}};
    f.spy.controller = 5;
    ai.controllers.clear();
    m.unit_created = {};
    check(m.AddReturningSpy(saved) == &f.spy && f.spy.controller == 5 &&
          f.player.HasProposedPromotions(UINT32_MAX) && f.rng.calls == 4, "missing controller and old id");
}

void returns() {
    PlayerEspionage m{2};
    m.TurnStartReturnSpies(3);
    movement::Relations relations{4};
    relations.alliance_types.assign(6, 1);
    m.relations = &relations;
    auto make = [](unsigned type, int turn, int owner) {
        return OffMapSpy{type, 1, 2, 8, turn, 5, target, owner};
    };
    m.off_map = {make(1, -1, 4), make(2, 11, 3), make(3, 10, 3), make(4, 9, -1),
                 make(5, 90, 4), make(6, 20, -1), make(7, 13, 3), make(8, 9, 2)};
    int queries = 0, capitals = 0;
    m.city_at = [&](PlotCoord p) -> std::optional<WorkerCityID> {
        check(p == target, "lookup coordinate");
        if (++queries == 1 || queries == 6) return {};
        return city;
    };
    m.capital = [&]() -> std::optional<PlotCoord> {
        if (++capitals == 3) return {};
        return home;
    };
    std::vector<unsigned> order;
    m.init_unit = [&](int, PlotCoord p, unsigned type, bool) -> SpyUnit* {
        check(p == (type >= 5 ? home : target), "valid or redirected");
        if (type == 3) {
            check(m.off_map.size() == 2, "snapshot cleared then survivors rebuilt");
            m.off_map.push_back(make(9, 1, 3));
        }
        order.push_back(type);
        return nullptr;
    };
    m.notify = [&](int owner, const Notification& record) {
        check(owner == 2 && record.type == 0xc50ce99b && record.location == home, "abort at capital");
        order.push_back(0);
    };
    m.TurnStartReturnSpies(10);
    check(queries == 8 && capitals == 3 && order == std::vector<unsigned>{3, 4, 5, 0, 6, 0} &&
          m.off_map == std::vector<OffMapSpy>{make(1, -1, 4), make(2, 11, 3), make(9, 1, 3),
                                              make(7, 13, 3)}, "no retries, no capital, future returns");
}

void turn() {
    PlayerEspionage m{5};
    std::vector<unsigned> types;
    m.notify = [&](int owner, const Notification& r) {
        check(owner == 5 && m.off_map.empty() && m.sources.empty(), "requests after expiry and return");
        types.push_back(r.type);
    };
    m.CheckNotifications();
    check(types == std::vector<unsigned>{0x23d49db5, 0x652183a2}, "two unconditional requests");
    m.sources.push_back({city, 8});
    auto& returning = m.off_map.emplace_back();
    returning.return_turn = 8;
    returning.destination = target;
    m.city_at = [&](PlotCoord) {
        check(m.sources.empty(), "expiry first");
        return city;
    };
    m.init_unit = [&](int, PlotCoord, unsigned, bool) -> SpyUnit* {
        types.push_back(0);
        return nullptr;
    };
    m.DoTurn(8);
    check(types == std::vector<unsigned>{0x23d49db5, 0x652183a2, 0, 0x23d49db5, 0x652183a2},
          "activation order");
}

void decisions() {
    PlayerEspionage m{2};
    Fixture f, g;
    movement::Unit a, b;
    TurnUnit first{a, f.health, f.unit.operations}, next{b, g.health, g.unit.operations};
    std::array<SpyDecisionUnit, 2> rows{{{first, true, true, 2}, {next, true, true, 2}}};
    check(!m.HasEscapingSpy({}) && !m.GetNextEscapingSpy({}) && !m.IsTrackingSpy(rows) &&
          !m.GetNextPursuedSpy(rows), "empty and own units");
    check(m.HasEscapingSpy(rows) && m.GetNextEscapingSpy(rows) == &first, "first escape, no plot gate");
    f.health.delayed_death = true;
    check(m.GetNextEscapingSpy(rows) == &next, "skip delayed death");
    rows[1].spy = false;
    check(!m.HasEscapingSpy(rows), "non-spy");
    f.health.owner = g.health.owner = 7;
    f.health.delayed_death = false;
    rows[1].spy = true;
    check(!m.IsTrackingSpy(rows), "invalid location");
    next.location = target;
    check(m.IsTrackingSpy(rows) && m.GetNextPursuedSpy(rows) == &next, "foreign escape here");
    first.location = home;
    check(m.GetNextPursuedSpy(rows) == &first, "major roster order");
    rows[0].plot_owner = 4;
    rows[1].escaping = false;
    check(!m.IsTrackingSpy(rows) && !m.GetNextPursuedSpy(rows), "other territory or not escaping");
}
} // namespace

int main() {
    constructors();
    sources();
    promotion_choices();
    promotion_predicates();
    reset_experience();
    experience();
    transfer();
    returns();
    turn();
    decisions();
    std::cout << "espionage checks passed\n";
}

#if 0 // XP2 scaffold
// GameCore::Player::Espionage
// XP2 test 0x2af0df0
void test_0x2af0df0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2af0df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::MissionHistoryRecord
// XP2 test 0x2af5460
void test_0x2af5460() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2af5460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Experience
// XP2 test 0x2c3b410
void test_0x2c3b410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c3b410";
}
// XP2 test 0x2c180e0
void test_0x2c180e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c180e0";
}
// XP2 test 0x2c18dd0
void test_0x2c18dd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c18dd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>
// XP2 test 0x2baabb0
void test_0x2baabb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2baabb0";
}
// XP2 test 0x2baad70
void test_0x2baad70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2baad70";
}
// XP2 test 0x2baabc0
void test_0x2baabc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2baabc0";
}
// XP2 test 0x2baac20
void test_0x2baac20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2baac20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>::WeightedElement
// XP2 test 0x2bb94e0
void test_0x2bb94e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bb94e0";
}
// XP2 test 0x2bb96a0
void test_0x2bb96a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bb96a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices
// XP2 test 0x24349f0
void test_0x24349f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24349f0";
}
// XP2 test 0x24f1a90
void test_0x24f1a90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24f1a90";
}
// XP2 test 0x236e7b0
void test_0x236e7b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236e7b0";
}
// XP2 test 0x236e7c0
void test_0x236e7c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236e7c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion
// XP2 test 0x2434d10
void test_0x2434d10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434d10";
}
// XP2 test 0x24f96c0
void test_0x24f96c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24f96c0";
}
// XP2 test 0x2370e50
void test_0x2370e50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2370e50";
}
// XP2 test 0x2370e60
void test_0x2370e60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2370e60";
}
#endif // XP2 scaffold
