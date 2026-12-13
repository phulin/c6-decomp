#include "c6/teleport_operations.hpp"

#include "c6/discovery.hpp"
#include "c6/formation_commands.hpp"
#include "c6/fortify.hpp"
#include "c6/improvement_entry.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::teleport_operations {

// Linux XP2 RVA 0x1fe2410
Id GetFeatureType(const plot_yield::Plot& plot) {
    return plot.feature;
}

// Linux XP2 RVA 0x1fe24c0
bool IsImpassable(const plot_yield::Plot& plot) {
    return plot.impassable;
}

// Linux XP2 RVA 0x1fe25b0
bool IsCity(const plot_yield::Plot& plot, const plot_yield::Definitions& defs) {
    return plot.IsCity(defs);
}

// Linux XP2 RVA 0x1fe2460
NotificationTarget GetOwningCity(const plot_yield::Plot& plot) {
    return {plot.owner, 2, plot.city_id};
}

// Linux XP2 RVA 0x20b4490
bool IsSpy(const initialization::UnitType& type) {
    return type.spy;
}

// Linux XP2 RVA 0x206dfe0
Id GetOperation(const ops::Operations& operations) {
    return operations.espionage_operation;
}

// Linux XP2 RVA 0x2a416a0
NotificationTarget World::GetCity(PlotCoord location) const {
    const auto& rules = terrain.builder.yields;
    const auto* plot = rules.map.GetPlot(location);
    if (!plot) return ObjectPairing::invalid;
    const auto& tile = rules.plots.at(plot->index);
    return tile.IsCity(rules.defs) ? GetOwningCity(tile) : ObjectPairing::invalid;
}

