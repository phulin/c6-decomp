#include "c6/melee_operations.hpp"
#include "c6/diplomacy.hpp"
#include "c6/espionage.hpp"
#include "c6/unit_lifetime.hpp"
#include "c6/visibility.hpp"
#include "construction_fixture.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::melee_operations;
using ranged_operations::Type;
using Stage = ranged_operations::Step;
namespace ops = skip_turn;
constexpr PlotCoord from{17, 11}, to{18, 12};
constexpr Hash attacker = 131073, defender = 65536;
constexpr Id enemy = 63;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

unit_operations::Definitions definitions() {
    std::vector<unit_operations::Definition> rows;
    for (Hash i = 0; i < 19; ++i) rows.push_back({0x10000000 + i});
    rows.push_back({ops::move_to_hash});
    return unit_operations::Definitions{std::move(rows)};
}

struct Fighter {
    movement::Player& player;
    initialization::StartingUnit& unit;
    movement::Unit& move;
    ops::Context context;
    ops::PathCache path;
    ops::FormationState group;
    ops::Manager orders;
    TurnUnit turn;
    UnitMaintenance maintenance;
    bool promote = false, notice = false;
    UnitExperience xp;
    Actor actor;

    Fighter(initialization::GrantPlayer& owner, Id player_id, Hash id, PlotCoord location,
            PlayerPromotions& promotions, ops::Effects& effects)
        : player(owner.movement), unit(owner.units.emplace(id,
              initialization::StartingUnit{player_id, 0, id}).first->second),
          move(player.units[id]),
          context{player_id, id, 0, -1, 1, -1, 19, true, true, true, false, false, true, true, 1, 1},
          group{player.formations[id], location, {}},
          orders{move, unit.operations, &path, context, effects, &group},
          turn{move, unit.health, unit.operations}, maintenance{turn},
          xp{unit, unit.health, promotions, promote, notice}, actor{orders, maintenance, {xp}} {
        group.find = [this](Hash) { return &orders; };
        group.formation.members = {id};
        group.formation.remaining_q8 = move.remaining_q8 = 512;
        move.formation = id;
        move.domain = group.formation.domain = 2;
        move.base_moves = 2;
        move.type = move.formation_class = unit.layer = 0;
        move.owner = player_id;
        move.activity = ops::awake;
        move.combat = unit.health.combat = 20;
        move.can_attack = group.formation.can_attack = true;
        unit.health.barbarian = player_id == enemy;
        unit.operations.location = turn.location = location;
        context.visible_to_any_human = [](PlotCoord) { return true; };
        context.visible_to_owner = [](const auto&) { return true; };
    }
};

struct Fixture : test::ConstructionFixture, ops::Effects, combat::HealthEffects {
    using Id = ranged_operations::Id;
    Map grid{44, 26, true, false};
    plot_yield::Rules tiles{grid, defs};
    visibility::Manager vision{game};
    unit_sight::Manager sight{grants, tiles, vision};
    PromotionUnitType promoted_types[1]{};
    PlayerPromotions promotions{gameplay, 5, promoted_types, {}};
    Fighter a{grants.State(0), 0, attacker, from, promotions, *this};
    Fighter d{grants.State(enemy), enemy, defender, to, promotions, *this};
    movement::Placement placement{grid, a.group.formation, a.player.units, 0, 0};
    std::vector<movement::Plot> terrain;
    std::vector<const Unit*> occupants;
    unit_lifetime::Manager lifetime{cities};
    ranged_operations::World combat_world{sight, gameplay, *this, *this,
        [&](const auto& u) -> Actor& { return &u == &a.move ? a.actor : d.actor; },
        [&](const auto&) -> const movement::Placement& { return placement; }, {}};
    movement::TwoLayer finder{{44, 26, true, false}, {false, true}};
    ops::MoveServices moves{a.player, *this};
    unit_operations::Definitions rows = definitions();
    unit_operations::Registry registry{rows};
    std::vector<Stage> stages;
    std::vector<Id> hits, kills, joint;
    std::vector<Hash> reports;

