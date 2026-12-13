#include "c6/unit_lifetime.hpp"
#include "c6/teleport_operations.hpp"

#include <algorithm>
#include <tuple>

namespace c6::unit_lifetime {

// Linux XP2 RVA 0x20e82e0
Component GetComponentID(const StartingUnit& unit) {
    return {static_cast<std::int16_t>(unit.owner), 1, unit.id};
}

// Linux XP2 RVA 0x2d31aa0
void RemovePromotableUnit(PromoteUnit& notice, Component unit) {
    if (unit == empty) return;
    for (auto it = notice.units.begin(); it != notice.units.end();) {
        if (*it != unit) {
            ++it;
            continue;
        }
        it = notice.units.erase(it);
        if (notice.GetTarget() == unit && !notice.units.empty()) {
            notice.SetTarget(notice.units.front());
        }
    }
}

bool Pairings::Less::operator()(Component a, Component b) const {
    return std::tie(a.owner, a.type, a.id) < std::tie(b.owner, b.type, b.id);
}

// Linux XP2 RVA 0x26967b0
bool Pairings::AddChild(Component parent, Component child) {
    if (parent == empty || child == empty) return false;
    auto& list = children[parent];
    if (std::ranges::find(list, child) != list.end()) return false;
    list.push_back(child);
    parents[child] = parent;
    if (report) report(Event::added, parent, child);
    return true;
}

// Linux XP2 RVA 0x26969d0
bool Pairings::RemoveChild(Component parent, Component child) {
    if (parent == empty || child == empty) return false;
    const auto found = children.find(parent);
    if (found == children.end()) return false;
    auto& list = found->second;
    const auto it = std::ranges::find(list, child);
    if (it == list.end()) return false;
    list.erase(it);
    parents.erase(child);
    if (report) report(Event::removed, parent, child);
    return true;
}

// Linux XP2 RVA 0x2696b40
bool Pairings::MoveChild(Component parent, Component child) {
    const auto previous = GetParent(child);
    if (previous == parent) return false;
    RemoveChild(previous, child);
    return AddChild(parent, child);
}

// Linux XP2 RVA 0x2696bb0
Component Pairings::GetParent(Component child) const {
    if (child == empty) return empty;
    const auto it = parents.find(child);
    return it == parents.end() ? empty : it->second;
}

// Linux XP2 RVA 0x2696c70
const std::vector<Component>& Pairings::GetChildren(Component parent) const {
    static const std::vector<Component> none;
    if (parent == empty) return none;
    const auto it = children.find(parent);
    return it == children.end() ? none : it->second;
}

// Linux XP2 RVA 0x2696d60
std::uint32_t Pairings::GetNumChildren(Component parent) const {
    if (parent == empty) return 0;
    const auto it = children.find(parent);
    return it == children.end() ? 0 : static_cast<std::uint32_t>(it->second.size());
}

// XP2 ignores the optional placement parameters and always passes (1, 0).
// Linux XP2 RVA 0x2ba5450
StartingUnit* Manager::Create(Id owner, initialization::Hash type, Id x, Id y, initialization::Hash city) {
    auto* unit = world.grants.Create(owner, type, city);
    if (!unit) return nullptr;
    if (world.grants.Set(*unit, x, y, 1, 0)) return unit;
    world.Destroy(unit);
    return nullptr;
}

// Linux XP2 RVA 0x2c15870
StartingUnit* Manager::EditUnit(Occupant key) const {
    if (key.owner == -1 || key.id == UINT32_MAX) return nullptr;
    auto& players = world.grants.players;
    const auto it = players.find(key.owner);
    return it == players.end() ? nullptr : it->second.FindByID(key.id);
}

// Linux XP2 RVA 0x2920240
bool Manager::IsBesieged(const District& district, PlotCoord location) const {
    const auto player = world.players.find(district.city.owner);
    const auto* city = player == world.players.end() ? nullptr
        : teleport_operations::FindCity(player->second, district.city.id);
    if (city ? city->GetCombat().HasSiegeProtection() : district.siege_protection) return false;
    const auto owner = district.city.owner;
    if (best_defender(owner, location)) return true;
    auto& grants = world.grants;
    bool surrounded = true;
    for (Id direction = 0; direction < 6; ++direction) {
        const auto* plot = grants.game.map->GetAdjacentPlot(location, direction);
        if (!plot || !plot->location.IsValid() || world.plots.at(plot->index).impassable) continue;
        for (const auto key : grants.occupants.GetUnits(plot->location, 0)) {
            const auto* unit = EditUnit(key);
            if (unit && auto_siege(*unit) && at_war(owner, key.owner)) return true;
        }
        // Even after finding a gap, a later unit can impose a siege.
        if (!enemy_or_zoc(owner, plot->location)) surrounded = false;
    }
    return surrounded;
}

// Linux XP2 RVA 0x2920480
void Manager::SetSiegeStatus(District& district, bool value) {
    if (district.state.besieged == value) return;
    district.state.besieged = value;
    if (report_siege) report_siege(district.city, value);
}

// Linux XP2 RVA 0x2be1ff0
void Manager::CheckSiegePlot(PlotCoord center, Id owner, const Map::Plot& plot) {
    const auto& map = *world.grants.game.map;
    if (plot.location == center || map.GetPlotDistance(map.GetPlotIndex(center), plot.index) > 3) return;
    const auto& tile = world.plots.at(plot.index);
    if (tile.owner == -1 || !tile.city || tile.owner == owner) return;
    const auto it = districts.find(plot.index);
    if (it == districts.end()) return;
    SetSiegeStatus(it->second, IsBesieged(it->second, plot.location));
}

// Linux XP2 RVA 0x2be1ab0
void Manager::CheckForSiegeNear(PlotCoord center, Id owner) {
    world.grants.game.map->IterateNeighbors(center.x, center.y, 3, [&](const Map::Plot* plot) {
        CheckSiegePlot(center, owner, *plot);
    });
}

// Linux XP2 RVA 0x26af000
bool Manager::DestroyUnit(StartingUnit* unit, bool delay) {
    if (!unit) return false;
    auto& grants = world.grants;
    const auto& map = *grants.game.map;
    const auto layer = unit->layer;
    for (Id direction = 0; direction < 6; ++direction) {
        const auto* plot = map.GetAdjacentPlot(unit->operations.location, direction);
        if (!plot) continue;
        for (const auto key : grants.occupants.GetUnits(plot->location, layer)) {
            const auto* other = EditUnit(key);
            if (!other) continue;
            auto& player = grants.players.at(other->owner);
            auto& roster = player.movement;
            const auto group = roster.units.at(other->id).formation;
            if (!group || !roster.formations.at(*group).HasMovedIntoZOC()) continue;
            const auto location = player.formation_locations.at(*group);
            const bool moved = map.GetPlot(location) && in_zoc(other->owner, *group, location);
            roster.SetHasMovedIntoZOC(*group, moved, grants.reports);
        }
    }

    // Each child unlinks itself. XP2 copies the list and resolves every ID
    // through the dying unit's owner, regardless of the owner in the key.
    const auto children = pairings.GetChildren(GetComponentID(*unit));
    for (const auto child : children) {
        if (auto* found = grants.players.at(unit->owner).FindByID(child.id)) {
            Kill(found, true, -1);
        }
    }
    const auto key = GetComponentID(*unit);
    pairings.RemoveChild(pairings.GetParent(key), key);
    CheckForSiegeNear(unit->operations.location, unit->owner);
    if (delay) {
        if (!unit->operations.IsDelayedDeath()) world.DelayedDestroy(unit);
    } else {
        world.Destroy(unit);
    }
    return true;
}

// Linux XP2 RVA 0x26aeff0
bool Manager::Kill(StartingUnit* unit, bool delay, Id) {
    return DestroyUnit(unit, delay);
}

// Bind the combat callbacks to the roster. The reference can expire in Kill.
// Linux XP2 RVA 0x26aeff0
void Manager::Kill(combat::MeleeUnit& health, bool delay, Id player) {
    Kill(EditUnit({health.owner, health.id}), delay, player);
}

// Linux XP2 RVA 0x26af300
bool Manager::DoDelayedDeath(StartingUnit& unit) {
    return combat::DoDelayedDeath(unit.health, *this);
}

} // namespace c6::unit_lifetime
