#include "c6/ranged_operations.hpp"
#include "c6/espionage.hpp"
#include "c6/visibility.hpp"
#include "construction_fixture.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::ranged_operations;
using Stage = ranged_operations::Step;
using Orders = unit_operations::Definitions;
constexpr PlotCoord from{18, 12}, to{18, 13};
constexpr Hash archer = 196610, warrior = 65536;
constexpr Id barbarian = 63;
constexpr Hash outer = TurnDistrict::outer, garrison = TurnDistrict::garrison;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

Orders definitions() {
    std::vector<unit_operations::Definition> rows;
    for (Hash i = 0; i < 26; ++i) rows.push_back({0x10000000 + i});
    rows.push_back({0x09d0292a});
    return Orders{std::move(rows)};
}

struct Participant {
    movement::Player& player;
    initialization::StartingUnit& unit;
    movement::Unit& move;
    ops::Context context;
    ops::PathCache path;
    ops::FormationState group;
    ops::Manager manager;
    TurnUnit turn;
    UnitMaintenance maintenance;
    bool promote = false, notice = false;
    UnitExperience xp;
    Actor actor;

    Participant(initialization::GrantPlayer& owner, Id player_id, Hash id, PlotCoord location,
                PlayerPromotions& promotions, ops::Effects& effects)
        : player(owner.movement), unit(owner.units.emplace(id,
              initialization::StartingUnit{player_id, 0, id}).first->second),
          move(player.units[id]),
          context{player_id, id, 0, -1, 1, -1, -1, true, true, true, false, false, true, true, 1, 1},
          group{player.formations[id], location, {}},
          manager{move, unit.operations, &path, context, effects, &group},
          turn{move, unit.health, unit.operations}, maintenance{turn},
          xp{unit, unit.health, promotions, promote, notice}, actor{manager, maintenance, {xp}} {
        group.find = [this](Hash) { return &manager; };
        group.formation.members = {id};
        group.formation.remaining_q8 = move.remaining_q8 = 512;
        move.formation = id;
        move.domain = 2;
        move.base_moves = 2;
        move.type = 0;
        move.formation_class = 0;
        move.owner = player_id;
        move.activity = ops::awake;
        move.combat = unit.health.combat = id == archer ? 15 : 20;
        move.ranged_combat = id == archer ? 25 : 0;
        unit.health.barbarian = player_id == barbarian;
        unit.operations.location = location;
        unit.range = unit.sight = 2;
        context.visible_to_any_human = [](PlotCoord) { return true; };
    }
};

struct Fixture : test::ConstructionFixture, ops::Effects, combat::HealthEffects, CityEndEffects {
    using Id = ranged_operations::Id;
    Map grid{44, 26, true, false};
    plot_yield::Rules tiles{grid, defs};
    visibility::Manager vision{game};
    unit_sight::Manager sight{grants, tiles, vision};
    PromotionUnitType promoted_types[1]{};
    PlayerPromotions promotions{gameplay, 5, promoted_types, {}};
    Participant a{grants.State(0), 0, archer, from, promotions, *this};
    Participant d{grants.State(barbarian), barbarian, warrior, to, promotions, *this};
    movement::Placement placement{grid, a.group.formation, a.player.units, 0, 0};
    movement::Plot empty{}, target{};
    std::vector<const movement::Unit*> defenders{nullptr, &d.move};
    Id hp = 0, wall = 0;
    TurnDistrict damage{8, hp, wall};
    Site site{barbarian, 20 * 256, true};
    District district{site, damage, *this};
    ranged_operations::World combat_world{sight, gameplay, *this, *this,
        [&](const auto& unit) -> Actor& { return &unit == &a.move ? a.actor : d.actor; },
        [&](const auto&) -> const movement::Placement& { return placement; },
        [&](const auto&) -> District& { return district; }};
    RangeAttack handler{combat_world};
    Orders rows = definitions();
    Registry registry{rows};
    ops::Request request;
    std::vector<ops::Event> events;
    std::vector<Stage> stages;
    std::vector<Hash> damage_types;
    std::vector<std::pair<Id, Id>> awards;
    Id kills = 0;

