#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/FoundCity/Player.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "Simulation/Movement/Plot.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Instance.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

#include "Simulation/UnitPlacement.hpp"
#include "GameCore/Formation/Instance.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::TeleportOperations {

// Linux XP2 RVA 0x1fe2410
Id GetFeatureType(const PlotYield::Plot& plot) {
    return plot.feature;
}

// Linux XP2 RVA 0x1fe24c0
bool IsImpassable(const PlotYield::Plot& plot) {
    return plot.impassable;
}

// Linux XP2 RVA 0x1fe25b0
bool IsCity(const PlotYield::Plot& plot, const GameCore::AI::ValueManager& defs) {
    return plot.IsCity(defs);
}

// Linux XP2 RVA 0x1fe2460
GameCore::Player::ComponentID GetOwningCity(const PlotYield::Plot& plot) {
    return {GameCore::PlayerTypes(plot.owner), plot.city_id, GameCore::Player::ComponentID::CITY};
}

// Linux XP2 RVA 0x20b4490
bool IsSpy(const Initialization::UnitType& type) {
    return type.spy;
}

// Linux XP2 RVA 0x206dfe0
Id GetOperation(const ops::Operations& operations) {
    return operations.espionage_operation;
}

GameCore::Player::ComponentID World::GetCity(PlotCoord location) const {
    Simulation::Map::LiveCityMap parent(terrain.builder.yields);
    return GameCore::Map::CityContainer(&parent).GetCity(location);
}

// Linux XP2 RVA 0x2a5cc90
const GameCore::City::Instance* FindSlot(const FoundCity::Player::List& cities, Hash id) {
    return cities.Slots().Find(id);
}

// Linux XP2 RVA 0x2a597e0
const GameCore::City::Instance* FindCity(const FoundCity::Player& player, Hash id) {
    return FindSlot(player.GetList(), id);
}

const GameCore::City::Instance* World::GetCity(Id owner, Hash id) const {
    return GameCore::City::CManager::GetCity(GameCore::PlayerTypes(owner), id, terrain.builder);
}

// Linux XP2 RVA 0x286dc80
const GameCore::City::Instance* World::GetCityAt(PlotCoord location) const {
    if (!location.IsValid()) return nullptr;
    const auto key = GetCity(location);
    return key.IsValid() ? GetCity(int(key.GetOwner()), key.GetID()) : nullptr;
}

namespace {

PlotCoord destination(const ops::Operation& order) {
    return order.parameters
        ? dynamic_cast<const GameCore::SharedParameters::SingleLocation&>(*order.parameters).AsLocation()
        : Initialization::invalid;
}

bool available(const World& world, const GameCore::Unit::Operations::Manager& actor, PlotCoord dest, Hash flags) {
    const auto status = actor.moves->placement_rules
        ? actor.moves->placement_rules->IsValidLocation(actor.unit, dest, flags)
        : actor.moves->validate(actor.unit, dest, flags, nullptr, INT32_MAX, {});
    if (status != 1) return false;
    const auto& rules = world.placement(actor);
    const auto occupants = rules.occupants(dest, actor.unit.layer);
    return rules.GetFriendlyUnitsOfTypeCount(actor.unit, occupants, false) < actor.context.plot_unit_limit;
}

bool publish(UnitOperations::Results& out, Rebase::Locations& plots) {
    if (plots.empty()) return false;
    out.arrays[targets] = std::move(plots);
    return true;
}

RebaseMember& member(Rebase& bases, const GameCore::Unit::Operations::Manager& actor) {
    const auto it = std::ranges::find(bases.units, &actor, &RebaseMember::manager);
    if (it == bases.units.end()) throw std::invalid_argument("missing aircraft in owner roster");
    return *it;
}

const Initialization::UnitType* definition(const World& world, const GameCore::Unit::Operations::Manager& actor) {
    const auto& types = world.terrain.builder.game.grants.types;
    return Hash(actor.unit.type) < types.size() ? &types[actor.unit.type] : nullptr;
}

const PlotYield::Plot* origin_city(const World& world, std::optional<PlotCoord> origin) {
    const auto& rules = world.terrain.builder.yields;
    const auto* plot = origin ? rules.map.GetPlot(*origin) : nullptr;
    if (!plot) return nullptr;
    const auto& tile = rules.plots.at(plot->index);
    return IsCity(tile, rules.defs) ? &tile : nullptr;
}

Id place(const World& world, GameCore::Unit::Operations::Manager& actor, PlotCoord destination, Hash options) {
    if (actor.moves->placement) return actor.moves->placement(actor, destination, options, 0);
    return world.SetUnit(actor, destination, options, 0);
}

} // namespace

