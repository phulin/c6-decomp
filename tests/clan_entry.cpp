#include "c6/clan_entry.hpp"
#include "c6/capabilities.hpp"
#include "c6/turn.hpp"
#include "construction_fixture.hpp"
#include "c6/relations.hpp"
#include "c6/visibility.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

void entry() {
    Map map{32, 4, true, false};
    const auto* plot = map.GetPlot(0, 1);
    ClanEntry rules{map};
    movement::Unit movement;
    movement.owner = 3;
    combat::MeleeUnit health{};
    skip_turn::Operations operations;
    TurnUnit unit{movement, health, operations};
    std::string calls;
    std::vector<PlotCoord> cities;
    rules.command_index = [&](auto hash) {
        check(hash == 0xad4cd51e || hash == 0x25eb8706, "command hashes");
        calls += hash == 0xad4cd51e ? 'r' : 'd';
        return hash == 0xad4cd51e ? 11 : 12;
    };
    check(rules.MakeRaidRequest() == 11 && rules.MakeDisperseRequest() == 12, "lookup indices");
    calls.clear();
    rules.entered = [&](auto& u) { check(&u == &unit, "entry unit"); calls += 'E'; };
    rules.report = [&](auto type, auto& u) {
        check(type == 0xa06c349e && &u == &unit, "entry report");
        calls += 'P';
    };
    rules.cities = [&](int owner) {
        check(owner == 3, "city owner");
        return std::span<const PlotCoord>(cities);
    };
    int allowed = 2;
    rules.can_start = [&](auto&, int request) {
        calls += request == 11 ? 'R' : 'D';
        return allowed-- > 0;
    };
    rules.execute = [&](auto&, int request) { calls += request == 11 ? 'A' : 'B'; };
    rules.OnUnitEnterBarbarianCamp(nullptr, plot);
    rules.OnUnitEnterBarbarianCamp(&unit, nullptr);
    check(calls.empty(), "null arguments");
    auto run = [&](const char* expected) {
        calls.clear();
        rules.OnUnitEnterBarbarianCamp(&unit, plot);
        check(calls == expected, "dispatch order");
    };
    unit.human = true;
    run("EP");
    rules.is_ai = [](int owner) { return owner == 3; };
    rules.observer = [](int) { return true; };
    run("EP");
    rules.observer = {};
    run("EPrdDB");
    cities = {{12, 1}, {24, 1}};
    run("EPrdDB");
    cities[1] = {23, 1};
    allowed = 2;
    run("EPrRRA");
    allowed = 1;
    run("EPrRR");
    allowed = 0;
    run("EPrRdD");
    rules.can_start = [&](auto&, int request) { return request == 12; };
    run("EPrdB");
}

struct ReportFixture : test::ConstructionFixture {
    diplomacy::DiplomaticRelations relations{5};
    diplomacy::PlayerDiplomacy diplomacy[5];
    visibility::Manager sight{game};
    ClanReports reports{game, relations};
    std::vector<ClanNotice> notices;
    std::vector<ClanLog> logs;
    BarbarianTribe tribe;

    ReportFixture() {
        game.visibility = &sight;
        game.lists.alive = game.lists.ever_alive = game.allocation = {4, 3, 2, 1, 0};
        sight.Initialize(16, 12, true, false);
        for (int id : game.lists.alive) {
            auto& p = processor.players[id];
            p.valid = true;
            p.human = id != 3;
            relations.players[id] = &diplomacy[id];
            diplomacy[id].player = id;
            sight.EditVisibility(id).SetGroupVisibilityCount(visibility::combined, 17, id != 2);
            sight.EditVisibility(id).SetGroupVisibilityCount(visibility::combined, 18, 1);
        }
        for (int id : {1, 2, 3}) relations.SetHasMet(id, 0, 9);
        tribe.index = 8;
        tribe.name = 6;
        tribe.camp = {1, 1};
        tribe.bribes = {5, 0, 0, 4, 0};
        reports.notify = [&](auto note) { notices.push_back(note); };
        reports.log = [&](auto kind, int index, int player, int target) {
            check(index == tribe.index && player >= 0 && (target != -1) == (kind == ClanLog::incite), "log");
            logs.push_back(kind);
        };
    }
};

