#include "GameCore/Unit/Commands/Relocation.hpp"

#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"

#include <algorithm>
#include <stdexcept>

namespace GameCore::Unit {

// Linux XP2 RVA 0x2429000
void MovementModifiers::SetCanParadrop(bool value) { can_paradrop = value; }

// Linux XP2 RVA 0x2702c70
bool MovementModifiers::CanParadrop() const { return can_paradrop; }

// Linux XP2 RVA 0x242cf70
void MovementModifiers::SetJumpRange(std::int32_t value) { jump_range = value; }

// Linux XP2 RVA 0x2d8b370
std::int32_t MovementModifiers::GetJumpRange() const { return jump_range; }

} // namespace GameCore::Unit

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a9610
bool AdjustUnitParadropAbility::Initialize(std::optional<bool> can_drop) {
    enabled = can_drop.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23a9670
bool AdjustUnitParadropAbility::Apply(Simulation::Movement::Unit& unit) const {
    unit.modifiers.SetCanParadrop(enabled);
    return true;
}

// Linux XP2 RVA 0x23a9690
bool AdjustUnitParadropAbility::Remove(Simulation::Movement::Unit& unit) const {
    unit.modifiers.SetCanParadrop(!enabled);
    return true;
}

// Linux XP2 RVA 0x23d8230
bool AdjustUnitJumpAbility::Initialize(std::optional<Simulation::RelocationCommands::Int> range_q8) {
    range = range_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23d82b0
bool AdjustUnitJumpAbility::Apply(Simulation::Movement::Unit& unit) const {
    unit.modifiers.SetJumpRange(range);
    return true;
}

// Linux XP2 RVA 0x23d82d0
bool AdjustUnitJumpAbility::Remove(Simulation::Movement::Unit& unit) const {
    unit.modifiers.SetJumpRange(range == 0);
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::RelocationCommands {

namespace {
namespace ops = SkipTurn;
using UnitCommands::priority_target;
constexpr std::string_view full_moves = "LOC_UNITCOMMAND_PARADROP_FAILURE_REQUIRES_FULL_MOVEMENT";
constexpr std::string_view in_zoc = "LOC_UNITCOMMAND_PARADROP_FAILURE_IN_ZOC";

bool fail(Values* out, std::string_view key) {
    if (out) out->strings[failures].push_back(key);
    return false;
}

bool publish(Values* out, Targets& choices) {
    if (choices.empty()) return false;
    if (out) out->arrays[targets] = std::move(choices);
    return true;
}

template<class Handler>
bool make_request(const GameCore::XP2::Unit::Commands::Manager& manager, Int id, PlotCoord target, GameCore::Unit::Commands::Request& request) {
    request.runtime_id = id;
    if (!manager.MakeParameters(request) || !request.parameters) return false;
    Handler::EditParameters(request.parameters)->SetAsLocation(target);
    return true;
}

template<class Handler>
PlotCoord destination(const GameCore::Unit::Commands::Command& command) {
    return command.parameters ? Handler::GetParameters(command.parameters)->target
                              : Initialization::invalid;
}

bool eligible_type(const State& state, const Actor& actor) {
    const auto domain = actor.operations.unit.domain;
    if (domain == 1 || domain == 0) return false;
    const auto& type = state.lifetime.world.grants.types.at(actor.unit.type);
    return !type.spy && !type.IsMakeTradeRoute() && !actor.unit.IsGreatPerson();
}

bool has_formation(const Actor& actor) {
    return actor.operations.unit.formation && actor.operations.formation;
}

bool valid(const Actor& actor, PlotCoord where, Hash flags) {
    const auto& op = actor.operations;
    if (const auto* rules = op.moves->placement_rules)
        return rules->IsValidLocation(op.unit, where, flags) == 1;
    return op.moves->validate(op.unit, where, flags, nullptr, INT32_MAX, {}) == 1;
}

bool within(const Actor& actor, const GameCore::Map::IInstance::Plot& plot, Int range) {
    const auto& map = *actor.operations.context.map;
    return map.GetPlotDistance(map.GetPlotIndex(actor.unit.operations.location), plot.index) <= range;
}

bool working_building(const State& state, Int plot, Int building) {
    const auto& world = state.lifetime.world;
    const auto city = world.plots.at(plot).purchased;
    if (!city) return false;
    const auto& buildings = world.players.at(city->owner).cities.at(city->id).buildings;
    return buildings.HasBuilding(building) && !buildings.IsPillaged(building);
}

bool active_improvement(const State& state, Int plot, const CapturePlot& site) {
    const auto it = state.improvement_property.find(plot);
    return site.type != -1 && !site.pillaged && it != state.improvement_property.end() && it->second > 0;
}

bool airlift_space(const State& state, const Actor& actor, PlotCoord target) {
    const auto& rules = state.placement(actor);
    const auto occupants = rules.occupants(target, actor.unit.layer);
    return rules.GetFriendlyUnitsOfTypeCount(occupants, false) < actor.operations.context.plot_unit_limit;
}

void split(State& state, Actor& actor) {
    auto& op = actor.operations;
    if (FormationCommands::GetUnitCount(op.formation->formation) < 2) return;
    if (!state.refresh) throw std::logic_error("relocation needs a new formation view");
    auto& world = state.lifetime.world;
    world.RemoveUnit(actor.unit.owner, op.unit.formation.value(), actor.unit.id);
    world.grants.CreateFormation(actor.unit);
    state.refresh(op);
}

void announce(State& state, Actor& actor, Hash command, Hash event, PlotCoord target) {
    actor.operations.Send({UnitCommands::command_started, command});
    actor.operations.Send({static_cast<ops::EventType>(event), 0, target.x, target.y,
                           actor.unit.operations.location});
    if (state.signal) state.signal(command, actor.unit, target);
}

void relocate(Actor& actor, PlotCoord target, Hash options) {
    auto& op = actor.operations;
    // The native commands ignore Set's status, even on a later validation failure.
    ops::MoveExecution(op).SetFormation(target, options, 0);
    op.formation->CompleteMovement();
    op.moves->player.FinishFormationMoves(op.unit.formation.value(), op.moves->reports);
}
} // namespace

}

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7d290
void Airlift::Register(GameCore::XP2::Unit::Commands::Manager& manager, Simulation::RelocationCommands::State& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d7d310
std::unique_ptr<Airlift> Airlift::Create(Simulation::RelocationCommands::State& state) {
    return std::make_unique<Airlift>(state);
}

// Linux XP2 RVA 0x2d8a910
void Jump::Register(GameCore::XP2::Unit::Commands::Manager& manager, Simulation::RelocationCommands::State& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d8a990
std::unique_ptr<Jump> Jump::Create(Simulation::RelocationCommands::State& state) {
    return std::make_unique<Jump>(state);
}

// Linux XP2 RVA 0x2d8cff0
void Paradrop::Register(GameCore::XP2::Unit::Commands::Manager& manager, Simulation::RelocationCommands::State& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d8d070
std::unique_ptr<Paradrop> Paradrop::Create(Simulation::RelocationCommands::State& state) {
    return std::make_unique<Paradrop>(state);
}

} // namespace GameCore::Unit::Commands

namespace Simulation::RelocationCommands {

void State::Register() {
    GameCore::Unit::Commands::Airlift::Register(registry, *this);
    GameCore::Unit::Commands::Jump::Register(registry, *this);
    GameCore::Unit::Commands::Paradrop::Register(registry, *this);
}

// Linux XP2 RVA 0x2bee9c0
bool State::CanDropOnLocation(const Actor& actor, PlotCoord where) const {
    if (!where.IsValid()) return false;
    const auto& grants = lifetime.world.grants;
    const auto list = grants.occupants.GetUnits(where, actor.unit.layer);
    if (list.empty()) return true;
    // XP2 only dereferences begin(). Even an unresolved first ID ends the search.
    Hash count = 0;
    if (const auto* other = lifetime.EditUnit(list.front())) {
        if (other->owner == actor.unit.owner) {
            count = grants.AreUnitsOfSameType(actor.unit, *other, false);
        } else if (Hash(other->type) < grants.types.size()) {
            const auto& type = grants.types[other->type];
            if (!type.IsMakeTradeRoute() && !type.spy) return false;
        }
    }
    return count < actor.operations.context.plot_unit_limit;
}

// Linux XP2 RVA 0x2c41520
Int State::SetLandUnit(GameCore::Unit::Operations::Manager& op, PlotCoord target, Hash options, Hash validate) {
    if (options != 1 && options != 5) throw std::invalid_argument("unsupported relocation options");
    if (op.unit.domain != 2) throw std::invalid_argument("land placement requires a land unit");
    Initialization::UnitPlacement move(op, *op.moves, &lifetime.world.grants);
    return move.Set(target, options, validate);
}

}

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7d370
Airlift::Airlift(Simulation::RelocationCommands::State& state) : BaseHandler(Simulation::RelocationCommands::airlift), state(state) {}

// Linux XP2 RVA 0x2d7d350
Simulation::RelocationCommands::Int Airlift::GetCommandType(const GameCore::XP2::Unit::Commands::Manager& manager) {
    return manager.GetHandlerIDFromHash(Simulation::RelocationCommands::airlift);
}

// Linux XP2 RVA 0x2d7de10
bool Airlift::MakeRequests(const GameCore::XP2::Unit::Commands::Manager& manager, Simulation::PlotCoord target, Request& out) {
    return Simulation::RelocationCommands::make_request<Airlift>(manager, GetCommandType(manager), target, out);
}

// Linux XP2 RVA 0x2d7dea0
std::shared_ptr<Simulation::UnitCommands::Parameters> Airlift::MakeParameters() const {
    return std::make_shared<Simulation::RelocationCommands::Location>();
}

// Linux XP2 RVA 0x2d7e3a0
void Airlift::InspectSite(const Simulation::UnitCommands::Actor& actor, Simulation::RelocationCommands::Int building, const GameCore::Map::IInstance::Plot& plot, bool& found) const {
    const auto& fields = state.fields(actor.unit.owner);
    const auto district = std::ranges::find(fields.districts, plot.index, &Simulation::CaptureDistrict::plot);
    if (district != fields.districts.end() && district->key.owner == actor.unit.owner &&
        district->GetAirSlots() > 0 && Simulation::RelocationCommands::working_building(state, plot.index, building)) found = true;
    const auto site = fields.plots.find(plot.index);
    if (site != fields.plots.end() && site->second.improvement_owner == actor.unit.owner &&
        Simulation::RelocationCommands::active_improvement(state, plot.index, site->second)) found = true;
}

// Linux XP2 RVA 0x2d7dac0
bool Airlift::IsValidAirliftLocation(const Simulation::UnitCommands::Actor& actor, Simulation::PlotCoord where, Simulation::RelocationCommands::Int building) const {
    bool found = false;
    actor.operations.context.map->IterateNeighbors(where.x, where.y, 1, [&](auto* plot) {
        InspectSite(actor, building, *plot, found);
    });
    return found;
}

// Linux XP2 RVA 0x2d7e000
void Airlift::InspectDistrictTarget(const Simulation::UnitCommands::Actor& actor, const GameCore::Map::IInstance::Plot& plot, Simulation::RelocationCommands::Targets& out) const {
    if (Simulation::RelocationCommands::valid(actor, plot.location, 5) && Simulation::RelocationCommands::airlift_space(state, actor, plot.location))
        out.push_back(plot.index);
}

// Linux XP2 RVA 0x2d7e1d0
void Airlift::InspectImprovementTarget(const Simulation::UnitCommands::Actor& actor, const GameCore::Map::IInstance::Plot& plot, Simulation::RelocationCommands::Targets& out) const {
    if (Simulation::RelocationCommands::valid(actor, plot.location, 5) && Simulation::RelocationCommands::airlift_space(state, actor, plot.location))
        out.push_back(plot.index);
}

// Linux XP2 RVA 0x2d7d390
bool Airlift::CanStart(const Simulation::UnitCommands::Actor& actor, const Command& command, bool, Simulation::UnitCommands::Values* out) {
    if (!state.registry.hold_cycling.contains(hash) || !Simulation::RelocationCommands::has_formation(actor) ||
        !actor.operations.unit.CanMove() || !Simulation::RelocationCommands::eligible_type(state, actor)) return false;
    const auto from = actor.unit.operations.location;
    if (!from.IsValid()) return false;
    const auto& techs = state.building_prereqs;
    const auto it = std::ranges::find(techs, "TECH_ADVANCED_FLIGHT");
    const Simulation::RelocationCommands::Int building = it == techs.end() ? -1 : Simulation::RelocationCommands::Int(it - techs.begin());
    if (!IsValidAirliftLocation(actor, from, building)) return false;
    const auto target = Simulation::RelocationCommands::destination<Airlift>(command);
    if (target.IsValid()) {
        if (!IsValidAirliftLocation(actor, target, building)) return false;
        const auto& grants = state.lifetime.world.grants;
        for (auto key : grants.occupants.GetUnits(target, actor.unit.layer)) {
            const auto* other = state.lifetime.EditUnit(key);
            if (other && (other->owner != actor.unit.owner ||
                Simulation::Harvest::GetFormationClass(grants, *other) == Simulation::Harvest::GetFormationClass(grants, actor.unit)))
                return false;
        }
        return true;
    }

    const auto& map = *actor.operations.context.map;
    const auto& fields = state.fields(actor.unit.owner);
    Simulation::RelocationCommands::Targets choices;
    for (const auto& district : fields.districts) {
        if (!district.complete || district.GetAirSlots() <= 0 ||
            state.lifetime.world.plots.at(district.plot).city ||
            map.GetPlotDistance(district.plot, map.GetPlotIndex(from)) < 2 ||
            !Simulation::RelocationCommands::working_building(state, district.plot, building)) continue;
        const auto center = map.GetPlotXY(district.plot);
        map.IterateNeighbors(center.x, center.y, 1, [&](auto* plot) {
            InspectDistrictTarget(actor, *plot, choices);
        });
    }
    for (auto index : fields.GetImprovementPlots()) {
        const auto* center = map.GetPlot(index);
        const auto site = fields.plots.find(index);
        if (!center || site == fields.plots.end() || !Simulation::RelocationCommands::active_improvement(state, index, site->second))
            continue;
        map.IterateNeighbors(center->location.x, center->location.y, 1, [&](auto* plot) {
            InspectImprovementTarget(actor, *plot, choices);
        });
    }
    return Simulation::RelocationCommands::publish(out, choices);
}

// Linux XP2 RVA 0x2d7dbc0
void Airlift::Start(Simulation::UnitCommands::Actor& actor, const Command& command) {
    const auto target = Simulation::RelocationCommands::destination<Airlift>(command);
    if (!target.IsValid() || !Simulation::RelocationCommands::valid(actor, target, 5) || !Simulation::RelocationCommands::airlift_space(state, actor, target)) return;
    Simulation::RelocationCommands::announce(state, actor, hash, 0xa84839a6, target);
    Simulation::RelocationCommands::relocate(actor, target, 1);
    BaseHandler::Start(actor, command);
}

// Linux XP2 RVA 0x2d8d0d0
Paradrop::Paradrop(Simulation::RelocationCommands::State& state) : BaseHandler(Simulation::RelocationCommands::paradrop), state(state) {}

// Linux XP2 RVA 0x2d8d0b0
Simulation::RelocationCommands::Int Paradrop::GetCommandType(const GameCore::XP2::Unit::Commands::Manager& manager) {
    return manager.GetHandlerIDFromHash(Simulation::RelocationCommands::paradrop);
}

// Linux XP2 RVA 0x2d8d960
bool Paradrop::MakeRequests(const GameCore::XP2::Unit::Commands::Manager& manager, Simulation::PlotCoord target, Request& out) {
    // As in Jump::MakeRequests, XP2 looks up PriorityTarget here.
    return Simulation::RelocationCommands::make_request<Paradrop>(manager, manager.GetHandlerIDFromHash(Simulation::UnitCommands::priority_target), target, out);
}

// Linux XP2 RVA 0x2d8d9f0
std::shared_ptr<Simulation::UnitCommands::Parameters> Paradrop::MakeParameters() const {
    return std::make_shared<Simulation::RelocationCommands::Location>();
}

// Linux XP2 RVA 0x2d8dd20
void Paradrop::InspectAirfield(const Simulation::UnitCommands::Actor& actor, const GameCore::Map::IInstance::Plot& plot, bool& found) const {
    const auto& fields = state.fields(actor.unit.owner);
    const auto district = std::ranges::find(fields.districts, plot.index, &Simulation::CaptureDistrict::plot);
    if (district != fields.districts.end() && district->key.owner == actor.unit.owner &&
        district->GetAirSlots() > 0 && !state.lifetime.world.plots.at(plot.index).city) found = true;
    if (found) return;
    const auto it = fields.plots.find(plot.index);
    if (it == fields.plots.end()) return;
    const auto& site = it->second;
    // The occupation lookup uses the improvement type as its plot argument.
    if (site.type != -1 && site.improvement_owner == actor.unit.owner && !site.pillaged &&
        !fields.IsOccupiedByEnemy(site.type) && fields.definitions.at(site.type).GetAirSlots() > 0)
        found = true;
}

// Linux XP2 RVA 0x2d8d620
bool Paradrop::IsDepartingFromAirfield(const Simulation::UnitCommands::Actor& actor, Simulation::PlotCoord where) const {
    bool found = false;
    actor.operations.context.map->IterateNeighbors(where.x, where.y, 1, [&](auto* plot) {
        InspectAirfield(actor, *plot, found);
    });
    return found;
}

// Linux XP2 RVA 0x2d8db50
void Paradrop::InspectTarget(const Simulation::UnitCommands::Actor& actor, const GameCore::Map::IInstance::Plot& plot, Simulation::RelocationCommands::Targets& out) const {
    if (actor.operations.context.visible_to_owner(plot) && !state.lifetime.world.plots.at(plot.index).water &&
        Simulation::RelocationCommands::valid(actor, plot.location, 5) && state.CanDropOnLocation(actor, plot.location))
        out.push_back(plot.index);
}

// Linux XP2 RVA 0x2d8d0f0
bool Paradrop::CanStart(const Simulation::UnitCommands::Actor& actor, const Command& command, bool preview, Simulation::UnitCommands::Values* out) {
    auto& op = actor.operations;
    if (!state.registry.hold_cycling.contains(hash) || !op.unit.modifiers.CanParadrop() ||
        !Simulation::RelocationCommands::has_formation(actor) || !Simulation::RelocationCommands::eligible_type(state, actor) || !op.unit.CanMove()) return false;
    if (preview) return true;
    const auto from = actor.unit.operations.location;
    if (!from.IsValid()) return false;
    if (op.unit.HasMoved()) return Simulation::RelocationCommands::fail(out, Simulation::RelocationCommands::full_moves);
    const auto& map = *op.context.map;
    const auto& tile = state.lifetime.world.plots.at(map.GetPlotIndex(from));
    if (state.territory.GetDiplomaticTerritory(actor.unit.owner, &tile) != 1 &&
        !IsDepartingFromAirfield(actor, from))
        return Simulation::RelocationCommands::fail(out, "LOC_UNITCOMMAND_PARADROP_FAILURE_FRIENDLY_TERRITORY");
    if (Simulation::SkipTurn::MoveExecution(op).IsInZOC()) return Simulation::RelocationCommands::fail(out, Simulation::RelocationCommands::in_zoc);

    const auto target = Simulation::RelocationCommands::destination<Paradrop>(command);
    const auto range = IsDepartingFromAirfield(actor, from) ? state.long_range : state.short_range;
    if (target.IsValid()) {
        const auto* plot = map.GetPlot(target);
        return plot && op.context.visible_to_owner(*plot) && Simulation::RelocationCommands::valid(actor, target, 5) &&
            !state.lifetime.world.plots.at(plot->index).water && Simulation::RelocationCommands::within(actor, *plot, range) &&
            state.CanDropOnLocation(actor, target);
    }
    if (range < 0) throw std::invalid_argument("negative paradrop radius");
    Simulation::RelocationCommands::Targets choices;
    map.IterateNeighbors(from.x, from.y, range, [&](auto* plot) { InspectTarget(actor, *plot, choices); });
    return Simulation::RelocationCommands::publish(out, choices);
}

// Linux XP2 RVA 0x2d8d6d0
void Paradrop::Start(Simulation::UnitCommands::Actor& actor, const Command& command) {
    const auto target = Simulation::RelocationCommands::destination<Paradrop>(command);
    if (!target.IsValid() || !Simulation::RelocationCommands::valid(actor, target, 5) || !state.CanDropOnLocation(actor, target)) return;
    Simulation::RelocationCommands::split(state, actor);
    Simulation::RelocationCommands::announce(state, actor, hash, 0x2e056017, target);
    Simulation::RelocationCommands::relocate(actor, target, 1);
    actor.operations.SetActivityType(Simulation::SkipTurn::awake);
    BaseHandler::Start(actor, command);
}

// Linux XP2 RVA 0x2d8a9f0
Jump::Jump(Simulation::RelocationCommands::State& state) : BaseHandler(Simulation::RelocationCommands::jump), state(state) {}

// Linux XP2 RVA 0x2d8a9d0
Simulation::RelocationCommands::Int Jump::GetCommandType(const GameCore::XP2::Unit::Commands::Manager& manager) {
    return manager.GetHandlerIDFromHash(Simulation::RelocationCommands::jump);
}

// Linux XP2 RVA 0x2d8b090
bool Jump::MakeRequests(const GameCore::XP2::Unit::Commands::Manager& manager, Simulation::PlotCoord target, Request& out) {
    return Simulation::RelocationCommands::make_request<Jump>(manager, manager.GetHandlerIDFromHash(Simulation::UnitCommands::priority_target), target, out);
}

// Linux XP2 RVA 0x2d8b120
std::shared_ptr<Simulation::UnitCommands::Parameters> Jump::MakeParameters() const {
    return std::make_shared<Simulation::RelocationCommands::Location>();
}

// Linux XP2 RVA 0x2d8b280
void Jump::InspectTarget(const Simulation::UnitCommands::Actor& actor, const GameCore::Map::IInstance::Plot& plot, Simulation::RelocationCommands::Targets& out) const {
    if (actor.operations.context.visible_to_owner(plot) && Simulation::RelocationCommands::valid(actor, plot.location, 4) &&
        state.CanDropOnLocation(actor, plot.location)) out.push_back(plot.index);
}

// Linux XP2 RVA 0x2d8aa10
bool Jump::CanStart(const Simulation::UnitCommands::Actor& actor, const Command& command, bool preview, Simulation::UnitCommands::Values* out) {
    auto& op = actor.operations;
    if (!state.registry.hold_cycling.contains(hash) || op.unit.modifiers.GetJumpRange() <= 0 ||
        !Simulation::RelocationCommands::has_formation(actor) || !op.unit.CanMove()) return false;
    if (preview) return true;
    const auto from = actor.unit.operations.location;
    if (!from.IsValid()) return false;
    if (op.unit.HasMoved()) return Simulation::RelocationCommands::fail(out, Simulation::RelocationCommands::full_moves);
    if (Simulation::SkipTurn::MoveExecution(op).IsInZOC()) return Simulation::RelocationCommands::fail(out, Simulation::RelocationCommands::in_zoc);
    const auto target = Simulation::RelocationCommands::destination<Jump>(command);
    const auto range = op.unit.modifiers.GetJumpRange();
    const auto& map = *op.context.map;
    if (target.IsValid()) {
        const auto* plot = map.GetPlot(target);
        return plot && op.context.visible_to_owner(*plot) && Simulation::RelocationCommands::valid(actor, target, 4) &&
            Simulation::RelocationCommands::within(actor, *plot, range) && state.CanDropOnLocation(actor, target);
    }
    Simulation::RelocationCommands::Targets choices;
    map.IterateNeighbors(from.x, from.y, range, [&](auto* plot) { InspectTarget(actor, *plot, choices); });
    return Simulation::RelocationCommands::publish(out, choices);
}

// Linux XP2 RVA 0x2d8ae40
void Jump::Start(Simulation::UnitCommands::Actor& actor, const Command& command) {
    const auto target = Simulation::RelocationCommands::destination<Jump>(command);
    if (!target.IsValid() || !Simulation::RelocationCommands::valid(actor, target, 5) || !state.CanDropOnLocation(actor, target)) return;
    Simulation::RelocationCommands::split(state, actor);
    auto& op = actor.operations;
    op.Send({Simulation::UnitCommands::command_started, hash});
    op.SetActivityType(Simulation::RelocationCommands::jump_activity);
    Simulation::RelocationCommands::relocate(actor, target, 5);
    Simulation::TurnUnit{op.unit, actor.unit.health, actor.unit.operations}.SetEligibleToHeal(op.unit.can_heal_after_action);
    op.SetActivityType(Simulation::SkipTurn::awake);
    BaseHandler::Start(actor, command);
    op.UpdateAutomation();
}

// Linux XP2 RVA 0x2d7e4c0
const Simulation::RelocationCommands::Location* Airlift::GetParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>& parameters) {
    return static_cast<const Simulation::RelocationCommands::Location*>(parameters.get());
}

// Linux XP2 RVA 0x2d7e570
Simulation::RelocationCommands::Location* Airlift::EditParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>& parameters) {
    return static_cast<Simulation::RelocationCommands::Location*>(parameters.get());
}

// Linux XP2 RVA 0x2d8b380
const Simulation::RelocationCommands::Location* Jump::GetParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>& parameters) {
    return static_cast<const Simulation::RelocationCommands::Location*>(parameters.get());
}

// Linux XP2 RVA 0x2d8b390
Simulation::RelocationCommands::Location* Jump::EditParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>& parameters) {
    return static_cast<Simulation::RelocationCommands::Location*>(parameters.get());
}

// Linux XP2 RVA 0x2d8de30
const Simulation::RelocationCommands::Location* Paradrop::GetParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>& parameters) {
    return static_cast<const Simulation::RelocationCommands::Location*>(parameters.get());
}