void World::Register(Registry& registry) const {
    GameCore::Unit::Operations::ReBase::Register(registry, *this);
    GameCore::Unit::Operations::TeleportTo::Register(registry, *this);
    GameCore::Unit::Operations::TeleportToCity::Register(registry, *this);
}

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db85e0
Simulation::TeleportOperations::Hash TeleportTo::GetOperationHash() {
    return 0xc8ce5dfb;
}

// Linux XP2 RVA 0x2db7f40
Simulation::TeleportOperations::Id TeleportTo::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db7f70
TeleportTo::TeleportTo(const Simulation::TeleportOperations::World& world)
    : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2db7f00
std::unique_ptr<TeleportTo> TeleportTo::Create(const Simulation::TeleportOperations::World& world) {
    return std::make_unique<TeleportTo>(world);
}

// Linux XP2 RVA 0x2db7ed0
bool TeleportTo::Register(Simulation::UnitOperations::Registry& registry, const Simulation::TeleportOperations::World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2db8490
std::shared_ptr<Simulation::SkipTurn::Parameters> TeleportTo::MakeParameters() const {
    return std::make_shared<GameCore::SharedParameters::SingleLocation>();
}

// Linux XP2 RVA 0x2db8520
bool TeleportTo::MakeRequest(const Simulation::UnitOperations::Registry& registry, Simulation::PlotCoord dest, Simulation::SkipTurn::Request& out) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return false;
    out.runtime_id = registry.GetHandlerIDFromHash(GetOperationHash());
    out.parameters = handler->MakeParameters();
    dynamic_cast<GameCore::SharedParameters::SingleLocation&>(*out.parameters).target = dest;
    return true;
}

// Linux XP2 RVA 0x2db8d60
Simulation::TeleportOperations::Hash TeleportToCity::GetOperationHash() {
    return 0x1e5838b9;
}

// Linux XP2 RVA 0x2db86a0
Simulation::TeleportOperations::Id TeleportToCity::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db86d0
TeleportToCity::TeleportToCity(const Simulation::TeleportOperations::World& world)
    : Simulation::UnitOperations::PreviewHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2db8660
std::unique_ptr<TeleportToCity> TeleportToCity::Create(const Simulation::TeleportOperations::World& world) {
    return std::make_unique<TeleportToCity>(world);
}