    Fixture() {
        game.map = &grid;
        cities.plots.resize(grid.GetPlotCount());
        game.visibility = &vision;
        game.local_observer = 0;
        game.allocation = game.lists.alive = game.lists.ever_alive = {0, enemy};
        for (auto* f : {&a, &d}) {
            const auto owner = f->unit.owner;
            processor.players[owner].valid = processor.players[owner].alive = true;
            placement.players[owner] = {&f->player, true, true, owner, true};
            f->context.map = &grid;
            grants.occupants.AddUnit({owner, f->unit.id}, f->turn.location, 0, grid);
            ++grants.layer_zero_counts[grid.GetPlotIndex(f->turn.location)];
        }
        vision.Initialize(44, 26, true, false);
        vision.effects.team_visibility = [](const auto&) { return false; };
        vision.EditVisibility(0).SetGroupVisibilityCount(visibility::combined, grid.GetPlotIndex(to), 1);
        terrain.resize(grid.GetPlotCount());
        for (Hash i = 0; i < terrain.size(); ++i) {
            terrain[i].location = grid.GetPlot(i)->location;
            terrain[i].terrain_cost = 1;
        }
        placement.definitions[0] = {};
        placement.relations.player_count = 64;
        placement.relations.war_types.resize(2016, 0);
        placement.relations.alliance_types.resize(2016, -1);
        placement.plot = [&](PlotCoord p) -> const movement::Plot& { return terrain.at(grid.GetPlotIndex(p)); };
        placement.location = [&](const Unit& u) { return combat_world.actor(u).orders.operations.location; };
        placement.delayed_death = [&](const Unit& u) { return combat_world.actor(u).orders.operations.IsDelayedDeath(); };
        placement.occupants = [&](PlotCoord p, Id layer) -> movement::Occupants {
            occupants.clear();
            for (const auto& key : grants.occupants.GetUnits(p, layer))
                occupants.push_back(&grants.State(key.owner).movement.units.at(key.id));
            return occupants;
        };
        placement.visible = [](Id, PlotCoord) { return true; };
        placement.hidden_visible = [](Id, PlotCoord) { return false; };
        combat_world.effect = [&](Stage step, const Results&) { stages.push_back(step); };
        combat_world.joint_war_xp = [&](Id owner, Id, PlotCoord, Id) { joint.push_back(owner); };
        a.orders.moves = &moves;
        moves.finder = &finder;
        moves.BindPlacement(placement);
        combat_world.BindMoveTo(moves);
        moves.edge = [&](PlotCoord x, PlotCoord y) {
            return movement::Step{{1, 2, 2, 2}, {44, 26, true, false}, placement.plot(x),
                                  placement.plot(y), {}, false, false, false, {}};
        };
        moves.slowed_by_zoc = [](auto, auto, auto) { return false; };
        moves.tutorial = [](auto&, auto) { return 0; };
        moves.in_zoc = [](auto) { return false; };
        moves.children = [](auto&) { return std::vector<ops::Child>{}; };
        auto& q = finder.path.queries;
        q.edge = moves.edge;
        q.is_automated = [](auto) { return false; };
        q.canyon = [](auto) { return false; };
        q.revealed = [](auto) { return true; };
        q.feature = [](auto) { return std::nullopt; };
        q.renewal_zoc = q.slowed_by_zoc = [](auto, auto) { return false; };
        q.portal_exits = [](auto) { return std::span<const PlotCoord>{}; };
        auto& effects = moves.ordinary;
        effects.remove = [&](auto& m, auto p) {
            grants.occupants.RemoveUnit({m.unit.owner, m.context.unit_id}, p, 0);
        };
        effects.add = [&](auto& m, auto p) {
            grants.occupants.AddUnit({m.unit.owner, m.context.unit_id}, p, 0, grid);
        };
        effects.report_move = [&](auto& m, auto) { reports.push_back(m.context.unit_id); };
        effects.update_sight = effects.improvement_moved = [](auto&, auto) {};
        effects.aftermath = [](auto&, auto, auto) {};
        effects.fortification_grants = [](auto) { return std::vector<Id>{}; };
        registry.Initialize();
        check(ops::MoveTo::Register(registry), "register Move To");
        registry.Bind(a.context);
        registry.Bind(d.context);
        gameplay.seed = 0xb3d48262;
        gameplay.calls = 601;
        gameplay.resets = 0;
        gameplay.SetSynchronous(true);
    }