void reports() {
    ReportFixture f;
    auto& r = f.reports;
    auto* t = &f.tribe;
    check(t->GetTribeIndex() == 8 && t->GetPlayerBribeTurnsRemaining(-1) == 0 &&
          t->GetPlayerBribeTurnsRemaining(5) == 0 && t->GetPlayerBribeTurnsRemaining(3) == 4, "getters");
    r.OnTribeRaided(nullptr, 1);
    r.OnTribeRaided(t, 1);
    check(f.logs == std::vector{ClanLog::raid} && f.notices.empty(), "raid only logs");
    r.OnTribeHired(nullptr, 0, 7);
    r.OnTribeHired(t, 7, 7);
    r.OnTribeHired(t, 0, 7);
    check(f.logs.back() == ClanLog::hire && f.notices == std::vector<ClanNotice>{
        {0x10117226, 1, 6, {1, 1}, 0}}, "hire at camp, met human witnesses only");
    r.OnTribeBribed(nullptr, 3);
    r.OnTribeBribed(t, 3);
    check(f.logs.back() == ClanLog::bribe && f.notices.back() ==
          ClanNotice{0x8e4b63a9, 3, 6, {1, 1}, -1, 4}, "bribe includes AI and remaining turns");
    r.OnTribeBribeExpired(t, 3);
    r.OnTribeBribeExpired(t, -1);
    r.OnTribeBribeExpired(t, 63);
    r.OnTribeBribeExpired(nullptr, 1);
    r.OnTribeBribeExpired(t, 1);
    check(f.logs.size() == 3 && f.notices.size() == 3 &&
          f.notices.back() == ClanNotice{0xe441a24b, 1, 6, {1, 1}}, "expiry human only");
    f.notices.clear();
    movement::Unit movement;
    combat::MeleeUnit health{};
    skip_turn::Operations operations;
    TurnUnit unit{movement, health, operations};
    unit.location = {2, 1};
    unit.type = 7;
    r.OnTribeRansomed(nullptr, &unit, 0);
    r.OnTribeRansomed(t, nullptr, 0);
    r.OnTribeRansomed(t, &unit, 63);
    r.OnTribeRansomed(t, &unit, 0);
    check(f.logs.back() == ClanLog::ransom && f.notices == std::vector<ClanNotice>{
        {0xe8171fbe, 2, 6, {2, 1}, 0, 0, 7}, {0xe8171fbe, 1, 6, {2, 1}, 0, 0, 7}},
        "ransom at unit, alive order");
    f.notices.clear();
    r.OnTribeIncited(nullptr, 0, 1);
    r.OnTribeIncited(t, 63, 1);
    r.OnTribeIncited(t, 0, 63);
    r.OnTribeIncited(t, 0, 1);
    r.OnTribeIncited(t, 0, 2);
    r.OnTribeIncited(t, 0, 3);
    check(f.logs.size() == 7 && f.logs.back() == ClanLog::incite && f.notices == std::vector<ClanNotice>{
        {0x3168241a, 0, 6, {1, 1}, 1}, {0x3168241a, 1, 6, {1, 1}, 0},
        {0x3168241a, 0, 6, {1, 1}, 2}, {0x3168241a, 2, 6, {1, 1}},
        {0x3168241a, 0, 6, {1, 1}, 3}}, "hidden camp conceals inciter, AI target gets no alert");
}

