#include "GameCore/Combat/Ranged.hpp"

#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/Unit/Operations/Deploy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Combat/Melee.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Unit/Operations/ReligiousActions.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::ranged_operations {
namespace {

Id q8(Id value) { return Id(Hash(value) << 8); }
Id add(Id a, Id b) { return Id(Hash(a) + Hash(b)); }

bool in_range(const Map& map, PlotCoord from, PlotCoord dest, Id range) {
    return Map::GetPlotDistance(from, dest, map.GetGridWidth(), map.GetGridHeight(),
                                map.IsWrapX(), map.IsWrapY()) <= range;
}

} // namespace

// Linux XP2 RVA 0x2d955f0
Hash AirAttack::GetOperationHash() {
    return 0x1f633b1e;
}

// Linux XP2 RVA 0x2d94d60
AirAttack::AirAttack(World& state) : BaseHandler(GetOperationHash()), world(state) {}

// Linux XP2 RVA 0x2d94cf0
std::unique_ptr<AirAttack> AirAttack::Create(World& state) {
    return std::make_unique<AirAttack>(state);
}

// Linux XP2 RVA 0x2d94cc0
bool AirAttack::Register(Registry& registry, World& state) {
    return registry.Register(Create(state));
}

// Linux XP2 RVA 0x2d94d30
Id AirAttack::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d951b0
std::shared_ptr<ops::Parameters> AirAttack::MakeParameters() const {
    return std::make_shared<unit_operations::SingleLocation>();
}

// Linux XP2 RVA 0x2d95240
bool AirAttack::MakeRequest(const Registry& registry, PlotCoord target, ops::Request& request) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return false;
    request.runtime_id = handler->GetType();
    request.parameters = handler->MakeParameters();
    static_cast<unit_operations::SingleLocation&>(*request.parameters).SetAsLocation(target.x, target.y);
    return true;
}

// Linux XP2 RVA 0x2d94e50
bool AirAttack::CanStart(const ops::Manager& manager, const ops::Operation& order,
                         std::optional<PlotCoord>, bool visible_only,
                         unit_operations::Results* results) const {
    Targets targets;
    const bool allowed = CanStart(manager, order, visible_only, results ? &targets : nullptr);
    if (results) std::move(targets).Publish(*results);
    return allowed;
}

// Linux XP2 RVA 0x2d94e50
bool AirAttack::CanStart(const ops::Manager& manager, const ops::Operation& order,
                         std::optional<PlotCoord>, bool visible_only) const {
    return CanStart(manager, order, visible_only, nullptr);
}

// Linux XP2 RVA 0x2d94e50
bool AirAttack::CanStart(const ops::Manager& manager, const ops::Operation& order,
                         bool visible_only, Targets* out) const {
    const auto& unit = manager.unit;
    if (!fortify::IsCombat(unit) || unit.domain != 1) return false;
    if (visible_only) return true;
    const auto& a = world.actor(unit);
    const auto origin = manager.operations.location;
    const auto range = a.GetRange();
    const auto& map = world.placement(a).map;
    if (order.parameters && order.parameters->target.IsValid()) {
        const auto dest = order.parameters->target;
        return in_range(map, origin, dest, range) &&
               world.sight.visibility.GetVisibility(unit.owner).IsVisible(dest) &&
               world.TestAirAttackInto(a, dest);
    }
    if (!out || range < 0) return false;
    Targets targets;
    map.IterateNeighbors(origin.x, origin.y, range, [&](const auto* plot) {
        if (plot) VisitNeighbor(a, origin, range, *plot, targets);
    });
    if (targets.plots.empty()) return false;
    *out = std::move(targets);
    return out->any;
}

// Linux XP2 RVA 0x2d953f0
void AirAttack::VisitNeighbor(const Actor& a, PlotCoord origin, Id range, const Map::Plot& plot,
                              Targets& out) const {
    const auto dest = plot.location;
    const auto& rules = world.placement(a);
    if (!world.sight.visibility.GetVisibility(a.orders.unit.owner).IsVisible(dest) ||
        !in_range(rules.map, origin, dest, range)) return;
    const auto& site = rules.plot(dest).district;
    if (!site || !world.CanAttackTarget(a, *site, Type::air)) {
        const auto list = rules.occupants(dest, 0);
        bool candidate = false;
        for (const auto* unit : list)
            if (unit) candidate |= world.CanAttackTarget(a, world.actor(*unit), Type::air);
        if (!candidate && (!list.empty() || !world.CanAttackPlot(&a, &plot))) return;
    }
    out.plots.push_back(plot.index);
    const bool legal = world.TestAirAttackInto(a, dest);
    out.types.push_back(legal ? 0x34fec04du : 0u);
    out.any |= legal;
}