    Results result() { return {&a.actor, &d.actor, nullptr, to, Type::melee}; }

    void Kill(combat::MeleeUnit& victim, bool delay, Id killer) override {
        check(delay && killer != victim.owner, "delayed enemy kill");
        kills.push_back(killer);
        lifetime.Kill(victim, delay, killer);
    }
    void DamageChanged(const combat::MeleeUnit& u, Id, Id, Id) override { hits.push_back(u.owner); }
    bool HealOperationAtFront(const combat::MeleeUnit&) override { return false; }
    void ClearOperations(combat::MeleeUnit&) override {}
    void UnitHealed(const combat::MeleeUnit&, Id, Id) override {}
    std::optional<bool> CanStartOperation(Id, Id, Id) override { return {}; }
    void Send(Id, Hash, ops::Event) override {}
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
};

std::uint64_t fingerprint(std::string_view bytes) {
    std::uint64_t hash = 14695981039346656037ull;
    for (unsigned char c : bytes) hash = (hash ^ c) * 1099511628211ull;
    return hash;
}

void archive() {
    for (auto initial : {0, 90}) {
        Fixture f;
        auto& a = f.a;
        auto& d = f.d;
        d.unit.health.damage = initial;
        f.combat_world.modifiers = [](const Results&) {
            combat::MeleeContext c;
            c.plot_defense = 8; // Inferred net advantage for the unwounded defender.
            return c;
        };
        ops::Request request;
        check(ops::MoveTo::MakeRequest(f.registry, to, request), "coordinate request");
        request.parameters->modifiers = 16;
        std::ostringstream body, before, after;
        unit_operations::Codec{f.registry}.PutInBufferBody(body, {0, attacker, request, ops::InsertMode::use_request});
        check(body.str().size() == 40 && fingerprint(body.str()) == 0x2360d4ae439818e7ull, "archive order");
        f.gameplay.Write(before);
        check(a.orders.Execute(request) == ops::Result::continued, "queued Move To");
        f.gameplay.Write(after);
        check(fingerprint(before.str()) == 0x7ac305647ebf7ec3ull &&
              fingerprint(after.str()) == 0xccfccfab559a3856ull, "archive RNG states");
        check(f.gameplay.seed == 0x327884b0 && f.gameplay.calls == 603, "gameplay seed and count");
        check(a.unit.health.damage == (initial ? 25 : 36) && d.unit.health.damage == (initial ? 100 : 18),
              "archive damage");
        check(a.xp.points == (initial ? 5 : 4) && !d.xp.points, "archive experience");
        check(a.orders.operations.queue.empty() && !a.move.attacks_remaining && !a.move.remaining_q8 &&
              a.group.formation.has_moved && !a.group.formation.remaining_q8, "archive exhaustion");
        const auto destination = initial ? to : from;
        check(a.orders.operations.location == destination && a.group.location == destination &&
              d.orders.operations.location == (initial ? initialization::invalid : to) &&
              d.orders.operations.IsDelayedDeath() == bool(initial), "archive positions and death");
        check(f.hits == std::vector<Id>{enemy, 0} && f.joint == f.hits, "defender before attacker");
        std::vector<Stage> expected{Stage::propose, Stage::forget};
        if (initial) expected.insert(expected.end(), {Stage::defeated, Stage::propose_melee,
            Stage::death_notice, Stage::forget_melee, Stage::kill_points});
        else expected.push_back(Stage::multiplayer_notice);
        expected.insert(expected.end(), {Stage::post_combat, Stage::weariness, Stage::stats,
                                         Stage::game_signal, Stage::player_signal});
        check(f.stages == expected, "effect order");
    }
}

