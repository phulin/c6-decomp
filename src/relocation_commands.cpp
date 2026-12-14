#include "c6/relocation_commands.hpp"

#include "unit_placement.hpp"
#include "c6/formation_commands.hpp"
#include "c6/harvest.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::movement {

// Linux XP2 RVA 0x2429000
void MovementModifiers::SetCanParadrop(bool value) { can_paradrop = value; }

// Linux XP2 RVA 0x2702c70
bool MovementModifiers::CanParadrop() const { return can_paradrop; }

// Linux XP2 RVA 0x242cf70
void MovementModifiers::SetJumpRange(std::int32_t value) { jump_range = value; }

// Linux XP2 RVA 0x2d8b370
std::int32_t MovementModifiers::GetJumpRange() const { return jump_range; }

} // namespace c6::movement

namespace c6::relocation_commands {

// Linux XP2 RVA 0x23a9610
bool AdjustUnitParadropAbility::Initialize(std::optional<bool> can_drop) {
    enabled = can_drop.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23a9670
bool AdjustUnitParadropAbility::Apply(movement::Unit& unit) const {
    unit.modifiers.SetCanParadrop(enabled);
    return true;
}

// Linux XP2 RVA 0x23a9690
bool AdjustUnitParadropAbility::Remove(movement::Unit& unit) const {
    unit.modifiers.SetCanParadrop(!enabled);
    return true;
}

// Linux XP2 RVA 0x23d8230
bool AdjustUnitJumpAbility::Initialize(std::optional<Int> range_q8) {
    range = range_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23d82b0
bool AdjustUnitJumpAbility::Apply(movement::Unit& unit) const {
    unit.modifiers.SetJumpRange(range);
    return true;
}

// Linux XP2 RVA 0x23d82d0
bool AdjustUnitJumpAbility::Remove(movement::Unit& unit) const {
    unit.modifiers.SetJumpRange(range == 0);
    return true;
}

namespace {
namespace ops = skip_turn;
using unit_commands::priority_target;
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
bool make_request(const Manager& manager, Int id, PlotCoord target, Request& request) {
    request.runtime_id = id;
    if (!manager.MakeParameters(request) || !request.parameters) return false;
    Handler::EditParameters(request.parameters)->SetAsLocation(target);
    return true;
}

template<class Handler>
PlotCoord destination(const Command& command) {
    return command.parameters ? Handler::GetParameters(command.parameters)->target
                              : initialization::invalid;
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
    return op.moves->validate(op.unit, where, flags, nullptr, INT32_MAX, {}) == 1;
}

bool within(const Actor& actor, const Map::Plot& plot, Int range) {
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
    if (formation_commands::GetUnitCount(op.formation->formation) < 2) return;
    if (!state.refresh) throw std::logic_error("relocation needs a new formation view");
    auto& world = state.lifetime.world;
    world.RemoveUnit(actor.unit.owner, op.unit.formation.value(), actor.unit.id);
    world.grants.CreateFormation(actor.unit);
    state.refresh(op);
}

void announce(State& state, Actor& actor, Hash command, Hash event, PlotCoord target) {
    actor.operations.Send({unit_commands::command_started, command});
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

// Linux XP2 RVA 0x2d7d290
void Airlift::Register(Manager& manager, State& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d7d310
std::unique_ptr<Airlift> Airlift::Create(State& state) {
    return std::make_unique<Airlift>(state);
}

// Linux XP2 RVA 0x2d8a910
void Jump::Register(Manager& manager, State& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d8a990
std::unique_ptr<Jump> Jump::Create(State& state) {
    return std::make_unique<Jump>(state);
}

// Linux XP2 RVA 0x2d8cff0
void Paradrop::Register(Manager& manager, State& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d8d070
std::unique_ptr<Paradrop> Paradrop::Create(State& state) {
    return std::make_unique<Paradrop>(state);
}

void State::Register() {
    Airlift::Register(registry, *this);
    Jump::Register(registry, *this);
    Paradrop::Register(registry, *this);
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
Int State::SetLandUnit(ops::Manager& op, PlotCoord target, Hash options, Hash validate) {
    if (options != 1 && options != 5) throw std::invalid_argument("unsupported relocation options");
    if (op.unit.domain != 2) throw std::invalid_argument("land placement requires a land unit");
    initialization::UnitPlacement move(op, *op.moves, &lifetime.world.grants);
    return move.Set(target, options, validate);
}

// Linux XP2 RVA 0x2d7d370
Airlift::Airlift(State& state) : BaseHandler(airlift), state(state) {}

// Linux XP2 RVA 0x2d7d350
Int Airlift::GetCommandType(const Manager& manager) {
    return manager.GetHandlerIDFromHash(airlift);
}

// Linux XP2 RVA 0x2d7de10
bool Airlift::MakeRequests(const Manager& manager, PlotCoord target, Request& out) {
    return make_request<Airlift>(manager, GetCommandType(manager), target, out);
}

// Linux XP2 RVA 0x2d7dea0
std::shared_ptr<Parameters> Airlift::MakeParameters() const {
    return std::make_shared<Location>();
}

// Linux XP2 RVA 0x2d7e3a0
void Airlift::InspectSite(const Actor& actor, Int building, const Map::Plot& plot, bool& found) const {
    const auto& fields = state.fields(actor.unit.owner);
    const auto district = std::ranges::find(fields.districts, plot.index, &CaptureDistrict::plot);
    if (district != fields.districts.end() && district->key.owner == actor.unit.owner &&
        district->GetAirSlots() > 0 && working_building(state, plot.index, building)) found = true;
    const auto site = fields.plots.find(plot.index);
    if (site != fields.plots.end() && site->second.improvement_owner == actor.unit.owner &&
        active_improvement(state, plot.index, site->second)) found = true;
}

// Linux XP2 RVA 0x2d7dac0
bool Airlift::IsValidAirliftLocation(const Actor& actor, PlotCoord where, Int building) const {
    bool found = false;
    actor.operations.context.map->IterateNeighbors(where.x, where.y, 1, [&](auto* plot) {
        InspectSite(actor, building, *plot, found);
    });
    return found;
}

// Linux XP2 RVA 0x2d7e000
void Airlift::InspectDistrictTarget(const Actor& actor, const Map::Plot& plot, Targets& out) const {
    if (valid(actor, plot.location, 5) && airlift_space(state, actor, plot.location))
        out.push_back(plot.index);
}

// Linux XP2 RVA 0x2d7e1d0
void Airlift::InspectImprovementTarget(const Actor& actor, const Map::Plot& plot, Targets& out) const {
    if (valid(actor, plot.location, 5) && airlift_space(state, actor, plot.location))
        out.push_back(plot.index);
}

// Linux XP2 RVA 0x2d7d390
bool Airlift::CanStart(const Actor& actor, const Command& command, bool, Values* out) {
    if (!state.registry.hold_cycling.contains(hash) || !has_formation(actor) ||
        !actor.operations.unit.CanMove() || !eligible_type(state, actor)) return false;
    const auto from = actor.unit.operations.location;
    if (!from.IsValid()) return false;
    const auto& techs = state.building_prereqs;
    const auto it = std::ranges::find(techs, "TECH_ADVANCED_FLIGHT");
    const Int building = it == techs.end() ? -1 : Int(it - techs.begin());
    if (!IsValidAirliftLocation(actor, from, building)) return false;
    const auto target = destination<Airlift>(command);
    if (target.IsValid()) {
        if (!IsValidAirliftLocation(actor, target, building)) return false;
        const auto& grants = state.lifetime.world.grants;
        for (auto key : grants.occupants.GetUnits(target, actor.unit.layer)) {
            const auto* other = state.lifetime.EditUnit(key);
            if (other && (other->owner != actor.unit.owner ||
                harvest::GetFormationClass(grants, *other) == harvest::GetFormationClass(grants, actor.unit)))
                return false;
        }
        return true;
    }

    const auto& map = *actor.operations.context.map;
    const auto& fields = state.fields(actor.unit.owner);
    Targets choices;
    for (const auto& district : fields.districts) {
        if (!district.complete || district.GetAirSlots() <= 0 ||
            state.lifetime.world.plots.at(district.plot).city ||
            map.GetPlotDistance(district.plot, map.GetPlotIndex(from)) < 2 ||
            !working_building(state, district.plot, building)) continue;
        const auto center = map.GetPlotXY(district.plot);
        map.IterateNeighbors(center.x, center.y, 1, [&](auto* plot) {
            InspectDistrictTarget(actor, *plot, choices);
        });
    }
    for (auto index : fields.GetImprovementPlots()) {
        const auto* center = map.GetPlot(index);
        const auto site = fields.plots.find(index);
        if (!center || site == fields.plots.end() || !active_improvement(state, index, site->second))
            continue;
        map.IterateNeighbors(center->location.x, center->location.y, 1, [&](auto* plot) {
            InspectImprovementTarget(actor, *plot, choices);
        });
    }
    return publish(out, choices);
}

// Linux XP2 RVA 0x2d7dbc0
void Airlift::Start(Actor& actor, const Command& command) {
    const auto target = destination<Airlift>(command);
    if (!target.IsValid() || !valid(actor, target, 5) || !airlift_space(state, actor, target)) return;
    announce(state, actor, hash, 0xa84839a6, target);
    relocate(actor, target, 1);
    BaseHandler::Start(actor, command);
}

// Linux XP2 RVA 0x2d8d0d0
Paradrop::Paradrop(State& state) : BaseHandler(paradrop), state(state) {}

// Linux XP2 RVA 0x2d8d0b0
Int Paradrop::GetCommandType(const Manager& manager) {
    return manager.GetHandlerIDFromHash(paradrop);
}

// Linux XP2 RVA 0x2d8d960
bool Paradrop::MakeRequests(const Manager& manager, PlotCoord target, Request& out) {
    // As in Jump::MakeRequests, XP2 looks up PriorityTarget here.
    return make_request<Paradrop>(manager, manager.GetHandlerIDFromHash(priority_target), target, out);
}

// Linux XP2 RVA 0x2d8d9f0
std::shared_ptr<Parameters> Paradrop::MakeParameters() const {
    return std::make_shared<Location>();
}

// Linux XP2 RVA 0x2d8dd20
void Paradrop::InspectAirfield(const Actor& actor, const Map::Plot& plot, bool& found) const {
    const auto& fields = state.fields(actor.unit.owner);
    const auto district = std::ranges::find(fields.districts, plot.index, &CaptureDistrict::plot);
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
bool Paradrop::IsDepartingFromAirfield(const Actor& actor, PlotCoord where) const {
    bool found = false;
    actor.operations.context.map->IterateNeighbors(where.x, where.y, 1, [&](auto* plot) {
        InspectAirfield(actor, *plot, found);
    });
    return found;
}

// Linux XP2 RVA 0x2d8db50
void Paradrop::InspectTarget(const Actor& actor, const Map::Plot& plot, Targets& out) const {
    if (actor.operations.context.visible_to_owner(plot) && !state.lifetime.world.plots.at(plot.index).water &&
        valid(actor, plot.location, 5) && state.CanDropOnLocation(actor, plot.location))
        out.push_back(plot.index);
}

// Linux XP2 RVA 0x2d8d0f0
bool Paradrop::CanStart(const Actor& actor, const Command& command, bool preview, Values* out) {
    auto& op = actor.operations;
    if (!state.registry.hold_cycling.contains(hash) || !op.unit.modifiers.CanParadrop() ||
        !has_formation(actor) || !eligible_type(state, actor) || !op.unit.CanMove()) return false;
    if (preview) return true;
    const auto from = actor.unit.operations.location;
    if (!from.IsValid()) return false;
    if (op.unit.HasMoved()) return fail(out, full_moves);
    const auto& map = *op.context.map;
    const auto& tile = state.lifetime.world.plots.at(map.GetPlotIndex(from));
    if (state.territory.GetDiplomaticTerritory(actor.unit.owner, &tile) != 1 &&
        !IsDepartingFromAirfield(actor, from))
        return fail(out, "LOC_UNITCOMMAND_PARADROP_FAILURE_FRIENDLY_TERRITORY");
    if (ops::MoveExecution(op).IsInZOC()) return fail(out, in_zoc);

    const auto target = destination<Paradrop>(command);
    const auto range = IsDepartingFromAirfield(actor, from) ? state.long_range : state.short_range;
    if (target.IsValid()) {
        const auto* plot = map.GetPlot(target);
        return plot && op.context.visible_to_owner(*plot) && valid(actor, target, 5) &&
            !state.lifetime.world.plots.at(plot->index).water && within(actor, *plot, range) &&
            state.CanDropOnLocation(actor, target);
    }
    if (range < 0) throw std::invalid_argument("negative paradrop radius");
    Targets choices;
    map.IterateNeighbors(from.x, from.y, range, [&](auto* plot) { InspectTarget(actor, *plot, choices); });
    return publish(out, choices);
}

// Linux XP2 RVA 0x2d8d6d0
void Paradrop::Start(Actor& actor, const Command& command) {
    const auto target = destination<Paradrop>(command);
    if (!target.IsValid() || !valid(actor, target, 5) || !state.CanDropOnLocation(actor, target)) return;
    split(state, actor);
    announce(state, actor, hash, 0x2e056017, target);
    relocate(actor, target, 1);
    actor.operations.SetActivityType(ops::awake);
    BaseHandler::Start(actor, command);
}

// Linux XP2 RVA 0x2d8a9f0
Jump::Jump(State& state) : BaseHandler(jump), state(state) {}

// Linux XP2 RVA 0x2d8a9d0
Int Jump::GetCommandType(const Manager& manager) {
    return manager.GetHandlerIDFromHash(jump);
}

// Linux XP2 RVA 0x2d8b090
bool Jump::MakeRequests(const Manager& manager, PlotCoord target, Request& out) {
    return make_request<Jump>(manager, manager.GetHandlerIDFromHash(priority_target), target, out);
}

// Linux XP2 RVA 0x2d8b120
std::shared_ptr<Parameters> Jump::MakeParameters() const {
    return std::make_shared<Location>();
}

// Linux XP2 RVA 0x2d8b280
void Jump::InspectTarget(const Actor& actor, const Map::Plot& plot, Targets& out) const {
    if (actor.operations.context.visible_to_owner(plot) && valid(actor, plot.location, 4) &&
        state.CanDropOnLocation(actor, plot.location)) out.push_back(plot.index);
}

// Linux XP2 RVA 0x2d8aa10
bool Jump::CanStart(const Actor& actor, const Command& command, bool preview, Values* out) {
    auto& op = actor.operations;
    if (!state.registry.hold_cycling.contains(hash) || op.unit.modifiers.GetJumpRange() <= 0 ||
        !has_formation(actor) || !op.unit.CanMove()) return false;
    if (preview) return true;
    const auto from = actor.unit.operations.location;
    if (!from.IsValid()) return false;
    if (op.unit.HasMoved()) return fail(out, full_moves);
    if (ops::MoveExecution(op).IsInZOC()) return fail(out, in_zoc);
    const auto target = destination<Jump>(command);
    const auto range = op.unit.modifiers.GetJumpRange();
    const auto& map = *op.context.map;
    if (target.IsValid()) {
        const auto* plot = map.GetPlot(target);
        return plot && op.context.visible_to_owner(*plot) && valid(actor, target, 4) &&
            within(actor, *plot, range) && state.CanDropOnLocation(actor, target);
    }
    Targets choices;
    map.IterateNeighbors(from.x, from.y, range, [&](auto* plot) { InspectTarget(actor, *plot, choices); });
    return publish(out, choices);
}

// Linux XP2 RVA 0x2d8ae40
void Jump::Start(Actor& actor, const Command& command) {
    const auto target = destination<Jump>(command);
    if (!target.IsValid() || !valid(actor, target, 5) || !state.CanDropOnLocation(actor, target)) return;
    split(state, actor);
    auto& op = actor.operations;
    op.Send({unit_commands::command_started, hash});
    op.SetActivityType(jump_activity);
    relocate(actor, target, 5);
    TurnUnit{op.unit, actor.unit.health, actor.unit.operations}.SetEligibleToHeal(op.unit.can_heal_after_action);
    op.SetActivityType(ops::awake);
    BaseHandler::Start(actor, command);
    op.UpdateAutomation();
}

} // namespace c6::relocation_commands

namespace c6 {

// Linux XP2 RVA 0x2d7e4c0
const relocation_commands::Location* relocation_commands::Airlift::GetParameters(const std::shared_ptr<unit_commands::Parameters>& parameters) {
    return static_cast<const relocation_commands::Location*>(parameters.get());
}

// Linux XP2 RVA 0x2d7e570
relocation_commands::Location* relocation_commands::Airlift::EditParameters(const std::shared_ptr<unit_commands::Parameters>& parameters) {
    return static_cast<relocation_commands::Location*>(parameters.get());
}

// Linux XP2 RVA 0x2d8b380
const relocation_commands::Location* relocation_commands::Jump::GetParameters(const std::shared_ptr<unit_commands::Parameters>& parameters) {
    return static_cast<const relocation_commands::Location*>(parameters.get());
}

// Linux XP2 RVA 0x2d8b390
relocation_commands::Location* relocation_commands::Jump::EditParameters(const std::shared_ptr<unit_commands::Parameters>& parameters) {
    return static_cast<relocation_commands::Location*>(parameters.get());
}

// Linux XP2 RVA 0x2d8de30
const relocation_commands::Location* relocation_commands::Paradrop::GetParameters(const std::shared_ptr<unit_commands::Parameters>& parameters) {
    return static_cast<const relocation_commands::Location*>(parameters.get());
}

// Linux XP2 RVA 0x2d8de60
relocation_commands::Location* relocation_commands::Paradrop::EditParameters(const std::shared_ptr<unit_commands::Parameters>& parameters) {
    return static_cast<relocation_commands::Location*>(parameters.get());
}

}  // namespace c6

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Airlift
// XP2 pending 0x2d7e620
c6::relocation_commands::Airlift::~Airlift() {
    /* XP2 assembly
    0x2d7e620: push   rbx
    0x2d7e621: mov    rbx,rdi
    0x2d7e624: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d7e629: mov    rdi,rbx
    0x2d7e62c: pop    rbx
    0x2d7e62d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d7e620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Jump
// XP2 pending 0x2d8b3a0
c6::relocation_commands::Jump::~Jump() {
    /* XP2 assembly
    0x2d8b3a0: push   rbx
    0x2d8b3a1: mov    rbx,rdi
    0x2d8b3a4: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d8b3a9: mov    rdi,rbx
    0x2d8b3ac: pop    rbx
    0x2d8b3ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d8b3a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Paradrop
// XP2 pending 0x2d8de70
c6::relocation_commands::Paradrop::~Paradrop() {
    /* XP2 assembly
    0x2d8de70: push   rbx
    0x2d8de71: mov    rbx,rdi
    0x2d8de74: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d8de79: mov    rdi,rbx
    0x2d8de7c: pop    rbx
    0x2d8de7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d8de70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitJumpAbility
// XP2 pending 0x2438610
c6::relocation_commands::AdjustUnitJumpAbility::~AdjustUnitJumpAbility() {
    /* XP2 assembly
    0x2438610: push   rbx
    0x2438611: mov    rbx,rdi
    0x2438614: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438619: mov    rdi,rbx
    0x243861c: pop    rbx
    0x243861d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438610";
}
// XP2 pending 0x2614360
c6::relocation_commands::AdjustUnitJumpAbility::AdjustUnitJumpAbility() {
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
    throw "TODO: reconstruct 0x2614360";
}
// XP2 pending 0x23d8210
const char * c6::relocation_commands::AdjustUnitJumpAbility::GetTypeName() {
    /* XP2 assembly
    0x23d8210: lea    rax,[rip+0xacbba1]        # 2ea3db8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe688>
    0x23d8217: ret
    */
    throw "TODO: reconstruct 0x23d8210";
}
// XP2 pending 0x23d8220
void c6::relocation_commands::AdjustUnitJumpAbility::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d8220: ret
    */
    throw "TODO: reconstruct 0x23d8220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitParadropAbility
// XP2 pending 0x2436580
c6::relocation_commands::AdjustUnitParadropAbility::~AdjustUnitParadropAbility() {
    /* XP2 assembly
    0x2436580: push   rbx
    0x2436581: mov    rbx,rdi
    0x2436584: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436589: mov    rdi,rbx
    0x243658c: pop    rbx
    0x243658d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436580";
}
// XP2 pending 0x25958a0
c6::relocation_commands::AdjustUnitParadropAbility::AdjustUnitParadropAbility() {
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
    throw "TODO: reconstruct 0x25958a0";
}
// XP2 pending 0x23a95f0
const char * c6::relocation_commands::AdjustUnitParadropAbility::GetTypeName() {
    /* XP2 assembly
    0x23a95f0: lea    rax,[rip+0xa69e55]        # 2e1344c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x199c>
    0x23a95f7: ret
    */
    throw "TODO: reconstruct 0x23a95f0";
}
// XP2 pending 0x23a9600
void c6::relocation_commands::AdjustUnitParadropAbility::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a9600: ret
    */
    throw "TODO: reconstruct 0x23a9600";
}
#endif // XP2 scaffold
