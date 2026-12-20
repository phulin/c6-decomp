#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "Simulation/Hotseat/Units.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/Rules/Movement/Definitions.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Map/Route/Manager.hpp"

#include <array>
#include <ostream>
#include <stdexcept>

namespace Simulation {
namespace {
namespace init = Initialization;
namespace mv = Simulation::Movement;
namespace op = SkipTurn;
namespace orders = UnitOperations;

// City centers cap their underlying terrain cost at one. The tile west of
// each capital uses rough land with the same yields as the ordinary plains.
constexpr mv::Parameters costs{1, 2, 2, 2};
constexpr std::array<mv::TerrainDefinition, 3> terrain_costs{{{2}, {1}, {2}}};
} // namespace

HotseatUnits::HotseatUnits(GameCore::Map::Improvement::Builder& world, GameCore::Exports::Context& context,
                           PlayerOperations::Effects& host, Id mining)
    : cities(world.game), grants(cities.grants), map(*grants.game.map), messages(context), effects(host),
      build(world),
      cache{handlers, [this](Id id) { return messages.turns.players.at(id).IsTurnActive(); },
            [this](const auto& packet) { messages.BroadcastMessage(packet, orders::Codec{handlers}); },
            [this](Id owner, Hash id) { return find(owner, id); }},
      plots(map.GetPlotCount()), occupants(map.GetPlotCount()) {
    handlers.Initialize();
    if (!GameCore::Unit::Operations::MoveTo::Register(handlers)) throw std::logic_error("missing Move To");
    if (!GameCore::Unit::Operations::XP2::BuildImprovement::Register(handlers, build))
        throw std::logic_error("missing Build Improvement");
    build.definitions.resize(2);
    for (auto& row : build.definitions) row.units.push_back({0});
    build.definitions[0].terrains = {{1}};
    build.definitions[0].housing = {1, 2};
    build.definitions[1].terrains = {{2}};
    build.definitions[1].tech = mining;
    for (auto& tile : build.tiles) tile.area = 0;
    build.areas[0].counts.resize(build.definitions.size());
    messages.manager.BindUnitOperations(cache, [this](Id owner) { return actors.contains(owner); });
    grants.experience = [this](Unit& unit) -> GameCore::Unit::Experience& {
        return experience.try_emplace(&unit, unit, grants.game.gameplay).first->second.state;
    };
    grants.operation_definitions = &rows;
    grants.types = {{.hash = GameCore::Utilities::MakeHash("UNIT_BUILDER"),
                     .formation_class = GameCore::Utilities::MakeHash("FORMATION_CLASS_CIVILIAN"),
                     .base_moves = 2, .sight = 2, .build_charges = 3}};
    grants.plot = [this](const Unit& unit, const auto& plot) {
        const auto& p = tile(plot.location);
        return init::PlacementPlot{.terrain = p.terrain, .owner = p.owner,
            .impassable = p.impassable, .revealed = true, .water = p.water,
            .city_domain_valid = p.city_domain_valid, .district = p.city,
            .borders_closed = p.owner != -1 && p.owner != unit.owner, .city = p.city};
    };
}

void HotseatUnits::add(CityTransfer::Roster& roster, const GameCore::City::Instance& capital) {
    const auto center = capital.GetLocation();
    const auto index = map.GetPlotIndex(center);
    cities.plots.at(index - 1).terrain = cities.yield_rules->plots.at(index - 1).terrain = 2;
    auto* unit = grants.InitUnit(capital.key.owner, center, grants.types.front().hash, capital.key.id);
    if (!unit || unit->GetLocation() != center || unit->GetLocationLayer(grants.occupants) != 0)
        throw std::logic_error("Builder did not reach its capital");
    actors.try_emplace(unit->owner, *this, *unit, roster);
}

const mv::Plot& HotseatUnits::tile(PlotCoord pos) {
    const auto index = map.GetPlotIndex(pos);
    const auto& source = cities.plots.at(index);
    auto& tile = plots.at(index);
    tile.location = pos;
    tile.terrain = source.terrain;
    tile.terrain_cost = terrain_costs.at(tile.terrain).GetMovementCost();
    tile.owner = source.owner;
    tile.city = source.city;
    tile.city_owner = tile.city ? source.owner : -1;
    tile.has_city_attributes = source.HasCityAttributes();
    tile.city_domain_valid = tile.city;
    tile.city_domains = source.valid_domains;
    tile.water = source.water;
    tile.impassable = source.impassable;
    return tile;
}

// Keep a separate borrowed view per plot so a neighboring query cannot
// invalidate the current stack. There is only one occupied layer.
mv::Occupants HotseatUnits::stack(PlotCoord pos, Id layer) {
    if (layer != 0) return {};
    auto& list = occupants.at(map.GetPlotIndex(pos));
    list.clear();
    for (const auto key : grants.occupants.GetUnits(pos, layer)) {
        auto& roster = grants.players.at(int(key.GetOwner()));
        const auto* unit = roster.FindByID(key.GetID());
        list.push_back(unit ? &roster.movement.units.at(unit->id) : nullptr);
    }
    return list;
}

HotseatUnits::Actor::Actor(HotseatUnits& w, Unit& record, CityTransfer::Roster& roster)
    : unit(record), player(roster.grants.movement), moving(player.units.at(unit.id)),
      group(player.formations.at(*moving.formation)),
      context{unit.owner, unit.id, -1, -1, 0, -1, -1, false, false, true,
              false, false, true, true, 0, 1},
      formation{group, group.GetLocation(), [this](Hash id) { return id == unit.id ? &manager : nullptr; }},
      placement{w.map, group, player.units, unit.owner, unit.layer},
      services{player, roster}, manager{moving, unit.operations, &group.cache, context, w, &formation, &services},
      turn{moving, unit.health, unit.operations, {}, nullptr, unit.GetLocation(), unit.type, -1, true},
      maintenance{unit.owner, w.climate} {
    w.handlers.Bind(context);
    context.map = &w.map;
    context.visible_to_owner = [](const auto&) { return true; };
    context.visible_to_any_human = [](PlotCoord) { return true; };
    context.adjacent_cost = [this](const auto& plot) -> std::optional<Id> {
        if (placement.IsValidLocation(moving, plot.location, 0) != 1) return {};
        return placement.plot(plot.location).GetMovementCost(costs.city_cost);
    };

    placement.definitions[unit.type] = {"UNIT_BUILDER", GameCore::Utilities::MakeHash("DOMAIN_LAND"),
                                         unit.GetDefinition(w.grants)->formation_class};
    for (Id id : {0, 1}) {
        auto& slot = placement.players[id];
        slot.player = &w.grants.players.at(id).movement;
        slot.valid = slot.alive = slot.visibility = slot.enforces_borders = true;
        slot.team = w.grants.game.GetTeam(id);
        slot.blocked_entry = {false};
    }
    placement.relations = {2, {-1}, {-1}, {false}};
    placement.plot = [&w](PlotCoord pos) -> const mv::Plot& { return w.tile(pos); };
    placement.occupants = [&w](PlotCoord pos, Id layer) { return w.stack(pos, layer); };
    placement.unit_layer = [&w](Id owner, Hash id, PlotCoord pos) {
        return w.grants.occupants.GetUnitLayerID({GameCore::PlayerTypes(owner), id, GameCore::Player::ComponentID::UNIT}, pos.x, pos.y);
    };
    placement.visible = [](Id, PlotCoord) { return true; };
    const auto subject = [&w](const mv::Unit& u) -> const Unit& { return w.actors.at(u.owner).unit; };
    placement.location = [subject](const auto& u) { return subject(u).GetLocation(); };
    placement.delayed_death = [subject](const auto& u) { return subject(u).operations.IsDelayedDeath(); };
    placement.dead = [subject](const auto& u) { return subject(u).health.IsDead(); };
    placement.zoc = [subject](const auto& u) { return subject(u).zoc; };

    paths.Initialize(w.map);
    services.finder = paths.finders.front().get();
    services.BindPlacement(placement);
    services.ordinary.grants = &w.grants;
    services.ordinary.report_move = [this](auto&, PlotCoord) { turn.location = unit.GetLocation(); };
    services.children = [](auto&) { return std::vector<op::Child>{}; };
    services.tutorial = [](auto&, PlotCoord) { return 0; };
    auto& q = services.finder->path.queries;
    q.edge = services.edge = [this](PlotCoord from, PlotCoord to) {
        const auto& dest = placement.plot(to);
        return GameCore::Rules::Movement::Instance{costs, services.finder->path.grid, placement.plot(from), dest,
            group.GetIgnores(player.units, dest.terrain, -1), group.can_embark, false, false, {}, &group};
    };
    q.is_automated = [this](Hash) { return unit.operations.IsAutomated(); };
    q.revealed = [](PlotCoord) { return true; };
    q.feature = [](PlotCoord) { return std::nullopt; };
    if (const auto* portals = GameCore::Map::Route::Manager::Get(w.grants.game))
        portals->BindMovement(services);
    q.canyon = q.hills = [](PlotCoord) { return false; };
    q.adjacent_nonrevealed = [](PlotCoord) { return 0; };

    maintenance.units.emplace(unit.id, UnitMaintenance{turn});
    roster.manager.upkeep->unit_activation = &maintenance;
    start.actors.emplace(unit.id, UnitStartActor{turn, manager});
    start.Bind(roster, w.messages.effects);
}

GameCore::Unit::Operations::Manager* HotseatUnits::find(Id owner, Hash id) {
    auto it = actors.find(owner);
    if (it == actors.end() || it->second.unit.GetID() != id ||
        it->second.unit.operations.IsDelayedDeath()) return nullptr;
    auto& actor = it->second;
    auto& context = actor.context;
    auto& turns = messages.turns;
    context.turn = turns.turn;
    context.turn_active = turns.players.at(owner).IsTurnActive();
    context.local_player = turns.local_player;
    context.automation_player = turns.GetPlayerProcessingAutomation();
    context.tactical_commands = turns.IsAllowTacticalCommands(owner);
    return &actor.manager;
}

bool HotseatUnits::improve(Id owner, Hash id, Id type) {
    if (Hash(type) >= build.definitions.size() || !messages.PlayerDecisionReady(owner)) return false;
    auto* actor = find(owner, id);
    if (!actor || !actor->IsReadyToMove()) return false;
    const auto hash = GameCore::Unit::Operations::XP2::BuildImprovement::GetOperationHash();
    const orders::Arguments args{{orders::Key::improvement, build.yields.defs.improvements.at(type).hash}};
    const GameCore::Exports::UnitOperations api{cache};
    if (!api.CanStart(owner, id, hash, args, false)) return false;
    api.Request(owner, id, hash, args);
    messages.ProcessMessages();
    return true;
}

bool HotseatUnits::move(Id owner, Hash id, Id plot) {
    if (!messages.PlayerDecisionReady(owner)) return false;
    auto* actor = find(owner, id);
    const auto* target = map.GetPlot(plot);
    if (!actor || !target || !actor->IsReadyToMove()) return false;
    const auto pos = target->location;
    const orders::Arguments args{{orders::Key::x, Hash(pos.x)}, {orders::Key::y, Hash(pos.y)}};
    const GameCore::Exports::UnitOperations api{cache};
    if (!api.CanStart(owner, id, op::move_to_hash, args, false)) return false;
    // XP2 CanStart checks the operation, not reachability. Restrict this
    // external order to paths finishing now, without touching the live cache.
    const op::MoveExecution preview(*actor);
    if (preview.TestMoveTo(pos, 0) != 1) return false;
    api.Request(owner, id, op::move_to_hash, args);
    messages.ProcessMessages();
    return true;
}

void HotseatUnits::inspect(Id owner, std::ostream& out) const {
    const auto& a = actors.at(owner);
    if (a.unit.operations.IsDelayedDeath()) {
        out << "-1\n";
        return;
    }
    out << a.unit.GetID() << ' ' << a.group.GetID() << ' ' << a.unit.GetPlot(map)->index << ' '
        << a.unit.GetLocationLayer(grants.occupants) << ' ' << a.moving.GetMovesRemaining() << ' '
        << a.group.GetMovesRemaining() << ' ' << Builder::GetBuildCharges(a.unit) << ' '
        << a.group.HasMoved() << ' ' << a.unit.GetOperationQueue().size() << '\n';
}

HotseatUnits::Experience::Experience(Unit& unit, GameCore::Random& random)
    : promotions{random, 5, {}, {}}, state(GameCore::Unit::Experience::Create(unit, promotions, ready, notify)) {}

std::optional<bool> HotseatUnits::CanStartOperation(Id, Id, Id) { return {}; }

void HotseatUnits::Send(Id, Hash, SkipTurn::Event) {}

void HotseatUnits::ProcessPending() {}

void HotseatUnits::UpdateEndTurnBlockingState(Id id) { effects.UpdateEndTurnBlockingState(id); }

} // namespace Simulation