    Fixture() {
        game.map = &grid;
        game.visibility = &vision;
        game.local_observer = 0;
        game.allocation = game.lists.alive = game.lists.ever_alive = {0, barbarian};
        for (Id owner : game.allocation) {
            processor.players[owner].valid = processor.players[owner].alive = true;
            placement.players[owner] = {&grants.State(owner).movement, true, true, owner, true};
        }
        vision.Initialize(44, 26, true, false);
        vision.EditVisibility(0).SetGroupVisibilityCount(visibility::combined, grid.GetPlotIndex(to), 1);
        a.unit.vision.plots.emplace_back(grid.GetPlotIndex(to), 1);
        placement.definitions[0] = {};
        placement.relations.player_count = 64;
        placement.relations.war_types.resize(64 * 63 / 2, 0);
        placement.plot = [&](PlotCoord p) -> const movement::Plot& { return p == to ? target : empty; };
        placement.location = [&](const movement::Unit& u) { return &u == &d.move ? to : from; };
        placement.delayed_death = [&](const movement::Unit& u) {
            return combat_world.actor(u).orders.operations.IsDelayedDeath();
        };
        placement.occupants = [&](PlotCoord p, Id layer) -> movement::Occupants {
            if (p == to && layer == d.move.layer) return defenders;
            return {};
        };
        placement.visible = [&](Id owner, PlotCoord p) { return vision.GetVisibility(owner).IsVisible(p); };
        placement.hidden_visible = [](Id, PlotCoord) { return false; };
        combat_world.can_declare = [](Id, Id) { return false; };
        combat_world.effect = [&](Stage step, const Results&) { stages.push_back(step); };
        combat_world.joint_war_xp = [&](Id owner, Id, PlotCoord p, Id value) {
            check(p == to, "joint war location");
            awards.emplace_back(owner, value);
        };
        district.location = to;
        damage.garrison_max = 200;
        damage.outer_max = 100;
        a.context.map = d.context.map = &grid;
        registry.Initialize();
        registry.RegisterAvailable({.ranged = &combat_world});
        check(registry.GetHandlerFromHash(RangeAttack::GetOperationHash()), "register attack");
        registry.Bind(a.context);
        registry.Bind(d.context);
        check(RangeAttack::MakeRequest(registry, to, request), "make attack request");
        gameplay.seed = 0xb3d48262;
        gameplay.calls = 601;
        gameplay.resets = 0;
        gameplay.SetSynchronous(true);
    }

    Results units() { return {&a.actor, &d.actor, nullptr, to, Type::ranged}; }
    Results buildings() { return {&a.actor, nullptr, &district, to, Type::ranged}; }
    void Kill(combat::MeleeUnit& target, bool delay, Id killer) override {
        check(&target == &d.unit.health && delay && killer == 0, "delayed death attribution");
        ++kills;
        target.delayed_death = d.unit.operations.delayed_death = true;
    }
    void DamageChanged(const combat::MeleeUnit& victim, Id now, Id old, Id maximum) override {
        check(&victim == &d.unit.health && now > old && maximum == victim.max_damage, "damage event");
    }
    bool HealOperationAtFront(const combat::MeleeUnit&) override { return false; }
    void ClearOperations(combat::MeleeUnit&) override { throw std::runtime_error("heal queue"); }
    void UnitHealed(const combat::MeleeUnit&, Id, Id) override { throw std::runtime_error("heal"); }
    std::optional<bool> CanStartOperation(Id, Id, Id) override { return {}; }
    void Send(Id, Hash, ops::Event e) override { events.push_back(e); }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
    void StartDestroy(Hash, Id) override {}
    std::span<const Hash> DistrictOrder(Hash) const override { return {}; }
    TurnDistrict* FindDistrict(Id, Hash) override { return &damage; }
    void SignalBesieged(Hash) override {}
    void NotifyBesieged(Id, Hash, Hash) override {}
    Id GarrisonHeal() const override { return 0; }
    bool IsMajor(Id owner) const override { return owner == 0; }
    bool CanRaze(Hash, Id) const override { return false; }
    void ReportDamage(Hash id, Hash defense, Id, Id) override {
        check(id == damage.id, "district identity");
        damage_types.push_back(defense);
    }
};

std::uint64_t fingerprint(std::string_view bytes) {
    std::uint64_t hash = 14695981039346656037ull;
    for (unsigned char c : bytes) hash = (hash ^ c) * 1099511628211ull;
    return hash;
}