struct OperationsFixture : ReportFixture {
    Clans clans{100, 10, 2};
    std::vector<NpcUnitDefinition> definitions{};
    NpcPlayer npc{63, yields, definitions};
    BarbarianManager manager;
    ClanOperations rules{manager, builder};
    PlayerUnitProduction production;
    OperationsFixture() {
        reports.log = [&](auto kind, int index, int player, int) {
            check(index == 0 && player == 0, "operation log");
            logs.push_back(kind);
        };
        manager.names = {{0}, {-1}};
        manager.clans = &clans;
        manager.player = &npc;
        clans.reports = &reports;
        clans.best_tech = [](auto&) { return -1; };
        for (auto& location : yields.plots) location.terrain = 0;
        manager.types = {{.bribe_cost = 11, .incite_cost = 5, .hire_interval = 3, .bribe_interval = 7,
            .incite_interval = 11, .hire_points = 1, .bribe_points = -2, .incite_points = 3, .ransom_points = 4}};
        manager.tribes.resize(1);
        auto& t = manager.tribes[0];
        t.index = t.name = 0;
        t.camp = p->location;
        t.alive = true;
        t.stats.resize(64);
        t.bribes.resize(64);
        manager.economic = Economic{150};
        rules.bribe_cost_per_city = 3;
        rules.hire_scalar = 0.30f;
        rules.ransom_scalar = 0.50f;
        rules.units = [&](int owner) -> const auto& { check(owner == 0, "price owner"); return production; };
        production.entries = {{.cost = 100}, {.cost = 17}};
    }
};

void prices() {
    OperationsFixture f;
    auto& rules = f.rules;
    auto& t = f.manager.tribes[0];
    check(t.GetTribeType(f.manager) == 0 && f.tribe.GetTribeType(f.manager) == -1, "definition lookup");
    f.tribe.name = 1;
    check(f.tribe.GetTribeType(f.manager) == -1 && !rules.GetOperationInterval(f.tribe, rules.hire) &&
          !rules.GetOperationConversionPointChange(f.tribe, rules.bribe), "missing type");
    check(rules.GetOperationInterval(t, rules.hire) == 4 && rules.GetOperationInterval(t, rules.bribe) == 10 &&
          rules.GetOperationInterval(t, rules.incite) == 16 && !rules.GetOperationInterval(t, rules.ransom) &&
          !rules.GetOperationInterval(t, 0), "scaled intervals");
    check(rules.GetOperationConversionPointChange(t, rules.hire) == 1 &&
          rules.GetOperationConversionPointChange(t, rules.bribe) == -2 &&
          rules.GetOperationConversionPointChange(t, rules.incite) == 3 &&
          rules.GetOperationConversionPointChange(t, rules.ransom) == 4 &&
          !rules.GetOperationConversionPointChange(t, 0), "unscaled points");
    check(!rules.GetRaidClanGoldReward(0, 0), "no camp definition");
    f.builder.definitions.resize(2);
    f.builder.definitions[1].camp = true;
    f.builder.definitions[1].dispersal_gold = 20;
    auto& bonuses = f.grants.players.at(0).treasury.dispersal_gold_q8;
    bonuses[1] = 511;
    check(rules.GetRaidClanGoldReward(-1, 0) == 31, "floor dispersal bonus before scaling");
    bonuses[1] = -20 * 256;
    check(!rules.GetRaidClanGoldReward(0, 0), "zero reward");
    check(rules.GetHireClanGoldCost(-1, 0, 0) == 118 && rules.GetHireClanGoldCost(0, -1, 1) == -1 &&
          rules.GetHireClanGoldCost(0, 0, -1) == -1, "hire scalar truncated to Q8 before multiplication");
    check(!rules.GetBribeClanGoldCost(-1, 0) && rules.GetBribeClanGoldCost(0, 0) == 21 &&
          rules.GetBribeClanGoldCost(0, 1) == 16, "per city plus base and game speed");
    movement::Unit movement;
    combat::MeleeUnit health{};
    skip_turn::Operations operations;
    TurnUnit unit{movement, health, operations};
    unit.type = 1;
    check(rules.GetRansomClanGoldCost(-1, 0, unit) == 34, "ransom type cost");
    check(!rules.GetInciteClanGoldCost(-1, 1, 0) && rules.GetInciteClanGoldCost(0, 1, 0) == 39 &&
          rules.GetInciteClanGoldCost(0, 0, 1) == 31, "target bribe scaled again for incitement");
    rules.bribe_cost_per_city = -4;
    check(rules.GetBribeClanGoldCost(0, 0) == 16, "ignore nonpositive city factor");
}