void legality() {
    Fixture f;
    auto& w = f.combat_world;
    auto& a = f.a.actor;
    check(!a.IsCannotAttack() && a.CanAttack() && !a.IsSuicide() && !a.GetPostCombatHeal(),
          "unit combat fields");
    check(w.TestAttackInto(a, to) && w.TestAttackInto(a, to.x, to.y) &&
          w.TestAttackInto(a, f.grid.GetPlot(to)) && f.moves.test_target_attack(f.a.orders, *f.grid.GetPlot(to)),
          "coordinate, plot and Move To tests");
    bool flag = true;
    check(!w.TestAttackInto(a, nullptr) && !w.AttackInto(a, nullptr, &flag) &&
          !w.AttackInto(a, from, &flag) && flag, "missing plot or opponent preserves output");
    a.cannot_attack = true;
    check(a.IsCannotAttack() && !a.CanAttack() && !w.TestAttackInto(a, to), "unit prohibition");
    a.cannot_attack = false;
    f.a.move.combat = 0;
    check(!a.CanAttack(), "noncombat actor");
    f.a.move.religious_strength = 10;
    check(a.CanAttack(), "religious exception");
    f.a.move.religious_strength = 0;
    f.a.move.combat = 20;
    f.a.move.attacks_remaining = 0;
    check(!w.TestAttackInto(a, to), "exhausted attacks");
    f.a.move.attacks_remaining = 1;
    auto validate = f.moves.validate;
    f.moves.validate = [](const auto&, auto, Hash flags, auto* out, Id range, auto filter) {
        check(flags == 1 && !out && range == INT32_MAX && !filter, "attack validation arguments");
        return 2;
    };
    check(!w.TestAttackInto(a, to), "alternate placement rejected");
    f.moves.validate = validate;
    f.d.move.domain = 1;
    check(!w.TestAttackInto(a, to), "air target excluded");
    f.terrain[f.grid.GetPlotIndex(to)].district = movement::PlacementDistrict{enemy, 0, true};
    check(IsEnemyDefensibleDistrict(f.placement, to, 0) && !IsEnemyDefensibleDistrict(f.placement, to, -1) &&
          !IsEnemyDefensibleDistrict(f.placement, initialization::invalid, 0) &&
          w.TestAttackInto(a, to), "defensible district takes priority");
    w.other_attack = [](Actor&, PlotCoord p, Type type, bool*) { return p == to && type == Type::melee; };
    check(w.AttackInto(a, f.grid.GetPlot(to), &flag) && flag && f.gameplay.calls == 601, "district boundary");
    f.terrain[f.grid.GetPlotIndex(to)].district.reset();
    f.d.move.domain = 2;
    std::ranges::fill(f.placement.relations.war_types, -1);
    check(!w.TestAttackInto(a, to) && !w.AttackInto(a, to.x, to.y) && f.hits.empty() &&
          f.gameplay.calls == 601, "peace rejects without drawing or applying damage");
}