void registration() {
    Fixture f;
    auto& h = f.handler;
    auto& w = f.combat_world;
    check(RangeAttack::GetOperationHash() == 0x09d0292a && h.hash == 0x09d0292a &&
          h.GetType() == -1 && RangeAttack::Create(w)->hash == h.hash, "constructor and factory");
    check(RangeAttack::GetOperationType(f.a.context) == 26 && f.registry.GetHandler(26)->hash == h.hash,
          "archived runtime index");
    auto p = h.MakeParameters();
    check(dynamic_cast<unit_operations::SingleLocation*>(p.get()) && !p->target.IsValid(),
          "SingleLocation allocation");
    Orders none{{}};
    Registry missing{none};
    auto request = f.request;
    check(!RangeAttack::Register(missing, w) && !RangeAttack::MakeRequest(missing, from, request) &&
          request.parameters == f.request.parameters, "missing definition leaves output alone");
    request.flags = 7;
    check(RangeAttack::MakeRequest(f.registry, from, request) && request.parameters->target == from &&
          request.parameters != f.request.parameters && request.flags == 7, "replace parameters only");
    unit_operations::Arguments args{{unit_operations::key::x, 18}, {unit_operations::key::y, 13}};
    check(f.registry.MakeRequest(h.hash, args, request) && request.parameters->target == to,
          "typed location request");
    std::ostringstream body;
    unit_operations::Codec{f.registry}.PutInBufferBody(body, {0, archer, f.request, ops::InsertMode::use_request});
    check(body.str().size() == 40 && fingerprint(body.str()) == 0x8ffc82193f34d7a5ull,
          "archived command body");
}

void actor_fields() {
    Fixture f;
    auto& a = f.a.actor;
    check(a.GetRange() == 2 && a.GetFormationUnitCount() == 1 && !a.GetCanAttackAfterMoving(),
          "range, formation and attack defaults");
    f.a.manager.formation = nullptr;
    check(a.GetFormationUnitCount() == -1, "no formation");
    f.a.manager.formation = &f.a.group;
    f.a.move.modifiers.extra_moves = 1;
    check(a.GetCanAttackAfterMoving(), "extra movement allows attack after moving");
    f.a.move.move_after_attacking = -1;
    check(!a.GetCanMoveAfterAttacking(), "negative move-after-attack");
    f.a.move.move_after_attacking = 1;
    check(a.GetCanMoveAfterAttacking(), "positive move-after-attack");
    check(a.GetAttacksRemaining() == 1 && a.ChangeAttacksRemaining(3) &&
          a.GetAttacksRemaining() == 4 && a.ChangeAttacksRemaining(-5) &&
          !a.ChangeAttacksRemaining(-1) && a.GetAttacksRemaining() == 0 &&
          f.events.size() == 2 && Hash(f.events.front().type) == 0x35597c21 &&
          f.events.front().first == 4 && f.events.back().first == 0, "attack clamp and reporting");
    f.a.move.attacks_remaining = INT32_MAX;
    check(a.ChangeAttacksRemaining(1) && !a.GetAttacksRemaining(), "wrap before clamp");
    f.a.move.remaining_q8 = 127;
    a.SyncMovesRemaining(f.a.player, f);
    check(f.a.group.formation.remaining_q8 == 127 && f.a.group.formation.has_moved,
          "formation attributes refreshed");
}

