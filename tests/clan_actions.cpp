#include "c6/clan_actions.hpp"
#include "c6/capabilities.hpp"
#include "c6/harvest.hpp"
#include "c6/relations.hpp"
#include "c6/unit_lifetime.hpp"
#include "c6/visibility.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
namespace ops = player_operations;
using enum ops::Operation;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Fixture : test::ConstructionFixture {
    visibility::Manager sight{game};
    harvest::World harvest{builder, sight};
    unit_lifetime::Manager lifetime{cities};
    diplomacy::DiplomaticRelations relations{3};
    diplomacy::PlayerDiplomacy diplomacy[3];
    ClanReports reports{game, relations};
    Clans clans{100, 10, 2};
    std::vector<NpcUnitDefinition> definitions{{"swords", {"M"}, 20}};
    NpcPlayer npc{63, yields, definitions};
    BarbarianManager manager;
    ClanOperations rules{manager, builder};
    ops::ClanActions actions{rules, harvest, lifetime, relations};
    PlayerUnitProduction production;
    Treasury& gold = grants.players.at(0).treasury;
    ops::Parameters params{{ops::BribeClan::plot_key, Hash(p->index)}, {42, ops::Array{7, 2}}};
    std::string trace;

    Fixture() {
        processor.turn = 10;
        for (Id i = 0; i < 3; ++i) {
            processor.players[i].valid = true;
            processor.players[i].human = i == 0;
            relations.players[i] = &diplomacy[i];
            diplomacy[i].player = i;
        }
        for (auto& tile : yields.plots) tile.terrain = 0;
        builder.definitions = {{.camp = true}};
        plot.improvement = 0;
        plot.owner = -1;
        plot.city_id = initialization::none;
        grants.types = {{.hash = 100, .base_moves = 2, .combat = 20},
                        {.hash = 101, .base_moves = 3, .build_charges = 3}};
        grants.plot = [](const auto&, const auto&) { return initialization::PlacementPlot{.terrain = 0}; };
        manager.player = &npc;
        manager.clans = &clans;
        manager.types = {{.scout = "S", .melee = "M", .ranged = "R", .bribe_cost = 11, .incite_cost = 5,
            .hire_interval = 3, .incite_interval = 7, .hire_points = 1, .incite_points = 3, .ransom_points = 4}};
        manager.names = {{0}};
        manager.tribes.resize(1);
        auto& t = tribe();
        t.index = t.name = 0;
        t.camp = p->location;
        t.alive = true;
        t.stats.resize(64);
        clans.can_train = [](auto&, int) { return false; };
        clans.reports = &reports;
        reports.log = [&](auto, auto, auto, auto) { trace += 'L'; };
        rules.bribe_cost_per_city = 2;
        rules.hire_scalar = rules.ransom_scalar = 0.5f;
        production.entries = {{.cost = 100}, {.cost = 17}};
        rules.units = [&](Id player) -> const auto& { check(player == 0, "price player"); return production; };
    }

    BarbarianTribe& tribe() { return manager.tribes.front(); }

    initialization::StartingUnit& capture(Id owner = 0, Id type = 1) {
        auto* unit = grants.InitUnit(63, type, p->location);
        unit->barbarian_tribe = 0;
        grants.players.at(63).movement.units.at(unit->id).SetOriginalOwner(owner);
        return *unit;
    }

    void request(ops::BaseHandler& handler, ops::Operation expected) {
        ops::Request out;
        out.parameters[90] = 9u;
        check(handler.type == expected && !handler.MakeRequest(0, params, nullptr) &&
              handler.MakeRequest(0, params, &out) && out.type == expected && out.parameters == params,
              "request type and copied variant map");
        handler.Initialize(0, out);
        capabilities::Manager caps;
        game.capability_manager = &caps;
        check(!handler.CanStart(true, nullptr), "mode disabled");
        game.capability_manager = nullptr;
        handler.parameters.clear();
        check(!handler.CanStart(true, nullptr), "missing plot");
        handler.parameters[ops::BribeClan::plot_key] = 1u;
        check(!handler.CanStart(true, nullptr), "no tribe at plot");
        handler.Start();
        handler.Initialize(0, out);
    }
};