void selection() {
    Fixture f;
    auto& w = f.combat_world;
    auto& a = f.a.move;
    auto& d = f.d.move;
    auto& p = f.placement;
    a.religion = 2;
    d.religion = 3;
    a.religious_strength = d.religious_strength = 50;
    d.combat = 0;
    Unit stronger = d;
    stronger.religious_strength = 60;
    check(IsBetterReligiousDefenderThan(&stronger, &d, &a) &&
          !IsBetterReligiousDefenderThan(&d, &stronger, &a) &&
          !IsBetterReligiousDefenderThan(&d, &d, &a) &&
          !IsBetterReligiousDefenderThan(&a, nullptr, &a) &&
          IsBetterReligiousDefenderThan(nullptr, nullptr, nullptr), "religion, strength and tie");
    const Unit* list[]{nullptr, &a, &d, &stronger};
    check(w.GetBestReligiousDefender(p, list, -1, 0, &a, 8) == &stronger &&
          !w.GetBestReligiousDefender(p, list, 4, 0, &a, 8) &&
          !w.GetBestReligiousDefender(p, list, enemy, 0, &a, 0), "ordered filters");
    stronger.remaining_q8 = 0;
    check(w.GetBestReligiousDefender(p, list, enemy, 0, &a, 12) == &d &&
          w.GetBestReligiousDefender(p, to, -1, 0, &a, 8) == &d &&
          w.TestAttackInto(f.a.actor, to), "mobile defender and actor layer");
    w.other_attack = [](Actor&, PlotCoord, Type t, bool*) { return t == Type::religious; };
    check(w.AttackInto(f.a.actor, to), "religious resolution delegated");
    d.religion = a.religion;
    check(!w.AttackInto(f.a.actor, to), "same religion has no religious defender");
    const Id layers[]{0, 3};
    check(GetDefenderCount(p, to, -1, true, layers) == 1 && !GetDefenderCount(p, to, -1, false, layers),
          "optional religious count");
    d.combat = 20;
    f.grants.occupants.AddUnit({0, attacker}, to, 3, f.grid);
    check(GetDefenderCount(p, to, enemy, false, layers) == 2, "no owner filter across layers");
    f.d.orders.operations.delayed_death = true;
    check(GetDefenderCount(p, to, 0, true, layers) == 1 &&
          !GetDefenderCount(p, initialization::invalid, 0, true, layers), "absent, delayed and invalid");
}

void generation() {
    Fixture f;
    auto r = f.result();
    auto& w = f.combat_world;
    Results empty;
    check(!w.GenerateMeleeCombatResults(nullptr, nullptr) && !w.GenerateMeleeCombatResults(&empty, nullptr),
          "incomplete pair");
    w.GenerateMeleeUnitVsUnitCombatResults(r, nullptr);
    check(r.attack.damage_to == 30 && r.defense.damage_to == 30 && r.retaliates && r.GetAttackerAdvances() &&
          r.attacker_xp == 4 && r.defender_xp == 3 && f.gameplay.calls == 601, "average melee");
    check(ranged_operations::CalculateExperienceEarned(r, true, false) == 4 &&
          ranged_operations::CalculateExperienceEarned(r, false, true) == 4, "melee XP base and kill");
    f.d.unit.health.damage = 90;
    w.layers = {0, 3};
    f.grants.occupants.AddUnit({0, attacker}, to, 3, f.grid);
    check(w.GenerateMeleeCombatResults(&r, &f.gameplay) && r.defense.final_damage_to >= 100 &&
          !r.GetAttackerAdvances() && r.attacker_xp == 5 && r.defender_xp == 4 && f.gameplay.calls == 603,
          "second layer blocks advance and both XP roles use the defender kill flag");
    f.d.actor.retreat_when_killed = true;
    w.find_retreat = [](Actor&, bool probe) { return probe ? from : initialization::invalid; };
    check(w.GenerateCombatResults(r, nullptr) && r.retreat && r.defense.damage_to == 9 &&
          r.defense.final_damage_to == 99 && r.attacker_xp == 5, "kill XP before retreat");
    f.d.unit.health.formation_class = combat::FormationClass::civilian;
    f.stages.clear();
    w.GenerateMeleeUnitVsUnitCombatResults(r, &f.gameplay);
    check(!r.attack.damage_to && !r.defense.damage_to && f.stages.empty() && f.gameplay.calls == 603,
          "no civilian proposal or draw");
}