void legality() {
    Fixture f;
    auto& a = f.a.move;
    auto& d = f.d.move;
    auto& w = f.combat_world;
    auto& shooter = f.a.actor;
    auto& defender = f.d.actor;
    check(GetCombatType(&a, &d) == Type::ranged && GetCombatType(&a, &f.site) == Type::ranged &&
          GetCombatType(nullptr, &d) == Type::none && GetCombatType(nullptr, &f.site) == Type::none,
          "combat type selection");
    a.bombard_combat = 25;
    check(GetCombatType(&a, &d) == Type::melee && !w.TestRangedAttackInto(shooter, to),
          "tie falls back to melee then fails the melee strength gate");
    a.bombard_combat = 26;
    check(GetCombatType(&a, &d) == Type::bombard && GetCombatType(&a, &f.site) == Type::bombard &&
          w.TestRangedAttackInto(shooter, to), "bombard stronger");
    a.religious_strength = d.religious_strength = 10;
    check(GetCombatType(&a, &d) == Type::religious &&
          w.CanAttackTarget(shooter, defender, Type::religious), "religious pair");
    a.ranged_combat = a.bombard_combat = 0;
    check(GetCombatType(&a, &f.site) == Type::religious &&
          !w.CanAttackTarget(shooter, f.site, Type::religious), "religious district rejection");
    a.religious_strength = d.religious_strength = 0;
    check(w.CanAttackTarget(shooter, defender, Type::melee), "physical fallback");
    a.ranged_combat = 25;
    a.embarked = true;
    check(!CanFightWhileEmbarked(a, Type::ranged) && !CanFightWhileEmbarked(a, Type::bombard) &&
          CanFightWhileEmbarked(a, Type::melee) && !w.CanAttackTarget(shooter, f.site, Type::ranged),
          "embarked land");
    a.fight_while_embarked = true;
    check(CanFightWhileEmbarked(a, Type::ranged), "ability");
    a.embarked = false;
    check(!CanAttackDomain(a, 1) && CanAttackDomain(a, 2), "land domain rules");
    a.domain = 1;
    check(CanAttackDomain(a, 1) && GetCombatType(&a, &d) == Type::air &&
          w.CanAttackTarget(shooter, defender, Type::air), "air selection");
    a.bombard_combat = 26;
    check(!CanAttackDomain(a, 1), "bombard cannot hit air");
    a.domain = 2;
    d.domain = 1;
    check(!w.TestRangedAttackInto(shooter, to) && !w.CanAttackTarget(shooter, defender, Type::ranged),
          "air exclusion");
    d.domain = 2;
    d.formation_class = 2;
    check(!w.CanAttackTarget(shooter, defender, Type::bombard), "civilian");
    d.embarked = a.bypass_combat = true;
    check(w.CanAttackTarget(shooter, defender, Type::bombard), "embarked bypass");
    d.embarked = a.bypass_combat = false;
    d.formation_class = 1;
    check(w.CanAttackTarget(shooter, defender, Type::ranged), "armed single support");
    f.d.group.formation.members.push_back(2);
    check(!w.CanAttackTarget(shooter, defender, Type::ranged), "escorted support");
    f.target.district = f.site;
    check(w.TestRangedAttackInto(shooter, to) && !w.CanAttackTarget(shooter, 0, nullptr, Type::ranged) &&
          w.CanAttackTarget(shooter, 0, &f.site, Type::ranged), "district priority");
    f.target.district->defensible = false;
    check(!w.TestRangedAttackInto(shooter, to), "nondefensible district falls back to unit");
    check(w.CanAttackPlayer(shooter, 0, barbarian) && !w.CanAttackPlayer(shooter, -1, 0),
          "at war and invalid players");
    std::ranges::fill(f.placement.relations.war_types, -1);
    check(!w.CanAttackPlayer(shooter, 0, barbarian), "peace and cannot declare");
    w.can_declare = [](Id, Id) { return true; };
    w.banned = [](Id owner, Hash hash) { return owner == barbarian && hash == 0x1b4d9d8f; };
    check(!w.CanAttackPlayer(shooter, 0, barbarian), "defender ban");
    w.banned = [](Id, Hash) { return false; };
    check(w.CanAttackPlayer(shooter, 0, barbarian) && !w.TestRangedAttackInto(shooter, to),
          "declaration allowed but best-defender query requires war");
}