void selection() {
    Fixture f;
    auto& t = f.tribe();
    auto& c = f.clans;
    auto select = [&] { return c.SelectBestTribeHireUnit(f.manager, t); };
    auto& stats = t.EditStats(0);
    for (int type : {2, 1, 2, 3, 1}) stats.AddHiredUnit(type);
    check(stats.hired == std::vector{2, 1, 3}, "ordered distinct hired types");
    c.unique_claims = {{-1, 1}, {2, 4}, {2, 0}};
    check(c.GetUniqueUnitClaimTribe(-1) == -1 && c.GetUniqueUnitClaimTribe(0) == -1 &&
          c.GetUniqueUnitClaimTribe(2) == 4, "first claim and sentinel");
    t.name = -1;
    check(select() == -1, "missing tribe definition");
    t.name = 0;
    f.definitions[0].can_ever_train = false;
    check(select() == -1, "no candidates");
    f.definitions[0].can_ever_train = true;
    f.definitions[0].base_moves = 2;
    f.definitions.push_back({"scout", {"S"}, 20});
    f.definitions[1].base_moves = 2;
    f.definitions.push_back({"bow", {"R"}, 10});
    f.definitions[2].ranged_combat = 20;
    std::vector<int> order;
    c.can_train = [&](auto&, int id) { order.push_back(id); return false; };
    check(select() == 0 && order == std::vector{0, 1, 2}, "melee first, stable tie");
    f.definitions[1].base_moves = 3;
    check(select() == 1, "equal strength prefers faster scout");
    c.unique_claims = {{2, 0}};
    check(select() == 2, "equal strength own claim can be slower");
    c.unique_claims.clear();
    f.definitions[2].ranged_combat = 21;
    check(select() == 2, "use stronger ranged rating");
}

void spawn() {
    Fixture f;
    ops::HireClan handler{f.actions};
    handler.player = 0;
    auto& tribe = f.tribe();
    auto* unit = f.grants.Create(0, 100);
    const auto* center = f.map.GetPlot(f.city.identity.location);
    const auto* first = found_city::CityHexspace::GetPlotFromCityIndex(f.map, f.city, 1);
    const auto* second = found_city::CityHexspace::GetPlotFromCityIndex(f.map, f.city, 3);
    auto spawn = [&] { return handler.FindSpawnPlot(tribe, unit); };
    check(!handler.FindSpawnPlot(BarbarianTribe{}, unit) && spawn() == center, "invalid camp and center fallback");
    auto& tile = f.yields.plots[first->index];
    tile.owner = 0;
    f.yields.plots[second->index].owner = 0;
    check(spawn() == first && !initialization::GetUnitCount(f.grants, *first), "first equal distance");
    f.grants.layer_zero_counts[first->index] = 1;
    check(spawn() == second && initialization::GetUnitCount(f.grants, *first) == 1, "occupied");
    f.grants.layer_zero_counts[first->index] = 255;
    check(spawn() == first && initialization::GetUnitCount(f.grants, *first) == -1, "signed count");
    tile.impassable = true;
    check(spawn() == second, "impassable");
    tile.impassable = false;
    f.builder.tiles[first->index].mountain = true;
    check(spawn() == second, "mountain");
    f.builder.tiles[first->index].mountain = false;
    tile.improvement = 0;
    check(spawn() == second, "camp improvement");
    tile.improvement = -1;
    f.grants.plot = [&](const auto&, const auto& p) {
        return initialization::PlacementPlot{.terrain = 0, .impassable = &p == first};
    };
    check(spawn() == second && handler.FindSpawnPlot(tribe, nullptr) == first, "optional unit validation");
    f.plot.owner = 0;
    f.plot.improvement = -1;
    check(spawn() == f.p, "strictly closer tile replaces first");
}

