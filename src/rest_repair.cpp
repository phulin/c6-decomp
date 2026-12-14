#include "c6/rest_repair.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::rest_repair {
namespace {

using Int = std::int32_t;
using combat::Territory;
using ops::Context;
using ops::Manager;
using ops::Node;
using ops::Operation;
using ops::ProcessingData;
using ops::Request;
using ops::StartData;

Int add(Int a, Int b) {
    return static_cast<Int>(static_cast<std::int64_t>(a) + b);
}

Int modifier(const combat::HealingModifiers& values, Territory territory) {
    switch (territory) {
    case Territory::friendly: return values.friendly;
    case Territory::neutral: return values.neutral;
    case Territory::enemy: return values.enemy;
    default: return 0;
    }
}

bool crowded(const Manager& manager) {
    return manager.context.unit_human && fortify::GetFortifyTurns(manager.operations) == 0 &&
           manager.FormationFriendlyCount() > manager.context.plot_unit_limit;
}

UnitStartActor& actor(const Rules& rules, const Manager& manager) {
    return rules.start.actors.at(manager.context.unit_id);
}

void increment(const Rules& rules, Manager& manager) {
    auto& health = actor(rules, manager).unit.health;
    fortify::SetFortifyTurns(manager.operations, add(fortify::GetFortifyTurns(manager.operations), 1));
    health.fortify_turns = fortify::GetFortifyTurns(manager.operations);
}

const AlertSight& sight(const Rules& rules) {
    if (!rules.start.sight) throw std::invalid_argument("missing alert sight queries");
    return *rules.start.sight;
}

fortify::Handler fortification(const Rules& rules, const Manager& manager) {
    return {manager.unit, manager.operations, manager.context, manager.effects, &manager,
            &actor(rules, manager).unit.health.fortify_turns};
}

}  // namespace

// Linux XP2 RVA 0x291ee40
Int District::GetYieldIncludingBuildings(Int yield) const {
    auto total = yields.GetYield(yield);
    if (!city) return total;
    if (!city->state.buildings) throw std::invalid_argument("missing district city buildings");
    const auto& buildings = *city->state.buildings;
    for (std::size_t i = 0; i < city->buildings.size(); ++i) {
        const auto type = static_cast<Int>(i);
        if (!buildings.HasBuilding(type) || buildings.IsPillaged(type) ||
            buildings.GetBuildingLocation(type) != yields.plot.index) continue;
        for (const auto& change : city->buildings[i].changes) {
            if (change.yield != -1 && change.yield == yield) total = add(total, change.amount);
        }
    }
    return total;
}

// Linux XP2 RVA 0x2ae2900
Int GetReligionHealRate(const Map& map, std::span<const District> districts,
                        PlotCoord plot, Int multiplier) {
    Int best = 0;
    for (const auto& district : districts) {
        if (!district.allows_holy_city || !district.yields.state.complete) continue;
        if (map.GetPlotDistance(district.yields.plot.index, map.GetPlotIndex(plot)) > 1) continue;
        const auto faith = district.GetYieldIncludingBuildings(district.yields.rules.defs.types.faith);
        const auto product = static_cast<std::int64_t>(faith) * multiplier;
        best = std::max(best, static_cast<Int>(product));
    }
    return best;
}

// Linux XP2 RVA 0x2dab1c0
std::uint32_t RestRepair::GetOperationHash() {
    return 0x7d63187b;
}

