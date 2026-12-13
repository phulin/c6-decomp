#include "c6/rebase.hpp"
#include "c6/improvement_entry.hpp"
#include "c6/fortify.hpp"
#include "c6/discovery.hpp"
#include "c6/starting_grants.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6 {
namespace {

skip_turn::Manager& operations(const RebaseMember& member) {
    auto* manager = member.manager;
    if (!manager || !manager->moves || &manager->unit != &member.unit.movement ||
        &manager->operations != &member.unit.operations ||
        manager->context.unit_id != member.unit.health.id ||
        manager->context.owner != member.unit.health.owner) {
        throw std::invalid_argument("rebase requires the live unit operation manager");
    }
    return *manager;
}

bool can_return(const TurnUnit& unit, PlotCoord destination) {
    return unit.location != destination || unit.GetActivityType() == skip_turn::intercept;
}

} // namespace

// Linux XP2 RVA 0x20e82e0
NotificationTarget RebaseMember::GetComponentID() const noexcept {
    return {static_cast<std::int16_t>(unit.health.owner), 1, unit.health.id};
}

// Linux XP2 RVA 0x2c291b0
std::int32_t RebaseMember::GetAirSlots() const noexcept {
    if (!definition_air_slots) return 0;
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(*definition_air_slots) +
                                     extra_air_slots);
}

RebaseMember* Rebase::Find(NotificationTarget key) {
    const auto it = std::ranges::find(units, key, &RebaseMember::GetComponentID);
    return it == units.end() ? nullptr : &*it;
}

RebaseMember& Rebase::Member(const skip_turn::Manager& manager) {
    auto* member = Find({static_cast<std::int16_t>(manager.context.owner), 1, manager.context.unit_id});
    if (!member || member->manager != &manager) {
        throw std::invalid_argument("missing rebase unit in owner roster");
    }
    return *member;
}

void Rebase::BindCapture() {
    owner.find_unit = [this](NotificationTarget key) -> TurnUnit* {
        auto* member = Find(key);
        return member ? &member->unit : nullptr;
    };
    owner.try_rebase = [this](TurnUnit& unit, const Map::Plot& origin, bool notify) {
        auto it = std::ranges::find_if(units, [&](auto& entry) { return &entry.unit == &unit; });
        if (it == units.end()) throw std::invalid_argument("unknown aircraft");
        return TryReBase(&*it, &origin, notify);
    };
}

void Rebase::BindChildren(skip_turn::MoveServices& world) {
    world.children = [this](const skip_turn::Manager& parent) {
        std::vector<skip_turn::Child> children;
        for (auto key : owner.pairing.GetChildren(Member(parent).GetComponentID())) {
            children.push_back({static_cast<std::uint32_t>(key.GetType()), key.id});
        }
        return children;
    };
    world.rebase_unit = [this](skip_turn::Manager& unit, PlotCoord from, PlotCoord to, bool notify) {
        ReBaseUnit(Member(unit), from, to, notify);
    };
}

void Rebase::BindAirPlacement(skip_turn::MoveServices& world) {
    world.placement = [this](skip_turn::Manager& unit, PlotCoord dest, std::uint32_t options,
                             std::uint32_t validate) {
        return SetAirUnit(Member(unit), dest, options, validate);
    };
}

// Linux XP2 RVA 0x2beedb0
void Rebase::InspectImprovement(const RebaseMember& member, const Map::Plot& origin,
                                std::int32_t range, const Map::Plot& candidate, Locations& out) const {
    if (!operations(member).context.visible_to_owner(candidate) ||
        owner.map.GetPlotDistance(origin.index, candidate.index) > range) return;
    const auto it = owner.plots.find(candidate.index);
    if (it == owner.plots.end()) return;
    const auto& site = it->second;
    // XP2 passes the improvement type as the player improvement query's index.
    if (site.type == -1 || site.improvement_owner != member.unit.health.owner ||
        site.pillaged || owner.IsOccupiedByEnemy(site.type)) return;
    const auto slots = owner.definitions.at(site.type).GetAirSlots();
    if (slots <= 0) return;
    const auto base = site.GetImprovementID(candidate.index);
    if (base != owner.pairing.GetParent(member.GetComponentID()) &&
        slots <= owner.pairing.GetNumChildren(base)) return;
    if (can_return(member.unit, candidate.location)) out.push_back(candidate.index);
}