void state() {
    OperationsFixture f;
    auto& t = f.manager.tribes.front();
    t.EditStats(0).last_turns[2] = 8;
    check(t.GetStats(0).last_turns[2] == 8 && t.GetStats(1).last_turns[2] == -1, "stats player index");
    std::vector<int> deltas;
    f.clans.conversion_changed = [&](auto& tribe, int delta) {
        check(&tribe == &t, "conversion signal");
        deltas.push_back(delta);
    };
    t.SetConversionPoints(f.manager, 10);
    t.ChangeConversionPoints(f.manager, -40);
    t.ChangeConversionPoints(f.manager, 0);
    check(!t.conversion && deltas == std::vector{10, -10, 0}, "conversion clamps and signals actual delta");
    t.SetConversionPoints(f.manager, -1);
    t.ChangeConversionPoints(f.manager, 4);
    t.SetConversionPoints(f.manager, 7);
    check(t.conversion == -1 && deltas.size() == 4, "disabled conversion");
    auto& npc = f.npc;
    npc.tree_target = [](auto id) -> std::optional<TreeTarget> {
        if (id == 20) return TreeTarget{2, 1};
        if (id == 30) return TreeTarget{1};
        return {};
    };
    std::vector<unsigned> removed;
    npc.remove_tree = [&](auto id) { removed.push_back(id); };
    t.attack_tree = 90;
    check(t.GetAttackTarget(npc) == -1 && t.GetRaidingTarget(npc) == -1, "missing trees");
    t.raiding_tree = 20;
    t.attack_tree = 30;
    check(t.GetRaidingTarget(npc) == 1 && t.GetAttackTarget(npc) == 1, "target city or component");
    t.SetPlayerBribeTurnsRemaining(npc, 2, 5);
    t.SetPlayerBribeTurnsRemaining(npc, -1, 5);
    t.ChangePlayerBribeTurnsRemaining(npc, 64, 5);
    t.SetPlayerBribeTurnsRemaining(npc, 1, -8);
    check(t.bribes[1] == 0 && removed.empty(), "unrelated or invalid bribes");
    t.ChangePlayerBribeTurnsRemaining(npc, 1, 3);
    check(removed == std::vector{20u, 30u} && t.raiding_tree == 0xffffffff && t.attack_tree == 0xffffffff,
          "remove both matching trees in order");
    t.ChangePlayerBribeTurnsRemaining(npc, 1, -6);
    check(t.bribes[1] == 0 && t.bribes[2] == 5, "bribe lower bound");
}

namespace ops = c6::player_operations;

struct OperationEffects : ops::Effects {
    std::string events;
    void ReportOperation(int id, unsigned operation) override {
        check(id == 0 && operation == 0x5229c613, "operation report");
        events += 'R';
    }
    void UpdateEndTurnBlockingState(int id) override {
        check(id == 0, "operation blocking player");
        events += 'B';
    }
};

