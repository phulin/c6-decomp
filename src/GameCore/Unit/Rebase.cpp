#include "GameCore/Unit/Rebase.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "Simulation/UnitPlacement.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation {
namespace {

GameCore::Unit::Operations::Manager& operations(const RebaseMember& member) {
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
    return unit.location != destination || unit.GetActivityType() == SkipTurn::intercept;
}

} // namespace

// Linux XP2 RVA 0x20e82e0
GameCore::Player::ComponentID RebaseMember::GetComponentID() const noexcept {
    return {GameCore::PlayerTypes(unit.health.owner), unit.health.id, GameCore::Player::ComponentID::UNIT};
}

// Linux XP2 RVA 0x2c291b0
std::int32_t RebaseMember::GetAirSlots() const noexcept {
    if (!definition_air_slots) return 0;
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(*definition_air_slots) +
                                     (carrier ? carrier->air_slot_modifier : 0));
}

RebaseMember* Rebase::Find(GameCore::Player::ComponentID key) {
    const auto it = std::ranges::find(units, key, &RebaseMember::GetComponentID);
    return it == units.end() ? nullptr : &*it;
}

RebaseMember& Rebase::Member(const GameCore::Unit::Operations::Manager& manager) {
    auto* member = Find({GameCore::PlayerTypes(manager.context.owner), manager.context.unit_id, GameCore::Player::ComponentID::UNIT});
    if (!member || member->manager != &manager) {
        throw std::invalid_argument("missing rebase unit in owner roster");
    }
    return *member;
}

void Rebase::BindCapture() {
    owner.find_unit = [this](GameCore::Player::ComponentID key) -> TurnUnit* {
        auto* member = Find(key);
        return member ? &member->unit : nullptr;
    };
    owner.try_rebase = [this](TurnUnit& unit, const GameCore::Map::IInstance::Plot& origin, bool notify) {
        auto it = std::ranges::find_if(units, [&](auto& entry) { return &entry.unit == &unit; });
        if (it == units.end()) throw std::invalid_argument("unknown aircraft");
        return TryReBase(&*it, &origin, notify);
    };
}

void Rebase::BindChildren(SkipTurn::MoveServices& world) {
    world.children = [this](const GameCore::Unit::Operations::Manager& parent) {
        std::vector<SkipTurn::Child> children;
        for (auto key : owner.pairing.GetChildren(Member(parent).GetComponentID())) {
            children.push_back({static_cast<std::uint32_t>(key.GetType()), key.GetID()});
        }
        return children;
    };
    world.rebase_unit = [this](GameCore::Unit::Operations::Manager& unit, PlotCoord from, PlotCoord to, bool notify) {
        ReBaseUnit(Member(unit), from, to, notify);
    };
}

void Rebase::BindAirPlacement(SkipTurn::MoveServices& world) {
    if (owner.units) {
        auto& grants = owner.units->world.grants;
        auto& player = grants.players.at(owner.player);
        if (&occupants != &grants.occupants || &layer_zero_counts != &grants.layer_zero_counts ||
            &world.player != &player.movement || (roster && roster != &player) ||
            (world.ordinary.grants && world.ordinary.grants != &grants))
            throw std::invalid_argument("air placement requires the captured player's map and roster");
        roster = &player;
        for (auto& member : units) {
            auto it = player.units.find(member.unit.health.id);
            if (it != player.units.end() && &it->second.health == &member.unit.health)
                member.carrier = &it->second;
        }
        world.ordinary.grants = &grants;
        // The rebase path requests unfiltered unit validation. An explicitly
        // bound movement validator can also handle custom movement filters.
        if (!world.validate) world.validate = [this, &grants](const Simulation::Movement::Unit& moving,
                 PlotCoord at, std::uint32_t flags, PlotCoord* out, std::int32_t range,
                 const Simulation::Movement::PlacementFilter& filter) {
            if (filter) throw std::invalid_argument("filtered movement requires placement rules");
            const auto member = std::ranges::find_if(units, [&](const RebaseMember& entry) {
                return &entry.unit.movement == &moving;
            });
            if (member == units.end()) throw std::invalid_argument("missing rebase member");
            const auto& unit = roster->units.at(member->unit.health.id);
            return grants.IsValidLocation(unit, at, flags, out, range);
        };
    }
    world.placement = [this](GameCore::Unit::Operations::Manager& unit, PlotCoord dest, std::uint32_t options,
                             std::uint32_t validate) {
        return SetAirUnit(Member(unit), dest, options, validate);
    };
}