// Linux XP2 RVA 0x2a5cc90
const found_city::Record* FindSlot(const std::map<Hash, found_city::Record>& cities, Hash id) {
    if (id == UINT32_MAX) return nullptr;
    // This lookup uses only the slot, even for a stale serial number.
    for (const auto& [key, city] : cities) {
        if ((key & 0xffff) == (id & 0xffff)) return &city;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a597e0
const found_city::Record* FindCity(const found_city::Player& player, Hash id) {
    return FindSlot(player.cities, id);
}

// Linux XP2 RVA 0x286dc40
const found_city::Record* World::GetCity(Id owner, Hash id) const {
    if (!terrain.builder.yields.players.GetValidPlayer(owner)) return nullptr;
    const auto& players = terrain.builder.game.players;
    const auto player = players.find(owner);
    return player == players.end() ? nullptr : FindCity(player->second, id);
}

// Linux XP2 RVA 0x286dc80
const found_city::Record* World::GetCityAt(PlotCoord location) const {
    if (!location.IsValid()) return nullptr;
    const auto key = GetCity(location);
    return key.IsValid() ? GetCity(key.owner, key.id) : nullptr;
}

namespace {

PlotCoord destination(const ops::Operation& order) {
    return order.parameters
        ? dynamic_cast<const unit_operations::SingleLocation&>(*order.parameters).AsLocation()
        : initialization::invalid;
}

bool available(const World& world, const ops::Manager& actor, PlotCoord dest, Hash flags) {
    if (actor.moves->validate(actor.unit, dest, flags, nullptr, INT32_MAX, {}) != 1) return false;
    const auto& rules = world.placement(actor);
    const auto occupants = rules.occupants(dest, actor.unit.layer);
    return rules.GetFriendlyUnitsOfTypeCount(actor.unit, occupants, false) < actor.context.plot_unit_limit;
}

bool publish(unit_operations::Results& out, Rebase::Locations& plots) {
    if (plots.empty()) return false;
    out.arrays[targets] = std::move(plots);
    return true;
}

RebaseMember& member(Rebase& bases, const ops::Manager& actor) {
    const auto it = std::ranges::find(bases.units, &actor, &RebaseMember::manager);
    if (it == bases.units.end()) throw std::invalid_argument("missing aircraft in owner roster");
    return *it;
}

const initialization::UnitType* definition(const World& world, const ops::Manager& actor) {
    const auto& types = world.terrain.builder.game.grants.types;
    return Hash(actor.unit.type) < types.size() ? &types[actor.unit.type] : nullptr;
}

const plot_yield::Plot* origin_city(const World& world, std::optional<PlotCoord> origin) {
    const auto& rules = world.terrain.builder.yields;
    const auto* plot = origin ? rules.map.GetPlot(*origin) : nullptr;
    if (!plot) return nullptr;
    const auto& tile = rules.plots.at(plot->index);
    return IsCity(tile, rules.defs) ? &tile : nullptr;
}

Id place(const World& world, ops::Manager& actor, PlotCoord destination, Hash options) {
    if (actor.moves->placement) return actor.moves->placement(actor, destination, options, 0);
    return world.SetUnit(actor, destination, options, 0);
}

} // namespace

void World::Register(Registry& registry) const {
    ReBase::Register(registry, *this);
    TeleportTo::Register(registry, *this);
    TeleportToCity::Register(registry, *this);
}

// Linux XP2 RVA 0x2db85e0
Hash TeleportTo::GetOperationHash() {
    return 0xc8ce5dfb;
}

// Linux XP2 RVA 0x2db7f40
Id TeleportTo::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db7f70
TeleportTo::TeleportTo(const World& world)
    : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2db7f00
std::unique_ptr<TeleportTo> TeleportTo::Create(const World& world) {
    return std::make_unique<TeleportTo>(world);
}

// Linux XP2 RVA 0x2db7ed0
bool TeleportTo::Register(Registry& registry, const World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2db8490
std::shared_ptr<ops::Parameters> TeleportTo::MakeParameters() const {
    return std::make_shared<unit_operations::SingleLocation>();
}

// Linux XP2 RVA 0x2db8520
bool TeleportTo::MakeRequest(const Registry& registry, PlotCoord dest, ops::Request& out) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return false;
    out.runtime_id = registry.GetHandlerIDFromHash(GetOperationHash());
    out.parameters = handler->MakeParameters();
    dynamic_cast<unit_operations::SingleLocation&>(*out.parameters).target = dest;
    return true;
}

// Linux XP2 RVA 0x2db8d60
Hash TeleportToCity::GetOperationHash() {
    return 0x1e5838b9;
}

// Linux XP2 RVA 0x2db86a0
Id TeleportToCity::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db86d0
TeleportToCity::TeleportToCity(const World& world)
    : PreviewHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2db8660
std::unique_ptr<TeleportToCity> TeleportToCity::Create(const World& world) {
    return std::make_unique<TeleportToCity>(world);
}

// Linux XP2 RVA 0x2db8630
bool TeleportToCity::Register(Registry& registry, const World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2db8ae0
std::shared_ptr<ops::Parameters> TeleportToCity::MakeParameters() const {
    return std::make_shared<unit_operations::SingleLocation>();
}

// Linux XP2 RVA 0x2dc1ff0
Hash xp1::TeleportToCity::GetOperationHash() {
    return 0x1e5838b9;
}

// Linux XP2 RVA 0x2dc1cb0
Id xp1::TeleportToCity::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc1ce0
xp1::TeleportToCity::TeleportToCity(const World& world)
    : teleport_operations::TeleportToCity(world) {}

// Linux XP2 RVA 0x2dc1c40
std::unique_ptr<xp1::TeleportToCity> xp1::TeleportToCity::Create(const World& world) {
    return std::make_unique<xp1::TeleportToCity>(world);
}

// Linux XP2 RVA 0x2dc1c10
bool xp1::TeleportToCity::Register(Registry& registry, const World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2da8250
Hash ReBase::GetOperationHash() {
    return 0xc124d677;
}

// Linux XP2 RVA 0x2da79b0
Id ReBase::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da79e0
ReBase::ReBase(const World& world)
    : PreviewHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2da7970
std::unique_ptr<ReBase> ReBase::Create(const World& world) {
    return std::make_unique<ReBase>(world);
}

// Linux XP2 RVA 0x2da7940
bool ReBase::Register(Registry& registry, const World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2da81c0
std::shared_ptr<ops::Parameters> ReBase::MakeParameters() const {
    return std::make_shared<unit_operations::SingleLocation>();
}

// Linux XP2 RVA 0x2da8100
bool ReBase::MakeRequest(const Registry& registry, PlotCoord dest, ops::Request& out) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return false;
    out.runtime_id = handler->GetType();
    out.parameters = handler->MakeParameters();
    dynamic_cast<unit_operations::SingleLocation&>(*out.parameters).target = dest;
    return true;
}

// Linux XP2 RVA 0x2db8060
bool TeleportTo::CanUnitEverTeleport(const ops::Manager* actor) const {
    if (!actor || !actor->context.has_plot) return false;
    const auto& rules = world.terrain.builder.yields;
    const auto* plot = rules.map.GetPlot(actor->operations.location);
    return plot && rules.plots.at(plot->index).IsWater(rules.defs);
}

// Linux XP2 RVA 0x2db8090
bool TeleportTo::IsValidTeleportDestination(const ops::Manager* actor, const Map::Plot* dest) const {
    if (!actor || !dest || !dest->location.IsValid() || !CanUnitEverTeleport(actor) ||
        actor->operations.location == dest->location) return false;
    const auto& rules = world.terrain.builder.yields;
    const auto& tile = rules.plots.at(dest->index);
    if (!tile.IsWater(rules.defs) || world.placement(*actor).plot(dest->location).IsShallowWater() ||
        world.terrain.IsLake(*dest) || IsImpassable(tile) || GetFeatureType(tile) != -1) return false;
    return available(world, *actor, dest->location, 0);
}

// Linux XP2 RVA 0x2db7fa0
bool TeleportTo::CanStart(const ops::Manager& actor, const ops::Operation& order,
                          std::optional<PlotCoord>, bool visible_only) const {
    if (!actor.operations.location.IsValid() || !CanUnitEverTeleport(&actor)) return false;
    if (visible_only) return true;
    if (!actor.context.map) return false;
    const auto dest = destination(order);
    return dest.IsValid() && IsValidTeleportDestination(&actor, actor.context.map->GetPlot(dest));
}

// Linux XP2 RVA 0x2db8210
void TeleportTo::Start(ops::Manager& actor, const ops::Node& node, ops::StartData&) const {
    const auto dest = destination(node);
    if (!dest.IsValid()) return;
    actor.Send({ops::EventType::started, GetHash(), 0});
    if (place(world, actor, dest, 0) != 1) return;
    std::vector<ops::Manager*> members;
    (void)actor.formation->GetUnits(members);
    for (auto* peer : members) {
        if (&peer->unit != &actor.unit) place(world, *peer, dest, 8);
    }
    auto& moves = *actor.moves;
    auto& roster = world.terrain.builder.game.grants.players.at(actor.context.owner);
    const auto children = moves.children(actor);
    for (const auto child : children) {
        if (child.type != 1) continue;
        auto* child_unit = roster.FindByID(child.id);
        if (!child_unit) continue;
        auto* unit = actor.formation->find(child_unit->id);
        if (!unit) continue;
        if (unit->unit.activity == ops::intercept) {
            moves.rebase_unit(*unit, unit->operations.location, dest, false);
        } else {
            place(world, *unit, dest, 8);
        }
    }
}

// Linux XP2 RVA 0x2db8b70
bool TeleportToCity::CanUnitEverTeleport(const ops::Manager* actor) const {
    if (!actor) return false;
    const auto* type = definition(world, *actor);
    if (!type) return false;
    if (type->IsMakeTradeRoute()) return true;
    const auto& player = world.terrain.builder.game.grants.players.at(actor->context.owner);
    return player.units.at(actor->context.unit_id).IsGreatPerson() ||
           world.teleport_types.contains(actor->unit.type);
}

// Linux XP2 RVA 0x2db8bf0
bool TeleportToCity::IsValidTeleportDestination(const ops::Manager* actor, PlotCoord dest) const {
    if (!actor || !dest.IsValid() || !CanUnitEverTeleport(actor) ||
        actor->operations.location == dest) return false;
    const auto* city = world.GetCityAt(dest);
    const auto* district = world.districts.GetDistrictAt(dest);
    const auto owner = actor->context.owner;
    if ((!city || city->key.owner != owner) &&
        (!district || actor->unit.domain != 0 || district->key.owner != owner)) return false;
    return available(world, *actor, dest, 1);
}

// Shared suffix of the two CanStart bodies. XP2 scans district lists, including
// other players, in alive order and writes the result only when nonempty.
bool TeleportToCity::CheckTargets(const ops::Manager& actor, const ops::Operation& order,
                                  const plot_yield::Plot& origin, unit_operations::Results* results) const {
    const auto* type = definition(world, actor);
    if (type && !IsSpy(*type) && !type->IsMakeTradeRoute() &&
        origin.owner != actor.context.owner) return false;
    const auto dest = destination(order);
    if (dest.IsValid()) return IsValidTeleportDestination(&actor, dest);
    if (!results) return false;
    Rebase::Locations plots;
    for (const auto id : world.terrain.builder.game.grants.game.lists.alive) {
        const auto it = world.districts.players.find(id);
        if (it == world.districts.players.end()) continue;
        for (const auto& district : it->second) {
            const auto* plot = world.districts.map.GetPlot(district.plot);
            if (plot && IsValidTeleportDestination(&actor, plot->location)) plots.push_back(plot->index);
        }
    }
    return publish(*results, plots);
}

// Linux XP2 RVA 0x2db8700
bool TeleportToCity::CanStart(const ops::Manager& actor, const ops::Operation& order,
                              std::optional<PlotCoord> plot, bool visible_only,
                              unit_operations::Results* results) const {
    if (!actor.operations.location.IsValid() || !CanUnitEverTeleport(&actor)) return false;
    if (visible_only) return true;
    if (!actor.unit.CanMove()) return false;
    const auto* origin = origin_city(world, plot);
    return origin && CheckTargets(actor, order, *origin, results);
}

// Linux XP2 RVA 0x2dc1d10
bool xp1::TeleportToCity::CanStart(const ops::Manager& actor, const ops::Operation& order,
                                   std::optional<PlotCoord> plot, bool visible_only,
                                   unit_operations::Results* results) const {
    if (!actor.operations.location.IsValid() || !CanUnitEverTeleport(&actor)) return false;
    if (visible_only) return true;
    if (!actor.unit.CanMove()) return false;
    const auto* origin = origin_city(world, plot);
    return origin && GetOperation(actor.operations) == -1 && CheckTargets(actor, order, *origin, results);
}

// Linux XP2 RVA 0x2db89e0
void TeleportToCity::Start(ops::Manager& actor, const ops::Node& node, ops::StartData&) const {
    const auto dest = destination(node);
    if (!dest.IsValid()) return;
    const auto& ctx = actor.context;
    if (formation_commands::GetUnitCount(actor.formation->formation) >= 2) {
        auto& cities = world.terrain.builder.game;
        cities.RemoveUnit(ctx.owner, actor.unit.formation.value(), ctx.unit_id);
        cities.grants.CreateFormation(cities.grants.players.at(ctx.owner).units.at(ctx.unit_id));
        world.refresh(actor);
    }
    actor.Send({ops::EventType::started, GetHash(), 0});
    place(world, actor, dest, 0);
    actor.moves->player.FinishUnitMoves(ctx.unit_id, actor.moves->reports);
}

// Linux XP2 RVA 0x2da7ae0
bool ReBase::CanStart(const ops::Manager& actor, const ops::Operation& order,
                      std::optional<PlotCoord>, bool visible_only, unit_operations::Results* results) const {
    if (actor.unit.domain != 1 || actor.unit.GetMovesRemaining() <= 0) return false;
    if (visible_only) return true;
    const auto& map = *actor.context.map;
    const auto origin = actor.operations.location;
    const auto* from = map.GetPlot(origin);
    const auto dest = destination(order);
    auto& bases = world.bases(actor.context.owner);
    const auto& air = member(bases, actor);
    if (!dest.IsValid()) {
        if (!results) return false;
        Rebase::Locations plots;
        plots.reserve(64);
        (void)bases.GetReBaseLocations(&air, from, plots);
        return publish(*results, plots);
    }

    const Id range = Id(2u * actor.unit.GetMaxMoves());
    if (Map::GetPlotDistance(origin, dest, map.GetGridWidth(), map.GetGridHeight(),
                             map.IsWrapX(), map.IsWrapY()) > range) return false;
    const auto* plot = map.GetPlot(dest);
    const auto& sites = bases.owner;
    // For each parent kind, the intercept branch also accepts the current
    // parent or a full base. ReBaseUnit still performs its own checks.
    const auto accepts = [&](NotificationTarget key, Id slots) {
        return (key != sites.pairing.GetParent(air.GetComponentID()) &&
                slots > sites.pairing.GetNumChildren(key) && dest != actor.operations.location) ||
               actor.unit.activity == ops::intercept;
    };
    const auto* district = world.districts.GetDistrictAt(dest);
    if (district && district->key.owner == actor.context.owner && !district->pillaged &&
        !sites.IsOccupiedByEnemy(plot->index, true) &&
        accepts(district->key, district->GetAirSlots())) return true;
    for (const auto& carrier : bases.units) {
        if (carrier.unit.location == dest && carrier.GetAirSlots() > 0 &&
            accepts(carrier.GetComponentID(), carrier.GetAirSlots())) return true;
    }
    if (!plot) return false;
    const auto it = sites.plots.find(plot->index);
    if (it == sites.plots.end()) return false;
    const auto& site = it->second;
    if (site.type == -1 || site.improvement_owner != actor.context.owner ||
        sites.IsOccupiedByEnemy(site.type)) return false;
    return accepts(site.GetImprovementID(plot->index), sites.definitions.at(site.type).GetAirSlots());
}

// Linux XP2 RVA 0x2da7a10
void ReBase::Start(ops::Manager* actor, const ops::Node& node, ops::StartData& data) const {
    if (actor) {
        const auto dest = destination(node);
        if (dest.IsValid()) {
            auto& bases = world.bases(actor->context.owner);
            if (bases.ReBaseUnit(member(bases, *actor), actor->operations.location, dest, false)) {
                actor->Send({ops::EventType::started, GetHash(), 0});
            }
        }
    }
    data.remove = true;
}

// Partial. Teleport options 0 and 8, deployed units with stable local visibility.
// Exceptional placement and embark changes require the MoveServices override.
// Linux XP2 RVA 0x2c41520
Id World::SetUnit(ops::Manager& actor, PlotCoord dest, Hash options, Hash validate) const {
    if ((options != 0 && options != 8) || validate != 0)
        throw std::invalid_argument("unexpected teleport placement flags");
    const auto& ctx = actor.context;
    auto& grants = terrain.builder.game.grants;
    auto& player = grants.players.at(ctx.owner);
    if (actor.unit.domain == 1) {
        auto& air = bases(ctx.owner);
        const auto status = air.SetAirUnit(member(air, actor), dest, options, validate);
        if (actor.unit.formation) player.formation_locations[*actor.unit.formation] = actor.operations.location;
        return status;
    }
    const auto& map = *ctx.map;
    const auto from = actor.operations.location;
    if (!map.IsPlot(from) || !map.IsPlot(dest))
        throw std::invalid_argument("teleport placement requires deployed units");
    const auto& rules = placement(actor);
    const auto& tile = rules.plot(dest);
    const bool water = tile.water && !(tile.has_city_attributes && tile.IsDomainValid(actor.unit.domain));
    if (actor.unit.embarked ? !water : water && rules.CanEmbark(actor.unit))
        throw std::invalid_argument("teleport placement requires stable embarkation");

    auto& unit = player.units.at(ctx.unit_id);
    const initialization::Occupant key{ctx.owner, ctx.unit_id};
    const Id layer = grants.occupants.RemoveUnit(key, from, -1);
    if (layer == 0) --grants.layer_zero_counts[map.GetPlotIndex(from)];
    actor.operations.SetLocation(dest);
    if (actor.formation) {
        player.formation_locations[actor.unit.formation.value()] = actor.formation->location = dest;
    }
    unit.layer = actor.unit.layer = layer == -1 ? grants.types.at(unit.type).layer : layer;
    grants.occupants.AddUnit(key, dest, unit.layer, map);
    const auto index = map.GetPlotIndex(dest);
    if (unit.layer == 0) ++grants.layer_zero_counts[index];
    // The owner's turn view also supplies carrier locations and occupation.
    if (bases) {
        auto& live = bases(ctx.owner);
        const auto it = std::ranges::find(live.units, &actor, &RebaseMember::manager);
        if (it != live.units.end()) {
            auto& turn = it->unit;
            turn.location = dest;
            turn.plot = live.end_plot ? live.end_plot(index) : nullptr;
            if (layer == 0) std::erase(live.owner.plots[map.GetPlotIndex(from)].layer_zero, &turn);
            if (unit.layer == 0) live.owner.plots[index].layer_zero.push_back(&turn);
        }
    }

    actor.CompleteMovement();
    auto& effects = actor.moves->ordinary;
    effects.report_move(actor, from);
    if (effects.unit_sight) effects.unit_sight->UpdateMap(unit, dest, true);
    else effects.update_sight(actor, dest);
    if (effects.entry) effects.entry->placed(key.owner, key.id, from);
    else effects.improvement_moved(actor, from);
    fortify::SetFortifyTurns(actor.operations, 0);
    for (auto turns : effects.fortification_grants(dest)) {
        if (turns > 0) fortify::SetFortifyTurns(actor.operations, turns);
    }
    effects.aftermath(actor, from, from);
    if (effects.discovery) effects.discovery->after_placement(key.owner, key.id, from);
    return 1;
}

} // namespace c6::teleport_operations