// Linux XP2 RVA 0x2d94d90
bool AirAttack::Update(ops::Manager& manager, const ops::Node& node, ops::ProcessingData& data) const {
    if (!node.parameters) throw std::invalid_argument("AirAttack requires SingleLocation");
    // Resolution may clear the queue containing this node.
    const auto previous = node.previous_activity;
    const auto dest = node.parameters->target;
    auto& a = world.actor(manager.unit);
    if (world.TestAirAttackInto(a, dest)) world.AirAttackInto(a, dest);
    data.done = true;
    if (!manager.operations.IsDelayedDeath() && previous == ops::intercept)
        manager.SetActivityType(ops::intercept);
    return false;
}

// Linux XP2 RVA 0x2aa6fd0
bool World::AreTeamsFriendly(const Actor& a, Id target) const {
    const auto& players = placement(a).players;
    if (!relations || !players.contains(target) || !players.at(target).valid) return false;
    const auto friendly = [&](Id owner, Id other) {
        return relations->HasDeclaredFriendship(owner, other) || relations->IsAllied(owner, other) ||
               relations->IsPermanentlyAllied(owner, other);
    };
    const auto owner = a.orders.unit.owner;
    const auto first = players.at(owner).team;
    const auto second = players.at(target).team;
    if (first == -1 || second == -1) return friendly(owner, target);
    const auto& living = sight.units.game.lists.alive;
    for (Id x : living) {
        if (players.at(x).team != first) continue;
        for (Id y : living)
            if (x != y && players.at(y).team == second && friendly(x, y)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2be0660
bool World::CanAttackPlot(const Actor* a, const Map::Plot* plot) const {
    if (!a || !plot) return false;
    const auto& tile = sight.tiles.plots.at(plot->index);
    const Id owner = a->orders.unit.owner;
    return tile.owner != -1 && tile.owner != owner && !tile.impassable &&
           CanAttackPlayer(*a, owner, tile.owner);
}

bool World::meets_air_health_threshold(const Actor& a, Id incoming) const {
    const auto& unit = a.orders.unit;
    bool advanced = false;
    if (air_pillage && air_pillage->players.contains(unit.owner)) {
        const auto& effects = air_pillage->players.at(unit.owner).units;
        auto it = effects.find(a.orders.context.unit_id);
        advanced = it != effects.end() && it->second.GetAdvancedPillaging();
    }
    const auto damage = add(a.maintenance.unit.health.damage, incoming);
    const auto percent = Id(Hash(damage) * 100u) / 100;
    return 100 - percent >= (advanced ? 1 : 50);
}

// Linux XP2 RVA 0x2be0d80
bool World::CanUseWMD(const Actor& a, Results* results) const {
    const auto& units = sight.units;
    if (units.types.at(a.orders.unit.type).wmd_capable) return true;
    const auto& abilities = units.abilities;
    const auto ability = std::ranges::find(abilities, 0x14a05859u, &unit_upgrade::Ability::hash);
    if (ability != abilities.end() && a.xp.state.unit.veteran.HasAbility(Id(ability - abilities.begin())))
        return true;
    if (results) results->wmd_status = WMDStatus::incapable;
    return false;
}

// Linux XP2 RVA 0x2be0cb0
bool World::CanDeployWMD(const Actor* a, Id incoming, Results* results) const {
    WMDStatus status = WMDStatus::deployed;
    if (!a) status = WMDStatus::no_attacker;
    else if (!CanUseWMD(*a, nullptr)) status = WMDStatus::incapable;
    else if (!meets_air_health_threshold(*a, incoming)) status = WMDStatus::intercepted;
    if (results) results->wmd_status = status;
    return status == WMDStatus::deployed;
}

// Linux XP2 RVA 0x2be0af0
bool World::CanAirPillage(const Actor& a, Id incoming, PlotCoord dest) const {
    const auto& unit = a.orders.unit;
    if (!fortify::IsCombat(unit) || unit.domain != 1 || unit.bombard_combat <= 0 ||
        unit.bombard_combat <= unit.ranged_combat) return false;
    if (!meets_air_health_threshold(a, incoming)) return false;
    const auto* plot = sight.tiles.map.GetPlot(dest);
    if (!plot) return false;
    const auto& tile = sight.tiles.plots.at(plot->index);
    if (tile.owner == unit.owner) return false;
    const auto& p = placement(a).plot(dest);
    if (p.district && p.district->complete &&
        !sight.tiles.defs.districts.at(p.district_type).internal_only &&
        CanAttackPlayer(a, unit.owner, p.district->owner)) return true;
    if (tile.GetImprovementType() == -1 || tile.IsImprovementPillaged()) return false;
    if (!air_pillage) throw std::logic_error("Air pillage requires improvement ownership");
    const Id owner = air_pillage->build.game.plots.at(plot->index).GetImprovementOwner();
    return owner != unit.owner && !tile.impassable && CanAttackPlayer(a, unit.owner, owner);
}

// Linux XP2 RVA 0x28ce260
bool World::TestAirAttackInto(const Actor& a, PlotCoord dest) const {
    if (a.GetAttacksRemaining() <= 0) return false;
    const auto& unit = a.orders.unit;
    const auto& rules = placement(a);
    const auto* d = rules.GetEnemyDistrict(dest, unit.owner);
    if (d && d->defensible && d->complete && !AreTeamsFriendly(a, d->owner) &&
        CanAttackTarget(a, *d, GetCombatType(&unit, d))) return true;
    const auto* defender = rules.GetBestDefender(dest, -1, unit.owner, &unit, 8);
    if (!defender) return CanAirPillage(a, 0, dest);
    return !AreTeamsFriendly(a, defender->owner) &&
           CanAttackTarget(a, actor(*defender), GetCombatType(&unit, defender));
}

// Linux XP2 RVA 0x28ce3a0
bool World::TestAirAttackInto(const Actor& a, Id x, Id y) const {
    return TestAirAttackInto(a, PlotCoord{x, y});
}

// Linux XP2 RVA 0x28ce3d0
bool World::TestAirAttackInto(const Actor& a, const Map::Plot* plot) const {
    return plot && TestAirAttackInto(a, plot->location);
}

// Linux XP2 RVA 0x2c28960
Id Actor::GetAntiAirCombat() const {
    const auto& unit = maintenance.unit.health;
    Id base = unit.anti_air_combat;
    if (base <= 0) return base;
    if (unit.formation == combat::MilitaryFormation::corps || unit.formation == combat::MilitaryFormation::army)
        base = add(base, 7);
    base = add(base, std::max(0, anti_air_modifier));
    return base > 0 ? add(base, unit.GetEraStrengthModifier()) : base;
}

Id World::support_modifier(const Unit& defender, const Unit& attacker) const {
    Results r{&actor(attacker), &actor(defender), nullptr, {-9999, -9999}, Type::air};
    auto context = modifiers ? modifiers(r) : combat::MeleeContext{};
    context.pass_results_to_modifiers = false;
    auto unit = r.defender->maintenance.unit.health;
    unit.combat_adjacency = false;
    unit.fortify_turns = fortify::GetFortifyTurns(r.defender->orders.operations);
    return combat::GetDefenseStrengthModifier(unit, r.attacker->maintenance.unit.health, context);
}

// Linux XP2 RVA 0x2bdff40
bool World::IsBetterAntiAirThan(const Unit* candidate, const Unit* best, const Unit* attacker) const {
    if (!best) return true;
    if (!candidate) return false;
    const auto score = [&](const Unit& u) {
        return add(q8(actor(u).GetAntiAirCombat()), attacker ? support_modifier(u, *attacker) : 0);
    };
    const Id value = score(*candidate);
    return value > score(*best);
}

// Linux XP2 RVA 0x28cd8b0
const Unit* World::GetBestAntiAir(const movement::Placement& rules, PlotCoord dest, const Unit* excluded,
                                  Id defender_owner, Id attacker_owner, const Unit* attacker, Hash flags) const {
    const Id layer = attacker ? attacker->layer : 0;
    const auto center = rules.occupants(dest, layer);
    const bool visibility = attacker_owner != -1 && (flags & 0x40) && rules.players.at(attacker_owner).visibility;
    const Unit* best = nullptr;
    const auto scan = [&](movement::Occupants list) {
        for (const auto* u : list) {
            if (!u || rules.delayed_death(*u) || u->owner == attacker_owner ||
                actor(*u).maintenance.unit.health.anti_air_combat <= 0 ||
                (u->embarked && !u->fight_while_embarked) ||
                (defender_owner != -1 && u->owner != defender_owner) ||
                ((flags & 1) && attacker_owner != -1 && !rules.IsAtWarWith(u->owner, attacker_owner)) ||
                (visibility && !rules.IsUnitVisible(attacker_owner, u, 0)) ||
                ((flags & 4) && (!u->CanMove() || u->IsCargo()))) continue;
            if (IsBetterAntiAirThan(u, best, attacker) && u != excluded) best = u;
        }
    };
    scan(center);
    if (best) return best;
    for (Id dir = 0; dir < 6; ++dir)
        scan(rules.occupants(rules.map.GetAdjacentPlotLocation(dest, dir), layer));
    return best;
}

// Linux XP2 RVA 0x28cd150
void World::AddSupportMembers(Results* r, Hash flags) const {
    if (!r) return;
    const Type type = r->type == Type::none ? GetCombatTypeFromMembers(*r) : r->type;
    r->ClearSupportMembers();
    if (!r->attacker || (type != Type::air && type != Type::icbm)) return;
    const auto& a = r->attacker->orders.unit;
    const auto* defender = !r->district && r->defender ? &r->defender->orders.unit : nullptr;
    auto location = r->GetLocation();
    if (!location.IsValid()) location = r->GetLocation(Slot::defender);
    if (!location.IsValid()) return;
    const auto& rules = placement(*r->attacker);
    deploy_operations::Patrol patrol{rules, [&](const Unit& d, const Unit& u) { return support_modifier(d, u); }};
    if (defender || type != Type::icbm) {
        if (auto* i = patrol.GetBestInterceptor(location, defender, -1, a.owner, &a, flags)) {
            auto& member = actor(*i);
            if (!defender) member.orders.SetAutomateType(-1);
            r->SetUnit(Slot::interceptor, &member);
        }
    }
    if (auto* u = GetBestAntiAir(rules, location, defender, -1, a.owner, &a, flags))
        r->SetUnit(Slot::anti_air, &actor(*u));
}

// Linux XP2 RVA 0x28cdcb0
bool World::AirAttackInto(Actor& a, PlotCoord dest) const {
    Results r{&a, nullptr, nullptr, dest, Type::air};
    const auto& unit = a.orders.unit;
    const auto& rules = placement(a);
    bool pillage = false;
    const auto* site = rules.GetEnemyDistrict(dest, unit.owner);
    if (site && site->defensible) r.SetDistrict(Slot::defender, &district(*site));
    else {
        const Hash flags = CanAttackDomain(unit, 1) ? 9 : 0x19;
        if (auto* d = rules.GetBestDefender(dest, -1, unit.owner, &unit, flags)) {
            r.SetUnit(Slot::defender, &actor(*d));
            r.defender->orders.SetAutomateType(-1);
        } else if (unit.bombard_combat > unit.ranged_combat) {
            if (site) pillage = true;
            else {
                const auto& tile = sight.tiles.plots.at(sight.tiles.map.GetPlotIndex(dest));
                pillage = tile.GetImprovementType() != -1 && !tile.IsImprovementPillaged();
            }
        }
    }
    AddSupportMembers(&r, 0);
    if (r.interceptor.actor) r.interceptor.actor->orders.SetAutomateType(-1);
    if (!GenerateCombatResults(r, &gameplay) && !pillage) return false;
    ResolveCombat(r);
    return true;
}

// Linux XP2 RVA 0x28ce200
bool World::AirAttackInto(Actor& a, Id x, Id y) const {
    return AirAttackInto(a, PlotCoord{x, y});
}

// Linux XP2 RVA 0x28ce230
bool World::AirAttackInto(Actor& a, const Map::Plot* plot) const {
    return plot && AirAttackInto(a, plot->location);
}

// A proposal targets one support unit at a time. The two members act in this
// order even when the first hit would take the attacker to zero health.
Id World::generate_support(Results& r, Random* random, bool location) const {
    const auto& health = r.attacker->maintenance.unit.health;
    combat::Strength attack{q8(health.GetCombat(true)), 0};
    Id incoming = 0;
    for (auto* support : {&r.interceptor, &r.anti_air}) {
        if (!support->actor) continue;
        auto& d = *support->actor;
        const auto& defender = d.maintenance.unit.health;
        const bool intercept = support == &r.interceptor;
        Results pair{r.attacker, &d, nullptr, r.location, intercept ? Type::melee : Type::ranged};
        pair.execution = r.execution;
        emit(Step::propose, pair);
        const auto proposal = proposals ? proposals->ProposeCombat(
            {health, defender, sight.tiles.map.GetPlot(r.location), combat::CombatType(pair.type)}) : 0;
        const Id base = intercept ? defender.GetCombat(false) : d.GetAntiAirCombat();
        auto context = modifiers ? modifiers(pair) : combat::MeleeContext{};
        if (proposals) {
            context.proposals = proposals;
            context.proposal_id = proposal;
        }
        strengths(pair, context);
        attack.modifier_q8 = pair.attack.strength.modifier_q8;
        const combat::Strength defense{q8(base), pair.defense.strength.modifier_q8};
        auto& hit = support->hit;
        const Id damage = combat::CalculateUnitVsUnitDamage(attack, defense, random);
        incoming = add(incoming, damage);
        if (intercept) {
            const Id counter = combat::CalculateUnitVsUnitDamage(defense, attack, random);
            hit.SetDamageTo(counter);
            hit.SetFinalDamageTo(add(defender.damage, counter));
            hit.SetMaxHitPoints(defender.max_damage);
        }
        hit.SetDamageFrom(damage);
        hit.SetCombatStrength(base);
        hit.SetStrengthModifier(defense.RoundedModifier());
        if (intercept) {
            // The attacker XP call reads the old final damage before the combined hit is stored.
            if (location) r.attack.SetExperience(CalculateExperienceEarned(pair, true, r.attack.GetFinalDamageTo() >= 100));
            hit.SetExperience(CalculateExperienceEarned(pair, false,
                (location || !r.defender) && hit.GetFinalDamageTo() >= 100));
        } else if (defender.GetCombat(false) > 0) {
            const Id xp = CalculateExperienceEarned(pair, false, false);
            if (location) r.defense.SetExperience(xp);
            else hit.SetExperience(xp);
        }
        if (proposals) proposals->ForgetCombat(proposal);
        emit(Step::forget, pair);
    }
    const combat::MemberDamage total{attack, incoming, add(health.damage, incoming)};
    if (location) r.attack.StoreHit(total);
    else static_cast<combat::MemberDamage&>(r.attack) = total;
    r.attack.SetMaxHitPoints(health.max_damage);
    return incoming;
}

void World::generate_air_strike(Results& r, Type type) const {
    r.type = type;
    emit(Step::propose, r);
    const auto& health = r.attacker->maintenance.unit.health;
    // In addition to the ordinary modifier for existing wounds, XP2 applies
    // a reduction based on wounds including both pending support hits.
    const Id penalty = health.no_reduction_for_damage ? 0 : combat::GetStrengthReductionForDamage(
        Id(Hash(r.attack.final_damage_to) * 100u) / 100, health.reduction_percent);
    const auto base = r.attack.strength.base_q8;
    strengths(r, modifiers ? modifiers(r) : combat::MeleeContext{});
    if (type == Type::melee || type == Type::none) r.attack.strength.base_q8 = base;
    r.attack.strength.modifier_q8 = Id(Hash(r.attack.strength.modifier_q8) - Hash(penalty));
    emit(Step::forget, r);
}

// Linux XP2 RVA 0x28d2a40
void World::GenerateAirUnitVsUnitCombatResults(Results& r, Random* random) const {
    const auto& d = *r.defender;
    const auto& unit = d.orders.unit;
    const auto& health = d.maintenance.unit.health;
    const auto& types = sight.units.types;
    const bool fighter = Hash(unit.type) < types.size() &&
                         types[unit.type].promotion_class == "PROMOTION_CLASS_AIR_FIGHTER";
    const Id anti = d.GetAntiAirCombat();
    const Id base = fighter ? health.GetCombat(true) : (anti > 0 ? anti : unit.combat);
    generate_support(r, random);
    const auto& a = r.attacker->orders.unit;
    Type type = Type::melee;
    if (unit.domain != 1) {
        if (a.ranged_combat > a.bombard_combat) type = Type::ranged;
        else if (a.bombard_combat > a.ranged_combat) type = Type::bombard;
        else type = Type::none;
    }
    generate_air_strike(r, type);
    r.defense.strength.base_q8 = q8(base);
    r.defense.damage_to = combat::CalculateUnitVsUnitDamage(r.defense.strength, r.attack.strength, random);
    r.defense.final_damage_to = add(health.damage, r.defense.damage_to);
    r.defense.damage_from = 0;
    if (fighter || anti > 0) {
        r.defense.damage_from = combat::CalculateUnitVsUnitDamage(r.attack.strength, r.defense.strength, random);
        r.attack.damage_to = add(r.attack.damage_to, r.defense.damage_from);
        r.attack.final_damage_to = add(r.attack.final_damage_to, r.defense.damage_from);
    }
    r.defense.maximum = health.max_damage;
    r.defense.xp = CalculateExperienceEarned(r, false, false);
    r.attack.xp = CalculateExperienceEarned(r, true, r.defense.final_damage_to >= 100);
    r.advances = false;
    r.retaliates = type == Type::melee;
    r.type = Type::air;
}

// Linux XP2 RVA 0x28d3a60
void World::GenerateAirUnitVsDistrictCombatResults(Results& r, Random* random) const {
    generate_support(r, random);
    const auto& a = r.attacker->orders.unit;
    const auto& d = *r.district;
    const auto type = a.ranged_combat > a.bombard_combat ? Type::ranged :
                      a.bombard_combat > a.ranged_combat ? Type::bombard : Type::melee;
    r.defense_type = GetDefenseType(d, *r.attacker);
    generate_air_strike(r, type);
    r.defense.damage_to = CalculateDamage(r, TurnDistrict::garrison, random);
    r.defense.outer = CalculateDamage(r, TurnDistrict::outer, random);
    r.defense.final_damage_to = add(d.damage.garrison_damage, r.defense.damage_to);
    r.defense.final_outer = add(d.damage.outer_damage, r.defense.outer);
    r.defense.maximum = d.damage.garrison_max;
    r.defense.outer_max = d.damage.outer_max;
    r.attack.xp = d.HasMaxDamage() ? 0 : CalculateExperienceEarned(r, true, r.attack.final_damage_to >= 100);
    r.defense.xp = 0;
    r.advances = r.retaliates = false;
    r.attack.era = sight.units.game.players.at(a.owner).era;
    r.defense.era = sight.units.game.players.at(d.site.owner).era;
    r.type = Type::air;
}

// Linux XP2 RVA 0x28d20e0
bool World::GenerateAirUnitVsLocationCombatResults(Results& r, Random* random) const {
    const Id incoming = generate_support(r, random, true);
    if (r.wmd != UINT32_MAX) (void)CanDeployWMD(r.attacker, incoming, &r);
    else if (CanAirPillage(*r.attacker, incoming, r.location)) r.SetLocationIsPillaged(true);
    return true;
}

// Linux XP2 RVA 0x28cf2f0
bool World::GenerateAirCombatResults(Results* r, Random* random) const {
    if (!r) return false;
    if (r->wmd != UINT32_MAX) return GenerateAirUnitVsLocationCombatResults(*r, random);
    switch (r->GetVersusType()) {
    case 0xadac056f: GenerateAirUnitVsLocationCombatResults(*r, random); break;
    case 0xc2f3d823: GenerateAirUnitVsDistrictCombatResults(*r, random); break;
    case 0x58e7998b: GenerateAirUnitVsUnitCombatResults(*r, random); break;
    default: return false;
    }
    return true;
}

// Linux XP2 RVA 0x28c9640
void World::SendUnitDeathNotification(const Results& r, Slot victim, Slot victor) const {
    const auto& unit = *r.GetUnit(victim);
    const auto* other = r.GetUnit(victor);
    if (unit_notification) unit_notification(unit.orders.unit.owner, 0x3f11d594, r.GetLocation());
    else emit(victim == Slot::attacker ? Step::attacker_death_notice :
              victim == Slot::interceptor ? Step::interceptor_death_notice : Step::death_notice, r);
    if (unit_killed) unit_killed(unit, other);
}

void World::air_relic(const Results& r, Slot victim) const {
    const auto& unit = r.GetUnit(victim)->xp.state.unit;
    if (Hash(unit.religion.IsRelicUponDeath()) != relics::governor) return;
    if (religious && religious->actions.relics)
        religious->actions.relics(unit.owner).CreateRelic(unit.operations.location, relics::governor);
    else emit(Step::create_relic, r);
}

void World::air_defeat_event(const Results& r, Slot victim, Slot victor) const {
    if (unit_defeated) unit_defeated(0x754cbd1b, *r.GetUnit(victim), *r.GetUnit(victor));
    else emit(victim == Slot::attacker ? Step::attacker_defeated :
              victim == Slot::interceptor ? Step::interceptor_defeated : Step::defeated, r);
}

// Linux XP2 RVA 0x28dbaf0
void World::ResolveInterceptorKilledByAttacker(const Results& r) const {
    air_defeat_event(r, Slot::interceptor, Slot::attacker);
    air_relic(r, Slot::interceptor);
    SendUnitDeathNotification(r, Slot::interceptor, Slot::attacker);
}

// Linux XP2 RVA 0x28dbd80
void World::ResolveAttackerKilledByInterceptor(const Results& r) const {
    air_relic(r, Slot::attacker);
    air_defeat_event(r, Slot::attacker, Slot::interceptor);
    SendUnitDeathNotification(r, Slot::attacker, Slot::interceptor);
}

void World::air_multiplayer_notice(const Results& r, Slot recipient) const {
    if (!sight.units.game.config.IsAnyMultiplayer()) return;
    const auto& orders = r.GetUnit(recipient)->orders;
    if (unit_notification) unit_notification(orders.unit.owner, 0x1ed7d191, orders.operations.location);
    else emit(recipient == Slot::interceptor ? Step::interceptor_multiplayer_notice :
              recipient == Slot::anti_air ? Step::anti_air_multiplayer_notice : Step::multiplayer_notice, r);
}

// Linux XP2 RVA 0x28dbff0
void World::ResolveNonFatalAttackerInterception(const Results& r) const {
    emit(Step::interception, r);
    air_multiplayer_notice(r, Slot::interceptor);
}

// Linux XP2 RVA 0x28dc2f0
void World::ResolveAttackerKilledByAntiAir(const Results& r) const {
    air_relic(r, Slot::attacker);
    air_defeat_event(r, Slot::attacker, Slot::anti_air);
    SendUnitDeathNotification(r, Slot::attacker, Slot::anti_air);
    air_multiplayer_notice(r, Slot::anti_air);
}

// Linux XP2 RVA 0x28dc670
void World::ResolveNonFatalAttackerAntiAir(const Results& r) const {
    emit(Step::anti_air, r);
    air_multiplayer_notice(r, Slot::anti_air);
}

namespace {

// The resolvers attribute the fatal hit before the first health callback.
std::optional<Slot> attacker_loss(const Results& r) {
    const auto& unit = r.attacker->maintenance.unit.health;
    Id damage = add(unit.damage, r.GetDamageFrom(Slot::interceptor));
    if (damage >= unit.max_damage) return Slot::interceptor;
    damage = add(damage, r.GetDamageFrom(Slot::anti_air));
    if (damage >= unit.max_damage) return Slot::anti_air;
    if (r.defender && add(damage, r.GetDamageFrom(Slot::defender)) >= unit.max_damage) return Slot::defender;
    return {};
}

} // namespace

void World::resolve_support(const Results& r, std::optional<Slot> loss, bool unit_target) const {
    auto& a = *r.attacker;
    if (auto* i = r.interceptor.actor) {
        const Id owner = i->orders.unit.owner;
        // The manager receives the interceptor's own owner for this damage.
        combat::ChangeDamage(i->maintenance.unit.health, r.GetDamageTo(Slot::interceptor), owner, health);
        i->xp.state.ChangeExperience(r.interceptor.hit.xp);
        if (joint_war_xp)
            joint_war_xp(i->orders.unit.owner, a.orders.unit.owner, r.location, r.interceptor.hit.xp);
        if (i->maintenance.unit.health.IsDead()) ResolveInterceptorKilledByAttacker(r);
        else if (loss == Slot::interceptor) ResolveAttackerKilledByInterceptor(r);
        else ResolveNonFatalAttackerInterception(r);
    }
    if (loss == Slot::interceptor) return;
    if (r.anti_air.actor) {
        if (loss == Slot::anti_air) ResolveAttackerKilledByAntiAir(r);
        else ResolveNonFatalAttackerAntiAir(r);
    }
    if (!unit_target || loss == Slot::anti_air) return;
    if (loss == Slot::defender) {
        air_relic(r, Slot::attacker);
        air_defeat_event(r, Slot::attacker, Slot::defender);
        SendUnitDeathNotification(r, Slot::attacker, Slot::defender);
    } else if (r.defender->maintenance.unit.health.IsDead()) {
        air_relic(r, Slot::defender);
        air_defeat_event(r, Slot::defender, Slot::attacker);
        SendUnitDeathNotification(r, Slot::defender, Slot::attacker);
    } else air_multiplayer_notice(r, Slot::defender);
}

// Linux XP2 RVA 0x28da4f0
void World::ResolveAirUnitVsUnitCombat(const Results& r) const {
    if (!r.attacker || !r.defender) return;
    auto& a = *r.attacker;
    auto& d = *r.defender;
    const auto& map = placement(a).map;
    if (!map.GetPlot(r.location) && !map.GetPlot(d.orders.operations.location)) return;
    const auto loss = attacker_loss(r);
    combat::ChangeDamage(d.maintenance.unit.health, r.defense.damage_to, a.orders.unit.owner, health);
    combat::ChangeDamage(a.maintenance.unit.health, r.attack.damage_to, d.orders.unit.owner, health);
    resolve_support(r, loss, true);
    a.xp.state.ChangeExperience(r.attack.xp);
    d.xp.state.ChangeExperience(r.defense.xp);
    if (joint_war_xp) {
        joint_war_xp(d.orders.unit.owner, a.orders.unit.owner, r.location, r.defense.xp);
        joint_war_xp(a.orders.unit.owner, d.orders.unit.owner, r.location, r.attack.xp);
    }
    a.orders.Clear();
    d.orders.Clear();
    a.maintenance.unit.SetEligibleToHeal(a.orders.unit.can_heal_after_action);
    auto& player = sight.units.players.at(a.orders.unit.owner).movement;
    player.FinishFormationMoves(a.orders.unit.formation.value(), reports);
    a.SyncMovesRemaining(player, reports);
}

// Linux XP2 RVA 0x28db470
void World::ResolveAirUnitVsDistrictCombat(const Results& r) const {
    if (!r.attacker || !r.district) return;
    auto& a = *r.attacker;
    const auto& map = placement(a).map;
    if (!map.GetPlot(r.location) && !map.GetPlot(r.district->location)) return;
    const auto loss = attacker_loss(r);
    combat::ChangeDamage(a.maintenance.unit.health, r.attack.damage_to, r.district->site.owner, health);
    resolve_support(r, loss);
    const Id owner = a.orders.unit.owner, turn = a.orders.context.turn;
    if (r.defense.outer > 0 && r.district->damage.outer_max > 0)
        ChangeDamage(r.district, r.defense.outer, TurnDistrict::outer, owner, turn);
    ChangeDamage(r.district, r.defense.damage_to, TurnDistrict::garrison, owner, turn);
    a.xp.state.ChangeExperience(r.attack.xp);
    if (joint_war_xp) joint_war_xp(owner, r.district->site.owner, r.location, r.attack.xp);
    a.orders.Clear();
    a.maintenance.unit.SetEligibleToHeal(a.orders.unit.can_heal_after_action);
}

void World::pillage_location(const Results& r, const Map::Plot& plot) const {
    if (!air_pillage) throw std::logic_error("Air pillage requires the pillage manager");
    auto& p = *air_pillage;
    auto& unit = r.attacker->xp.state.unit;
    const auto& tile = p.build.yields.plots.at(plot.index);
    const Id improvement = tile.GetImprovementType();
    Id building = -1, district = -1;
    if (improvement != -1) {
        auto* stats = p.players.at(unit.owner).stats;
        if (!stats) throw std::logic_error("Air pillage requires player stats");
        p.SetImprovementPillaged(&plot, true, unit.owner);
        stats->ChangeNumPillagedTiles(1);
    } else {
        auto& players = p.build.game.players;
        if (!players.contains(tile.owner)) return;
        auto& cities = players.at(tile.owner).cities;
        if (!cities.contains(tile.city_id)) return;
        auto& city = cities.at(tile.city_id);
        auto* roster = city.queue.effects.districts;
        auto* work = roster ? roster->EditDistrictAt(plot.location) : nullptr;
        if (!work) return;
        building = p.first_pillagable_building(city, *work);
        if (building != -1) {
            city.buildings.SetPillaged(building, true, false, unit.owner, city.queue,
                                       p.production_cost(city, building));
        } else {
            district = work->GetType();
            if (!work->state.complete || work->IsPillaged() ||
                p.build.yields.defs.districts.at(district).internal_only) return;
            roster->SetPillaged(district, plot.location, true, unit.owner, -1, city.queue);
        }
    }
    if (p.on_pillage) p.on_pillage(unit, improvement, building, district, plot.index);
}

// Linux XP2 RVA 0x28d9cf0
void World::ResolveAirUnitVsLocationCombat(const Results& r) const {
    const auto* plot = sight.tiles.map.GetPlot(r.location);
    if (!r.attacker || !plot) return;
    auto& a = *r.attacker;
    const auto loss = attacker_loss(r);
    combat::ChangeDamage(a.maintenance.unit.health, r.GetDamageTo(Slot::attacker), -1, health);
    resolve_support(r, loss);
    if (r.wmd != UINT32_MAX && r.wmd_status == WMDStatus::deployed) {
        if (!detonate_wmd) throw std::logic_error("Missing DetonateWMD binding");
        detonate_wmd(a.orders.unit.owner, r.wmd, r.location);
    } else if (r.wmd_status == WMDStatus::intercepted) {
        if (!change_weapon_count) throw std::logic_error("Missing ChangeWeaponCount binding");
        change_weapon_count(a.orders.unit.owner, r.wmd, -1);
    }
    Id owner = -1;
    if (r.location_pillaged) {
        owner = sight.tiles.plots.at(plot->index).owner;
        pillage_location(r, *plot);
    }
    a.xp.state.ChangeExperience(r.attack.xp);
    if (owner != -1 && joint_war_xp) joint_war_xp(a.orders.unit.owner, owner, r.location, r.attack.xp);
    a.orders.Clear();
    a.maintenance.unit.SetEligibleToHeal(a.orders.unit.can_heal_after_action);
}

// Linux XP2 RVA 0x28d55f0
void World::ResolveAirCombat(const Results& r) const {
    if (r.wmd != UINT32_MAX) return ResolveAirUnitVsLocationCombat(r);
    switch (r.GetVersusType()) {
    case 0xadac056f: ResolveAirUnitVsLocationCombat(r); break;
    case 0xc2f3d823: ResolveAirUnitVsDistrictCombat(r); break;
    case 0x58e7998b: ResolveAirUnitVsUnitCombat(r); break;
    }
}

} // namespace c6::ranged_operations