// Linux XP2 RVA 0x2db8630
bool TeleportToCity::Register(Simulation::UnitOperations::Registry& registry, const Simulation::TeleportOperations::World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2db8ae0
std::shared_ptr<Simulation::SkipTurn::Parameters> TeleportToCity::MakeParameters() const {
    return std::make_shared<GameCore::SharedParameters::SingleLocation>();
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc1ff0
Simulation::TeleportOperations::Hash TeleportToCity::GetOperationHash() {
    return 0x1e5838b9;
}

// Linux XP2 RVA 0x2dc1cb0
Simulation::TeleportOperations::Id TeleportToCity::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc1ce0
TeleportToCity::TeleportToCity(const Simulation::TeleportOperations::World& world)
    : GameCore::Unit::Operations::TeleportToCity(world) {}

// Linux XP2 RVA 0x2dc1c40
std::unique_ptr<TeleportToCity> TeleportToCity::Create(const Simulation::TeleportOperations::World& world) {
    return std::make_unique<TeleportToCity>(world);
}

// Linux XP2 RVA 0x2dc1c10
bool TeleportToCity::Register(Simulation::UnitOperations::Registry& registry, const Simulation::TeleportOperations::World& world) {
    return registry.Register(Create(world));
}

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da8250
Simulation::TeleportOperations::Hash ReBase::GetOperationHash() {
    return 0xc124d677;
}

// Linux XP2 RVA 0x2da79b0
Simulation::TeleportOperations::Id ReBase::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da79e0
ReBase::ReBase(const Simulation::TeleportOperations::World& world)
    : Simulation::UnitOperations::PreviewHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2da7970
std::unique_ptr<ReBase> ReBase::Create(const Simulation::TeleportOperations::World& world) {
    return std::make_unique<ReBase>(world);
}

// Linux XP2 RVA 0x2da7940
bool ReBase::Register(Simulation::UnitOperations::Registry& registry, const Simulation::TeleportOperations::World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2da81c0
std::shared_ptr<Simulation::SkipTurn::Parameters> ReBase::MakeParameters() const {
    return std::make_shared<GameCore::SharedParameters::SingleLocation>();
}

// Linux XP2 RVA 0x2da8100
bool ReBase::MakeRequest(const Simulation::UnitOperations::Registry& registry, Simulation::PlotCoord dest, Simulation::SkipTurn::Request& out) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return false;
    out.runtime_id = handler->GetType();
    out.parameters = handler->MakeParameters();
    dynamic_cast<GameCore::SharedParameters::SingleLocation&>(*out.parameters).target = dest;
    return true;
}

// Linux XP2 RVA 0x2db8060
bool TeleportTo::CanUnitEverTeleport(const Manager* actor) const {
    if (!actor || !actor->context.has_plot) return false;
    const auto& rules = world.terrain.builder.yields;
    const auto* plot = rules.map.GetPlot(actor->operations.location);
    return plot && rules.plots.at(plot->index).IsWater(rules.defs);
}

// Linux XP2 RVA 0x2db8090
bool TeleportTo::IsValidTeleportDestination(const Manager* actor, const GameCore::Map::IInstance::Plot* dest) const {
    if (!actor || !dest || !dest->location.IsValid() || !CanUnitEverTeleport(actor) ||
        actor->operations.location == dest->location) return false;
    const auto& rules = world.terrain.builder.yields;
    const auto& tile = rules.plots.at(dest->index);
    if (!tile.IsWater(rules.defs) || world.placement(*actor).plot(dest->location).IsShallowWater() ||
        world.terrain.IsLake(*dest) || Simulation::TeleportOperations::IsImpassable(tile) || Simulation::TeleportOperations::GetFeatureType(tile) != -1) return false;
    return Simulation::TeleportOperations::available(world, *actor, dest->location, 0);
}

// Linux XP2 RVA 0x2db7fa0
bool TeleportTo::CanStart(const Manager& actor, const Simulation::SkipTurn::Operation& order,
                          std::optional<Simulation::PlotCoord>, bool visible_only) const {
    if (!actor.operations.location.IsValid() || !CanUnitEverTeleport(&actor)) return false;
    if (visible_only) return true;
    if (!actor.context.map) return false;
    const auto dest = Simulation::TeleportOperations::destination(order);
    return dest.IsValid() && IsValidTeleportDestination(&actor, actor.context.map->GetPlot(dest));
}

// Linux XP2 RVA 0x2db8210
void TeleportTo::Start(Manager& actor, const Node& node, Simulation::SkipTurn::StartData&) const {
    const auto dest = Simulation::TeleportOperations::destination(node);
    if (!dest.IsValid()) return;
    actor.Send({Simulation::SkipTurn::EventType::started, GetHash(), 0});
    if (Simulation::TeleportOperations::place(world, actor, dest, 0) != 1) return;
    std::vector<Manager*> members;
    (void)actor.formation->GetUnits(members);
    for (auto* peer : members) {
        if (&peer->unit != &actor.unit) Simulation::TeleportOperations::place(world, *peer, dest, 8);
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
        if (unit->unit.activity == Simulation::SkipTurn::intercept) {
            moves.rebase_unit(*unit, unit->operations.location, dest, false);
        } else {
            Simulation::TeleportOperations::place(world, *unit, dest, 8);
        }
    }
}

// Linux XP2 RVA 0x2db8b70
bool TeleportToCity::CanUnitEverTeleport(const Manager* actor) const {
    if (!actor) return false;
    const auto* type = Simulation::TeleportOperations::definition(world, *actor);
    if (!type) return false;
    if (type->IsMakeTradeRoute()) return true;
    const auto& player = world.terrain.builder.game.grants.players.at(actor->context.owner);
    return player.units.at(actor->context.unit_id).IsGreatPerson() ||
           world.teleport_types.contains(actor->unit.type);
}

// Linux XP2 RVA 0x2db8bf0
bool TeleportToCity::IsValidTeleportDestination(const Manager* actor, Simulation::PlotCoord dest) const {
    if (!actor || !dest.IsValid() || !CanUnitEverTeleport(actor) ||
        actor->operations.location == dest) return false;
    const auto* city = world.GetCityAt(dest);
    const auto* district = world.districts.GetDistrictAt(dest);
    const auto owner = actor->context.owner;
    if ((!city || city->key.owner != owner) &&
        (!district || actor->unit.domain != 0 || int(district->key.GetOwner()) != owner)) return false;
    return Simulation::TeleportOperations::available(world, *actor, dest, 1);
}

// Shared suffix of the two CanStart bodies. XP2 scans district lists, including
// other players, in alive order and writes the result only when nonempty.
bool TeleportToCity::CheckTargets(const Manager& actor, const Simulation::SkipTurn::Operation& order,
                                  const Simulation::PlotYield::Plot& origin, Simulation::UnitOperations::Results* results) const {
    const auto* type = Simulation::TeleportOperations::definition(world, actor);
    if (type && !Simulation::TeleportOperations::IsSpy(*type) && !type->IsMakeTradeRoute() &&
        origin.owner != actor.context.owner) return false;
    const auto dest = Simulation::TeleportOperations::destination(order);
    if (dest.IsValid()) return IsValidTeleportDestination(&actor, dest);
    if (!results) return false;
    Simulation::Rebase::Locations plots;
    for (const auto id : world.terrain.builder.game.grants.game.lists.alive) {
        const auto it = world.districts.players.find(id);
        if (it == world.districts.players.end()) continue;
        for (const auto& district : it->second) {
            const auto* plot = world.districts.map.GetPlot(district.plot);
            if (plot && IsValidTeleportDestination(&actor, plot->location)) plots.push_back(plot->index);
        }
    }
    return Simulation::TeleportOperations::publish(*results, plots);
}

// Linux XP2 RVA 0x2db8700
bool TeleportToCity::CanStart(const Manager& actor, const Simulation::SkipTurn::Operation& order,
                              std::optional<Simulation::PlotCoord> plot, bool visible_only,
                              Simulation::UnitOperations::Results* results) const {
    if (!actor.operations.location.IsValid() || !CanUnitEverTeleport(&actor)) return false;
    if (visible_only) return true;
    if (!actor.unit.CanMove()) return false;
    const auto* origin = Simulation::TeleportOperations::origin_city(world, plot);
    return origin && CheckTargets(actor, order, *origin, results);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc1d10
bool TeleportToCity::CanStart(const GameCore::Unit::Operations::Manager& actor, const Simulation::SkipTurn::Operation& order,
                                   std::optional<Simulation::PlotCoord> plot, bool visible_only,
                                   Simulation::UnitOperations::Results* results) const {
    if (!actor.operations.location.IsValid() || !CanUnitEverTeleport(&actor)) return false;
    if (visible_only) return true;
    if (!actor.unit.CanMove()) return false;
    const auto* origin = Simulation::TeleportOperations::origin_city(world, plot);
    return origin && Simulation::TeleportOperations::GetOperation(actor.operations) == -1 && CheckTargets(actor, order, *origin, results);
}

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db89e0
void TeleportToCity::Start(Manager& actor, const Node& node, Simulation::SkipTurn::StartData&) const {
    const auto dest = Simulation::TeleportOperations::destination(node);
    if (!dest.IsValid()) return;
    const auto& ctx = actor.context;
    if (Simulation::FormationCommands::GetUnitCount(actor.formation->formation) >= 2) {
        auto& cities = world.terrain.builder.game;
        cities.RemoveUnit(ctx.owner, actor.unit.formation.value(), ctx.unit_id);
        cities.grants.CreateFormation(cities.grants.players.at(ctx.owner).units.at(ctx.unit_id));
        world.refresh(actor);
    }
    actor.Send({Simulation::SkipTurn::EventType::started, GetHash(), 0});
    Simulation::TeleportOperations::place(world, actor, dest, 0);
    actor.moves->player.FinishUnitMoves(ctx.unit_id, actor.moves->reports);
}

// Linux XP2 RVA 0x2da7ae0
bool ReBase::CanStart(const Manager& actor, const Simulation::SkipTurn::Operation& order,
                      std::optional<Simulation::PlotCoord>, bool visible_only, Simulation::UnitOperations::Results* results) const {
    if (actor.unit.domain != 1 || actor.unit.GetMovesRemaining() <= 0) return false;
    if (visible_only) return true;
    const auto& map = *actor.context.map;
    const auto origin = actor.operations.location;
    const auto* from = map.GetPlot(origin);
    const auto dest = Simulation::TeleportOperations::destination(order);
    auto& bases = world.bases(actor.context.owner);
    const auto& air = Simulation::TeleportOperations::member(bases, actor);
    if (!dest.IsValid()) {
        if (!results) return false;
        Simulation::Rebase::Locations plots;
        plots.reserve(64);
        (void)bases.GetReBaseLocations(&air, from, plots);
        return Simulation::TeleportOperations::publish(*results, plots);
    }

    const Simulation::TeleportOperations::Id range = Simulation::TeleportOperations::Id(2u * actor.unit.GetMaxMoves());
    if (GameCore::Map::IInstance::GetPlotDistance(origin, dest, map.GetGridWidth(), map.GetGridHeight(),
                             map.IsWrapX(), map.IsWrapY()) > range) return false;
    const auto* plot = map.GetPlot(dest);
    const auto& sites = bases.owner;
    // For each parent kind, the intercept branch also accepts the current
    // parent or a full base. ReBaseUnit still performs its own checks.
    const auto accepts = [&](GameCore::Player::ComponentID key, Simulation::TeleportOperations::Id slots) {
        return (key != sites.pairing.GetParent(air.GetComponentID()) &&
                slots > sites.pairing.GetNumChildren(key) && dest != actor.operations.location) ||
               actor.unit.activity == Simulation::SkipTurn::intercept;
    };
    const auto* district = world.districts.GetDistrictAt(dest);
    if (district && int(district->key.GetOwner()) == actor.context.owner && !district->pillaged &&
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
void ReBase::Start(Manager* actor, const Node& node, Simulation::SkipTurn::StartData& data) const {
    if (actor) {
        const auto dest = Simulation::TeleportOperations::destination(node);
        if (dest.IsValid()) {
            auto& bases = world.bases(actor->context.owner);
            if (bases.ReBaseUnit(Simulation::TeleportOperations::member(bases, *actor), actor->operations.location, dest, false)) {
                actor->Send({Simulation::SkipTurn::EventType::started, GetHash(), 0});
            }
        }
    }
    data.remove = true;
}

} // namespace GameCore::Unit::Operations

namespace Simulation::TeleportOperations {

// Linux XP2 RVA 0x2c41520
Id World::SetUnit(GameCore::Unit::Operations::Manager& actor, PlotCoord dest, Hash options, Hash validate) const {
    if ((options != 0 && options != 8) || validate != 0)
        throw std::invalid_argument("unexpected teleport placement flags");
    Initialization::UnitPlacement move(actor, *actor.moves, &terrain.builder.game.grants);
    if (actor.unit.domain == 1) {
        move.bases = &bases(actor.context.owner);
        move.turn = &member(*move.bases, actor).unit;
    } else {
        move.rules = &placement(actor);
        if (bases) {
            auto& live = bases(actor.context.owner);
            const auto it = std::ranges::find(live.units, &actor, &RebaseMember::manager);
            if (it != live.units.end()) {
                move.bases = &live;
                move.turn = &it->unit;
            }
        }
    }
    return move.Set(dest, options, validate);
}

} // namespace Simulation::TeleportOperations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da8280
GameCore::SharedParameters::SingleLocation* ReBase::EditParameters(Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<GameCore::SharedParameters::SingleLocation*>(parameters);
}

// Linux XP2 RVA 0x2da8290
const GameCore::SharedParameters::SingleLocation* ReBase::GetParameters(const Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<const GameCore::SharedParameters::SingleLocation*>(parameters);
}

// Linux XP2 RVA 0x2db8610
GameCore::SharedParameters::SingleLocation* TeleportTo::EditParameters(Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<GameCore::SharedParameters::SingleLocation*>(parameters);
}

// Linux XP2 RVA 0x2db8620
const GameCore::SharedParameters::SingleLocation* TeleportTo::GetParameters(const Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<const GameCore::SharedParameters::SingleLocation*>(parameters);
}

// Linux XP2 RVA 0x2db8d90
GameCore::SharedParameters::SingleLocation* TeleportToCity::EditParameters(Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<GameCore::SharedParameters::SingleLocation*>(parameters);
}

// Linux XP2 RVA 0x2db8da0
const GameCore::SharedParameters::SingleLocation* TeleportToCity::GetParameters(const Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<const GameCore::SharedParameters::SingleLocation*>(parameters);
}

// Linux XP2 RVA 0x2da8260
ReBase::~ReBase() = default;

// Linux XP2 RVA 0x2db85f0
TeleportTo::~TeleportTo() = default;

// Linux XP2 RVA 0x2db8d70
TeleportToCity::~TeleportToCity() = default;

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc2000
TeleportToCity::~TeleportToCity() = default;

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations {

void ReBase::Start(Manager& actor, const Node& node, Simulation::SkipTurn::StartData& data) const {
    Start(&actor, node, data);
}

} // namespace GameCore::Unit::Operations
