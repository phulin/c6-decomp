#include "GameCore/Combat/Ranged.hpp"

#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/Unit/Operations/Deploy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Combat/Melee.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Unit/Operations/ReligiousActions.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

#include "GameCore/Combat/UnitProposal.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::RangedOperations {
namespace {

Id q8(Id value) { return Id(Hash(value) << 8); }
Id add(Id a, Id b) { return Id(Hash(a) + Hash(b)); }

bool in_range(const GameCore::Map::IInstance& map, PlotCoord from, PlotCoord dest, Id range) {
    return GameCore::Map::IInstance::GetPlotDistance(from, dest, map.GetGridWidth(), map.GetGridHeight(),
                                map.IsWrapX(), map.IsWrapY()) <= range;
}

} // namespace

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d955f0
Simulation::RangedOperations::Hash AirAttack::GetOperationHash() {
    return 0x1f633b1e;
}

// Linux XP2 RVA 0x2d94d60
AirAttack::AirAttack(GameCore::Combat::Manager& state) : BaseHandler(GetOperationHash()), world(state) {}

// Linux XP2 RVA 0x2d94cf0
std::unique_ptr<AirAttack> AirAttack::Create(GameCore::Combat::Manager& state) {
    return std::make_unique<AirAttack>(state);
}

// Linux XP2 RVA 0x2d94cc0
bool AirAttack::Register(Simulation::RangedOperations::Registry& registry, GameCore::Combat::Manager& state) {
    return registry.Register(Create(state));
}

// Linux XP2 RVA 0x2d94d30
Simulation::RangedOperations::Id AirAttack::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d951b0
std::shared_ptr<Simulation::SkipTurn::Parameters> AirAttack::MakeParameters() const {
    return std::make_shared<GameCore::SharedParameters::SingleLocation>();
}

// Linux XP2 RVA 0x2d95240
bool AirAttack::MakeRequest(const Simulation::RangedOperations::Registry& registry, Simulation::PlotCoord target, Simulation::SkipTurn::Request& request) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return false;
    request.runtime_id = handler->GetType();
    request.parameters = handler->MakeParameters();
    static_cast<GameCore::SharedParameters::SingleLocation&>(*request.parameters).SetAsLocation(target.x, target.y);
    return true;
}

// Linux XP2 RVA 0x2d94e50
bool AirAttack::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation& order,
                         std::optional<Simulation::PlotCoord>, bool visible_only,
                         Simulation::UnitOperations::Results* results) const {
    Simulation::RangedOperations::Targets targets;
    const bool allowed = CanStart(manager, order, visible_only, results ? &targets : nullptr);
    if (results) std::move(targets).Publish(*results);
    return allowed;
}

// Linux XP2 RVA 0x2d94e50
bool AirAttack::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation& order,
                         std::optional<Simulation::PlotCoord>, bool visible_only) const {
    return CanStart(manager, order, visible_only, nullptr);
}

// Linux XP2 RVA 0x2d94e50
bool AirAttack::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation& order,
                         bool visible_only, Simulation::RangedOperations::Targets* out) const {
    const auto& unit = manager.unit;
    if (!Simulation::Fortify::IsCombat(unit) || unit.domain != 1) return false;
    if (visible_only) return true;
    const auto& a = world.actor(unit);
    const auto origin = manager.operations.location;
    const auto range = a.GetRange();
    const auto& map = world.placement(a).map;
    if (order.parameters && order.parameters->target.IsValid()) {
        const auto dest = order.parameters->target;
        return Simulation::RangedOperations::in_range(map, origin, dest, range) &&
               world.sight.visibility.GetVisibility(unit.owner).IsVisible(dest) &&
               world.TestAirAttackInto(a, dest);
    }
    if (!out || range < 0) return false;
    Simulation::RangedOperations::Targets targets;
    map.IterateNeighbors(origin.x, origin.y, range, [&](const auto* plot) {
        if (plot) VisitNeighbor(a, origin, range, *plot, targets);
    });
    if (targets.plots.empty()) return false;
    *out = std::move(targets);
    return out->any;
}

// Linux XP2 RVA 0x2d953f0
void AirAttack::VisitNeighbor(const Simulation::RangedOperations::Actor& a, Simulation::PlotCoord origin, Simulation::RangedOperations::Id range, const GameCore::Map::IInstance::Plot& plot,
                              Simulation::RangedOperations::Targets& out) const {
    const auto dest = plot.location;
    const auto& rules = world.placement(a);
    if (!world.sight.visibility.GetVisibility(a.orders.unit.owner).IsVisible(dest) ||
        !Simulation::RangedOperations::in_range(rules.map, origin, dest, range)) return;
    const auto& site = rules.plot(dest).district;
    if (!site || !world.CanAttackTarget(a, *site, Simulation::RangedOperations::Type::air)) {
        const auto list = rules.occupants(dest, 0);
        bool candidate = false;
        for (const auto* unit : list)
            if (unit) candidate |= world.CanAttackTarget(a, world.actor(*unit), Simulation::RangedOperations::Type::air);
        if (!candidate && (!list.empty() || !world.CanAttackPlot(&a, &plot))) return;
    }
    out.plots.push_back(plot.index);
    const bool legal = world.TestAirAttackInto(a, dest);
    out.types.push_back(legal ? 0x34fec04du : 0u);
    out.any |= legal;
}