void hire() {
    Fixture f;
    ops::HireClan handler{f.actions};
    f.request(handler, hire_clan);
    check(ops::HireClan::Create(f.actions)->type == hire_clan, "hire factory");
    auto& tribe = f.tribe();
    f.definitions[0].can_ever_train = false;
    check(!handler.CanStart(true, nullptr), "cannot preview absent hire");
    handler.Start();
    f.definitions[0].can_ever_train = true;
    f.rules.hire_scalar = -0.5f;
    check(!handler.CanStart(true, nullptr), "negative cost");
    f.rules.hire_scalar = 0;
    f.gold.SetGoldBalance(-1);
    check(handler.CanStart(false, nullptr), "free hire");
    f.rules.hire_scalar = 0.5f;
    f.gold.SetGoldBalance(200 * 256 - 1);
    check(!handler.CanStart(false, nullptr) && handler.CanStart(true, nullptr), "hire balance preview");
    f.gold.SetGoldBalance(200 * 256);
    auto& state = f.grants.players.at(0);
    f.grants.dispatch = [&](auto step, auto, auto* unit, auto) {
        if (step == initialization::GrantStep::entry_effects) {
            state.movement.FinishUnitMoves(unit->id, f.grants.reports);
            f.trace += 'P';
        }
    };
    f.gold.gold_signal = [&](auto, auto balance) {
        const auto& unit = state.units.begin()->second;
        check(balance == 0 && unit.operations.location == f.city.identity.location &&
              state.movement.units.at(unit.id).remaining_q8 == 512 && !tribe.last_hire, "restore before debit");
        f.trace += 'G';
    };
    f.clans.conversion_changed = [&](auto&, int delta) { check(delta == 1, "hire points"); f.trace += 'C'; };
    f.clans.hired = [&](auto& t, int player, int type) {
        check(!type && !player && t.last_hire == 10 && t.GetStats(player).counts[1] == 1 &&
              t.GetStats(player).hired == std::vector{0}, "hire stats");
        f.trace += 'S';
    };
    f.rules.report = [&](auto hash, auto location, int index, int player) {
        check(hash == 0xca77a9e6 && location == tribe.camp && !index && !player, "hire event");
        f.trace += 'R';
    };
    check(handler.CanStart(false, nullptr), "exact price");
    handler.Start();
    check(f.trace == "PGCLSR" && !f.gameplay.calls, "hire and notification order");
    f.gold.gold_signal = {};
    f.gold.SetGoldBalance(200 * 256);
    f.processor.turn = 12;
    check(!handler.CanStart(false, nullptr) && handler.CanStart(true, nullptr), "hire cooldown");
    f.processor.turn = 13;
    check(handler.CanStart(false, nullptr), "hire interval boundary");
    f.grants.plot = [](const auto&, const auto&) { return initialization::PlacementPlot{.impassable = true}; };
    f.clans.hired = {};
    handler.Start();
    const auto& stats = tribe.GetStats(0);
    check(!state.units.rbegin()->second.operations.location.IsValid() && f.gold.GetGoldBalance() == 0 &&
          stats.hired.size() == 1 && stats.counts[1] == 2 && stats.last_turns[1] == 13,
          "no valid destination still restores and charges");
}