// Linux XP2 RVA 0x2bee230
bool Rebase::GetReBaseLocations(const RebaseMember* member, const Map::Plot* origin,
                                Locations& out) const {
    if (!member || !origin) return false;
    const auto& unit = member->unit;
    const auto range = static_cast<std::int32_t>(2u * unit.movement.GetMaxMoves());
    if (range < 0) throw std::invalid_argument("negative rebase radius");
    const auto available = [&](NotificationTarget key, std::int32_t slots) {
        return key == owner.pairing.GetParent(member->GetComponentID()) ||
               slots > owner.pairing.GetNumChildren(key);
    };
    const auto append = [&](const Map::Plot* plot) {
        if (plot && owner.map.GetPlotDistance(plot->index, origin->index) <= range &&
            can_return(unit, plot->location)) out.push_back(plot->index);
    };
    for (const auto& district : owner.districts) {
        // This occupation test reads the origin plot even for a distant district.
        if (!district.complete || district.pillaged || district.IsMarkedForDelete() ||
            !district.has_city || district.city_delayed_death ||
            owner.IsOccupiedByEnemy(origin->index, true)) continue;
        if (available(district.key, district.GetAirSlots())) append(owner.map.GetPlot(district.plot));
    }
    for (const auto& carrier : units) {
        if (available(carrier.GetComponentID(), carrier.GetAirSlots())) {
            append(owner.map.GetPlot(carrier.unit.location));
        }
    }
    owner.map.IterateNeighbors(origin->location.x, origin->location.y, range, [&](auto* plot) {
        InspectImprovement(*member, *origin, range, *plot, out);
    });
    return !out.empty();
}

// Linux XP2 RVA 0x26b04a0
bool Rebase::TryReBase(RebaseMember* member, const Map::Plot* origin, bool notify) {
    if (!member || member->unit.IsDelayedDeath()) return false;
    Locations out;
    out.reserve(64);
    (void)GetReBaseLocations(member, origin, out);
    if (out.empty()) return false;
    const auto* destination = owner.map.GetPlot(static_cast<std::int32_t>(out.front()));
    return destination && ReBaseUnit(*member, origin->location, destination->location, notify);
}

// Linux XP2 RVA 0x2a4e7d0
std::span<const initialization::Occupant> Rebase::GetUnits(PlotCoord location) const {
    return occupants.GetUnits(location, 0);
}

// Local extraction of the three parent searches in ReBaseUnit.
bool Rebase::Pair(RebaseMember& member, const Map::Plot& plot) {
    auto& pairs = owner.pairing;
    const auto child = member.GetComponentID();
    const auto player = member.unit.health.owner;
    const auto accept = [&](NotificationTarget key, std::int32_t slots) {
        if (pairs.GetParent(child) == key) return true;
        if (slots <= 0 || slots <= pairs.GetNumChildren(key)) return false;
        pairs.MoveChild(key, child);
        return true;
    };
    const auto district = std::ranges::find(owner.districts, plot.index, &CaptureDistrict::plot);
    if (district != owner.districts.end() && district->key.owner == player &&
        district->complete && !district->pillaged && district->GetAirSlots() > 0 &&
        accept(district->key, district->GetAirSlots())) return true;

    for (const auto unit : GetUnits(plot.location)) {
        if (unit.owner != player) continue;
        auto* carrier = Find({child.owner, 1, unit.id});
        if (carrier && accept(carrier->GetComponentID(), carrier->GetAirSlots())) return true;
    }
    const auto it = owner.plots.find(plot.index);
    if (it == owner.plots.end()) return false;
    const auto& site = it->second;
    if (site.type == -1 || site.improvement_owner != player) return false;
    const auto slots = owner.definitions.at(site.type).GetAirSlots();
    return slots > 0 && accept(site.GetImprovementID(plot.index), slots);
}

// Linux XP2 RVA 0x26b05c0
bool Rebase::ReBaseUnit(RebaseMember& member, PlotCoord origin, PlotCoord destination, bool notify) {
    if (!destination.IsValid()) return false;
    const auto* plot = owner.map.GetPlot(destination);
    if (!plot || !Pair(member, *plot)) return false;

    auto& manager = operations(member);
    manager.SetActivityType(fortify::heal);
    const auto delta = static_cast<std::uint32_t>(manager.unit.GetMaxMoves()) << 8;
    auto& world = *manager.moves;
    const auto id = manager.context.unit_id;
    world.player.ChangeUnitMovesRemaining(id, static_cast<std::int32_t>(delta), world.reports);
    world.player.RestoreMovement(manager.unit.formation.value(), world.reports);
    // Neither a failed MoveTo nor a destination equal to the unit's location undoes pairing.
    skip_turn::MoveExecution(manager).MoveTo(destination, 0x800);
    world.player.FinishUnitMoves(id, world.reports);
    if (notify) owner.notify(member.unit.health.owner, 0xf9daff70, origin);
    return true;
}