// Linux XP2 RVA 0x2beedb0
void Rebase::InspectImprovement(const RebaseMember& member, const GameCore::Map::IInstance::Plot& origin,
                                std::int32_t range, const GameCore::Map::IInstance::Plot& candidate, Locations& out) const {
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
bool Rebase::GetReBaseLocations(const RebaseMember* member, const GameCore::Map::IInstance::Plot* origin,
                                Locations& out) const {
    if (!member || !origin) return false;
    const auto& unit = member->unit;
    const auto range = static_cast<std::int32_t>(2u * unit.movement.GetMaxMoves());
    if (range < 0) throw std::invalid_argument("negative rebase radius");
    const auto available = [&](GameCore::Player::ComponentID key, std::int32_t slots) {
        return key == owner.pairing.GetParent(member->GetComponentID()) ||
               slots > owner.pairing.GetNumChildren(key);
    };
    const auto append = [&](const GameCore::Map::IInstance::Plot* plot) {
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
bool Rebase::TryReBase(RebaseMember* member, const GameCore::Map::IInstance::Plot* origin, bool notify) {
    if (!member || member->unit.IsDelayedDeath()) return false;
    Locations out;
    out.reserve(64);
    (void)GetReBaseLocations(member, origin, out);
    if (out.empty()) return false;
    const auto* destination = owner.map.GetPlot(static_cast<std::int32_t>(out.front()));
    return destination && ReBaseUnit(*member, origin->location, destination->location, notify);
}

// Local extraction of the three parent searches in ReBaseUnit.
bool Rebase::Pair(RebaseMember& member, const GameCore::Map::IInstance::Plot& plot) {
    auto& pairs = owner.pairing;
    const auto child = member.GetComponentID();
    const auto player = member.unit.health.owner;
    const auto accept = [&](GameCore::Player::ComponentID key, std::int32_t slots) {
        if (pairs.GetParent(child) == key) return true;
        if (slots <= 0 || slots <= pairs.GetNumChildren(key)) return false;
        pairs.MoveChild(key, child);
        return true;
    };
    const auto district = std::ranges::find(owner.districts, plot.index, &CaptureDistrict::plot);
    if (district != owner.districts.end() && int(district->key.GetOwner()) == player &&
        district->complete && !district->pillaged && district->GetAirSlots() > 0 &&
        accept(district->key, district->GetAirSlots())) return true;

    for (const auto& unit : occupants.GetUnits(plot.location)) {
        if (int(unit.GetOwner()) != player) continue;
        auto* carrier = Find(unit);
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
    manager.SetActivityType(Fortify::heal);
    const auto delta = static_cast<std::uint32_t>(manager.unit.GetMaxMoves()) << 8;
    auto& world = *manager.moves;
    const auto id = manager.context.unit_id;
    world.player.ChangeUnitMovesRemaining(id, static_cast<std::int32_t>(delta), world.reports);
    world.player.RestoreMovement(manager.unit.formation.value(), world.reports);
    // Neither a failed MoveTo nor a destination equal to the unit's location undoes pairing.
    SkipTurn::MoveExecution(manager).MoveTo(destination, 0x800);
    world.player.FinishUnitMoves(id, world.reports);
    if (notify) owner.notify(member.unit.health.owner, 0xf9daff70, origin);
    return true;
}

// Linux XP2 RVA 0x26b0aa0
bool Rebase::MoveUnit(RebaseMember& member, PlotCoord destination) {
    if (!destination.IsValid() || !owner.map.GetPlot(destination)) return false;
    auto& manager = operations(member);
    SkipTurn::MoveExecution(manager).MoveTo(destination, 0x800);
    manager.moves->player.FinishUnitMoves(manager.context.unit_id, manager.moves->reports);
    return true;
}

// Linux XP2 RVA 0x26b0b20
bool Rebase::PlaceUnit(RebaseMember& member, PlotCoord destination) {
    if (!destination.IsValid() || !owner.map.GetPlot(destination)) return false;
    auto& manager = operations(member);
    const auto status = SkipTurn::MoveExecution(manager).SetFormation(destination, 1, 0x50);
    manager.moves->player.FinishUnitMoves(manager.context.unit_id, manager.moves->reports);
    return status != 0;
}

// Linux XP2 RVA 0x2c41520
std::int32_t Rebase::SetAirUnit(RebaseMember& member, PlotCoord destination,
                                std::uint32_t options, std::uint32_t validate) {
    auto& manager = operations(member);
    if (manager.unit.domain != 1) throw std::invalid_argument("air placement requires an aircraft");
    Initialization::UnitPlacement placement(manager, *manager.moves);
    placement.bases = this;
    placement.turn = &member.unit;
    return placement.Set(destination, options, validate);
}

} // namespace Simulation
