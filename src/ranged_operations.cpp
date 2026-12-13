#include "c6/ranged_operations.hpp"
#include "c6/melee_operations.hpp"
#include "c6/espionage.hpp"
#include "c6/formation_commands.hpp"
#include "c6/visibility.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::ranged_operations {
namespace {

constexpr auto garrison = TurnDistrict::garrison, outer = TurnDistrict::outer;

Id add(Id a, Id b) {
    return Id(Hash(a) + Hash(b));
}

Id q8(Id value) {
    return Id(Hash(value) << 8);
}

Id ceil_q8(Id value) {
    return (value >> 8) + ((value & 255) != 0);
}

Type physical(const Unit& a, Type fallback) {
    if (a.ranged_combat > 0 && a.ranged_combat > a.bombard_combat && a.ranged_combat > a.combat)
        return Type::ranged;
    if (a.bombard_combat > 0 && a.bombard_combat > a.ranged_combat && a.bombard_combat > a.combat)
        return Type::bombard;
    return fallback;
}

Type preferred(const Unit& a) {
    if (a.ranged_combat > a.bombard_combat) return Type::ranged;
    if (a.bombard_combat > a.ranged_combat) return Type::bombard;
    return Type::none;
}

void append_target(const World& world, const Actor& a, const Map::Plot& plot, Targets& targets) {
    targets.plots.push_back(plot.index);
    const bool legal = world.TestRangedAttackInto(a, plot.location);
    targets.types.push_back(legal ? 0x34fec04du : 0u);
    targets.any |= legal;
}

} // namespace

// Linux XP2 RVA 0x2c289f0
Id Actor::GetRange() const {
    return xp.state.unit.range;
}

// Linux XP2 RVA 0x2c281e0
Id Actor::GetFormationUnitCount() const {
    return orders.formation ? Id(formation_commands::GetUnitCount(orders.formation->formation)) : -1;
}

// Linux XP2 RVA 0x2c27f20
bool Actor::GetCanAttackAfterMoving() const {
    const auto& unit = orders.unit;
    return attack_after_moving || (unit.base_moves && unit.GetMaxMoves() > *unit.base_moves);
}

// Linux XP2 RVA 0x28e0800
bool Actor::GetCanMoveAfterAttacking() const {
    return orders.unit.move_after_attacking > 0;
}

// Linux XP2 RVA 0x26b0d90
Id Actor::GetAttacksRemaining() const {
    return orders.unit.attacks_remaining;
}

// Linux XP2 RVA 0x2c27e40
bool Actor::ChangeAttacksRemaining(Id delta) {
    auto& attacks = orders.unit.attacks_remaining;
    const Id next = std::max(0, add(attacks, delta));
    if (next == attacks) return false;
    attacks = next;
    orders.Send({ops::EventType(0x35597c21), 0, attacks});
    return true;
}

// Linux XP2 RVA 0x293d400
void Actor::SyncMovesRemaining(movement::Player& player, movement::Reporter& reports) const {
    player.UpdateAttributes(orders.unit.formation.value(), reports);
}

// Linux XP2 RVA 0x28ccce0
Type GetCombatType(const Unit* a, const Unit* d) {
    if (!a) return Type::none;
    if (a->domain == 1) return Type::air;
    if (!d) return Type::none;
    if (a->religious_strength > 0 && d->religious_strength > 0) return Type::religious;
    return physical(*a, Type::melee);
}

// Linux XP2 RVA 0x28ccf20
Type GetCombatType(const Unit* a, const Site* d) {
    if (!a) return Type::none;
    if (a->domain == 1) return Type::air;
    if (!d) return Type::none;
    return physical(*a, a->religious_strength > 0 ? Type::religious : Type::melee);
}

// Linux XP2 RVA 0x2be0720
bool CanAttackDomain(const Unit& a, Id domain) {
    return domain != 1 || (a.domain == 1 && a.bombard_combat <= a.ranged_combat);
}

// Linux XP2 RVA 0x28e04e0
bool CanBypassCombatUnits(const Unit& unit) {
    return unit.bypass_combat;
}

// Linux XP2 RVA 0x24225d0
void SetBypassCombatUnits(Unit& unit, bool value) {
    unit.bypass_combat = value;
}