void targeting() {
    Fixture f;
    auto& a = f.a;
    auto& h = f.handler;
    auto& order = f.request;
    auto allowed = [&] { return h.CanStart(a.manager, order, from, false); };
    check(allowed() && h.HasNecessaryVisionOfPlot(a.actor, from, to, 2, false), "explicit target");
    a.unit.vision.plots.clear();
    check(!allowed() && !h.HasNecessaryVisionOfPlot(a.actor, from, to, 2, false), "blocked direct sight");
    a.unit.range = 3;
    check(allowed() && h.HasNecessaryVisionOfPlot(a.actor, from, to, 3, true), "indirect fire");
    Targets out;
    h.VisitRing(a.actor, nullptr, out);
    h.VisitRing(a.actor, f.grid.GetPlot(from), out);
    check(!out.any && out.plots.empty(), "skip absent and unseen plots");
    h.VisitRing(a.actor, f.grid.GetPlot(to), out);
    check(out.any && out.types == std::vector<Hash>{0x34fec04d}, "ring target marker");
    auto& view = f.vision.EditVisibility(0);
    const auto index = f.grid.GetPlotIndex(to);
    view.SetGroupVisibilityCount(visibility::combined, index, 0);
    view.SetGroupRevealed(visibility::combined, index, true);
    check(!allowed(), "revealed but not visible");
    ops::Request query;
    check(h.CanStart(a.manager, query, false, nullptr) &&
          !h.CanStart(a.manager, query, false, &out) && out.any, "no result writes on empty range");
    view.SetGroupVisibilityCount(visibility::combined, index, 1);
    check(h.CanStart(a.manager, query, false, &out) && out.plots == std::vector<Hash>{Hash(index)},
          "indirect ring enumeration");
    a.unit.range = 2;
    check(h.CanStart(a.manager, query, false, &out) && out.plots.size() == 19 &&
          out.types.size() == 19 && std::ranges::count(out.types, 0u) == 18,
          "direct sight disk includes plots without targets");
    a.unit.vision.plots.emplace_back(index, 1);
    order.parameters->target = {23, 13};
    check(!allowed(), "distance");
    order.parameters->target = to;
    f.target.district = f.site;
    f.defenders.clear();
    order.parameters->modifiers = 16;
    check(!allowed(), "modifier 16 needs combat unit on attack layer");
    f.defenders.push_back(&f.d.move);
    check(allowed(), "modifier 16 with combat unit");
    f.defenders.clear();
    order.parameters->modifiers = 17;
    check(allowed(), "modifier comparison is equality");
    a.context.friendly_count = 2;
    check(!allowed() && h.CanStart(a.manager, order, from, true), "visible only skips stack");
    a.context.friendly_count = 1;
    a.move.remaining_q8 = 511;
    check(!allowed() && !h.CanStart(a.manager, order, from, true), "movement restriction");
    a.actor.attack_after_moving = true;
    check(allowed(), "attack after moving");
    a.move.domain = 1;
    check(!allowed(), "air excluded");
    a.move.domain = 2;
    a.move.ranged_combat = 0;
    check(!allowed(), "no ranged strength");
    a.move.bombard_combat = 8;
    check(allowed(), "bombard qualifies");
    a.manager.formation = nullptr;
    check(!allowed(), "formation required");
}

void experience() {
    Fixture f;
    auto r = f.units();
    check(CalculateExperienceEarned(r, false, false) == 3 &&
          CalculateExperienceEarned(r, true, false) == 3 &&
          CalculateExperienceEarned(r, true, true) == 4, "XP ratio and kill");
    f.a.actor.xp.general_q8 = 384;
    check(CalculateExperienceEarned(r, true, false) == 5, "two ceilings");
    f.a.xp.level = 2;
    check(CalculateExperienceEarned(r, true, true) == 1, "barbarian soft cap");
    f.a.xp.at_threshold = true;
    check(CalculateExperienceEarned(r, true, true) == 0, "already at threshold");
    f.a.xp.at_threshold = false;
    f.d.unit.health.barbarian = false;
    f.a.move.ranged_combat = 1;
    check(CalculateExperienceEarned(r, true, true) == 10, "per-combat XP cap");
    f.d.move.combat = 0;
    check(!CalculateExperienceEarned(r, false, false) && !CalculateExperienceEarned(r, true, true),
          "defenseless target");
    r = f.buildings();
    check(CalculateExperienceEarned(r, true, false) == 5, "district experience");
    f.district.free_cities = true;
    check(CalculateExperienceEarned(r, true, false) == 2, "free city soft cap before multiplier");
}