void incite() {
    Fixture f;
    ops::InciteClan handler{f.actions};
    f.request(handler, incite_clan);
    check(ops::InciteClan::Create(f.actions)->type == incite_clan, "incite factory");
    auto& tribe = f.tribe();
    tribe.turns_in_enemy_territory = 5;
    tribe.SetRampageTarget(1);
    tribe.SetRampageTarget(1);
    check(tribe.rampage_target == 1 && tribe.turns_in_enemy_territory == 5, "set only target");
    tribe.SetRampageTarget(-1);
    tribe.incite_targets = {{0, 4}, {2, 3}, {1, 2}};
    check(!handler.CanStart(false, nullptr) && handler.CanStart(true, nullptr), "preview without known targets");
    f.relations.SetHasMet(0, 1, 1);
    check(handler.GetAgainstPlayer(tribe) == -1 && handler.CanStart(false, nullptr),
          "human can open choice without affording a specific target");
    handler.Start();
    check(tribe.rampage_target == -1 && !tribe.last_incite && f.trace.empty(), "no choice does nothing");
    handler.parameters[ops::key::flags] = 3u;
    check(handler.GetAgainstPlayer(tribe) == -1, "auto flag is equality");
    f.processor.players[0].human = false;
    check(handler.GetAgainstPlayer(tribe) == 1, "AI chooses known target");
    f.processor.players[0].human = true;
    handler.parameters[ops::key::flags] = 1u;
    check(handler.GetAgainstPlayer(tribe) == 1, "human auto selection");
    handler.parameters[ops::key::other_player] = 2u;
    check(handler.GetAgainstPlayer(tribe) == 2, "explicit target bypasses contact");
    f.manager.types[0].incite_cost = -12;
    check(!handler.CanStart(true, nullptr), "negative price hidden");
    f.manager.types[0].incite_cost = -11;
    f.gold.SetGoldBalance(-1);
    check(handler.CanStart(false, nullptr), "zero price accepted");
    f.manager.types[0].incite_cost = 5;
    f.cities.players[2].cities.try_emplace(17, WorkerCityID{2, 17}, f.grants.State(2).religion);
    f.gold.SetGoldBalance(18 * 256 - 1);
    check(!handler.CanStart(false, nullptr) && handler.CanStart(true, nullptr), "incite price uses target city count");
    f.gold.SetGoldBalance(18 * 256);
    f.gold.gold_signal = [&](int player, int balance) {
        check(!player && !balance && tribe.rampage_target == 2 && !tribe.last_incite, "rampage before debit");
        f.trace += 'G';
    };
    f.clans.conversion_changed = [&](auto& t, int change) {
        check(change == 3 && !t.inciter, "conversion before properties");
        f.trace += 'C';
    };
    f.clans.incited = [&](auto& t, int player, int target) {
        check(!player && target == 2 && t.last_incite == 10 && t.inciter == player && t.incited_against == target &&
              t.GetStats(player).counts[3] == 1 && t.GetStats(player).last_turns[3] == 10, "incite state");
        f.trace += 'S';
    };
    f.actions.report = [&](auto hash, auto location, int index, int player, int target) {
        check(hash == 0xeb93226e && location == tribe.camp && !index && !player && target == 2, "incite event");
        f.trace += 'R';
    };
    check(handler.CanStart(false, nullptr), "exact incite balance");
    handler.Start();
    check(f.trace == "GCLSR" && !f.gameplay.calls, "incite order");
    f.gold.gold_signal = {};
    f.gold.SetGoldBalance(18 * 256);
    f.processor.turn = 16;
    check(!handler.CanStart(false, nullptr) && handler.CanStart(true, nullptr), "incite cooldown");
    f.processor.turn = 17;
    check(handler.CanStart(false, nullptr), "incite cooldown boundary");
}

void prisoners() {
    Fixture f;
    auto& t = f.tribe();
    f.capture().barbarian_tribe = 1;
    f.capture().health.damage = 100;
    f.capture().operations.delayed_death = true;
    f.capture(0, 0);
    auto& foreign = f.capture(2);
    auto& npc = f.grants.players.at(63);
    check(!t.FindFirstRansomUnit(npc, 0) && t.FindFirstRansomUnit(npc, 2) == &foreign,
          "tribe, health, delayed death, combat and original owner");
    auto& first = f.capture();
    auto& second = f.capture();
    check(t.FindFirstRansomUnit(npc, 0) == &first, "first slot");
    auto& moving = npc.movement.units.at(first.id);
    check(moving.GetOriginalOwner() == 0, "read original owner");
    moving.SetOriginalOwner(1);
    check(moving.GetOriginalOwner() == 1 && moving.owner == 63 && t.FindFirstRansomUnit(npc, 0) == &second,
          "changed original owner changes selection");
}