void resolution() {
    for (const bool lethal : {false, true}) {
        Fixture f;
        auto& a = f.a;
        auto& w = f.combat_world;
        auto r = f.result();
        constexpr Hash escort = 8;
        a.player.units[escort] = a.move;
        a.group.formation.members.push_back(escort);
        a.group.find = [&](Hash id) -> ops::Manager* { return id == attacker ? &a.orders : nullptr; };
        r.advances = true;
        r.defense.damage_to = lethal ? 100 : 5;
        r.attack.damage_to = 6;
        a.move.can_heal_after_action = true;
        if (lethal) w.ResolveMeleeCombat(r);
        else w.ResolveMeleeUnitVsUnitCombat(r);
        check(a.move.remaining_q8 == 256 && a.player.units.at(escort).remaining_q8 == (lethal ? 256 : 512),
              "blocked movement charges unit, advance charges formation");
        check(a.orders.operations.location == (lethal ? to : from) && a.move.attacks_remaining == 1 &&
              a.move.eligible_to_heal && a.unit.health.eligible_to_heal && !a.orders.operations.needs_movement_completion,
              "placement and heal eligibility before attack decrement");
    }
    Fixture blocked;
    auto combat = blocked.result();
    combat.advances = true;
    blocked.moves.slowed_by_zoc = [](auto, auto, auto) { return true; };
    blocked.combat_world.ResolveMeleeUnitVsUnitCombat(combat);
    check(!blocked.a.move.remaining_q8 && blocked.a.orders.operations.location == from,
          "combat edge uses ZOC minimum even without advance");
    Fixture f;
    auto& w = f.combat_world;
    f.a.unit.health.damage = 97;
    f.a.actor.retreat_when_killed = true;
    f.d.actor.post_combat_heal = 2;
    f.a.orders.operations.fortify_turns = 1;
    f.d.orders.operations.automation = 2;
    f.a.orders.operations.needs_movement_completion = true;
    w.find_retreat = [](Actor&, bool) { return initialization::invalid; };
    bool teleported = false;
    check(w.AttackInto(f.a.actor, to.x, to.y, &teleported) && teleported &&
          f.a.unit.health.IsDead() && f.kills == std::vector<Id>{enemy} &&
          f.hits == std::vector<Id>{enemy, 0, enemy}, "failed attacker retreat still sets flag, defender heals");
    check(!f.a.orders.operations.fortify_turns && !f.a.orders.operations.needs_movement_completion &&
          f.d.orders.operations.automation == -1 && !f.a.move.attacks_remaining &&
          f.stages[2] == Stage::attacker_defeated && f.stages[3] == Stage::attacker_death_notice,
          "preparation and attacker death effects");
}

void capture() {
    Fixture f;
    auto& w = f.combat_world;
    f.d.unit.health.damage = 90;
    f.a.move.move_after_attacking = 1;
    w.capture_allowed = [](const Results&) { return true; };
    w.try_capture = [&](const Results& r) {
        check(f.d.orders.operations.IsDelayedDeath() && r.location == to &&
              f.stages.back() == Stage::propose_melee, "capture inside proposal after kill");
        return 1;
    };
    bool flag = true;
    check(w.AttackInto(f.a.actor, f.grid.GetPlot(to), &flag) && flag && f.a.move.remaining_q8 == 256 &&
          f.a.orders.operations.location == to &&
          std::ranges::find(f.stages, Stage::death_notice) == f.stages.end(), "capture suppresses notice");
    Fixture civilian;
    civilian.d.move.formation_class = 2;
    civilian.d.unit.health.formation_class = combat::FormationClass::civilian;
    civilian.d.unit.health.combat = civilian.d.move.combat = 0;
    civilian.moves.captures.try_capture = [](auto&, auto&, auto) { return 1; };
    check(civilian.combat_world.AttackInto(civilian.a.actor, to) && civilian.gameplay.calls == 601 &&
          civilian.hits.empty() && civilian.a.move.attacks_remaining == 1 &&
          civilian.a.unit.operations.location == from, "occupied civilian capture skips exchange and movement");
    civilian.moves.captures.try_capture = [](auto&, auto&, auto) { return 0; };
    check(civilian.combat_world.AttackInto(civilian.a.actor, to) &&
          civilian.d.unit.health.IsDead() && civilian.a.unit.operations.location == to &&
          civilian.a.move.remaining_q8 == 256 && civilian.a.move.attacks_remaining == 1 &&
          civilian.gameplay.calls == 601, "uncaptured civilian killed before ordinary movement");
}