void generation() {
    Fixture f;
    auto r = f.units();
    auto& w = f.combat_world;
    f.a.unit.health.damage = 50;
    f.a.unit.health.combat_adjacency = f.d.unit.health.combat_adjacency = true;
    f.d.unit.operations.fortify_turns = 1;
    w.modifiers = [](const auto&) {
        combat::MeleeContext c;
        c.river_crossing = true;
        c.adjacent_to_defender = {{0, 7, true, false, false}, {63, 8, true, false, false}};
        return c;
    };
    w.GenerateRangedUnitVsUnitCombatResults(r, nullptr);
    check(r.attack.strength.modifier_q8 == -5 * 256 && r.defense.strength.modifier_q8 == 3 * 256 &&
          r.attack.damage_to == 0 && r.attack.final_damage_to == 0 && !r.retaliates && !r.advances &&
          r.defense.damage_to == 27 && f.gameplay.calls == 601, "average damage omits melee bonuses");
    f.d.move.domain = 0;
    w.GenerateRangedUnitVsUnitCombatResults(r, nullptr);
    check(r.attack.strength.modifier_q8 == -22 * 256, "ranged vs naval penalty");
    f.d.move.domain = 2;
    f.a.move.bombard_combat = 42;
    w.GenerateBombardUnitVsUnitCombatResults(r, nullptr);
    check(r.type == Type::bombard && r.attack.strength.base_q8 == 42 * 256 &&
          r.attack.strength.modifier_q8 == -22 * 256 && r.defense.damage_to == 27,
          "bombard vs land penalty");
    f.d.unit.health.damage = 90;
    f.d.actor.retreat_when_killed = true;
    w.find_retreat = [](Actor&, bool test) { check(test, "test retreat"); return from; };
    check(w.GenerateCombatResults(r, nullptr) && r.retreat && r.defense.damage_to == 9 &&
          r.defense.final_damage_to == 99 && r.attacker_xp == 3, "retreat adjustment follows XP");
    r.type = Type::air;
    check(!w.GenerateCombatResults(r, nullptr), "reject other result types");
    f.d.move.combat = 0;
    w.GenerateBombardUnitVsUnitCombatResults(r, &f.gameplay);
    check(r.defense.damage_to == 65 && f.gameplay.calls == 601, "no draw for base zero");
}

void versus_type() {
    Fixture f;
    Results r;
    check(r.GetVersusType() == 0xc6867715, "no attacking member");
    r.attacking_district = &f.district;
    check(r.GetVersusType() == 0xad159255, "district versus plot");
    r.defender = &f.d.actor;
    check(r.GetVersusType() == 0x068286ea, "district versus unit");
    r.district = &f.district;
    check(r.GetVersusType() == 0xc24a4f19, "district defender wins priority");
    r.attacker = &f.a.actor;
    check(r.GetVersusType() == 0xc2f3d823, "unit attacker wins priority");
    r.district = nullptr;
    check(r.GetVersusType() == 0x58e7998b, "unit versus unit");
    r.defender = nullptr;
    check(r.GetVersusType() == 0xadac056f, "unit versus plot");
}

void dispatch() {
    Fixture f;
    auto& w = f.combat_world;
    Results r;
    check(!w.GenerateRangedCombatResults(nullptr, nullptr) &&
          !w.GenerateBombardCombatResults(&r, nullptr) &&
          !w.GenerateCombatResults(Type::ranged, nullptr, &f.d.actor, r) &&
          !w.GenerateCombatResults(Type::ranged, nullptr, &f.district, r), "missing members");
    check(w.GenerateCombatResults(Type::ranged, &f.a.actor, &f.d.actor, r) && r.location == to &&
          r.defense.damage_to == 29 && r.defender == &f.d.actor, "target position from unit");
    r.location = from;
    check(w.GenerateCombatResults(Type::ranged, &f.a.actor, &f.d.actor, r) && r.location == from,
          "preserve an explicit result location");
    check(w.GenerateCombatResults(Type::ranged, &f.a.actor, &f.district, r) &&
          r.location == to && !r.defender && r.district == &f.district, "district overwrites location");
    check(w.GenerateRangedCombatResults(&r, nullptr) && r.type == Type::ranged,
          "district ranged dispatch");
    f.a.move.bombard_combat = 30;
    check(w.GenerateBombardCombatResults(&r, nullptr) && r.type == Type::bombard && r.outer == 44,
          "district bombard dispatch");
    w.ResolveRangedCombat(r);
    check(f.wall == 44 && !f.d.unit.health.damage, "district resolution");
    r = f.units();
    check(w.GenerateBombardCombatResults(&r, nullptr) && r.type == Type::bombard &&
          w.GenerateRangedCombatResults(&r, nullptr) && r.type == Type::ranged,
          "unit dispatch");
    w.ResolveRangedCombat(r);
    check(f.d.unit.health.damage == 36, "unit resolution");
}