void ransom() {
    Fixture f;
    ops::RansomClan handler{f.actions};
    f.request(handler, ransom_clan);
    check(ops::RansomClan::Create(f.actions)->type == ransom_clan, "ransom factory");
    check(!handler.CanStart(true, nullptr), "no captive");
    handler.Start();
    auto& original = f.capture();
    original.build_charges = 1;
    auto& npc = f.grants.players.at(63);
    auto& state = f.grants.players.at(0);
    auto& tribe = f.tribe();
    f.gold.SetGoldBalance(-1);
    f.rules.ransom_scalar = 0;
    check(!handler.CanStart(false, nullptr), "zero ransom still checks balance");
    f.rules.ransom_scalar = -0.5f;
    check(handler.CanStart(false, nullptr), "negative ransom compared directly");
    f.rules.ransom_scalar = 0.5f;
    f.gold.SetGoldBalance(34 * 256 - 1);
    check(!handler.CanStart(false, nullptr) && handler.CanStart(true, nullptr), "ransom preview");
    f.gold.SetGoldBalance(34 * 256);
    check(handler.CanStart(false, nullptr), "exact ransom balance");
    f.gold.gold_signal = [&](int, int balance) {
        check(!balance && state.units.empty() && npc.units.size() == 1, "ransom charged before replacement");
        f.trace += 'G';
    };
    f.grants.dispatch = [&](auto step, auto, auto* unit, auto) {
        if (step == initialization::GrantStep::game_unit) {
            state.movement.units.at(unit->id).original_owner = 2;
            f.trace += 'U';
        }
    };
    f.actions.processed = [&](auto& unit) {
        const auto& movement = state.movement.units.at(unit.id);
        check(unit.processed_turn && !movement.remaining_q8 && movement.original_owner == 0,
              "owner, exhausted and processed");
        f.trace += 'P';
    };
    f.actions.unit_signal = [&](auto& unit) {
        check(unit.operations.location == f.city.identity.location && unit.build_charges == 3,
              "fresh unit at city, no transfer of spent charges");
        f.trace += 'S';
    };
    f.actions.ai_unit_captured = [&](auto player, auto ids) {
        check(!player && ids.size() == 2 && ids[0] == ids[1] && state.units.contains(ids[0]) &&
              npc.units.size() == 1, "unassigned double AI entry before destruction");
        f.trace += 'A';
    };
    f.clans.conversion_changed = [&](auto&, int delta) {
        check(npc.units.empty() && npc.movement.units.empty() && delta == 4 &&
              !initialization::GetUnitCount(f.grants, *f.p), "destroy captive before conversion");
        f.trace += 'C';
    };
    f.clans.ransomed = [&](auto& t, auto& unit, int player) {
        check(!player && t.GetStats(player).counts[4] == 1 && t.GetStats(player).last_turns[4] == 10 &&
              state.FindByID(unit.id) == &unit, "ransom stats and signal");
        f.trace += 'T';
    };
    f.actions.report = [&](auto hash, auto location, int index, int player, int type) {
        check(hash == 0x0a172bfa && location == tribe.camp && !index && !player && type == 1, "ransom event");
        f.trace += 'R';
    };
    handler.Start();
    check(f.trace == "GUPSACLTR" && !f.gameplay.calls && !handler.CanStart(true, nullptr),
          "ransom order and no remaining prisoner");
}