// Linux XP2 RVA 0x2d8de60
Simulation::RelocationCommands::Location* Paradrop::EditParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>& parameters) {
    return static_cast<Simulation::RelocationCommands::Location*>(parameters.get());
}

// Linux XP2 RVA 0x2d7e620
Airlift::~Airlift() = default;

// Linux XP2 RVA 0x2d8b3a0
Jump::~Jump() = default;

// Linux XP2 RVA 0x2d8de70
Paradrop::~Paradrop() = default;

} // namespace GameCore::Unit::Commands

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d8210
const char* AdjustUnitJumpAbility::GetTypeName() { return "EFFECT_ADJUST_UNIT_JUMP_ABILITY"; }

// Linux XP2 RVA 0x23d8220
void AdjustUnitJumpAbility::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2614360
void AdjustUnitJumpAbility::Construct() {
    /* XP2 assembly
    0x2614360: push   rbx
    0x2614361: mov    rbx,rdi
    0x2614364: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2614369: mov    rax,QWORD PTR [rip+0x14f3620]        # 3b07990 <vtable for GameEffects::Effects::AdjustUnitJumpAbility+0xaa188>
    0x2614370: add    rax,0x10
    0x2614374: mov    QWORD PTR [rbx],rax
    0x2614377: pop    rbx
    0x2614378: ret
    */
    ::xp2::unimplemented(0x2614360);
}

// Linux XP2 RVA 0x23a95f0
const char* AdjustUnitParadropAbility::GetTypeName() { return "EFFECT_ADJUST_UNIT_PARADROP_ABILITY"; }

// Linux XP2 RVA 0x23a9600
void AdjustUnitParadropAbility::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25958a0
void AdjustUnitParadropAbility::Construct() {
    /* XP2 assembly
    0x25958a0: push   rbx
    0x25958a1: mov    rbx,rdi
    0x25958a4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x25958a9: mov    rax,QWORD PTR [rip+0x15780a8]        # 3b0d958 <vtable for GameEffects::Effects::AdjustUnitParadropAbility+0xb9c70>
    0x25958b0: add    rax,0x10
    0x25958b4: mov    QWORD PTR [rbx],rax
    0x25958b7: pop    rbx
    0x25958b8: ret
    */
    ::xp2::unimplemented(0x25958a0);
}

} // namespace GameEffects::Effects