// Linux XP2 RVA 0x2d94d90
bool AirAttack::Update(Manager& manager, const Node& node, Simulation::SkipTurn::ProcessingData& data) const {
    if (!node.parameters) throw std::invalid_argument("AirAttack requires SingleLocation");
    // Resolution may clear the queue containing this node.
    const auto previous = node.previous_activity;
    const auto dest = node.parameters->target;
    auto& a = world.actor(manager.unit);
    if (world.TestAirAttackInto(a, dest)) world.AirAttackInto(a, dest);
    data.done = true;
    if (!manager.operations.IsDelayedDeath() && previous == Simulation::SkipTurn::intercept)
        manager.SetActivityType(Simulation::SkipTurn::intercept);
    return false;
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Combat {

// Linux XP2 RVA 0x2aa6fd0
bool Manager::AreTeamsFriendly(const Simulation::RangedOperations::Actor& a, Simulation::RangedOperations::Id target) const {
    const auto& players = placement(a).players;
    if (!relations || !players.contains(target) || !players.at(target).valid) return false;
    const auto friendly = [&](Simulation::RangedOperations::Id owner, Simulation::RangedOperations::Id other) {
        return relations->HasDeclaredFriendship(owner, other) || relations->IsAllied(owner, other) ||
               relations->IsPermanentlyAllied(owner, other);
    };
    const auto owner = a.orders.unit.owner;
    const auto first = players.at(owner).team;
    const auto second = players.at(target).team;
    if (first == -1 || second == -1) return friendly(owner, target);
    const auto& living = sight.units.game.lists.alive;
    for (Simulation::RangedOperations::Id x : living) {
        if (players.at(x).team != first) continue;
        for (Simulation::RangedOperations::Id y : living)
            if (x != y && players.at(y).team == second && friendly(x, y)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2be0660
bool Manager::CanAttackPlot(const Simulation::RangedOperations::Actor* a, const GameCore::Map::IInstance::Plot* plot) const {
    if (!a || !plot) return false;
    const auto& tile = sight.tiles.plots.at(plot->index);
    const Simulation::RangedOperations::Id owner = a->orders.unit.owner;
    return tile.owner != -1 && tile.owner != owner && !tile.impassable &&
           CanAttackPlayer(*a, owner, tile.owner);
}

bool Manager::meets_air_health_threshold(const Simulation::RangedOperations::Actor& a, Simulation::RangedOperations::Id incoming) const {
    const auto& unit = a.orders.unit;
    bool advanced = false;
    if (air_pillage && air_pillage->players.contains(unit.owner)) {
        const auto& effects = air_pillage->players.at(unit.owner).units;
        auto it = effects.find(a.orders.context.unit_id);
        advanced = it != effects.end() && it->second.GetAdvancedPillaging();
    }
    const auto damage = Simulation::RangedOperations::add(a.maintenance.unit.health.damage, incoming);
    const auto percent = Simulation::RangedOperations::Id(Simulation::RangedOperations::Hash(damage) * 100u) / 100;
    return 100 - percent >= (advanced ? 1 : 50);
}

// Linux XP2 RVA 0x2be0d80
bool Manager::CanUseWMD(const Simulation::RangedOperations::Actor& a, Results* results) const {
    const auto& units = sight.units;
    if (units.types.at(a.orders.unit.type).wmd_capable) return true;
    const auto& abilities = units.abilities;
    const auto ability = std::ranges::find(abilities, 0x14a05859u, &Simulation::UnitUpgrade::Ability::hash);
    if (ability != abilities.end() && a.xp.state.unit.veteran.HasAbility(Simulation::RangedOperations::Id(ability - abilities.begin())))
        return true;
    if (results) results->wmd_status = Simulation::RangedOperations::WMDStatus::incapable;
    return false;
}

// Linux XP2 RVA 0x2be0cb0
bool Manager::CanDeployWMD(const Simulation::RangedOperations::Actor* a, Simulation::RangedOperations::Id incoming, Results* results) const {
    Simulation::RangedOperations::WMDStatus status = Simulation::RangedOperations::WMDStatus::deployed;
    if (!a) status = Simulation::RangedOperations::WMDStatus::no_attacker;
    else if (!CanUseWMD(*a, nullptr)) status = Simulation::RangedOperations::WMDStatus::incapable;
    else if (!meets_air_health_threshold(*a, incoming)) status = Simulation::RangedOperations::WMDStatus::intercepted;
    if (results) results->wmd_status = status;
    return status == Simulation::RangedOperations::WMDStatus::deployed;
}

// Linux XP2 RVA 0x2be0af0
bool Manager::CanAirPillage(const Simulation::RangedOperations::Actor& a, Simulation::RangedOperations::Id incoming, Simulation::PlotCoord dest) const {
    const auto& unit = a.orders.unit;
    if (!Simulation::Fortify::IsCombat(unit) || unit.domain != 1 || unit.bombard_combat <= 0 ||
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
    const Simulation::RangedOperations::Id owner = air_pillage->build.game.plots.at(plot->index).GetImprovementOwner();
    return owner != unit.owner && !tile.impassable && CanAttackPlayer(a, unit.owner, owner);
}

// Linux XP2 RVA 0x28ce260
bool Manager::TestAirAttackInto(const Simulation::RangedOperations::Actor& a, Simulation::PlotCoord dest) const {
    if (a.GetAttacksRemaining() <= 0) return false;
    const auto& unit = a.orders.unit;
    const auto& rules = placement(a);
    const auto* d = rules.GetEnemyDistrict(dest, unit.owner);
    if (d && d->defensible && d->complete && !AreTeamsFriendly(a, d->owner) &&
        CanAttackTarget(a, *d, Simulation::RangedOperations::GetCombatType(&unit, d))) return true;
    const auto* defender = rules.GetBestDefender(dest, -1, unit.owner, &unit, 8);
    if (!defender) return CanAirPillage(a, 0, dest);
    return !AreTeamsFriendly(a, defender->owner) &&
           CanAttackTarget(a, actor(*defender), Simulation::RangedOperations::GetCombatType(&unit, defender));
}

// Linux XP2 RVA 0x28ce3a0
bool Manager::TestAirAttackInto(const Simulation::RangedOperations::Actor& a, Simulation::RangedOperations::Id x, Simulation::RangedOperations::Id y) const {
    return TestAirAttackInto(a, Simulation::PlotCoord{x, y});
}

// Linux XP2 RVA 0x28ce3d0
bool Manager::TestAirAttackInto(const Simulation::RangedOperations::Actor& a, const GameCore::Map::IInstance::Plot* plot) const {
    return plot && TestAirAttackInto(a, plot->location);
}

} // namespace GameCore::Combat

namespace Simulation::RangedOperations {

// Linux XP2 RVA 0x2c28960
Id Actor::GetAntiAirCombat() const {
    const auto& unit = maintenance.unit.health;
    Id base = unit.anti_air_combat;
    if (base <= 0) return base;
    if (unit.formation == Combat::MilitaryFormation::corps || unit.formation == Combat::MilitaryFormation::army)
        base = add(base, 7);
    base = add(base, std::max(0, anti_air_modifier));
    return base > 0 ? add(base, unit.GetEraStrengthModifier()) : base;
}

}

namespace GameCore::Combat {

Simulation::RangedOperations::Id Manager::support_modifier(const Simulation::RangedOperations::Unit& defender, const Simulation::RangedOperations::Unit& attacker) const {
    Results r{&actor(attacker), &actor(defender), nullptr, {-9999, -9999}, Simulation::RangedOperations::Type::air};
    auto context = modifiers ? modifiers(r) : Simulation::Combat::MeleeContext{};
    context.pass_results_to_modifiers = false;
    auto unit = r.defender->maintenance.unit.health;
    unit.combat_adjacency = false;
    unit.fortify_turns = Simulation::Fortify::GetFortifyTurns(r.defender->orders.operations);
    return Simulation::Combat::GetDefenseStrengthModifier(unit, r.attacker->maintenance.unit.health, context);
}

// Linux XP2 RVA 0x2bdff40
bool Manager::IsBetterAntiAirThan(const Simulation::RangedOperations::Unit* candidate, const Simulation::RangedOperations::Unit* best, const Simulation::RangedOperations::Unit* attacker) const {
    if (!best) return true;
    if (!candidate) return false;
    const auto score = [&](const Simulation::RangedOperations::Unit& u) {
        return Simulation::RangedOperations::add(Simulation::RangedOperations::q8(actor(u).GetAntiAirCombat()), attacker ? support_modifier(u, *attacker) : 0);
    };
    const Simulation::RangedOperations::Id value = score(*candidate);
    return value > score(*best);
}

// Linux XP2 RVA 0x28cd8b0
const Simulation::RangedOperations::Unit* Manager::GetBestAntiAir(const GameCore::Rules::Players::Shared::Instance& rules, Simulation::PlotCoord dest, const Simulation::RangedOperations::Unit* excluded,
                                  Simulation::RangedOperations::Id defender_owner, Simulation::RangedOperations::Id attacker_owner, const Simulation::RangedOperations::Unit* attacker, Simulation::RangedOperations::Hash flags) const {
    const Simulation::RangedOperations::Id layer = attacker ? attacker->layer : 0;
    const auto center = rules.occupants(dest, layer);
    const bool visibility = attacker_owner != -1 && (flags & 0x40) && rules.players.at(attacker_owner).visibility;
    const Simulation::RangedOperations::Unit* best = nullptr;
    const auto scan = [&](Simulation::Movement::Occupants list) {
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
    for (Simulation::RangedOperations::Id dir = 0; dir < 6; ++dir)
        scan(rules.occupants(rules.map.GetAdjacentPlotLocation(dest, dir), layer));
    return best;
}

// Linux XP2 RVA 0x28cd150
void Manager::AddSupportMembers(Results* r, Simulation::RangedOperations::Hash flags) const {
    if (!r) return;
    const Simulation::RangedOperations::Type type = r->type == Simulation::RangedOperations::Type::none ? GetCombatTypeFromMembers(*r) : r->type;
    r->ClearSupportMembers();
    if (!r->attacker || (type != Simulation::RangedOperations::Type::air && type != Simulation::RangedOperations::Type::icbm)) return;
    const auto& a = r->attacker->orders.unit;
    const auto* defender = !r->district && r->defender ? &r->defender->orders.unit : nullptr;
    auto location = r->GetLocation();
    if (!location.IsValid()) location = r->GetLocation(Simulation::RangedOperations::Slot::defender);
    if (!location.IsValid()) return;
    const auto& rules = placement(*r->attacker);
    Simulation::DeployOperations::Patrol patrol{rules, [&](const Simulation::RangedOperations::Unit& d, const Simulation::RangedOperations::Unit& u) { return support_modifier(d, u); }};
    if (defender || type != Simulation::RangedOperations::Type::icbm) {
        if (auto* i = patrol.GetBestInterceptor(location, defender, -1, a.owner, &a, flags)) {
            auto& member = actor(*i);
            if (!defender) member.orders.SetAutomateType(-1);
            r->SetUnit(Simulation::RangedOperations::Slot::interceptor, &member);
        }
    }
    if (auto* u = GetBestAntiAir(rules, location, defender, -1, a.owner, &a, flags))
        r->SetUnit(Simulation::RangedOperations::Slot::anti_air, &actor(*u));
}

// Linux XP2 RVA 0x28cdcb0
bool Manager::AirAttackInto(Simulation::RangedOperations::Actor& a, Simulation::PlotCoord dest) const {
    Results r{&a, nullptr, nullptr, dest, Simulation::RangedOperations::Type::air};
    const auto& unit = a.orders.unit;
    const auto& rules = placement(a);
    bool pillage = false;
    const auto* site = rules.GetEnemyDistrict(dest, unit.owner);
    if (site && site->defensible) r.SetDistrict(Simulation::RangedOperations::Slot::defender, &district(*site));
    else {
        const Simulation::RangedOperations::Hash flags = Simulation::RangedOperations::CanAttackDomain(unit, 1) ? 9 : 0x19;
        if (auto* d = rules.GetBestDefender(dest, -1, unit.owner, &unit, flags)) {
            r.SetUnit(Simulation::RangedOperations::Slot::defender, &actor(*d));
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
bool Manager::AirAttackInto(Simulation::RangedOperations::Actor& a, Simulation::RangedOperations::Id x, Simulation::RangedOperations::Id y) const {
    return AirAttackInto(a, Simulation::PlotCoord{x, y});
}

// Linux XP2 RVA 0x28ce230
bool Manager::AirAttackInto(Simulation::RangedOperations::Actor& a, const GameCore::Map::IInstance::Plot* plot) const {
    return plot && AirAttackInto(a, plot->location);
}

// A proposal targets one support unit at a time. The two members act in this
// order even when the first hit would take the attacker to zero health.
Simulation::RangedOperations::Id Manager::generate_support(Results& r, GameCore::Random* random, bool location) const {
    const auto& health = r.attacker->maintenance.unit.health;
    Simulation::Combat::Strength attack{Simulation::RangedOperations::q8(health.GetCombat(true)), 0};
    Simulation::RangedOperations::Id incoming = 0;
    for (auto* support : {&r.interceptor, &r.anti_air}) {
        if (!support->actor) continue;
        auto& d = *support->actor;
        const auto& defender = d.maintenance.unit.health;
        const bool intercept = support == &r.interceptor;
        Results pair{r.attacker, &d, nullptr, r.location, intercept ? Simulation::RangedOperations::Type::melee : Simulation::RangedOperations::Type::ranged};
        pair.execution = r.execution;
        emit(Simulation::RangedOperations::Step::propose, pair);
        const auto proposal = proposals ? proposals->ProposeCombat(
            {health, defender, sight.tiles.map.GetPlot(r.location), Simulation::Combat::CombatType(pair.type)}) : 0;
        const Simulation::RangedOperations::Id base = intercept ? defender.GetCombat(false) : d.GetAntiAirCombat();
        auto context = modifiers ? modifiers(pair) : Simulation::Combat::MeleeContext{};
        if (proposals) {
            context.proposals = proposals;
            context.proposal_id = proposal;
        }
        strengths(pair, context);
        attack.modifier_q8 = pair.attack.strength.modifier_q8;
        const Simulation::Combat::Strength defense{Simulation::RangedOperations::q8(base), pair.defense.strength.modifier_q8};
        auto& hit = support->hit;
        const Simulation::RangedOperations::Id damage = Simulation::Combat::CalculateUnitVsUnitDamage(attack, defense, random);
        incoming = Simulation::RangedOperations::add(incoming, damage);
        if (intercept) {
            const Simulation::RangedOperations::Id counter = Simulation::Combat::CalculateUnitVsUnitDamage(defense, attack, random);
            hit.SetDamageTo(counter);
            hit.SetFinalDamageTo(Simulation::RangedOperations::add(defender.damage, counter));
            hit.SetMaxHitPoints(defender.max_damage);
        }
        hit.SetDamageFrom(damage);
        hit.SetCombatStrength(base);
        hit.SetStrengthModifier(defense.RoundedModifier());
        if (intercept) {
            // The attacker XP call reads the old final damage before the combined hit is stored.
            if (location) r.attack.SetExperience(Simulation::RangedOperations::CalculateExperienceEarned(pair, true, r.attack.GetFinalDamageTo() >= 100));
            hit.SetExperience(Simulation::RangedOperations::CalculateExperienceEarned(pair, false,
                (location || !r.defender) && hit.GetFinalDamageTo() >= 100));
        } else if (defender.GetCombat(false) > 0) {
            const Simulation::RangedOperations::Id xp = Simulation::RangedOperations::CalculateExperienceEarned(pair, false, false);
            if (location) r.defense.SetExperience(xp);
            else hit.SetExperience(xp);
        }
        if (proposals) proposals->ForgetCombat(proposal);
        emit(Simulation::RangedOperations::Step::forget, pair);
    }
    const Simulation::Combat::MemberDamage total{attack, incoming, Simulation::RangedOperations::add(health.damage, incoming)};
    if (location) r.attack.StoreHit(total);
    else static_cast<Simulation::Combat::MemberDamage&>(r.attack) = total;
    r.attack.SetMaxHitPoints(health.max_damage);
    return incoming;
}

void Manager::generate_air_strike(Results& r, Simulation::RangedOperations::Type type) const {
    r.type = type;
    emit(Simulation::RangedOperations::Step::propose, r);
    Simulation::RangedOperations::UnitProposal proposal(*this, r);
    const auto& health = r.attacker->maintenance.unit.health;
    // In addition to the ordinary modifier for existing wounds, XP2 applies
    // a reduction based on wounds including both pending support hits.
    const Simulation::RangedOperations::Id penalty = health.no_reduction_for_damage ? 0 : Simulation::Combat::GetStrengthReductionForDamage(
        Simulation::RangedOperations::Id(Simulation::RangedOperations::Hash(r.attack.final_damage_to) * 100u) / 100, health.reduction_percent);
    const auto base = r.attack.strength.base_q8;
    strengths(r, proposal.bind(modifiers ? modifiers(r) : Simulation::Combat::MeleeContext{}));
    if (type == Simulation::RangedOperations::Type::melee || type == Simulation::RangedOperations::Type::none) r.attack.strength.base_q8 = base;
    r.attack.strength.modifier_q8 = Simulation::RangedOperations::Id(Simulation::RangedOperations::Hash(r.attack.strength.modifier_q8) - Simulation::RangedOperations::Hash(penalty));
    proposal.forget();
    emit(Simulation::RangedOperations::Step::forget, r);
}

// Linux XP2 RVA 0x28d2a40
void Manager::GenerateAirUnitVsUnitCombatResults(Results& r, GameCore::Random* random) const {
    const auto& d = *r.defender;
    const auto& unit = d.orders.unit;
    const auto& health = d.maintenance.unit.health;
    const auto& types = sight.units.types;
    const bool fighter = Simulation::RangedOperations::Hash(unit.type) < types.size() &&
                         types[unit.type].promotion_class == "PROMOTION_CLASS_AIR_FIGHTER";
    const Simulation::RangedOperations::Id anti = d.GetAntiAirCombat();
    const Simulation::RangedOperations::Id base = fighter ? health.GetCombat(true) : (anti > 0 ? anti : unit.combat);
    generate_support(r, random);
    const auto& a = r.attacker->orders.unit;
    Simulation::RangedOperations::Type type = Simulation::RangedOperations::Type::melee;
    if (unit.domain != 1) {
        if (a.ranged_combat > a.bombard_combat) type = Simulation::RangedOperations::Type::ranged;
        else if (a.bombard_combat > a.ranged_combat) type = Simulation::RangedOperations::Type::bombard;
        else type = Simulation::RangedOperations::Type::none;
    }
    generate_air_strike(r, type);
    r.defense.strength.base_q8 = Simulation::RangedOperations::q8(base);
    r.defense.damage_to = Simulation::Combat::CalculateUnitVsUnitDamage(r.defense.strength, r.attack.strength, random);
    r.defense.final_damage_to = Simulation::RangedOperations::add(health.damage, r.defense.damage_to);
    r.defense.damage_from = 0;
    if (fighter || anti > 0) {
        r.defense.damage_from = Simulation::Combat::CalculateUnitVsUnitDamage(r.attack.strength, r.defense.strength, random);
        r.attack.damage_to = Simulation::RangedOperations::add(r.attack.damage_to, r.defense.damage_from);
        r.attack.final_damage_to = Simulation::RangedOperations::add(r.attack.final_damage_to, r.defense.damage_from);
    }
    r.defense.maximum = health.max_damage;
    r.defense.xp = Simulation::RangedOperations::CalculateExperienceEarned(r, false, false);
    r.attack.xp = Simulation::RangedOperations::CalculateExperienceEarned(r, true, r.defense.final_damage_to >= 100);
    r.advances = false;
    r.retaliates = type == Simulation::RangedOperations::Type::melee;
    r.type = Simulation::RangedOperations::Type::air;
}

// Linux XP2 RVA 0x28d3a60
void Manager::GenerateAirUnitVsDistrictCombatResults(Results& r, GameCore::Random* random) const {
    generate_support(r, random);
    const auto& a = r.attacker->orders.unit;
    const auto& d = *r.district;
    const auto type = a.ranged_combat > a.bombard_combat ? Simulation::RangedOperations::Type::ranged :
                      a.bombard_combat > a.ranged_combat ? Simulation::RangedOperations::Type::bombard : Simulation::RangedOperations::Type::melee;
    r.defense_type = GetDefenseType(d, *r.attacker);
    generate_air_strike(r, type);
    r.defense.damage_to = CalculateDamage(r, Simulation::TurnDistrict::garrison, random);
    r.defense.outer = CalculateDamage(r, Simulation::TurnDistrict::outer, random);
    r.defense.final_damage_to = Simulation::RangedOperations::add(d.damage.garrison_damage, r.defense.damage_to);
    r.defense.final_outer = Simulation::RangedOperations::add(d.damage.outer_damage, r.defense.outer);
    r.defense.maximum = d.damage.garrison_max;
    r.defense.outer_max = d.damage.outer_max;
    r.attack.xp = d.HasMaxDamage() ? 0 : Simulation::RangedOperations::CalculateExperienceEarned(r, true, r.attack.final_damage_to >= 100);
    r.defense.xp = 0;
    r.advances = r.retaliates = false;
    r.attack.era = sight.units.game.players.at(a.owner).era;
    r.defense.era = sight.units.game.players.at(d.site.owner).era;
    r.type = Simulation::RangedOperations::Type::air;
}

// Linux XP2 RVA 0x28d20e0
bool Manager::GenerateAirUnitVsLocationCombatResults(Results& r, GameCore::Random* random) const {
    const Simulation::RangedOperations::Id incoming = generate_support(r, random, true);
    if (r.wmd != UINT32_MAX) (void)CanDeployWMD(r.attacker, incoming, &r);
    else if (CanAirPillage(*r.attacker, incoming, r.location)) r.SetLocationIsPillaged(true);
    return true;
}

// Linux XP2 RVA 0x28cf2f0
bool Manager::GenerateAirCombatResults(Results* r, GameCore::Random* random) const {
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
void Manager::SendUnitDeathNotification(const Results& r, Simulation::RangedOperations::Slot victim, Simulation::RangedOperations::Slot victor) const {
    const auto& unit = *r.GetUnit(victim);
    const auto* other = r.GetUnit(victor);
    if (unit_notification) unit_notification(unit.orders.unit.owner, 0x3f11d594, r.GetLocation());
    else emit(victim == Simulation::RangedOperations::Slot::attacker ? Simulation::RangedOperations::Step::attacker_death_notice :
              victim == Simulation::RangedOperations::Slot::interceptor ? Simulation::RangedOperations::Step::interceptor_death_notice : Simulation::RangedOperations::Step::death_notice, r);
    if (unit_killed) unit_killed(unit, other);
}

void Manager::air_relic(const Results& r, Simulation::RangedOperations::Slot victim) const {
    const auto& unit = r.GetUnit(victim)->xp.state.unit;
    if (Simulation::RangedOperations::Hash(unit.religion.IsRelicUponDeath()) != Simulation::Relics::governor) return;
    if (religious && religious->actions.relics)
        religious->actions.relics(unit.owner).CreateRelic(unit.operations.location, Simulation::Relics::governor);
    else emit(Simulation::RangedOperations::Step::create_relic, r);
}

void Manager::air_defeat_event(const Results& r, Simulation::RangedOperations::Slot victim, Simulation::RangedOperations::Slot victor) const {
    if (unit_defeated) unit_defeated(0x754cbd1b, *r.GetUnit(victim), *r.GetUnit(victor));
    else emit(victim == Simulation::RangedOperations::Slot::attacker ? Simulation::RangedOperations::Step::attacker_defeated :
              victim == Simulation::RangedOperations::Slot::interceptor ? Simulation::RangedOperations::Step::interceptor_defeated : Simulation::RangedOperations::Step::defeated, r);
}

// Linux XP2 RVA 0x28dbaf0
void Manager::ResolveInterceptorKilledByAttacker(const Results& r) const {
    air_defeat_event(r, Simulation::RangedOperations::Slot::interceptor, Simulation::RangedOperations::Slot::attacker);
    air_relic(r, Simulation::RangedOperations::Slot::interceptor);
    SendUnitDeathNotification(r, Simulation::RangedOperations::Slot::interceptor, Simulation::RangedOperations::Slot::attacker);
}

// Linux XP2 RVA 0x28dbd80
void Manager::ResolveAttackerKilledByInterceptor(const Results& r) const {
    air_relic(r, Simulation::RangedOperations::Slot::attacker);
    air_defeat_event(r, Simulation::RangedOperations::Slot::attacker, Simulation::RangedOperations::Slot::interceptor);
    SendUnitDeathNotification(r, Simulation::RangedOperations::Slot::attacker, Simulation::RangedOperations::Slot::interceptor);
}

void Manager::air_multiplayer_notice(const Results& r, Simulation::RangedOperations::Slot recipient) const {
    if (!sight.units.game.config.IsAnyMultiplayer()) return;
    const auto& orders = r.GetUnit(recipient)->orders;
    if (unit_notification) unit_notification(orders.unit.owner, 0x1ed7d191, orders.operations.location);
    else emit(recipient == Simulation::RangedOperations::Slot::interceptor ? Simulation::RangedOperations::Step::interceptor_multiplayer_notice :
              recipient == Simulation::RangedOperations::Slot::anti_air ? Simulation::RangedOperations::Step::anti_air_multiplayer_notice : Simulation::RangedOperations::Step::multiplayer_notice, r);
}

// Linux XP2 RVA 0x28dbff0
void Manager::ResolveNonFatalAttackerInterception(const Results& r) const {
    emit(Simulation::RangedOperations::Step::interception, r);
    air_multiplayer_notice(r, Simulation::RangedOperations::Slot::interceptor);
}

// Linux XP2 RVA 0x28dc2f0
void Manager::ResolveAttackerKilledByAntiAir(const Results& r) const {
    air_relic(r, Simulation::RangedOperations::Slot::attacker);
    air_defeat_event(r, Simulation::RangedOperations::Slot::attacker, Simulation::RangedOperations::Slot::anti_air);
    SendUnitDeathNotification(r, Simulation::RangedOperations::Slot::attacker, Simulation::RangedOperations::Slot::anti_air);
    air_multiplayer_notice(r, Simulation::RangedOperations::Slot::anti_air);
}

// Linux XP2 RVA 0x28dc670
void Manager::ResolveNonFatalAttackerAntiAir(const Results& r) const {
    emit(Simulation::RangedOperations::Step::anti_air, r);
    air_multiplayer_notice(r, Simulation::RangedOperations::Slot::anti_air);
}

} // namespace GameCore::Combat

namespace Simulation::RangedOperations {

namespace {

// The resolvers attribute the fatal hit before the first health callback.
std::optional<Slot> attacker_loss(const GameCore::Combat::Results& r) {
    const auto& unit = r.attacker->maintenance.unit.health;
    Id damage = add(unit.damage, r.GetDamageFrom(Slot::interceptor));
    if (damage >= unit.max_damage) return Slot::interceptor;
    damage = add(damage, r.GetDamageFrom(Slot::anti_air));
    if (damage >= unit.max_damage) return Slot::anti_air;
    if (r.defender && add(damage, r.GetDamageFrom(Slot::defender)) >= unit.max_damage) return Slot::defender;
    return {};
}

} // namespace

}

namespace GameCore::Combat {

void Manager::resolve_support(const Results& r, std::optional<Simulation::RangedOperations::Slot> loss, bool unit_target) const {
    auto& a = *r.attacker;
    if (auto* i = r.interceptor.actor) {
        const Simulation::RangedOperations::Id owner = i->orders.unit.owner;
        // The manager receives the interceptor's own owner for this damage.
        Simulation::Combat::ChangeDamage(i->maintenance.unit.health, r.GetDamageTo(Simulation::RangedOperations::Slot::interceptor), owner, health);
        i->xp.state.ChangeExperience(r.interceptor.hit.xp);
        if (joint_war_xp)
            joint_war_xp(i->orders.unit.owner, a.orders.unit.owner, r.location, r.interceptor.hit.xp);
        if (i->maintenance.unit.health.IsDead()) ResolveInterceptorKilledByAttacker(r);
        else if (loss == Simulation::RangedOperations::Slot::interceptor) ResolveAttackerKilledByInterceptor(r);
        else ResolveNonFatalAttackerInterception(r);
    }
    if (loss == Simulation::RangedOperations::Slot::interceptor) return;
    if (r.anti_air.actor) {
        if (loss == Simulation::RangedOperations::Slot::anti_air) ResolveAttackerKilledByAntiAir(r);
        else ResolveNonFatalAttackerAntiAir(r);
    }
    if (!unit_target || loss == Simulation::RangedOperations::Slot::anti_air) return;
    if (loss == Simulation::RangedOperations::Slot::defender) {
        air_relic(r, Simulation::RangedOperations::Slot::attacker);
        air_defeat_event(r, Simulation::RangedOperations::Slot::attacker, Simulation::RangedOperations::Slot::defender);
        SendUnitDeathNotification(r, Simulation::RangedOperations::Slot::attacker, Simulation::RangedOperations::Slot::defender);
    } else if (r.defender->maintenance.unit.health.IsDead()) {
        air_relic(r, Simulation::RangedOperations::Slot::defender);
        air_defeat_event(r, Simulation::RangedOperations::Slot::defender, Simulation::RangedOperations::Slot::attacker);
        SendUnitDeathNotification(r, Simulation::RangedOperations::Slot::defender, Simulation::RangedOperations::Slot::attacker);
    } else air_multiplayer_notice(r, Simulation::RangedOperations::Slot::defender);
}

// Linux XP2 RVA 0x28da4f0
void Manager::ResolveAirUnitVsUnitCombat(const Results& r) const {
    if (!r.attacker || !r.defender) return;
    auto& a = *r.attacker;
    auto& d = *r.defender;
    const auto& map = placement(a).map;
    if (!map.GetPlot(r.location) && !map.GetPlot(d.orders.operations.location)) return;
    const auto loss = Simulation::RangedOperations::attacker_loss(r);
    Simulation::Combat::ChangeDamage(d.maintenance.unit.health, r.defense.damage_to, a.orders.unit.owner, health);
    Simulation::Combat::ChangeDamage(a.maintenance.unit.health, r.attack.damage_to, d.orders.unit.owner, health);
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
void Manager::ResolveAirUnitVsDistrictCombat(const Results& r) const {
    if (!r.attacker || !r.district) return;
    auto& a = *r.attacker;
    const auto& map = placement(a).map;
    if (!map.GetPlot(r.location) && !map.GetPlot(r.district->location)) return;
    const auto loss = Simulation::RangedOperations::attacker_loss(r);
    Simulation::Combat::ChangeDamage(a.maintenance.unit.health, r.attack.damage_to, r.district->site.owner, health);
    resolve_support(r, loss);
    const Simulation::RangedOperations::Id owner = a.orders.unit.owner, turn = a.orders.context.turn;
    if (r.defense.outer > 0 && r.district->damage.outer_max > 0)
        Simulation::RangedOperations::ChangeDamage(r.district, r.defense.outer, Simulation::TurnDistrict::outer, owner, turn);
    Simulation::RangedOperations::ChangeDamage(r.district, r.defense.damage_to, Simulation::TurnDistrict::garrison, owner, turn);
    a.xp.state.ChangeExperience(r.attack.xp);
    if (joint_war_xp) joint_war_xp(owner, r.district->site.owner, r.location, r.attack.xp);
    a.orders.Clear();
    a.maintenance.unit.SetEligibleToHeal(a.orders.unit.can_heal_after_action);
}

void Manager::pillage_location(const Results& r, const GameCore::Map::IInstance::Plot& plot) const {
    if (!air_pillage) throw std::logic_error("Air pillage requires the pillage manager");
    auto& p = *air_pillage;
    auto& unit = r.attacker->xp.state.unit;
    const auto& tile = p.build.yields.plots.at(plot.index);
    const Simulation::RangedOperations::Id improvement = tile.GetImprovementType();
    Simulation::RangedOperations::Id building = -1, district = -1;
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
void Manager::ResolveAirUnitVsLocationCombat(const Results& r) const {
    const auto* plot = sight.tiles.map.GetPlot(r.location);
    if (!r.attacker || !plot) return;
    auto& a = *r.attacker;
    const auto loss = Simulation::RangedOperations::attacker_loss(r);
    Simulation::Combat::ChangeDamage(a.maintenance.unit.health, r.GetDamageTo(Simulation::RangedOperations::Slot::attacker), -1, health);
    resolve_support(r, loss);
    if (r.wmd != UINT32_MAX && r.wmd_status == Simulation::RangedOperations::WMDStatus::deployed) {
        if (!detonate_wmd) throw std::logic_error("Missing DetonateWMD binding");
        detonate_wmd(a.orders.unit.owner, r.wmd, r.location);
    } else if (r.wmd_status == Simulation::RangedOperations::WMDStatus::intercepted) {
        if (!change_weapon_count) throw std::logic_error("Missing ChangeWeaponCount binding");
        change_weapon_count(a.orders.unit.owner, r.wmd, -1);
    }
    Simulation::RangedOperations::Id owner = -1;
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
void Manager::ResolveAirCombat(const Results& r) const {
    if (r.wmd != UINT32_MAX) return ResolveAirUnitVsLocationCombat(r);
    switch (r.GetVersusType()) {
    case 0xadac056f: ResolveAirUnitVsLocationCombat(r); break;
    case 0xc2f3d823: ResolveAirUnitVsDistrictCombat(r); break;
    case 0x58e7998b: ResolveAirUnitVsUnitCombat(r); break;
    }
}

} // namespace GameCore::Combat
