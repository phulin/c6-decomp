#include "Simulation/PlotYield/DistrictState.hpp"
#include "Simulation/DistrictYields.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::RestRepair {
namespace {

using Int = std::int32_t;
using Combat::Territory;
using ops::Context;
using ops::Operation;
using ops::ProcessingData;
using ops::Request;
using ops::StartData;

Int add(Int a, Int b) {
    return static_cast<Int>(static_cast<std::int64_t>(a) + b);
}

Int modifier(const GameCore::Unit::HealthModifiers& values, Territory territory) {
    switch (territory) {
    case Territory::friendly: return values.friendly;
    case Territory::neutral: return values.neutral;
    case Territory::enemy: return values.enemy;
    default: return 0;
    }
}

bool crowded(const GameCore::Unit::Operations::Manager& manager) {
    return manager.context.unit_human && Fortify::GetFortifyTurns(manager.operations) == 0 &&
           manager.FormationFriendlyCount() > manager.context.plot_unit_limit;
}

UnitStartActor& actor(const Rules& rules, const GameCore::Unit::Operations::Manager& manager) {
    return rules.start.actors.at(manager.context.unit_id);
}

void increment(const Rules& rules, GameCore::Unit::Operations::Manager& manager) {
    auto& health = actor(rules, manager).unit.health;
    Fortify::SetFortifyTurns(manager.operations, add(Fortify::GetFortifyTurns(manager.operations), 1));
    health.fortify_turns = Fortify::GetFortifyTurns(manager.operations);
}

const AlertSight& sight(const Rules& rules) {
    if (!rules.start.sight) throw std::invalid_argument("missing alert sight queries");
    return *rules.start.sight;
}

Fortify::Handler fortification(const Rules& rules, const GameCore::Unit::Operations::Manager& manager) {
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
Int GetReligionHealRate(const GameCore::Map::IInstance& map, std::span<const District> districts,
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

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dab1c0
std::uint32_t RestRepair::GetOperationHash() {
    return 0x7d63187b;
}

// Linux XP2 RVA 0x2daaaf0
Simulation::RestRepair::Int RestRepair::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dab110
Simulation::SkipTurn::Request RestRepair::MakeRequest(const Simulation::SkipTurn::Context& context) {
    return Simulation::SkipTurn::Request{Simulation::SkipTurn::Operation{GetOperationType(context)}};
}

// Linux XP2 RVA 0x2daab50
bool RestRepair::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord> plot,
                          bool visible_only) const {
    const auto id = manager.context.unit_id;
    const auto* roster = rules.start.roster;
    if (!roster || !rules.start.actors.contains(id)) return false;
    const auto it = roster->units.find(id);
    if (it == roster->units.end()) return false;
    const auto& record = it->second;
    const auto& subject = rules.start.Actor(id);
    const auto& unit = manager.unit;
    const auto& health = record.health;
    if (&subject.unit.movement != &unit || &record.operations != &manager.operations ||
        record.GetOwner() != manager.context.owner) return false;
    if (record.IsGreatPerson() || health.damage == 0 || Simulation::Fortify::IsWaiting(unit))
        return false;
    if (unit.GetDomain() == 2 && !unit.IsEmbarked() && health.GetCombat(false) > 0) return false;
    if (visible_only) return true;

    const auto& current = subject.unit.healing;
    if (current.strategic_resource && !Simulation::Combat::CanAccessResourceForUnitHealing(*current.strategic_resource))
        return false;
    if (subject.RestRepairCannotHealThisTerritory()) return false;
    const auto territory = current.current_territory(record.GetOwner(), record.GetLocation());
    if (record.GetReligion().GetReligiousStrength(unit) > 0) {
        if (!plot || !current.world || !current.world->plots.map.GetPlot(*plot)) return false;
        auto target = current;
        target.location = *plot;
        return target.religious_rate(health, territory) > 0;
    }
    if ((territory == Simulation::Combat::Territory::enemy || territory == Simulation::Combat::Territory::neutral) &&
        unit.IsEmbarked()) return false;
    const auto& base = unit.GetDomain() == 0 ? rules.naval : rules.land;
    return Simulation::RestRepair::add(Simulation::RestRepair::modifier(base, territory),
        Simulation::RestRepair::modifier(health.GetHealthModifiers(), territory)) > 0;
}

// Linux XP2 RVA 0x2daafe0
void RestRepair::Start(Manager& manager, const Node&, Simulation::SkipTurn::StartData&) const {
    manager.Send({Simulation::SkipTurn::EventType::started, GetHash()});
}

// Linux XP2 RVA 0x2dab030
bool RestRepair::Update(Manager& manager, const Node&, Simulation::Fortify::ProcessingData& data) const {
    if (Simulation::RestRepair::actor(rules, manager).unit.health.damage > 0) {
        if (!manager.moves) throw std::invalid_argument("missing movement for Rest/Repair");
        manager.moves->player.FinishUnitMoves(manager.context.unit_id, manager.moves->reports);
    }
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2dab060
bool RestRepair::CheckComplete(Manager& manager, const Node&, Simulation::Fortify::ProcessingData& data) const {
    const auto& subject = Simulation::RestRepair::actor(rules, manager);
    if (subject.unit.health.damage > 0 && !subject.RestRepairCannotHealThisTerritory()) {
        data.done = false;
        return true;
    }
    data.done = true;
    manager.SetActivityType(Simulation::SkipTurn::awake);
    return false;
}

// Linux XP2 RVA 0x2d9ff70
std::uint32_t Heal::GetOperationHash() {
    return 0x7eb896fb;
}

// Linux XP2 RVA 0x2d9fc10
Simulation::RestRepair::Int Heal::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9fc70
bool Heal::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>,
                    bool visible_only) const {
    const auto& subject = Simulation::RestRepair::actor(rules, manager);
    const auto& unit = manager.unit;
    if (subject.unit.health.damage <= 0 || !unit.formation || Simulation::RestRepair::crowded(manager)) return false;
    if (!Simulation::Fortify::IsFortifyable(unit) || Simulation::Fortify::IsWaiting(unit) || unit.embarked) return false;
    return visible_only || !subject.HealCannotHealThisTerritory();
}

// Linux XP2 RVA 0x2d9fdd0
bool Heal::Update(Manager& manager, const Node&, Simulation::Fortify::ProcessingData& data) const {
    if (!manager.unit.HasMoved() && Simulation::Fortify::IsFortifyable(manager.unit) &&
        Simulation::Fortify::GetFortifyTurns(manager.operations) < rules.fortify_max) {
        Simulation::RestRepair::increment(rules, manager);
    }
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2d9fe30
bool Heal::CheckComplete(Manager& manager, const Node&, Simulation::Fortify::ProcessingData& data) const {
    const auto& subject = Simulation::RestRepair::actor(rules, manager);
    if (subject.unit.health.damage > 0 && !subject.HealCannotHealThisTerritory()) {
        data.done = false;
        data.segment_done = true;
        return true;
    }
    data.done = true;
    manager.SetActivityType(Simulation::SkipTurn::awake);
    return false;
}

// Linux XP2 RVA 0x2daccc0
std::uint32_t Sleep::GetOperationHash() {
    return 0xfd89387a;
}

// Linux XP2 RVA 0x2dacaf0
Simulation::RestRepair::Int Sleep::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dacbc0
bool Sleep::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const {
    const auto& unit = manager.unit;
    if (!Simulation::Fortify::NoDefensiveBonus(unit) && Simulation::Fortify::IsCombat(unit) &&
        !unit.embarked && unit.domain != 1) return false;
    if (Simulation::RestRepair::crowded(manager) || (Simulation::Fortify::IsFortifyable(unit) && !unit.embarked)) return false;
    return !Simulation::Fortify::IsWaiting(unit) && manager.operations.espionage_operation == -1;
}

// Linux XP2 RVA 0x2dacb50
void Sleep::Start(Manager& manager, const Node&, Simulation::SkipTurn::StartData& data) const {
    manager.Send({Simulation::SkipTurn::EventType::started, GetHash(), 0});
    manager.SetActivityType(Simulation::SkipTurn::sleep);
    data.remove = true;
}

// Linux XP2 RVA 0x2d95c90
std::uint32_t Alert::GetOperationHash() {
    return 0xe547bc17;
}

// Linux XP2 RVA 0x2d95770
Simulation::RestRepair::Int Alert::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d95c70
Simulation::SkipTurn::Request Alert::MakeRequest(const Simulation::SkipTurn::Context& context) {
    return Simulation::SkipTurn::Request{Simulation::SkipTurn::Operation{GetOperationType(context)}};
}

// Linux XP2 RVA 0x2d957d0
bool Alert::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>,
                     bool visible_only) const {
    const auto& unit = manager.unit;
    if (!unit.formation || Simulation::RestRepair::crowded(manager) || !Simulation::Fortify::IsCombat(unit) || unit.embarked ||
        unit.activity == Simulation::SkipTurn::intercept) return false;
    return visible_only || !Simulation::RestRepair::actor(rules, manager).IsEnemyVisible(Simulation::RestRepair::sight(rules));
}

// Linux XP2 RVA 0x2d958d0
void Alert::Start(Manager& manager, const Node&, Simulation::SkipTurn::StartData&) const {
    manager.Send({Simulation::SkipTurn::EventType::started, GetHash()});
}

// Linux XP2 RVA 0x2d95920
bool Alert::Update(Manager& manager, const Node&, Simulation::Fortify::ProcessingData& data) const {
    if (Simulation::Fortify::IsFortifyable(manager.unit)) {
        if (Simulation::Fortify::GetFortifyTurns(manager.operations) < rules.fortify_max) {
            Simulation::RestRepair::increment(rules, manager);
        } else {
            manager.SetActivityType(Simulation::Fortify::sentry);
        }
    }
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2d95990
bool Alert::CheckComplete(Manager& manager, const Node&, Simulation::Fortify::ProcessingData& data) const {
    const auto it = rules.start.actors.find(manager.context.unit_id);
    if (it != rules.start.actors.end() && it->second.IsEnemyVisible(Simulation::RestRepair::sight(rules))) {
        data.done = true;
        manager.SetActivityType(Simulation::SkipTurn::awake);
    } else {
        data.done = false;
        data.segment_done = true;
    }
    return false;
}

// Linux XP2 RVA 0x2d95a20
bool Alert::Deactivate(Manager& manager, const Node& node) const {
    if (manager.unit.activity == Simulation::Fortify::sentry) manager.SetActivityType(Simulation::SkipTurn::awake);
    return BaseHandler::Deactivate(manager, node);
}

// Linux XP2 RVA 0x2d9e0a0
std::uint32_t Fortify::GetOperationHash() {
    return Simulation::Fortify::fortify_hash;
}

// Linux XP2 RVA 0x2d9de60
Simulation::RestRepair::Int Fortify::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9e080
Simulation::SkipTurn::Request Fortify::MakeRequest(const Simulation::SkipTurn::Context& context) {
    return Simulation::SkipTurn::Request{Simulation::SkipTurn::Operation{GetOperationType(context)}};
}

// Local queue adapters. The reconstructed methods are in fortify.cpp.
bool Fortify::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const {
    return Simulation::RestRepair::fortification(rules, manager).CanStart();
}

void Fortify::Start(Manager& manager, const Node&, Simulation::SkipTurn::StartData&) const {
    Simulation::RestRepair::fortification(rules, manager).Start();
}

bool Fortify::Update(Manager& manager, const Node&, Simulation::Fortify::ProcessingData& data) const {
    return Simulation::RestRepair::fortification(rules, manager).Update(data);
}

bool Fortify::CheckComplete(Manager& manager, const Node&, Simulation::Fortify::ProcessingData& data) const {
    return Simulation::RestRepair::fortification(rules, manager).CheckComplete(data, rules.fortify_max);
}

} // namespace GameCore::Unit::Operations

namespace Simulation::RestRepair {

bool QueueHealth::HealOperationAtFront(const Combat::MeleeUnit& unit) {
    const auto& manager = start.actors.at(unit.id).operations;
    const auto& queue = manager.operations.queue;
    return !queue.empty() && queue.front().runtime_id == GameCore::Unit::Operations::Heal::GetOperationType(manager.context);
}

void QueueHealth::ClearOperations(Combat::MeleeUnit& unit) {
    start.actors.at(unit.id).operations.Clear();
}

}  // namespace Simulation::RestRepair

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d95cf0
Alert::~Alert() = default;

// Linux XP2 RVA 0x2d9e0b0
Fortify::~Fortify() = default;

// Linux XP2 RVA 0x2d9ff80
Heal::~Heal() = default;

// Linux XP2 RVA 0x2dab1d0
RestRepair::~RestRepair() = default;

// Linux XP2 RVA 0x2daccd0
Sleep::~Sleep() = default;

// Linux XP2 RVA 0x2daab20
RestRepair::RestRepair(const Simulation::RestRepair::Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}

// Linux XP2 RVA 0x2d9fc40
Heal::Heal(const Simulation::RestRepair::Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}

// Linux XP2 RVA 0x2dacb20
Sleep::Sleep() : BaseHandler(GetOperationHash()) {}

// Linux XP2 RVA 0x2d957a0
Alert::Alert(const Simulation::RestRepair::Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}

// Linux XP2 RVA 0x2d9de90
Fortify::Fortify(const Simulation::RestRepair::Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}

} // namespace GameCore::Unit::Operations

namespace Simulation::RestRepair {

QueueHealth::QueueHealth(UnitStart& start) : start(start) {}

} // namespace Simulation::RestRepair