void stacked_captures() {
    Fixture f;
    Fighter escort{f.grants.State(enemy), enemy, 99, to, f.promotions, f};
    escort.move.combat = 0;
    escort.move.religious_strength = 20;
    escort.move.religion = 42;
    f.grants.occupants.AddUnit({enemy, 99}, to, 0, f.grid);
    f.combat_world.actor = [&](const Unit& u) -> Actor& {
        if (&u == &escort.move) return escort.actor;
        return &u == &f.a.move ? f.a.actor : f.d.actor;
    };
    std::string log;
    auto& effects = f.moves.captures;
    effects.try_capture = [&](auto& victim, auto& victor, auto p) {
        check(&victim == &escort.orders && &victor == &f.a.orders && p == to &&
              f.a.move.remaining_q8 == 256 && f.a.unit.operations.location == from, "cost before capture");
        log += 'c';
        return 0;
    };
    effects.kill = [&](auto& victim, bool delay, Id owner) {
        check(&victim == &escort.orders && delay && owner == 0, "escort death");
        log += 'k';
        f.lifetime.Kill(&escort.unit, delay, owner);
    };
    effects.notify = [&](auto&, auto&, Hash, PlotCoord p) {
        check(p == to, "escort notification");
        log += 'n';
    };
    effects.impact = [&](Id winner, Id religion, PlotCoord p, Id owner, bool kill) {
        check(winner == -1 && religion == 42 && p == to && owner == 0 && kill, "religion on loss");
        log += 'r';
    };
    f.d.unit.health.damage = 95;
    check(f.combat_world.AttackInto(f.a.actor, to) && log == "cknr" && f.a.orders.operations.location == to,
          "advancing formation handles civilian occupant before placement");
}

void aftermath() {
    Fixture f;
    auto r = f.result();
    auto& w = f.combat_world;
    f.a.actor.post_combat_heal = 11;
    f.a.unit.health.damage = 9;
    w.AwardPostCombatEffects(r);
    check(f.a.unit.health.damage == 9 && f.a.actor.GetPostCombatHeal() == 11, "heal only after a kill");
    f.d.unit.health.damage = 100;
    w.AwardPostCombatEffects(r);
    check(!f.a.unit.health.damage && f.hits == std::vector<Id>{0}, "winner heals through instance damage");
    diplomacy::PlayerDiplomacy a, d;
    War war{[&](Id owner, Id) {
        using city_range_attack::Weariness;
        return owner == 0 ? Weariness{a, 51, 20, 5} : Weariness{d, 4, 25, -10, -20};
    }, 15};
    war.ApplyWarWeariness(r, f.placement);
    check(!a.weariness[enemy] && !d.weariness[0], "no weariness for non-major pair");
    f.a.unit.health.major = f.d.unit.health.major = true;
    f.terrain[f.grid.GetPlotIndex(to)].owner = enemy;
    war.ApplyWarWeariness(r, f.placement);
    check(a.weariness[enemy] == 50 && d.weariness[0] == 52, "foreign attack and domestic loss");
    f.terrain[f.grid.GetPlotIndex(to)].owner = -1;
    f.a.unit.health.damage = 100;
    f.d.unit.health.damage = 0;
    war.ApplyWarWeariness(r, f.placement);
    check(a.weariness[enemy] == 176 && d.weariness[0] == 83, "foreign attacker loss");
    f.a.unit.health.damage = 0;
    w.war = &war;
    w.ResolveCombat(r);
    check(a.weariness[enemy] == 226 && d.weariness[0] == 114 &&
          std::ranges::find(f.stages, Stage::weariness) == f.stages.end(),
          "bound diplomacy updates replace external weariness");
}

} // namespace

int main() {
    try {
        legality();
        selection();
        generation();
        resolution();
        capture();
        stacked_captures();
        aftermath();
        archive();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