void resolution() {
    Fixture f;
    auto& w = f.combat_world;
    auto r = f.units();
    auto& a = f.a;
    auto& d = f.d;
    a.unit.operations.queue.emplace_back(f.request);
    d.unit.operations.queue.emplace_back(f.request);
    a.move.can_heal_after_action = true;
    r.defense.damage_to = 12;
    r.attacker_xp = 5;
    r.defender_xp = 3;
    w.ResolveRangedUnitVsUnitCombat(r);
    check(f.stages == std::vector<Stage>{Stage::multiplayer_notice}, "multiplayer nonlethal notice");
    f.stages.clear();
    f.config.game_mode = 0xe9685ee7;
    check(a.unit.operations.queue.empty() && d.unit.operations.queue.empty() &&
          a.move.eligible_to_heal && a.unit.health.eligible_to_heal &&
          d.unit.health.damage == 12 && a.xp.points == 5 && !d.xp.points &&
          f.awards == std::vector<std::pair<Id, Id>>{{63, 3}, {0, 5}}, "damage, XP and cleanup");
    a.move.attacks_remaining = 2;
    a.actor.force_retreat = true;
    d.move.activity = fortify::sentry;
    w.ResolveCombat(r);
    check(a.move.attacks_remaining == 1 && a.move.remaining_q8 == 512 && d.move.activity == ops::awake &&
          f.stages == std::vector<Stage>{Stage::force_retreat, Stage::post_combat,
              Stage::weariness, Stage::stats, Stage::game_signal, Stage::player_signal},
          "multiple attacks, forced retreat and sentry wake");
    a.move.move_after_attacking = 1;
    w.ResolveCombat(r);
    check(!a.move.attacks_remaining && a.move.remaining_q8 == 512, "move after last attack");
    r.defense.damage_to = 100;
    w.capture_allowed = [](const auto&) { return true; };
    w.try_capture = [](const auto&) { return 1; };
    f.stages.clear();
    w.ResolveRangedUnitVsUnitCombat(r);
    check(f.kills == 1 && f.stages == std::vector<Stage>{Stage::propose_melee, Stage::forget_melee},
          "capture suppresses death report");
}

void districts() {
    Fixture f;
    auto& w = f.combat_world;
    auto& a = f.a;
    auto r = f.buildings();
    f.target.district = f.site;
    f.game.players[0].era = 2;
    f.game.players[barbarian].era = 3;
    check(f.district.GetDefenseType() == outer, "walls first");
    f.district.bypass = true;
    check(f.district.GetDefenseType() == garrison, "bypass selects garrison");
    f.district.bypass = false;
    w.GenerateRangedUnitVsDistrictCombatResults(r, nullptr);
    check(r.attack.strength.modifier_q8 == -17 * 256 && r.defense.damage_to == 1 && r.outer == 9 &&
          r.attacker_era == 2 && r.defender_era == 3 && r.defense_type == outer && r.attacker_xp == 3, "ranged district penalty and wall scaling");
    check(w.CalculateDamage(r, garrison, nullptr) == 1 && w.CalculateDamage(r, outer, nullptr) == 9,
          "garrison and wall separately");
    f.district.bypass = true;
    check(w.CalculateDamage(r, garrison, nullptr) == 19, "adjacent bypass");
    f.district.urban_defenses = true;
    check(w.CalculateDamage(r, garrison, nullptr) == 1, "urban defense prevents bypass");
    a.actor.ignore_district_penalty = true;
    w.GenerateRangedUnitVsDistrictCombatResults(r, nullptr);
    check(r.outer == 36 && r.attack.strength.modifier_q8 == 0, "ignore ranged penalty");
    a.actor.ignore_district_penalty = false;
    a.move.bombard_combat = 30;
    f.game.players[barbarian].era = 4;
    w.GenerateBombardUnitVsDistrictCombatResults(r, nullptr);
    check(r.type == Type::bombard && r.attack.strength.base_q8 == 30 * 256 &&
          r.attacker_era == 2 && r.defender_era == 4 &&
          r.defense.damage_to == 1 && r.outer == 44 && r.final_outer == 44,
          "bombard full wall damage");
    w.ResolveRangedUnitVsDistrictCombat(r);
    check(f.wall == 44 && f.hp == 1 && f.damage.last_turn_damaged == 1 &&
          f.damage_types == std::vector<Hash>{outer, garrison} && a.xp.points == 3, "walls applied first");
    ChangeDamage(nullptr, 9, outer, 0, 5);
    ChangeDamage(&f.district, 200, outer, 0, 5);
    check(f.wall == 100 && f.damage.last_turn_damaged == 5 && f.district.GetDefenseType() == garrison,
          "district manager clamp");
    f.hp = 200;
    w.GenerateBombardUnitVsDistrictCombatResults(r, nullptr);
    check(r.attacker_xp == 0 && r.defense.strength.modifier_q8 == -10 * 256, "depleted garrison");
    f.hp = f.wall = 0;
    check(w.RangedAttackInto(a.actor, to) && f.hp == 1 && f.wall == 38 && f.gameplay.seed == 0x327884b0 &&
          f.gameplay.calls == 603 && !f.d.unit.health.damage && !a.move.attacks_remaining,
          "district priority, two draws and action consumption");
}