// Linux XP2 RVA 0x26b0aa0
bool Rebase::MoveUnit(RebaseMember& member, PlotCoord destination) {
    if (!destination.IsValid() || !owner.map.GetPlot(destination)) return false;
    auto& manager = operations(member);
    skip_turn::MoveExecution(manager).MoveTo(destination, 0x800);
    manager.moves->player.FinishUnitMoves(manager.context.unit_id, manager.moves->reports);
    return true;
}

// Linux XP2 RVA 0x26b0b20
bool Rebase::PlaceUnit(RebaseMember& member, PlotCoord destination) {
    if (!destination.IsValid() || !owner.map.GetPlot(destination)) return false;
    auto& manager = operations(member);
    const auto status = skip_turn::MoveExecution(manager).SetFormation(destination, 1, 0x50);
    manager.moves->player.FinishUnitMoves(manager.context.unit_id, manager.moves->reports);
    return status != 0;
}

// Partial. Initialized map, stable visibility and an already deployed aircraft.
// Reporting, sight, fortification grants and entry subscribers are supplied.
// Linux XP2 RVA 0x2c41520
std::int32_t Rebase::SetAirUnit(RebaseMember& member, PlotCoord destination,
                                std::uint32_t options, std::uint32_t validate) {
    auto& manager = operations(member);
    auto& world = *manager.moves;
    const auto initial = manager.operations.location;
    std::int32_t status = 1;
    if (options & 1) {
        PlotCoord alternate{-9999, -9999};
        status = world.validate(manager.unit, destination, validate, &alternate, INT32_MAX, {});
        if (!status) return 0;
        if (status == 2) destination = alternate;
    }
    const auto from = manager.operations.location;
    if (manager.unit.domain != 1 || manager.unit.embarked || manager.unit.can_embark ||
        !owner.map.IsPlot(from) || !owner.map.IsPlot(destination)) {
        throw std::invalid_argument("air placement requires an on-map non-embarking aircraft");
    }
    const initialization::Occupant key{manager.context.owner, manager.context.unit_id};
    auto layer = occupants.RemoveUnit(key, from, -1);
    if (layer == 0) {
        const auto old_index = owner.map.GetPlotIndex(from);
        --layer_zero_counts[old_index];
        std::erase(owner.plots[old_index].layer_zero, &member.unit);
    }
    manager.operations.SetLocation(destination);
    member.unit.location = destination;
    if (manager.formation) {
        manager.formation->location = destination;
        if (roster) roster->formation_locations.at(manager.unit.formation.value()) = destination;
    }
    const auto index = owner.map.GetPlotIndex(destination);
    member.unit.plot = end_plot(index);
    if (layer == -1) layer = manager.unit.layer;
    manager.unit.layer = layer;
    if (roster) roster->units.at(key.id).layer = layer;
    occupants.AddUnit(key, destination, layer, owner.map);
    if (layer == 0) {
        ++layer_zero_counts[index];
        owner.plots[index].layer_zero.push_back(&member.unit);
    }
    auto& effects = world.ordinary;
    if (options & 6) {
        manager.operations.SetNeedsMovementCompletion(true);
    } else {
        manager.CompleteMovement();
    }
    effects.report_move(manager, from);
    if (auto* sight = effects.unit_sight) {
        auto& unit = sight->units.State(manager.context.owner).units.at(manager.context.unit_id);
        sight->UpdateMap(unit, destination, true);
    } else effects.update_sight(manager, destination);
    if (effects.entry) effects.entry->placed(manager.context.owner, manager.context.unit_id, from);
    else effects.improvement_moved(manager, from);
    fortify::SetFortifyTurns(manager.operations, 0);
    for (auto turns : effects.fortification_grants(destination)) {
        if (turns > 0) fortify::SetFortifyTurns(manager.operations, turns);
    }
    effects.aftermath(manager, initial, from);
    if (effects.discovery) effects.discovery->after_placement(key.owner, key.id, initial);
    return status;
}

} // namespace c6