// Linux XP2 RVA 0x2daaaf0
Int RestRepair::GetOperationType(const Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dab110
Request RestRepair::MakeRequest(const Context& context) {
    return Request{Operation{GetOperationType(context)}};
}

// Linux XP2 RVA 0x2daab50
bool RestRepair::CanStart(const Manager& manager, const Operation&, std::optional<PlotCoord> plot,
                          bool visible_only) const {
    const auto it = rules.start.actors.find(manager.context.unit_id);
    if (it == rules.start.actors.end()) return false;
    const auto& subject = it->second;
    const auto& unit = manager.unit;
    const auto& health = subject.unit.health;
    if (rules.is_great_person(subject.unit) || health.damage == 0 || fortify::IsWaiting(unit))
        return false;
    if (unit.domain == 2 && !unit.embarked && unit.combat > 0) return false;
    if (visible_only) return true;

    const auto& current = subject.unit.healing;
    if (current.strategic_resource && !combat::CanAccessResourceForUnitHealing(*current.strategic_resource))
        return false;
    if (subject.RestRepairCannotHealThisTerritory()) return false;
    const auto territory = current.territory;
    if (health.religious_strength > 0) {
        if (!plot || (!rules.religious_plot && *plot != manager.operations.location))
            throw std::invalid_argument("missing religious healing plot");
        const auto target = rules.religious_plot ? rules.religious_plot(*plot) : current;
        return target.religious_rate(health, territory) > 0;
    }
    if ((territory == Territory::enemy || territory == Territory::neutral) && unit.embarked)
        return false;
    const auto& base = unit.domain == 0 ? rules.naval : rules.land;
    return add(modifier(base, territory), modifier(health.healing, territory)) > 0;
}

// Linux XP2 RVA 0x2daafe0
void RestRepair::Start(Manager& manager, const Node&, StartData&) const {
    manager.Send({ops::EventType::started, GetHash()});
}

// Linux XP2 RVA 0x2dab030
bool RestRepair::Update(Manager& manager, const Node&, ProcessingData& data) const {
    if (actor(rules, manager).unit.health.damage > 0) {
        if (!manager.moves) throw std::invalid_argument("missing movement for Rest/Repair");
        manager.moves->player.FinishUnitMoves(manager.context.unit_id, manager.moves->reports);
    }
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2dab060
bool RestRepair::CheckComplete(Manager& manager, const Node&, ProcessingData& data) const {
    const auto& subject = actor(rules, manager);
    if (subject.unit.health.damage > 0 && !subject.RestRepairCannotHealThisTerritory()) {
        data.done = false;
        return true;
    }
    data.done = true;
    manager.SetActivityType(ops::awake);
    return false;
}

// Linux XP2 RVA 0x2d9ff70
std::uint32_t Heal::GetOperationHash() {
    return 0x7eb896fb;
}

// Linux XP2 RVA 0x2d9fc10
Int Heal::GetOperationType(const Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9fc70
bool Heal::CanStart(const Manager& manager, const Operation&, std::optional<PlotCoord>,
                    bool visible_only) const {
    const auto& subject = actor(rules, manager);
    const auto& unit = manager.unit;
    if (subject.unit.health.damage <= 0 || !unit.formation || crowded(manager)) return false;
    if (!fortify::IsFortifyable(unit) || fortify::IsWaiting(unit) || unit.embarked) return false;
    return visible_only || !subject.HealCannotHealThisTerritory();
}

// Linux XP2 RVA 0x2d9fdd0
bool Heal::Update(Manager& manager, const Node&, ProcessingData& data) const {
    if (!manager.unit.HasMoved() && fortify::IsFortifyable(manager.unit) &&
        fortify::GetFortifyTurns(manager.operations) < rules.fortify_max) {
        increment(rules, manager);
    }
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2d9fe30
bool Heal::CheckComplete(Manager& manager, const Node&, ProcessingData& data) const {
    const auto& subject = actor(rules, manager);
    if (subject.unit.health.damage > 0 && !subject.HealCannotHealThisTerritory()) {
        data.done = false;
        data.segment_done = true;
        return true;
    }
    data.done = true;
    manager.SetActivityType(ops::awake);
    return false;
}

// Linux XP2 RVA 0x2daccc0
std::uint32_t Sleep::GetOperationHash() {
    return 0xfd89387a;
}

// Linux XP2 RVA 0x2dacaf0
Int Sleep::GetOperationType(const Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dacbc0
bool Sleep::CanStart(const Manager& manager, const Operation&, std::optional<PlotCoord>, bool) const {
    const auto& unit = manager.unit;
    if (!fortify::NoDefensiveBonus(unit) && fortify::IsCombat(unit) &&
        !unit.embarked && unit.domain != 1) return false;
    if (crowded(manager) || (fortify::IsFortifyable(unit) && !unit.embarked)) return false;
    return !fortify::IsWaiting(unit) && manager.operations.espionage_operation == -1;
}

// Linux XP2 RVA 0x2dacb50
void Sleep::Start(Manager& manager, const Node&, StartData& data) const {
    manager.Send({ops::EventType::started, GetHash(), 0});
    manager.SetActivityType(ops::sleep);
    data.remove = true;
}

// Linux XP2 RVA 0x2d95c90
std::uint32_t Alert::GetOperationHash() {
    return 0xe547bc17;
}

// Linux XP2 RVA 0x2d95770
Int Alert::GetOperationType(const Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d95c70
Request Alert::MakeRequest(const Context& context) {
    return Request{Operation{GetOperationType(context)}};
}

// Linux XP2 RVA 0x2d957d0
bool Alert::CanStart(const Manager& manager, const Operation&, std::optional<PlotCoord>,
                     bool visible_only) const {
    const auto& unit = manager.unit;
    if (!unit.formation || crowded(manager) || !fortify::IsCombat(unit) || unit.embarked ||
        unit.activity == ops::intercept) return false;
    return visible_only || !actor(rules, manager).IsEnemyVisible(sight(rules));
}

// Linux XP2 RVA 0x2d958d0
void Alert::Start(Manager& manager, const Node&, StartData&) const {
    manager.Send({ops::EventType::started, GetHash()});
}

// Linux XP2 RVA 0x2d95920
bool Alert::Update(Manager& manager, const Node&, ProcessingData& data) const {
    if (fortify::IsFortifyable(manager.unit)) {
        if (fortify::GetFortifyTurns(manager.operations) < rules.fortify_max) {
            increment(rules, manager);
        } else {
            manager.SetActivityType(fortify::sentry);
        }
    }
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2d95990
bool Alert::CheckComplete(Manager& manager, const Node&, ProcessingData& data) const {
    const auto it = rules.start.actors.find(manager.context.unit_id);
    if (it != rules.start.actors.end() && it->second.IsEnemyVisible(sight(rules))) {
        data.done = true;
        manager.SetActivityType(ops::awake);
    } else {
        data.done = false;
        data.segment_done = true;
    }
    return false;
}

// Linux XP2 RVA 0x2d95a20
bool Alert::Deactivate(Manager& manager, const Node& node) const {
    if (manager.unit.activity == fortify::sentry) manager.SetActivityType(ops::awake);
    return BaseHandler::Deactivate(manager, node);
}

// Linux XP2 RVA 0x2d9e0a0
std::uint32_t Fortify::GetOperationHash() {
    return fortify::fortify_hash;
}

// Linux XP2 RVA 0x2d9de60
Int Fortify::GetOperationType(const Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9e080
Request Fortify::MakeRequest(const Context& context) {
    return Request{Operation{GetOperationType(context)}};
}

// Local queue adapters. The reconstructed methods are in fortify.cpp.
bool Fortify::CanStart(const Manager& manager, const Operation&, std::optional<PlotCoord>, bool) const {
    return fortification(rules, manager).CanStart();
}

void Fortify::Start(Manager& manager, const Node&, StartData&) const {
    fortification(rules, manager).Start();
}

bool Fortify::Update(Manager& manager, const Node&, ProcessingData& data) const {
    return fortification(rules, manager).Update(data);
}

bool Fortify::CheckComplete(Manager& manager, const Node&, ProcessingData& data) const {
    return fortification(rules, manager).CheckComplete(data, rules.fortify_max);
}

bool QueueHealth::HealOperationAtFront(const combat::MeleeUnit& unit) {
    const auto& manager = start.actors.at(unit.id).operations;
    const auto& queue = manager.operations.queue;
    return !queue.empty() && queue.front().runtime_id == Heal::GetOperationType(manager.context);
}

void QueueHealth::ClearOperations(combat::MeleeUnit& unit) {
    start.actors.at(unit.id).operations.Clear();
}

}  // namespace c6::rest_repair

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Alert
// XP2 pending 0x2d95cf0
c6::rest_repair::Alert::~Alert() {
    /* XP2 assembly
    0x2d95cf0: push   rbx
    0x2d95cf1: mov    rbx,rdi
    0x2d95cf4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d95cf9: mov    rdi,rbx
    0x2d95cfc: pop    rbx
    0x2d95cfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d95cf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Fortify
// XP2 pending 0x2d9e0b0
c6::rest_repair::Fortify::~Fortify() {
    /* XP2 assembly
    0x2d9e0b0: push   rbx
    0x2d9e0b1: mov    rbx,rdi
    0x2d9e0b4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9e0b9: mov    rdi,rbx
    0x2d9e0bc: pop    rbx
    0x2d9e0bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d9e0b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Heal
// XP2 pending 0x2d9ff80
c6::rest_repair::Heal::~Heal() {
    /* XP2 assembly
    0x2d9ff80: push   rbx
    0x2d9ff81: mov    rbx,rdi
    0x2d9ff84: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9ff89: mov    rdi,rbx
    0x2d9ff8c: pop    rbx
    0x2d9ff8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d9ff80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::RestRepair
// XP2 pending 0x2dab1d0
c6::rest_repair::RestRepair::~RestRepair() {
    /* XP2 assembly
    0x2dab1d0: push   rbx
    0x2dab1d1: mov    rbx,rdi
    0x2dab1d4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dab1d9: mov    rdi,rbx
    0x2dab1dc: pop    rbx
    0x2dab1dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dab1d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Sleep
// XP2 pending 0x2daccd0
c6::rest_repair::Sleep::~Sleep() {
    /* XP2 assembly
    0x2daccd0: push   rbx
    0x2daccd1: mov    rbx,rdi
    0x2daccd4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2daccd9: mov    rdi,rbx
    0x2daccdc: pop    rbx
    0x2daccdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2daccd0";
}
#endif // XP2 scaffold