void update() {
    Fixture f;
    auto& a = f.a;
    auto& w = f.combat_world;
    ops::ProcessingData data;
    ops::Node node{f.request};
    a.move.attacks_remaining = 0;
    check(!f.handler.Update(a.manager, node, data) && !data.done && !data.action &&
          f.gameplay.calls == 601 && !f.d.unit.health.damage, "out of attacks at update");
    a.move.attacks_remaining = 1;
    f.defenders.clear();
    check(!w.RangedAttackInto(a.actor, 18, 13) && !w.RangedAttackInto(a.actor, nullptr) &&
          !w.RangedAttackInto(a.actor, f.grid.GetPlot(to)), "absent defender");
    check(a.manager.Execute(f.request) == ops::Result::rejected_removed &&
          a.unit.operations.queue.empty() && a.move.attacks_remaining == 1 && f.gameplay.calls == 601,
          "rejected queued order");
    f.defenders.push_back(&f.d.move);
    a.unit.range = 0;
    check(!f.handler.Update(a.manager, node, data) && data.done && !data.action &&
          f.d.unit.health.damage == 29, "update repeats target test only");
}

void archive() {
    for (Id initial : {0, 90}) {
        Fixture f;
        auto& a = f.a;
        auto& d = f.d;
        d.unit.health.damage = initial;
        a.unit.operations.fortify_turns = a.unit.health.fortify_turns = 2;
        a.unit.operations.needs_movement_completion = true;
        a.maintenance.SetHiddenVisibility(true);
        Id rolled_damage = 0;
        f.combat_world.effect = [&](Stage step, const Results& result) {
            f.stages.push_back(step);
            if (step == Stage::stats) rolled_damage = result.defense.damage_to;
        };
        std::ostringstream before, after;
        f.gameplay.Write(before);
        check(a.manager.Execute(f.request) == ops::Result::continued, "registry queue execution");
        f.gameplay.Write(after);
        check(fingerprint(before.str()) == 0x7ac305647ebf7ec3ull &&
              fingerprint(after.str()) == 0xd712b1f700b19907ull, "archived 18-byte RNG records");
        check(a.unit.operations.queue.empty() && !a.unit.operations.needs_movement_completion &&
              !a.unit.operations.fortify_turns && !a.unit.health.fortify_turns &&
              a.maintenance.hidden_visibility_forfeited && !a.move.hidden_visibility, "attack preparation");
        check(a.unit.operations.location == from && a.move.activity == ops::awake &&
              !a.move.remaining_q8 && !a.move.attacks_remaining && !a.unit.health.damage &&
              !a.group.formation.remaining_q8 && a.group.formation.has_moved, "archived movement");
        check(a.xp.points == (initial ? 4 : 3) && rolled_damage == (initial ? 41 : 29) &&
              d.unit.health.damage == (initial ? 100 : 29) && f.kills == (initial ? 1 : 0),
              "archived XP, damage and delayed death");
        check(f.gameplay.seed == 0x0b018ff3 && f.gameplay.calls == 602, "archived sync RNG");
        std::vector<Stage> expected{Stage::propose, Stage::forget};
        if (initial) expected.insert(expected.end(), {Stage::propose_melee, Stage::defeated,
            Stage::death_notice, Stage::forget_melee, Stage::kill_points});
        else expected.push_back(Stage::multiplayer_notice);
        expected.insert(expected.end(), {Stage::post_combat, Stage::weariness, Stage::stats,
            Stage::game_signal, Stage::player_signal});
        check(f.stages == expected, "lethal vs nonlethal effect order");
    }
}

} // namespace
int main() {
    try {
        registration();
        actor_fields();
        legality();
        targeting();
        experience();
        generation();
        versus_type();
        dispatch();
        resolution();
        districts();
        update();
        archive();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
