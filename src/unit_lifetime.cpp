#include "c6/unit_lifetime.hpp"
#include "c6/formation_commands.hpp"
#include "c6/routes.hpp"
#include "c6/terrain.hpp"
#include "c6/visibility.hpp"
#include "c6/teleport_operations.hpp"

#include <algorithm>
#include <tuple>

namespace c6::unit_lifetime {

// Linux XP2 RVA 0x26aece0
const Manager* Manager::Get(const components::Game& game) {
    return dynamic_cast<const Manager*>(game.GetComponentByIndex(game.unit_manager_index));
}

// Linux XP2 RVA 0x26aed00
Manager* Manager::Edit(components::Game& game) {
    return dynamic_cast<Manager*>(game.EditComponentByIndex(game.unit_manager_index));
}

// Linux XP2 RVA 0x26aed20
void Manager::RegisterComponent(components::Game& game, const char* name, components::Factory factory) {
    game.unit_manager_index = game.RegisterComponent(name, std::move(factory));
    game.unit_manager_hash = initialization::MakeHash(name);
}

// Linux XP2 RVA 0x26aeda0
std::unique_ptr<Manager> Manager::CreateComponent(found_city::World& world) {
    return std::make_unique<Manager>(world);
}

// Linux XP2 RVA 0x26aee10
Manager::Manager(found_city::World& state) : world(state) {}

// Linux XP2 RVA 0x26aee60
void Manager::Initialize(components::Game* parent) { game = parent; }

// Linux XP2 RVA 0x26aee70
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x26aee80
void Manager::Reset() {
    auto* parent = game;
    Uninitialize();
    Initialize(parent);
}

// Linux XP2 RVA 0x26af880
void Manager::ChangeMovesRemaining(const StartingUnit& unit, Id whole_moves) {
    auto& grants = world.grants;
    const auto delta = static_cast<Id>(static_cast<std::uint32_t>(whole_moves) << 8);
    grants.players.at(unit.owner).movement.ChangeUnitMovesRemaining(unit.id, delta, grants.reports);
}

// Linux XP2 RVA 0x26af8b0
void Manager::FinishMoves(const StartingUnit& unit) {
    auto& grants = world.grants;
    grants.players.at(unit.owner).movement.FinishUnitMoves(unit.id, grants.reports);
}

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
            const auto location = roster.formations.at(*group).GetLocation();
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

namespace c6::initialization {

// Linux XP2 RVA 0x26b0d10
std::optional<std::uint64_t>& StartingUnit::GetAutoArchive() { return archive_id; }

// Linux XP2 RVA 0x2ba54a0
StartingUnit* GrantPlayer::CreateAt(movement::Id key) {
    const auto slot = key & 0xffff;
    if (auto* previous = FindByID(slot)) return previous;
    unit_slots.ReserveSlot(units.size(), key);
    auto& moving = movement.units.try_emplace(key).first->second;
    moving.movement_owner = this;
    return &units.emplace(key, StartingUnit{movement.formations.owner, -1, key}).first->second;
}

// Linux XP2 RVA 0x2c283c0
void StartingUnit::PostAutoArchiveCreate(StartingGrants& grants) {
    archive_id = unit_lifetime::GetComponentID(*this).GetBits();
    auto& player = grants.players.at(owner).movement;
    auto& moving = player.units.at(id);
    if (const auto* group = player.formations.Find(moving.formation.value_or(none)))
        formation_commands::SetFormation(moving, group->GetID());
    else
        moving.formation.reset();
}

} // namespace c6::initialization

namespace c6::unit_lifetime {

// Linux XP2 RVA 0x26afd90
StartingUnit* Manager::CreateUnit(NotificationTarget header,
        const std::function<void(StartingUnit&, movement::Unit&)>& load) {
    auto& player = world.grants.players.at(header.GetPlayer());
    auto* unit = player.CreateAt(header.GetID());
    if (!unit) return nullptr;
    load(*unit, player.movement.units.at(unit->id));
    unit->PostAutoArchiveCreate(world.grants);
    return unit;
}

// Linux XP2 RVA 0x26afe20
bool Manager::DestroyUnit(NotificationTarget header) {
    auto* unit = EditUnit({header.GetPlayer(), header.GetID()});
    if (!unit) return false;
    Kill(unit, false, -1);
    return true;
}

// Linux XP2 RVA 0x26afe80
movement::Formation* Manager::CreateFormation(NotificationTarget header,
        const std::function<void(movement::Formation&)>& load) {
    auto& groups = world.grants.players.at(header.GetPlayer()).movement.formations;
    auto* group = groups.CreateAt(header.GetID());
    if (!group) return nullptr;
    load(*group);
    group->PostAutoArchiveCreate(world.grants);
    return group;
}

// Linux XP2 RVA 0x26aff10
bool Manager::DestroyFormation(NotificationTarget header) {
    auto& groups = world.grants.players.at(header.GetPlayer()).movement.formations;
    const auto* group = groups.Find(header.GetID());
    if (!group) return false;
    world.DestroyFormation(header.GetPlayer(), group->GetID());
    return true;
}

// Linux XP2 RVA 0x26b1660
MovementNode::MovementNode() : result{0, 0, 0, -1, -1} {}

// Linux XP2 RVA 0x26aec20
void MovementNode::Copy(const skip_turn::PathNode& node) { result = node; }

// Linux XP2 RVA 0x26aff80
bool Manager::GetMoveToPath(NotificationTarget key, std::uint32_t destination, std::vector<MovementNode>& nodes,
                            std::vector<Id>& crossings, const PathInputs& inputs) const {
    crossings.clear();
    const auto& map = *world.grants.game.map;
    if (destination >= static_cast<std::uint32_t>(map.GetPlotCount())) return false;
    nodes.clear();
    const auto* unit = EditUnit({key.GetOwner(), key.GetID()});
    const auto* plot = map.GetPlot(static_cast<Id>(destination));
    if (!unit || !plot) return false;
    const auto& moving = world.grants.players.at(unit->owner).movement.units.at(unit->id);
    const bool attack = inputs.can_attack ? inputs.can_attack(*unit) : moving.can_attack;
    const auto flags = attack && moving.GetAttacksRemaining() > 0 ? 0x4010u : 0x4000u;
    skip_turn::PathCache cache;
    if (inputs.test_move(&cache, plot->location, flags) <= 0) return false;

    const movement::Grid grid{map.GetGridWidth(), map.GetGridHeight(), map.IsWrapX(), map.IsWrapY()};
    const auto& path = cache.GetPathNodeArray();
    nodes.resize(path.size());
    std::int16_t entry = -1;
    for (std::size_t i = path.size(); i > 0; --i) {
        auto& node = nodes[i - 1];
        node.Copy(path[i - 1]);
        node.entry_source = entry;
        entry = -1;
        const auto from = node.result.GetLocation();
        const auto source = map.GetPlotIndex(from);
        const bool revealed = inputs.sight.IsRevealed(source);
        const auto& edge = inputs.edges[source];
        if (i == 1) continue;
        const auto to = path[i - 2].GetLocation();
        if (edge.river_count > 0 && edge.IsRiverCrossing(map.GetDirectionToPlot(from, to)) &&
            (inputs.sight.IsRevealed(source) || (map.IsPlot(to) && inputs.sight.IsRevealed(to))))
            crossings.push_back(source);
        if (!revealed || from == to || grid.IsAdjacentPlotCoord(from, to)) continue;
        const auto* first = inputs.routes.GetPortalAtPlot(from);
        const auto* second = inputs.routes.GetPortalAtPlot(to);
        if (!first || !second) continue;
        if (const auto* area = inputs.routes.GetSharedArea(from, to)) {
            node.exit_source = static_cast<std::int16_t>(inputs.routes.GetSourcePlotInArea(area, first->GetSourcePlots()));
            entry = static_cast<std::int16_t>(inputs.routes.GetSourcePlotInArea(area, second->GetSourcePlots()));
        }
    }
    return true;
}

} // namespace c6::unit_lifetime