void bribe() {
    OperationsFixture f;
    auto& r = f.rules;
    auto& t = f.manager.tribes[0];
    const auto plot = f.p->index;
    ops::BribeClan handler{r};
    ops::Request request;
    const ops::Parameters params{{ops::BribeClan::plot_key, unsigned(plot)}, {42, 11u}};
    check(handler.type == ops::Operation::bribe_clan && !handler.MakeRequest(0, params, nullptr) &&
          handler.MakeRequest(0, params, &request) && request.type == handler.type &&
          request.parameters == params, "bribe request preserves parameters");
    handler.Initialize(0, request);
    auto& gold = f.grants.players.at(0).treasury;
    capabilities::Manager caps;
    f.game.capability_manager = &caps;
    check(!handler.CanStart(true, nullptr), "disabled clans");
    caps.Initialize(capabilities::Rules{{0x6e293fcc}});
    handler.parameters.clear();
    check(!handler.CanStart(true, nullptr), "missing plot");
    handler.parameters[ops::BribeClan::plot_key] = 0u;
    check(!handler.CanStart(true, nullptr), "missing tribe");
    handler.Start();
    handler.Initialize(0, request);
    gold.SetGoldBalance(21 * 256 - 1);
    check(!handler.CanStart(false, nullptr) && handler.CanStart(true, nullptr) &&
          gold.GetGoldBalance() == 21 * 256 - 1 && !t.last_bribe, "preview insufficient balance");
    gold.SetGoldBalance(21 * 256);
    t.conversion = 3;
    std::string trace;
    gold.gold_signal = [&](auto, auto balance) { check(!balance && !t.bribes[0], "debit first"); trace += 'G'; };
    f.clans.conversion_changed = [&](auto& tribe, int delta) {
        check(delta == -2 && tribe.bribes[0] == 10 && tribe.conversion == 1, "conversion after timer");
        trace += 'C';
    };
    r.expel = [&](auto& tribe, auto player) {
        check(player == 0 && !tribe.last_bribe, "expel before stats");
        trace += 'E';
    };
    f.clans.bribed = [&](auto& tribe, auto player) {
        check(tribe.GetStats(player).counts[2] == 1 && tribe.GetStats(player).last_turns[2] == 1 &&
              tribe.last_bribe == 1 && f.notices.back().turns == 10, "bribe signal");
        trace += 'S';
    };
    r.report = [&](auto type, auto at, auto index, auto player) {
        check(type == 0x15f5c7c2 && at == t.camp && !index && !player, "bribe report");
        trace += 'R';
    };
    check(handler.CanStart(false, nullptr), "exact gold");
    handler.Start();
    check(trace == "GCESR" && f.logs == std::vector{ClanLog::bribe} && f.gameplay.calls == 0, "bribe order");
    gold.gold_signal = {};
    gold.SetGoldBalance(21 * 256);
    f.processor.turn = 10;
    check(!handler.CanStart(false, nullptr) && handler.CanStart(true, nullptr), "bribe cooldown");
    f.processor.turn = 11;
    check(handler.CanStart(false, nullptr), "bribe cooldown boundary independent of timer");
    f.manager.types[0].bribe_cost = -4;
    check(!handler.CanStart(true, nullptr), "negative quote rejects preview");
    f.manager.types[0].bribe_cost = -3;
    gold.SetGoldBalance(-1);
    check(handler.CanStart(false, nullptr), "zero cost bypass");
    t.max_scouts = 0;
    f.gameplay.Initialize(81);
    Random expected = f.gameplay;
    for (int i = 0; i < 10; ++i) {
        t.OnTurnActivate(f.manager, f.gameplay);
        expected.Get(100);
        check(t.bribes[0] == 9 - i && f.notices.size() == (i == 9 ? 2u : 1u), "activation decrements");
    }
    check(f.notices.back() == ClanNotice{0xe441a24b, 0, 0, t.camp} &&
          f.gameplay.calls == expected.calls && f.gameplay.seed == expected.seed, "expiry and RNG");
}

void dispatch() {
    OperationsFixture f;
    ops::Registry registry;
    registry.Initialize({.bribe = [&] { return std::make_unique<ops::BribeClan>(f.rules); }});
    OperationEffects effects;
    ops::Manager player{registry, effects, 0, true, true, true, false};
    ops::Request request;
    const ops::Parameters params{{ops::BribeClan::plot_key, unsigned(f.p->index)}};
    check(player.MakeRequest(ops::Operation::bribe_clan, params, request), "registered request");
    f.rules.expel = [&](auto&, auto) { effects.events += 'E'; };
    player.Process(request);
    check(effects.events.empty(), "insufficient gold rejected without common report");
    auto& gold = f.grants.players.at(0).treasury;
    gold.SetGoldBalance(80 * 256);
    player.Process(request);
    player.Process(request);
    check(effects.events == "ERB" && gold.GetGoldBalance() == 59 * 256 &&
          f.manager.tribes[0].bribes[0] == 10 && !f.gameplay.calls, "dispatch, common tail and cooldown");
}