// Linux XP2 RVA 0x2355970
bool AdjustUnitBypassCombatUnit::Initialize(std::optional<bool> bypass) {
    enabled = bypass.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23559e0
bool AdjustUnitBypassCombatUnit::Apply(Unit& unit) const {
    SetBypassCombatUnits(unit, enabled != 0);
    return true;
}

// Linux XP2 RVA 0x2355a10
bool AdjustUnitBypassCombatUnit::Remove(Unit& unit) const {
    SetBypassCombatUnits(unit, enabled == 0);
    return true;
}

// Linux XP2 RVA 0x28e0500
bool CanFightWhileEmbarked(const Unit& unit) {
    return unit.fight_while_embarked;
}

// Linux XP2 RVA 0x242cef0
void SetFightWhileEmbarked(Unit& unit, bool value) {
    unit.fight_while_embarked = value;
}

// Linux XP2 RVA 0x23d7e70
bool AdjustUnitFightWhileEmbarked::Initialize(std::optional<bool> can_fight) {
    enabled = can_fight.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23d7ee0
bool AdjustUnitFightWhileEmbarked::Apply(Unit& unit) const {
    SetFightWhileEmbarked(unit, enabled != 0);
    return true;
}

// Linux XP2 RVA 0x23d7f10
bool AdjustUnitFightWhileEmbarked::Remove(Unit& unit) const {
    SetFightWhileEmbarked(unit, enabled == 0);
    return true;
}

// Linux XP2 RVA 0x2be11f0
bool CanFightWhileEmbarked(const Unit& a, Type type) {
    return (type != Type::ranged && type != Type::bombard) || a.domain != 2 ||
           !a.embarked || CanFightWhileEmbarked(a);
}

// Linux XP2 RVA 0x2be0290
bool World::CanAttackPlayer(const Actor& a, Id player, Id target) const {
    if (player == -1 || target == -1) return false;
    if (placement(a).IsAtWarWith(player, target)) return true;
    return can_declare(player, target) && !banned(player, 0x1b4d9d8f) && !banned(target, 0x1b4d9d8f);
}

// Linux XP2 RVA 0x2be0240
bool World::CanAttackTarget(const Actor& a, Id player, const Site* d, Type type) const {
    return player != -1 && d && type != Type::religious && d->defensible &&
           CanAttackPlayer(a, player, d->owner);
}

// Linux XP2 RVA 0x2bd91a0
bool World::CanAttackTarget(const Actor& a, const Site& d, Type type) const {
    const auto& unit = a.orders.unit;
    if (!fortify::IsCombat(unit) || unit.owner == d.owner) return false;
    if (unit.embarked && !unit.fight_while_embarked && type != Type::melee && unit.domain != 1)
        return false;
    if (!a.GetCanAttackAfterMoving() && unit.HasMoved()) return false;
    return CanAttackTarget(a, unit.owner, &d, type);
}

// Linux XP2 RVA 0x2be0340
bool World::CanAttackTarget(const Actor& attacker, const Actor& defender, Type type) const {
    const auto& a = attacker.orders.unit;
    const auto& d = defender.orders.unit;
    if (!attacker.GetCanAttackAfterMoving() && a.HasMoved()) return false;
    if (type == Type::religious && a.religious_strength > 0) return d.religious_strength > 0;
    if (!fortify::IsCombat(a) || (!attacker.target_air && d.domain == 1)) return false;
    switch (type) {
    case Type::ranged:
    case Type::bombard: {
        if (a.ranged_combat <= 0 && a.bombard_combat <= 0) return false;
        bool valid = d.formation_class != 2 && d.formation_class != 1;
        if ((d.formation_class == 1 || d.embarked) && CanBypassCombatUnits(a)) valid = true;
        if (d.formation_class == 1 && defender.maintenance.unit.health.GetCombat(true) != 0 &&
            defender.GetFormationUnitCount() == 1) valid = true;
        if (!valid) return false;
        break;
    }
    case Type::melee:
        if (a.ranged_combat >= a.combat || a.bombard_combat >= a.combat ||
            (a.domain == 2 && d.embarked) || (a.domain != d.domain && !d.embarked)) return false;
        break;
    case Type::air:
        if (d.domain != 1 && (d.formation_class == 2 ||
            (a.bombard_combat <= 0 && a.ranged_combat <= 0))) return false;
        break;
    default: return false;
    }
    return CanAttackPlayer(attacker, a.owner, d.owner);
}

const Unit* World::best_defender(const Actor& a, PlotCoord location, Hash flags) const {
    const auto& unit = a.orders.unit;
    if (!CanAttackDomain(unit, 1)) flags |= 0x10;
    return placement(a).GetBestDefender(location, -1, unit.owner, &unit, flags);
}

// Linux XP2 RVA 0x28ccc20
bool World::TestPriorityTargetAttackInto(const Actor& a, PlotCoord location) const {
    if (a.GetAttacksRemaining() <= 0) return false;
    const auto& unit = a.orders.unit;
    const auto* site = placement(a).GetEnemyDistrict(location, unit.owner);
    if (site && site->defensible) return false;
    const auto* defender = best_defender(a, location, 0x29);
    if (!defender || fortify::IsCombat(*defender)) return false;
    return CanAttackTarget(a, actor(*defender), GetCombatType(&unit, defender));
}

// Linux XP2 RVA 0x28ccde0
bool World::TestRangedAttackInto(const Actor& a, PlotCoord location) const {
    if (a.GetAttacksRemaining() <= 0) return false;
    const auto& unit = a.orders.unit;
    auto type = preferred(unit);
    const auto* d = placement(a).GetEnemyDistrict(location, unit.owner);
    if (d && d->defensible) {
        if (type == Type::none) type = GetCombatType(&unit, d);
        return CanAttackTarget(a, *d, type);
    }
    const auto* defender = best_defender(a, location);
    if (!defender) return false;
    if (type == Type::none) type = GetCombatType(&unit, defender);
    return CanAttackTarget(a, actor(*defender), type);
}

// Linux XP2 RVA 0x2da6cc0
RangeAttack::RangeAttack(World& state) : BaseHandler(GetOperationHash()), world(state) {}

// Linux XP2 RVA 0x2da7770
Hash RangeAttack::GetOperationHash() {
    return 0x09d0292a;
}

// Linux XP2 RVA 0x2da6c50
std::unique_ptr<RangeAttack> RangeAttack::Create(World& state) {
    return std::make_unique<RangeAttack>(state);
}

// Linux XP2 RVA 0x2da6c20
bool RangeAttack::Register(Registry& registry, World& state) {
    return registry.Register(Create(state));
}

// Linux XP2 RVA 0x2da6c90
Id RangeAttack::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da7470
bool RangeAttack::MakeRequest(const Registry& registry, PlotCoord target, ops::Request& request) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return false;
    request.runtime_id = handler->GetType();
    request.parameters = handler->MakeParameters();
    static_cast<unit_operations::SingleLocation&>(*request.parameters).SetAsLocation(target.x, target.y);
    return true;
}

// Linux XP2 RVA 0x2da7530
std::shared_ptr<ops::Parameters> RangeAttack::MakeParameters() const {
    return std::make_shared<unit_operations::SingleLocation>();
}

// Linux XP2 RVA 0x2da6d80
bool RangeAttack::HasNecessaryVisionOfPlot(const Actor& a, PlotCoord from, PlotCoord to,
                                           Id range, bool indirect) const {
    const auto owner = a.orders.unit.owner;
    return world.sight.visibility.GetVisibility(owner).GetRevealedState(to) == visibility::State::visible &&
           (indirect || world.sight.CanSeePlot(&a.xp.state.unit, owner, range, from, to));
}

// Linux XP2 RVA 0x2da76b0
void RangeAttack::VisitRing(const Actor& a, const Map::Plot* plot, Targets& targets) const {
    if (plot && world.sight.visibility.GetVisibility(a.orders.unit.owner).GetRevealedState(plot->location)
                == visibility::State::visible)
        append_target(world, a, *plot, targets);
}

// The shared handler interface has no output map.
// Linux XP2 RVA 0x2da6de0
bool RangeAttack::CanStart(const ops::Manager& manager, const ops::Operation& request,
                           std::optional<PlotCoord>, bool visible_only) const {
    return CanStart(manager, request, visible_only, nullptr);
}

// Linux XP2 RVA 0x2da6de0
bool RangeAttack::CanStart(const ops::Manager& manager, const ops::Operation& request,
                           bool visible_only, Targets* out) const {
    const auto& unit = manager.unit;
    if (!unit.formation || !manager.formation) return false;
    const auto& a = world.actor(unit);
    if ((!a.GetCanAttackAfterMoving() && unit.HasMoved()) ||
        !CanFightWhileEmbarked(unit, Type::ranged) || unit.domain == 1 ||
        (unit.ranged_combat <= 0 && unit.bombard_combat <= 0)) return false;
    if (visible_only) return true;
    if (manager.FormationFriendlyCount() > manager.context.plot_unit_limit) return false;
    const auto from = manager.operations.location;
    const auto range = a.GetRange();
    const auto& map = world.placement(a).map;
    const auto target = request.parameters ? request.parameters->target : PlotCoord{-9999, -9999};
    if (target.IsValid()) {
        const auto modifiers = request.parameters->GetModifiers();
        if (Map::GetPlotDistance(from, target, map.GetGridWidth(), map.GetGridHeight(),
                                 map.IsWrapX(), map.IsWrapY()) > range ||
            !HasNecessaryVisionOfPlot(a, from, target, range, range > 2) ||
            !world.TestRangedAttackInto(a, target)) return false;
        if (modifiers != 16) return true;
        for (const auto* other : world.placement(a).occupants(target, unit.layer))
            if (other && fortify::IsCombat(*other)) return true;
        return false;
    }
    if (!out) return true;
    Targets targets;
    if (range >= 3) {
        for (Hash ring = 1; ring <= Hash(range); ++ring)
            map.IterateRing(from.x, from.y, ring, [&](const auto* plot) { VisitRing(a, plot, targets); });
    } else {
        const auto& roster = a.xp.state.unit;
        std::vector<unit_sight::PlotEntry> plots;
        world.sight.GetSightPlots(unit.owner, range, from.x, from.y, roster.CanSeeThroughFeatures(),
                                  roster.CanSeeThroughTerrain(), plots);
        for (const auto& entry : plots)
            if (entry.distance <= range) append_target(world, a, *map.GetPlot(entry.plot), targets);
    }
    const bool any = targets.any;
    // The result map's two array keys are written only for a nonempty list.
    if (!targets.plots.empty()) *out = std::move(targets);
    return any;
}

// Linux XP2 RVA 0x2da6cf0
bool RangeAttack::Update(ops::Manager& manager, const ops::Node& node, ops::ProcessingData& data) const {
    if (!node.parameters) throw std::invalid_argument("RangeAttack update requires SingleLocation");
    auto& a = world.actor(manager.unit);
    if (world.TestRangedAttackInto(a, node.parameters->target)) {
        world.RangedAttackInto(a, node.parameters->target);
        data.done = true;
    }
    return false;
}

// Linux XP2 RVA 0x2be01e0
Hash District::GetDefenseType() const {
    return damage.outer_damage == damage.outer_max || bypass ? garrison : outer;
}

// Partial, unit attacks against units or districts. The barbarian soft cap
// returns before the multiplier, and the inner ceiling precedes the XP bonus.
// Linux XP2 RVA 0x2bd93b0
Id CalculateExperienceEarned(const Results& r, bool attacking, bool kill) {
    auto* member = attacking ? r.attacker : r.defender;
    if (!member || !member->xp.CanEarnExperience() ||
        (!attacking && !fortify::IsCombat(member->orders.unit))) return 0;
    if (r.district) {
        if (!attacking) return 0;
        const bool capped = r.district->free_cities && member->xp.state.GetLevel() >= 2;
        const Id base = capped ? 1 : (kill ? 10 : 3);
        return ceil_q8(Id(Hash(base) * Hash(member->xp.GetExperienceModifier(true))));
    }
    if (!r.attacker || !r.defender) return 0;
    const auto& opponent = attacking ? *r.defender : *r.attacker;
    if (r.defender->orders.unit.owner != -1 &&
        (opponent.maintenance.unit.health.barbarian || opponent.free_cities) &&
        member->xp.state.GetLevel() >= 2) return 1;
    const auto& a = r.attacker->orders.unit;
    const bool melee = r.type != Type::ranged && r.type != Type::bombard;
    const Id attack = q8(melee ? a.combat : (r.type == Type::ranged ? a.ranged_combat : a.bombard_combat));
    const Id defense = q8(r.defender->orders.unit.combat);
    if (attack <= 0 || defense <= 0) return 0;
    const Id numerator = Id(Hash(attacking ? defense : attack) * (kill ? 2u : 1u));
    const auto ratio = Id((std::int64_t(numerator) * 256) / (attacking ? attack : defense));
    const auto base = ceil_q8(add(q8((melee ? 2 : 1) + attacking), ratio));
    return std::min(10, ceil_q8(Id(Hash(base) * Hash(member->xp.GetExperienceModifier(attacking)))));
}

void World::emit(Step step, const Results& r) const {
    if (effect) effect(step, r);
}

namespace {

// The physical strength helpers share the wounded, fuel, terrain and
// proposed-effect terms. Flanking, support, river and landing are melee only.
combat::MeleeUnit snapshot(const Actor& actor) {
    auto unit = actor.maintenance.unit.health;
    const auto& movement = actor.orders.unit;
    unit.remaining_moves_q8 = movement.GetMovesRemaining();
    unit.embarked = movement.embarked;
    unit.can_fight_embarked = movement.fight_while_embarked;
    unit.fortify_turns = fortify::GetFortifyTurns(actor.orders.operations);
    unit.combat_adjacency = false;
    unit.delayed_death = actor.orders.operations.IsDelayedDeath() || unit.delayed_death;
    return unit;
}

} // namespace

void World::strengths(Results& r, combat::MeleeContext context) {
    const auto& a = r.attacker->orders.unit;
    const bool ranged = r.type == Type::ranged;
    auto& attack = r.attack.strength;
    auto& defense = r.defense.strength;
    const bool melee = r.type == Type::melee;
    if (!melee) context.river_crossing = context.coastal_land = false;
    context.pass_results_to_modifiers = false;
    auto attacker = snapshot(*r.attacker);
    attacker.ignore_rivers = a.ignore_rivers;
    attacker.ignore_shores = a.ignore_shores;
    attack.base_q8 = q8(melee ? attacker.GetCombat(attacker.embarked && context.coastal_land)
                              : ranged ? a.ranged_combat : a.bombard_combat);
    if (r.defender) {
        const auto defender = snapshot(*r.defender);
        const auto& d = r.defender->orders.unit;
        if ((r.type == Type::bombard && d.domain == 2) || (ranged && a.domain == 2 && d.domain == 0))
            context.other_attack_q8 = add(context.other_attack_q8, q8(-17));
        defense.base_q8 = q8(d.combat);
        attack.modifier_q8 = combat::GetAttackStrengthModifier(attacker, defender, context);
        defense.modifier_q8 = combat::GetDefenseStrengthModifier(defender, attacker, context);
    } else {
        const auto& district = *r.district;
        combat::MeleeUnit opponent;
        opponent.barbarian = district.barbarian;
        if (ranged && a.domain != 0 && !r.attacker->ignore_district_penalty)
            context.other_attack_q8 = add(context.other_attack_q8, q8(-17));
        attack.modifier_q8 = combat::GetAttackStrengthModifier(attacker, opponent, context);
        defense.base_q8 = district.site.base_defense_q8;
        defense.modifier_q8 = district.defense_modifier_q8;
        if (const auto maximum = district.damage.garrison_max) {
            const Id percent = Id(Hash(district.damage.garrison_damage) * 100u) / maximum;
            const auto penalty = combat::GetStrengthReductionForDamage(percent,
                                    district.garrison_reduction_percent, 10);
            const Id bonus = add(context.other_defense_q8, combat::GetTerrainBonus(attacker, context));
            defense.modifier_q8 = add(defense.modifier_q8, Id(Hash(bonus) - Hash(penalty)));
        }
    }
}

void World::generate_unit(Results& r, Type type, Random* random) const {
    r.type = type;
    emit(Step::propose, r);
    strengths(r, modifiers ? modifiers(r) : combat::MeleeContext{});
    if (type == Type::bombard) emit(Step::forget, r);
    r.defense.damage_to = combat::CalculateUnitVsUnitDamage(r.defense.strength, r.attack.strength, random);
    const auto& defender = r.defender->maintenance.unit.health;
    r.defense.final_damage_to = add(defender.damage, r.defense.damage_to);
    if (type == Type::ranged) emit(Step::forget, r);
    r.attack.damage_to = r.attack.final_damage_to = 0;
    r.attacker_max = r.attacker->maintenance.unit.health.max_damage;
    r.defender_max = defender.max_damage;
    r.defender_xp = CalculateExperienceEarned(r, false, false);
    r.attacker_xp = CalculateExperienceEarned(r, true, r.defense.final_damage_to >= 100);
    r.advances = r.retaliates = false;
}

// Linux XP2 RVA 0x28d08c0
void World::GenerateRangedUnitVsUnitCombatResults(Results& r, Random* random) const {
    generate_unit(r, Type::ranged, random);
}

// Linux XP2 RVA 0x28d1750
void World::GenerateBombardUnitVsUnitCombatResults(Results& r, Random* random) const {
    generate_unit(r, Type::bombard, random);
}

// Partial, physical attacks. Adjacent support, player and religion effects are resolved inputs.
// Linux XP2 RVA 0x2bd8cc0
Id World::CalculateDamage(const Results& r, Hash defense, Random* random) const {
    const auto& d = *r.district;
    const auto& a = *r.attacker;
    const auto& attack = r.attack.strength;
    const auto& defend = r.defense.strength;
    DamageParameters p{add(attack.base_q8, attack.modifier_q8), add(defend.base_q8, defend.modifier_q8),
                       d.damage.garrison_max, d.damage.outer_damage, d.damage.outer_max, defense,
                       10, 1, 24, 5, 12, !d.urban_defenses && d.bypass && !d.prevent_bypass};
    if (!CanAttackTarget(a, d.site, r.type)) return 0;
    const auto value = c6::CalculateDamage(p, random);
    if (defense != outer || value <= 0) return value;
    Hash percent = 100;
    if (r.type == Type::melee) {
        const bool support = !d.urban_defenses && !d.prevent_melee && d.adjacent_wall_attack;
        if (!support && !d.permanent_wall_attack && !d.matching_religion_wall_attack) percent = 15;
    } else if (r.type == Type::ranged && !a.ignore_district_penalty) percent = 50;
    return Id(Hash(value) * percent) / 100;
}

// Linux XP2 RVA 0x291f920
bool District::HasMaxDamage() const {
    return damage.garrison_damage >= damage.garrison_max;
}

// Linux XP2 RVA 0x2be06d0
bool CanCapture(const Actor& a, const District&) {
    const auto& unit = a.orders.unit;
    const auto melee = snapshot(a).GetCombat();
    return unit.ranged_combat <= melee && unit.bombard_combat <= melee;
}

// Linux XP2 RVA 0x28d0110
void World::GenerateMeleeUnitVsDistrictCombatResults(Results& r, Random* random) const {
    auto& a = *r.attacker;
    auto& d = *r.district;
    const auto& unit = a.maintenance.unit.health;
    const auto& site = d.damage;
    r.type = Type::melee;
    r.district_owner = d.site.owner;
    r.district_major = sight.units.game.processor.players.at(r.district_owner).major;
    r.defense_type = d.GetDefenseType();
    emit(Step::propose, r);
    strengths(r, modifiers ? modifiers(r) : combat::MeleeContext{});
    emit(Step::forget, r);
    auto& attack = r.attack;
    auto& defense = r.defense;
    attack.damage_to = city_range_attack::Manager::CalculateDamage(
        add(defense.strength.base_q8, defense.strength.modifier_q8),
        add(attack.strength.base_q8, attack.strength.modifier_q8), random);
    defense.damage_to = CalculateDamage(r, garrison, random);
    r.outer = CalculateDamage(r, outer, random);
    attack.final_damage_to = add(unit.damage, attack.damage_to);
    defense.final_damage_to = add(site.garrison_damage, defense.damage_to);
    r.final_outer = add(site.outer_damage, r.outer);
    r.attacker_max = unit.max_damage;
    r.defender_max = site.garrison_max;
    r.outer_max = site.outer_max;
    if (attack.final_damage_to >= r.attacker_max && defense.final_damage_to >= r.defender_max) {
        const bool save_district = Id(Hash(attack.final_damage_to) - Hash(r.attacker_max)) >
                                   Id(Hash(defense.final_damage_to) - Hash(r.defender_max));
        auto& saved = save_district ? defense : attack;
        saved.final_damage_to = add(save_district ? r.defender_max : r.attacker_max, -1);
        saved.damage_to = Id(Hash(saved.final_damage_to) - Hash(save_district ? site.garrison_damage : unit.damage));
    }
    const bool lethal = defense.final_damage_to >= r.defender_max;
    r.defender_xp = 0;
    r.attacker_xp = CalculateExperienceEarned(r, true, lethal && site.city_center);
    r.advances = lethal && CanCapture(a, d) && (a.orders.unit.domain != 0 || !site.city_center || unit.major);
    r.retaliates = true;
    r.attacker_era = sight.units.game.players.at(a.orders.unit.owner).era;
    r.defender_era = sight.units.game.players.at(r.district_owner).era;
}

void World::generate_district(Results& r, Type type, Random* random) const {
    r.type = type;
    r.defense_type = r.district->GetDefenseType();
    emit(Step::propose, r);
    strengths(r, modifiers ? modifiers(r) : combat::MeleeContext{});
    emit(Step::forget, r);
    const auto& district = r.district->damage;
    r.defense.damage_to = CalculateDamage(r, garrison, random);
    r.defense.final_damage_to = add(district.garrison_damage, r.defense.damage_to);
    r.outer = CalculateDamage(r, outer, random);
    r.final_outer = add(district.outer_damage, r.outer);
    r.attack.damage_to = r.attack.final_damage_to = 0;
    r.attacker_max = r.attacker->maintenance.unit.health.max_damage;
    r.defender_max = district.garrison_max;
    r.outer_max = district.outer_max;
    r.attacker_xp = district.garrison_damage < district.garrison_max
        ? CalculateExperienceEarned(r, true, false) : 0;
    r.defender_xp = 0;
    r.attacker_era = sight.units.game.players.at(r.attacker->orders.unit.owner).era;
    r.defender_era = sight.units.game.players.at(r.district->site.owner).era;
    r.advances = r.retaliates = false;
}

// Linux XP2 RVA 0x28d0de0
void World::GenerateRangedUnitVsDistrictCombatResults(Results& r, Random* random) const {
    generate_district(r, Type::ranged, random);
}

// Linux XP2 RVA 0x28d1b80
void World::GenerateBombardUnitVsDistrictCombatResults(Results& r, Random* random) const {
    generate_district(r, Type::bombard, random);
}

// Partial, the two cases with an attacking unit.
// Linux XP2 RVA 0x28cf220
bool World::GenerateRangedCombatResults(Results* r, Random* random) const {
    if (!r || !r->attacker) return false;
    if (r->defender) GenerateRangedUnitVsUnitCombatResults(*r, random);
    else if (r->district) GenerateRangedUnitVsDistrictCombatResults(*r, random);
    else return false;
    return true;
}

// Linux XP2 RVA 0x28cf290
bool World::GenerateBombardCombatResults(Results* r, Random* random) const {
    if (!r || !r->attacker) return false;
    if (r->defender) GenerateBombardUnitVsUnitCombatResults(*r, random);
    else if (r->district) GenerateBombardUnitVsDistrictCombatResults(*r, random);
    else return false;
    return true;
}

// Partial, unit melee, religious, ranged, bombard and air with interceptor retreat.
// Linux XP2 RVA 0x28cdef0
bool World::GenerateCombatResults(Results& r, Random* random) const {
    if (r.type == Type::melee) {
        if (!GenerateMeleeCombatResults(&r, random)) return false;
    } else if (r.type == Type::religious) {
        if (!GenerateReligiousCombatResults(&r, random)) return false;
    } else if (r.type == Type::air) {
        if (!GenerateAirCombatResults(&r, random)) return false;
    } else if (r.type == Type::ranged) {
        if (!GenerateRangedCombatResults(&r, random)) return false;
    } else if (r.type == Type::bombard) {
        if (!GenerateBombardCombatResults(&r, random)) return false;
    } else return false;
    const auto retreat = [&](Actor* unit, combat::MemberDamage& hit, Id maximum, bool& flag) {
        if (!unit || hit.final_damage_to < maximum || !unit->retreat_when_killed) return;
        flag = true;
        if (find_retreat(*unit, true).IsValid()) {
            hit.final_damage_to = add(maximum, -1);
            hit.damage_to = Id(Hash(hit.final_damage_to) - Hash(unit->maintenance.unit.health.damage));
        }
    };
    retreat(r.attacker, r.attack, r.attacker_max, r.attacker_retreat);
    retreat(r.defender, r.defense, r.defender_max, r.retreat);
    auto& support = r.interceptor;
    retreat(support.actor, support.hit, support.maximum, support.retreat);
    return true;
}

// Explicit melee, ranged and bombard lack support members at 0x28cd150.
// Linux XP2 RVA 0x28ca120
bool World::GenerateCombatResults(Type type, Actor* attacker, Actor* defender, Results& r) const {
    if (!attacker || !defender) return false;
    r.attacker = attacker;
    r.defender = defender;
    r.district = nullptr;
    if (!r.location.IsValid()) r.location = defender->orders.operations.location;
    r.type = type;
    AddSupportMembers(&r, 0);
    return GenerateCombatResults(r, &gameplay);
}

// Linux XP2 RVA 0x28c9dd0
bool World::GenerateCombatResults(Type type, Actor* attacker, District* district, Results& r) const {
    if (!attacker || !district) return false;
    r.attacker = attacker;
    r.defender = nullptr;
    r.district = district;
    r.location = district->location;
    r.type = type;
    AddSupportMembers(&r, 0);
    return GenerateCombatResults(r, &gameplay);
}

// Linux XP2 RVA 0x28b93e0
void ChangeDamage(District* district, Id delta, Hash defense, Id owner, Id turn) {
    if (district) district->damage.ChangeDamage(defense, delta, owner, turn, district->effects);
}

// Linux XP2 RVA 0x28d89a0
void World::ResolveRangedUnitVsUnitCombat(const Results& r) const {
    if (!r.attacker || !r.defender) return;
    auto& a = *r.attacker;
    auto& d = *r.defender;
    const auto& map = placement(a).map;
    if (!map.GetPlot(r.location) && !map.GetPlot(d.orders.operations.location)) return;
    auto& target = d.maintenance.unit.health;
    combat::ChangeDamage(target, r.defense.damage_to, a.orders.unit.owner, health);
    a.xp.state.ChangeExperience(r.attacker_xp);
    d.xp.state.ChangeExperience(r.defender_xp);
    if (joint_war_xp) {
        joint_war_xp(d.orders.unit.owner, a.orders.unit.owner, r.location, r.defender_xp);
        joint_war_xp(a.orders.unit.owner, d.orders.unit.owner, r.location, r.attacker_xp);
    }
    if (target.IsDead()) {
        emit(Step::propose_melee, r);
        const bool captured = capture_allowed && capture_allowed(r) &&
            d.orders.unit.domain == a.orders.unit.domain && try_capture(r) == 1;
        if (!captured) {
            if (Hash(d.xp.state.unit.religion.IsRelicUponDeath()) == 0xb8cd57a7) emit(Step::create_relic, r);
            emit(Step::defeated, r);
            emit(Step::death_notice, r);
        }
        emit(Step::forget_melee, r);
    } else if (sight.units.game.config.IsAnyMultiplayer()) {
        emit(Step::multiplayer_notice, r);
    }
    a.orders.Clear();
    d.orders.Clear();
    a.maintenance.unit.SetEligibleToHeal(a.orders.unit.can_heal_after_action);
}

// Linux XP2 RVA 0x28d9280
void World::ResolveRangedUnitVsDistrictCombat(const Results& r) const {
    if (!r.attacker || !r.district) return;
    auto& a = *r.attacker;
    const auto& map = placement(a).map;
    if (!map.GetPlot(r.location) && !map.GetPlot(r.district->location)) return;
    const Id owner = a.orders.unit.owner;
    const Id turn = a.orders.context.turn;
    if (r.outer > 0 && r.district->damage.outer_max > 0)
        ChangeDamage(r.district, r.outer, outer, owner, turn);
    ChangeDamage(r.district, r.defense.damage_to, garrison, owner, turn);
    a.xp.state.ChangeExperience(r.attacker_xp);
    if (joint_war_xp) joint_war_xp(owner, r.district->site.owner, r.location, r.attacker_xp);
    a.orders.Clear();
    a.maintenance.unit.SetEligibleToHeal(a.orders.unit.can_heal_after_action);
}

// Partial, the two cases with an attacking unit.
// Linux XP2 RVA 0x28d5590
void World::ResolveRangedCombat(const Results& r) const {
    if (r.defender) ResolveRangedUnitVsUnitCombat(r);
    else if (r.district) ResolveRangedUnitVsDistrictCombat(r);
}

// Partial, unit-initiated melee, religious, ranged, bombard and air outcomes.
// Linux XP2 RVA 0x28cbbe0
void World::ResolveCombat(Results& r) const {
    auto& a = *r.attacker;
    if (r.type == Type::melee || r.type == Type::religious) {
        // Visibility selects a gameplay placement path before deaths change sight.
        const auto& local = sight.visibility.GetVisibility(sight.units.game.local_observer);
        r.individual_placement = local.IsVisible(r.location) || local.IsVisible(a.orders.operations.location) ||
            (r.defender && local.IsVisible(r.defender->orders.operations.location));
        if (r.type == Type::religious) ResolveReligiousCombat(r);
        else ResolveMeleeCombat(r);
    } else if (r.type == Type::air) ResolveAirCombat(r);
    else ResolveRangedCombat(r);
    a.ChangeAttacksRemaining(-1);
    if (!a.GetCanMoveAfterAttacking()) {
        auto& player = sight.units.players.at(a.orders.unit.owner).movement;
        if (a.GetAttacksRemaining() <= 0)
            player.FinishFormationMoves(a.orders.unit.formation.value(), reports);
        a.SyncMovesRemaining(player, reports);
    }
    if (r.defender && a.force_retreat) emit(Step::force_retreat, r);
    AwardPostCombatEffects(r);
    if (war && (r.defender || (r.district && r.type == Type::melee))) war->ApplyWarWeariness(r, placement(a));
    else emit(Step::weariness, r);
    if (r.defender && r.defender->orders.unit.activity == fortify::sentry) {
        r.defender->orders.Clear();
        r.defender->orders.SetActivityType(ops::awake);
    }
    emit(Step::stats, r);
    emit(Step::game_signal, r);
    emit(Step::player_signal, r);
}

// Linux XP2 RVA 0x28ccaf0
bool World::PriorityTargetAttackInto(Actor& a, PlotCoord location) const {
    const auto& unit = a.orders.unit;
    const auto type = unit.bombard_combat > unit.ranged_combat ? Type::bombard : Type::ranged;
    const auto* defender = best_defender(a, location, 0x29);
    Results r;
    if (!defender || !GenerateCombatResults(type, &a, &actor(*defender), r)) return false;
    r.defender->orders.SetAutomateType(-1);
    fortify::SetFortifyTurns(a.orders.operations, 0);
    a.maintenance.unit.health.fortify_turns = 0;
    a.orders.SetAutomateType(-1);
    a.orders.CompleteMovement();
    ResolveCombat(r);
    return true;
}

// Linux XP2 RVA 0x28cc5a0
bool World::RangedAttackInto(Actor& a, PlotCoord location) const {
    auto& manager = a.orders;
    const auto& unit = manager.unit;
    const auto type = unit.bombard_combat > unit.ranged_combat ? Type::bombard : Type::ranged;
    Results r;
    const auto* site = placement(a).GetEnemyDistrict(location, unit.owner);
    if (site && site->defensible) {
        if (!GenerateCombatResults(type, &a, &district(*site), r)) return false;
    } else {
        const auto* defender = best_defender(a, location);
        if (!defender || !GenerateCombatResults(type, &a, &actor(*defender), r)) return false;
        r.defender->orders.SetAutomateType(-1);
    }
    fortify::SetFortifyTurns(manager.operations, 0);
    a.maintenance.unit.health.fortify_turns = 0;
    a.maintenance.SetForfeitHiddenVisibility();
    manager.SetAutomateType(-1);
    manager.CompleteMovement();
    ResolveCombat(r);
    return true;
}

// Linux XP2 RVA 0x28cca30
bool World::RangedAttackInto(Actor& a, Id x, Id y) const {
    return RangedAttackInto(a, PlotCoord{x, y});
}

// Linux XP2 RVA 0x28cca60
bool World::RangedAttackInto(Actor& a, const Map::Plot* plot) const {
    return plot && RangedAttackInto(a, plot->location);
}

} // namespace c6::ranged_operations