void ransom_failures() {
    Fixture f;
    ops::RansomClan handler{f.actions};
    f.request(handler, ransom_clan);
    f.capture();
    f.gold.SetGoldBalance(34 * 256);
    auto cities = f.cities.players.extract(0);
    check(handler.CanStart(false, nullptr), "city checked only at execution");
    handler.Start();
    check(f.gold.GetGoldBalance() == 34 * 256 && f.trace.empty(), "no city no debit");
    f.cities.players.insert(std::move(cities));
    f.grants.types.pop_back();
    handler.Start();
    check(f.gold.GetGoldBalance() == 0 && f.grants.players.at(63).units.size() == 1 &&
          !f.tribe().GetStats(0).counts[4] && f.trace.empty(), "failed creation keeps debit and captive");
}

struct Effects : ops::Effects {
    std::vector<ops::Operation> reports;
    unsigned updates = 0;
    void ReportOperation(int player, unsigned op) override {
        check(!player && updates == reports.size(), "first report");
        reports.push_back(ops::Operation(op));
    }
    void UpdateEndTurnBlockingState(int player) override {
        check(!player && ++updates == reports.size(), "then blocking");
    }
};

void dispatch() {
    Fixture f;
    f.capture();
    f.actions.controller = [](auto&) { return 5u; };
    f.actions.ai_unit_captured = [&](int, auto ids) { check(ids.size() == 1, "assigned controller"); f.trace += 'A'; };
    ops::Factories factories;
    f.actions.Bind(factories);
    ops::Registry registry;
    registry.Initialize(factories);
    Effects effects;
    ops::Manager player{registry, effects, 0, true, true, true, false};
    check(registry.CreateHandler(bribe_clan)->type == bribe_clan, "bind bribe alongside actions");
    f.params[ops::key::other_player] = 2u;
    for (auto operation : {hire_clan, incite_clan, ransom_clan}) {
        ops::Request request;
        check(player.MakeRequest(operation, f.params, request) && request.parameters == f.params,
              "registered request");
        f.gold.SetGoldBalance(0);
        const auto prior = effects.updates;
        player.Process(request);
        check(effects.updates == prior, "no common effects for rejected request");
        f.gold.SetGoldBalance(300 * 256);
        player.Process(request);
        player.Process(request);
        check(effects.updates == prior + 1 && effects.reports.back() == operation, "once through dispatch");
    }
    check(f.trace == "LLAL" && !f.gameplay.calls && f.tribe().conversion == 8 &&
          f.grants.players.at(0).units.size() == 2 && f.grants.players.at(63).units.empty(),
          "all three operations share live tribe and rosters");
}

} // namespace

int main() {
    try {
        selection();
        spawn();
        hire();
        incite();
        prisoners();
        ransom();
        ransom_failures();
        dispatch();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    std::cout << "clan_actions checks passed\n";
}

#if 0 // XP2 scaffold
// GameCore::Player::Operations::HireClan
// XP2 test 0x26a58b0
void test_0x26a58b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a58b0";
}
// XP2 test 0x26a5620
void test_0x26a5620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a5620";
}
// XP2 test 0x26a5780
void test_0x26a5780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a5780";
}
// XP2 test 0x26a5790
void test_0x26a5790() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a5790";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Operations::InciteClan
// XP2 test 0x26a6230
void test_0x26a6230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a6230";
}
// XP2 test 0x26a5fc0
void test_0x26a5fc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a5fc0";
}
// XP2 test 0x26a60e0
void test_0x26a60e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a60e0";
}
// XP2 test 0x26a60f0
void test_0x26a60f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a60f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Operations::RansomClan
// XP2 test 0x26a6b50
void test_0x26a6b50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a6b50";
}
// XP2 test 0x26a6950
void test_0x26a6950() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a6950";
}
// XP2 test 0x26a6a20
void test_0x26a6a20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a6a20";
}
// XP2 test 0x26a6a30
void test_0x26a6a30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a6a30";
}
#endif // XP2 scaffold