void raid() {
    OperationsFixture f;
    auto& r = f.rules;
    auto& tribe = f.manager.tribes.front();
    f.manager.types[0].raid_interval = 3;
    f.manager.types[0].raid_points = -3;
    f.builder.definitions.resize(1);
    f.builder.definitions[0].camp = true;
    f.builder.definitions[0].dispersal_gold = 20;
    tribe.conversion = 8;
    auto& owner = f.grants.players.at(0);
    auto& record = owner.units.emplace(6, initialization::StartingUnit{0, 1, 6}).first->second;
    auto& movement = owner.movement.units[6];
    movement.owner = 0;
    movement.formation = 2;
    movement.base_moves = 2;
    owner.movement.formations[2].members = {6};
    TurnUnit unit{movement, record.health, record.operations};
    r.StartRaid(nullptr);
    r.StartRaid(&unit);
    unit.location = tribe.camp;
    check(!r.CanStartRaid(unit, true), "no moves");
    movement.remaining_q8 = 512;
    check(!r.CanStartRaid(unit), "noncombat unit");
    movement.combat = 20;
    check(!r.CanStartRaid(unit), "missing improvement");
    f.plot.improvement = 0;
    check(r.CanStartRaid(unit), "valid camp raid");
    std::string trace;
    owner.treasury.gold_signal = [&](auto, auto amount) {
        check(!movement.remaining_q8 && tribe.conversion == 8 && amount == 30, "moves before reward");
        trace += 'G';
    };
    f.clans.raided = [&](auto& t, auto id) {
        check(t.conversion == 5 && t.last_raid == 1 && t.GetStats(id).counts[0] == 1 &&
              t.GetStats(id).last_turns[0] == 1, "stats before raid signal");
        trace += 'S';
    };
    r.report = [&](auto type, auto at, auto index, auto player) {
        check(type == 0x35ee54b9 && at == tribe.camp && !index && !player, "raid report");
        trace += 'R';
    };
    r.base_start = [&](auto&) { trace += 'B'; };
    ClanEntry entry{f.map};
    const std::vector<PlotCoord> cities{{0, 0}};
    entry.cities = [&](auto) { return std::span<const PlotCoord>(cities); };
    entry.command_index = [](auto hash) { return hash == 0xad4cd51e ? 1 : 2; };
    entry.can_start = [&](auto& u, auto command) { return command == 1 && r.CanStartRaid(u); };
    entry.execute = [&](auto& u, auto) { r.StartRaid(&u); };
    entry.OnUnitEnterBarbarianCamp(&unit, f.p);
    check(trace == "GSRB" && f.logs == std::vector{ClanLog::raid} && !f.gameplay.calls &&
          f.plot.improvement == 0 && owner.treasury.GetGoldBalance() == 30 * 256, "AI raid on entry");
    movement.remaining_q8 = 256;
    f.processor.turn = 3;
    check(!r.CanStartRaid(unit) && r.CanStartRaid(unit, true), "raid cooldown");
    f.processor.turn = 4;
    check(r.CanStartRaid(unit), "unscaled raid cooldown");
}

} // namespace

int main() {
    entry();
    reports();
    prices();
    state();
    bribe();
    dispatch();
    raid();
    std::cout << "clan_entry checks passed\n";
}

#if 0 // XP2 scaffold
// GameCore::Player::Operations::BribeClan
// XP2 test 0x26a4d90
void test_0x26a4d90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a4d90";
}
// XP2 test 0x26a4c00
void test_0x26a4c00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a4c00";
}
// XP2 test 0x26a4cc0
void test_0x26a4cc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a4cc0";
}
// XP2 test 0x26a4cd0
void test_0x26a4cd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a4cd0";
}
// XP2 test 0x26a4ce0
void test_0x26a4ce0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a4ce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::DisperseClan
// XP2 test 0x2d80110
void test_0x2d80110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d80110";
}
// XP2 test 0x2d80040
void test_0x2d80040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d80040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::RaidClan
// XP2 test 0x2d90c90
void test_0x2d90c90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d90c90";
}
// XP2 test 0x2d90b00
void test_0x2d90b00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d90b00";
}
#endif // XP2 scaffold
