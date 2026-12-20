#include "GameCore/Unit/Operations/Manager.hpp"
#include "Simulation/Movement/Plot.hpp"
#include "Simulation/Movement/Player.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Operations/Movement.hpp"

#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::SkipTurn {

// Linux XP2 RVA 0x2d9c430
std::int32_t Parameters::GetModifiers() const {
    return modifiers;
}

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da4960
bool MoveTo::ChangeSelectionCycle(Manager&) {
    return false;
}

} // namespace GameCore::Unit::Operations

namespace GameCore::SharedParameters {

// Linux XP2 RVA 0x2705c50
Simulation::PlotCoord SingleLocation::AsLocation() const {
    return target;
}

// Linux XP2 RVA 0x2d9c9c0
void SingleLocation::SetAsLocation(Simulation::UnitOperations::Id x, Simulation::UnitOperations::Id y) {
    target = {x, y};
}

} // namespace GameCore::SharedParameters

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d95da0
bool AutomateExplore::Register(Simulation::UnitOperations::Registry& registry, const Simulation::MovementOperations::Exploration& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2d95dd0
std::unique_ptr<AutomateExplore> AutomateExplore::Create(const Simulation::MovementOperations::Exploration& world) {
    return std::make_unique<AutomateExplore>(world);
}

// Linux XP2 RVA 0x2d95e10
Simulation::MovementOperations::Id AutomateExplore::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d95e40
AutomateExplore::AutomateExplore(const Simulation::MovementOperations::Exploration& world) : Simulation::UnitOperations::PreviewHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2d96440
Simulation::MovementOperations::Hash AutomateExplore::GetOperationHash() {
    return 0x9c0b44c6;
}

// Linux XP2 RVA 0x2d963b0
std::shared_ptr<Simulation::SkipTurn::Parameters> AutomateExplore::MakeParameters() const {
    return std::make_shared<GameCore::SharedParameters::SingleLocation>();
}

// Linux XP2 RVA 0x2d96470
GameCore::SharedParameters::SingleLocation* AutomateExplore::EditParameters(Simulation::SkipTurn::Parameters* params) const {
    return dynamic_cast<GameCore::SharedParameters::SingleLocation*>(params);
}

// Linux XP2 RVA 0x2d96480
const GameCore::SharedParameters::SingleLocation* AutomateExplore::GetParameters(const Simulation::SkipTurn::Parameters* params) const {
    return dynamic_cast<const GameCore::SharedParameters::SingleLocation*>(params);
}

// Linux XP2 RVA 0x2d95e70
bool AutomateExplore::Update(Manager& actor, const Node&, Simulation::SkipTurn::ProcessingData& data) const {
    std::vector<Simulation::PlotCoord> points;
    points.reserve(actor.unit.GetMovesRemaining() >> 8);
    const auto owner = actor.context.owner;
    bool first = true;
    while (!actor.operations.IsDelayedDeath() && actor.unit.CanMove() &&
           world.get_influence(owner, actor.operations.location) == 0 && !world.can_promote(actor)) {
        if (!actor.formation) throw std::invalid_argument("exploration requires a formation");
        if (Simulation::FormationCommands::GetUnitCount(actor.formation->formation) != 1) break;
        constexpr Simulation::MovementOperations::Hash flags = 0x1042;
        const auto target = world.find_exploration_point(actor, flags, points, first);
        if (!target.IsValid()) {
            if (!first) actor.moves->player.FinishUnitMoves(actor.context.unit_id, actor.moves->reports);
            break;
        }
        const auto origin = actor.operations.location;
        if (actor.formation->formation.HasMovedIntoZOC()) break;
        Simulation::SkipTurn::MoveExecution movement(actor);
        auto previous = origin;
        while (movement.MoveTo(target, flags) > 0 && actor.operations.location != previous) {
            previous = actor.operations.location;
        }
        first = false;
        if (actor.operations.location == origin) {
            actor.moves->player.FinishUnitMoves(actor.context.unit_id, actor.moves->reports);
            break;
        }
    }
    data.done = first;
    return false;
}

// Linux XP2 RVA 0x2d960d0
bool AutomateExplore::CanStart(const Manager& actor, const Simulation::SkipTurn::Operation&,
                               std::optional<Simulation::PlotCoord>, bool visible_only,
                               Simulation::UnitOperations::Results* results) const {
    const auto& unit = actor.unit;
    if (unit.formation_class != 0 && unit.formation_class != 3) return false;
    if (unit.GetDomain() != 2 && unit.GetDomain() != 0) return false;
    if (visible_only) return actor.context.player_human;

    std::vector<Simulation::PlotCoord> points;
    points.reserve(unit.GetMovesRemaining() >> 8);
    const auto target = world.find_exploration_point(actor, 0x42, points, true);
    // Activation passes a null result map, skipping all four diagnostic checks.
    if (results) {
        using Reason = Simulation::UnitOperations::Results::Report::Reason;
        if (!world.plots) throw std::invalid_argument("exploration preview requires plot rules");
        const auto& plots = *world.plots;
        if (const auto* location = plots.map.GetPlot(target)) {
            const auto& plot = plots.plots.at(location->index);
            if (plot.IsGoodyHut(plots.defs)) {
                results->reports[0x87150719].push_back({Reason::goody_hut, plot.GetImprovementType()});
                return false;
            }
        }
        if (actor.formation && Simulation::FormationCommands::GetUnitCount(actor.formation->formation) >= 2) {
            results->reports[0x87150719].push_back({Reason::formation});
            return false;
        }
        if (world.get_influence(actor.context.owner, actor.operations.location) > 0) {
            results->reports[0x87150719].push_back({Reason::danger});
            return false;
        }
        if (world.can_promote(actor)) {
            results->reports[0x87150719].push_back({Reason::promotion});
            return false;
        }
    }
    return actor.context.player_human && target.IsValid();
}

// Linux XP2 RVA 0x2d963a0
bool AutomateExplore::CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const {
    return false;
}

// Linux XP2 RVA 0x2d9cca0
Simulation::MovementOperations::Hash Embark::GetOperationHash() {
    return 0x1124b3d3;
}

// Linux XP2 RVA 0x2d9cc20
Simulation::MovementOperations::Id Embark::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9cc50
Embark::Embark() : MoveTo(GetOperationHash()) {}

// Linux XP2 RVA 0x2d9cbb0
std::unique_ptr<Embark> Embark::Create() {
    return std::make_unique<Embark>();
}

// Linux XP2 RVA 0x2d9cb80
bool Embark::Register(Simulation::UnitOperations::Registry& registry) {
    return registry.Register(Create());
}

// Linux XP2 RVA 0x2d9cc80
bool Embark::CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const {
    return false;
}

// Linux XP2 RVA 0x2d9cc90
void Embark::Start(Manager&, const Node&, Simulation::SkipTurn::StartData& data) const {
    data.action = true;
}

// Linux XP2 RVA 0x2d9cb30
Simulation::MovementOperations::Hash Disembark::GetOperationHash() {
    return 0x324e52e7;
}

// Linux XP2 RVA 0x2d9cab0
Simulation::MovementOperations::Id Disembark::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9cae0
Disembark::Disembark() : MoveTo(GetOperationHash()) {}

// Linux XP2 RVA 0x2d9ca40
std::unique_ptr<Disembark> Disembark::Create() {
    return std::make_unique<Disembark>();
}

// Linux XP2 RVA 0x2d9ca10
bool Disembark::Register(Simulation::UnitOperations::Registry& registry) {
    return registry.Register(Create());
}

// Linux XP2 RVA 0x2d9cb10
bool Disembark::CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const {
    return false;
}

// Linux XP2 RVA 0x2d9cb20
void Disembark::Start(Manager&, const Node&, Simulation::SkipTurn::StartData& data) const {
    data.action = true;
}

} // namespace GameCore::Unit::Operations

namespace Simulation::MovementOperations {

// Linux XP2 RVA 0x2c12c50
bool IsImmobile(const GameCore::Unit::Operations::Manager& actor) {
    return actor.unit.GetDomain() == 3 || actor.unit.immobile ||
           (!actor.unit.movement_owner && actor.context.immobile);
}

// Local adapters for the shared command-side SingleUnit reader and codec.
void UnitTarget::WriteStream(std::ostream& out) const {
    UnitCommands::Codec::WriteUnit(out, unit.target, modifiers);
}

void UnitTarget::ReadStream(std::istream& in) {
    UnitCommands::Codec::ReadUnit(in, unit.target, modifiers);
}

bool UnitTarget::Read(const UnitOperations::Arguments& args) {
    UnitCommands::Values values;
    for (auto [key, value] : args) values.scalars.emplace(key, Id(value));
    return unit.Read(values);
}

namespace {

auto unit_id(const ops::Operation& order) {
    if (!order.parameters) throw std::invalid_argument("Move To Unit requires target parameters");
    return GameCore::Unit::Operations::MoveToUnit::GetParameters(order.parameters.get())->unit.AsUnitID();
}

// The live player/roster provider is reached only for valid component IDs.
const GameCore::Unit::Operations::Manager* lookup_target(const World& world, const ops::Operation& order) {
    const auto id = unit_id(order);
    return id.IsValid() ? world.find(int(id.GetOwner()), id.GetID()) : nullptr;
}

} // namespace

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da5190
Simulation::MovementOperations::Hash MoveToUnit::GetOperationHash() {
    return 0x59047564;
}

// Linux XP2 RVA 0x2da4e80
Simulation::MovementOperations::Id MoveToUnit::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da4eb0
MoveToUnit::MoveToUnit(const Simulation::MovementOperations::World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2da4e40
std::unique_ptr<MoveToUnit> MoveToUnit::Create(const Simulation::MovementOperations::World& world) {
    return std::make_unique<MoveToUnit>(world);
}

// Linux XP2 RVA 0x2da4e10
bool MoveToUnit::Register(Simulation::UnitOperations::Registry& registry, const Simulation::MovementOperations::World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2da5100
std::shared_ptr<Simulation::SkipTurn::Parameters> MoveToUnit::MakeParameters() const {
    return std::make_shared<Simulation::MovementOperations::UnitTarget>();
}

// IsImmobile runs before the native target-null guard. Refuse that invalid read.
// Linux XP2 RVA 0x2da5040
bool MoveToUnit::CanStart(const Manager&, const Simulation::SkipTurn::Operation& order,
                          std::optional<Simulation::PlotCoord> plot, bool) const {
    if (!order.parameters || !Simulation::MovementOperations::unit_id(order).IsValid()) return false;
    const auto* target = Simulation::MovementOperations::lookup_target(world, order);
    if (!target) throw std::invalid_argument("Move To Unit mobility requires a live target");
    if (Simulation::MovementOperations::IsImmobile(*target)) return false;
    if (!plot) throw std::invalid_argument("Move To Unit requires a comparison plot");
    return target->operations.location != *plot;
}

// Linux XP2 RVA 0x2da4ee0
bool MoveToUnit::Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const {
    return false;
}

// XP2 skips the location comparison for every live target. On the null
// branch, comparing the target's location would read through address 0x100.
// Linux XP2 RVA 0x2da4ef0
bool MoveToUnit::CheckComplete(Manager&, const Node& node, Simulation::SkipTurn::ProcessingData& data) const {
    const auto* target = Simulation::MovementOperations::lookup_target(world, node);
    if (!target) throw std::invalid_argument("Move To Unit completion requires a live target");
    data.done = true;
    return false;
}

// Linux XP2 RVA 0x2da4f60
const GameCore::Map::IInstance::Plot* MoveToUnit::GetTargetPlot(const Manager&, const Node& node) const {
    const auto* target = Simulation::MovementOperations::lookup_target(world, node);
    if (!target || !target->context.has_plot) return nullptr;
    if (!target->context.map) throw std::invalid_argument("Move To Unit needs a map");
    return target->context.map->GetPlot(target->operations.location);
}

// Linux XP2 RVA 0x2da4fb0
Simulation::MovementOperations::Id MoveToUnit::CalculateTimer(const Manager& actor, const Node& node, Simulation::MovementOperations::Id base, Simulation::MovementOperations::Id steps) const {
    const auto* plot = GetTargetPlot(actor, node);
    if (plot && actor.operations.location == plot->location) return Simulation::MovementOperations::Id(Simulation::MovementOperations::Hash(base) + steps);
    return std::min(base, 2);
}

// Linux XP2 RVA 0x2da5030
bool MoveToUnit::TimerComplete(Manager& actor, const Node&, Simulation::SkipTurn::ProcessingData&) const {
    return MoveTo::ChangeSelectionCycle(actor);
}

// Linux XP2 RVA 0x2dab6b0
Simulation::MovementOperations::Hash RouteTo::GetOperationHash() {
    return 0x411ac6df;
}

// Linux XP2 RVA 0x2dab3d0
Simulation::MovementOperations::Id RouteTo::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dab400
RouteTo::RouteTo() : BaseHandler(GetOperationHash()) {}

// Linux XP2 RVA 0x2dab390
std::unique_ptr<RouteTo> RouteTo::Create() {
    return std::make_unique<RouteTo>();
}

// Linux XP2 RVA 0x2dab360
bool RouteTo::Register(Simulation::UnitOperations::Registry& registry) {
    return registry.Register(Create());
}

// Linux XP2 RVA 0x2dab620
std::shared_ptr<Simulation::SkipTurn::Parameters> RouteTo::MakeParameters() const {
    return std::make_shared<GameCore::SharedParameters::SingleLocation>();
}

// Linux XP2 RVA 0x2dab6e0
GameCore::SharedParameters::SingleLocation* RouteTo::EditParameters(Simulation::SkipTurn::Parameters* params) const {
    return dynamic_cast<GameCore::SharedParameters::SingleLocation*>(params);
}

// Linux XP2 RVA 0x2dab6f0
const GameCore::SharedParameters::SingleLocation* RouteTo::GetParameters(const Simulation::SkipTurn::Parameters* params) const {
    return dynamic_cast<const GameCore::SharedParameters::SingleLocation*>(params);
}

// Linux XP2 RVA 0x2dab580
bool RouteTo::CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const {
    return false;
}

// Linux XP2 RVA 0x2dab590
void RouteTo::Start(Manager& actor, const Node&, Simulation::SkipTurn::StartData&) const {
    if (!actor.unit.CanMove()) return;
    actor.Send({Simulation::SkipTurn::EventType::started, GetHash(), 0});
    actor.Send({Simulation::SkipTurn::EventType(0x4b28bc37)});
}

// Linux XP2 RVA 0x2dab420
bool RouteTo::Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const {
    return false;
}

// Linux XP2 RVA 0x2dab430
bool RouteTo::CheckComplete(Manager& actor, const Node& node, Simulation::SkipTurn::ProcessingData&) const {
    const auto* params = GetParameters(node.parameters.get());
    if (!params) throw std::invalid_argument("Route To requires location parameters");
    // XP2 calls operator== and discards the result, even at the destination.
    (void)(actor.operations.location == params->AsLocation());
    return false;
}

// Linux XP2 RVA 0x2dab490
bool RouteTo::TimerComplete(Manager& actor, const Node&, Simulation::SkipTurn::ProcessingData&) const {
    return MoveTo::ChangeSelectionCycle(actor);
}

// Linux XP2 RVA 0x2dab4a0
const GameCore::Map::IInstance::Plot* RouteTo::GetTargetPlot(const Manager& actor, const Node& node) const {
    if (!actor.context.map) throw std::invalid_argument("Route To requires a map");
    const auto* params = GetParameters(node.parameters.get());
    if (!params) throw std::invalid_argument("Route To requires location parameters");
    return actor.context.map->GetPlot(params->AsLocation());
}

// Linux XP2 RVA 0x2dab500
Simulation::MovementOperations::Id RouteTo::CalculateTimer(const Manager& actor, const Node& node, Simulation::MovementOperations::Id base, Simulation::MovementOperations::Id steps) const {
    const auto* plot = GetTargetPlot(actor, node);
    if (plot && actor.operations.location == plot->location) return Simulation::MovementOperations::Id(Simulation::MovementOperations::Hash(base) + steps);
    return std::min(base, 2);
}

} // namespace GameCore::Unit::Operations

namespace Simulation::MovementOperations {

// Linux XP2 RVA 0x2c28e30
bool HasMovedIntoZOC(const GameCore::Unit::Operations::Manager& actor) {
    return actor.formation && actor.formation->formation.HasMovedIntoZOC();
}

// Linux XP2 RVA 0x26af9f0
bool AreSameFormationClass(const GameCore::Rules::Players::Shared::Instance& placement, Id first, Id second) {
    const auto lookup = [&](Id type) -> const Simulation::Movement::UnitDefinition* {
        const auto row = placement.definitions.find(type);
        return row == placement.definitions.end() ? nullptr : &row->second;
    };
    return Simulation::Movement::AreSameFormationClass(lookup(first), lookup(second));
}

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db7e80
Simulation::MovementOperations::Hash SwapUnits::GetOperationHash() {
    return 0x7fa205d1;
}

// Linux XP2 RVA 0x2db7740
Simulation::MovementOperations::Id SwapUnits::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db7770
SwapUnits::SwapUnits(const Simulation::MovementOperations::World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2db7700
std::unique_ptr<SwapUnits> SwapUnits::Create(const Simulation::MovementOperations::World& world) {
    return std::make_unique<SwapUnits>(world);
}

// Linux XP2 RVA 0x2db76d0
bool SwapUnits::Register(Simulation::UnitOperations::Registry& registry, const Simulation::MovementOperations::World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2db7b30
std::shared_ptr<Simulation::SkipTurn::Parameters> SwapUnits::MakeParameters() const {
    return std::make_shared<GameCore::SharedParameters::SingleLocation>();
}

// Linux XP2 RVA 0x2db7a20
Simulation::SkipTurn::Request SwapUnits::MakeRequest(const Simulation::UnitOperations::Registry& registry, Simulation::MovementOperations::Id x, Simulation::MovementOperations::Id y, Simulation::MovementOperations::Id flags) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return {};
    Simulation::SkipTurn::Request request{{handler->GetType()}};
    request.parameters = handler->MakeParameters();
    SwapUnits::EditParameters(request.parameters.get())->SetAsLocation(x, y);
    request.parameters->modifiers = request.flags = flags;
    return request;
}

// Linux XP2 RVA 0x2db7bc0
Manager* SwapUnits::GetSwapUnit(const Manager* actor, Simulation::PlotCoord dest) const {
    if (!actor || !actor->unit.CanMove() || Simulation::MovementOperations::HasMovedIntoZOC(*actor)) return nullptr;
    const auto origin = actor->operations.location;
    if (!actor->context.map) throw std::invalid_argument("Swap Units requires a map");
    const auto& map = *actor->context.map;
    if (!map.GetPlot(dest) || GameCore::Map::IInstance::GetPlotDistance(origin, dest, map.GetGridWidth(),
            map.GetGridHeight(), map.IsWrapX(), map.IsWrapY()) != 1) return nullptr;
    if (actor->unit.HasMoved()) {
        const Simulation::SkipTurn::MoveExecution preview(*actor);
        if (!preview.TestMoveTo(dest, 4)) return nullptr;
    }
    const auto* home = map.GetPlot(origin);
    const auto& rules = world.placement(*actor);
    const auto occupants = rules.occupants(dest, actor->unit.layer);
    if (!home) return nullptr;
    for (const auto* unit : occupants) {
        if (!unit) continue;
        auto* other = world.edit(*unit);
        if (!other || other->context.owner != actor->context.owner ||
            !Simulation::MovementOperations::AreSameFormationClass(rules, other->unit.type, actor->unit.type) ||
            !other->unit.CanMove() || Simulation::MovementOperations::HasMovedIntoZOC(*other)) continue;
        const auto remaining = other->unit.GetMovesRemaining();
        const auto cost = rules.plot(home->location).GetMovementCost(world.city_cost);
        if (remaining < Simulation::MovementOperations::Id(Simulation::MovementOperations::Hash(cost) << 8) && other->unit.HasMoved()) continue;
        // Both mutable checks populate the respective formation caches.
        if (Simulation::SkipTurn::MoveExecution(*actor).TestMoveTo(dest, 4) &&
            Simulation::SkipTurn::MoveExecution(*other).TestMoveTo(origin, 4)) return other;
    }
    return nullptr;
}

} // namespace GameCore::Unit::Operations

namespace Simulation::MovementOperations {

namespace {

PlotCoord destination(const ops::Operation& order) {
    return order.parameters
        ? GameCore::Unit::Operations::SwapUnits::GetParameters(order.parameters.get())->AsLocation()
        : PlotCoord{-9999, -9999};
}

} // namespace

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db77a0
bool SwapUnits::CanStart(const Manager& actor, const Simulation::SkipTurn::Operation& order,
                         std::optional<Simulation::PlotCoord>, bool) const {
    return GetSwapUnit(&actor, Simulation::MovementOperations::destination(order)) != nullptr;
}

// Linux XP2 RVA 0x2db7800
void SwapUnits::Start(Manager& actor, const Node& node, Simulation::SkipTurn::StartData& data) const {
    data.remove = true;
    const auto dest = Simulation::MovementOperations::destination(node);
    auto* other = GetSwapUnit(&actor, dest);
    if (!other) return;
    const auto parameters = node.parameters;
    std::vector<Manager*> members;
    (void)actor.formation->GetUnits(members);
    for (auto* member : members) {
        if (&member->unit == &actor.unit) continue;
        member->Clear();
        member->SetActivityType(Simulation::SkipTurn::awake);
    }
    const auto origin = actor.operations.location;
    // The second attempt runs even if the first failed. Read modifiers again
    // after the first placement and queue callbacks, as in the native handler.
    Simulation::SkipTurn::MoveExecution(actor).MoveTo(dest, parameters->GetModifiers() | 4);
    (void)other->formation->GetUnits(members);
    for (auto* member : members) {
        member->Clear();
        member->SetActivityType(Simulation::SkipTurn::awake);
    }
    Simulation::SkipTurn::MoveExecution(*other).MoveTo(origin, parameters->GetModifiers());
}

// Linux XP2 RVA 0x2dba3f0
Simulation::MovementOperations::Hash WaitFor::GetOperationHash() {
    return 0xcbb2f941;
}

// Linux XP2 RVA 0x2dba110
Simulation::MovementOperations::Id WaitFor::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dba140
WaitFor::WaitFor(const Simulation::MovementOperations::World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2dba0d0
std::unique_ptr<WaitFor> WaitFor::Create(const Simulation::MovementOperations::World& world) {
    return std::make_unique<WaitFor>(world);
}

// Linux XP2 RVA 0x2dba0a0
bool WaitFor::Register(Simulation::UnitOperations::Registry& registry, const Simulation::MovementOperations::World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dba360
std::shared_ptr<Simulation::SkipTurn::Parameters> WaitFor::MakeParameters() const {
    return std::make_shared<Simulation::MovementOperations::UnitTarget>();
}

// Linux XP2 RVA 0x2dba4d0
Simulation::MovementOperations::UnitTarget* WaitFor::EditParameters(Simulation::SkipTurn::Parameters* params) const {
    return dynamic_cast<Simulation::MovementOperations::UnitTarget*>(params);
}

// Linux XP2 RVA 0x2dba4e0
const Simulation::MovementOperations::UnitTarget* WaitFor::GetParameters(const Simulation::SkipTurn::Parameters* params) const {
    return dynamic_cast<const Simulation::MovementOperations::UnitTarget*>(params);
}

// Linux XP2 RVA 0x2dba4c0
bool WaitFor::CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const {
    return true;
}

// Linux XP2 RVA 0x2dba170
bool WaitFor::CheckComplete(Manager& actor, const Node& node, Simulation::SkipTurn::ProcessingData& data) const {
    const auto* params = GetParameters(node.parameters.get());
    if (!params) throw std::invalid_argument("Wait For requires unit parameters");
    const auto id = params->unit.AsUnitID();
    const auto* target = id.IsValid() ? world.find(int(id.GetOwner()), id.GetID()) : nullptr;
    if (target && target->operations.IsBusy()) actor.SetTimer(1);
    else data.done = true;
    return false;
}

// Linux XP2 RVA 0x2dba1f0
void WaitFor::Insert(Manager& actor, const Manager& target) {
    const auto* registry = actor.context.registry;
    if (!registry) return;
    const auto* handler = dynamic_cast<const WaitFor*>(registry->GetHandlerFromHash(GetOperationHash()));
    if (!handler) return;
    Node node;
    node.runtime_id = handler->GetType();
    node.parameters = handler->MakeParameters();
    handler->EditParameters(node.parameters.get())->unit.SetAsUnitID(
        {GameCore::PlayerTypes(target.context.owner), target.context.unit_id, GameCore::Player::ComponentID::UNIT});
    node.flags = 0;
    actor.GetPushNodeDefaults(node);
    Simulation::SkipTurn::NodeQueue::PushFront(actor.GetQueue(), node);
    actor.Send({Simulation::SkipTurn::EventType::inserted, 0, node.runtime_id});
}

// Linux XP2 RVA 0x2da51c0
Simulation::MovementOperations::UnitTarget* MoveToUnit::EditParameters(Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<Simulation::MovementOperations::UnitTarget*>(parameters);
}

// Linux XP2 RVA 0x2da51d0
const Simulation::MovementOperations::UnitTarget* MoveToUnit::GetParameters(const Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<const Simulation::MovementOperations::UnitTarget*>(parameters);
}

// Linux XP2 RVA 0x2db7eb0
GameCore::SharedParameters::SingleLocation* SwapUnits::EditParameters(Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<GameCore::SharedParameters::SingleLocation*>(parameters);
}

// Linux XP2 RVA 0x2db7ec0
const GameCore::SharedParameters::SingleLocation* SwapUnits::GetParameters(const Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<const GameCore::SharedParameters::SingleLocation*>(parameters);
}

// Linux XP2 RVA 0x2d96450
AutomateExplore::~AutomateExplore() = default;

// Linux XP2 RVA 0x2d9cb40
Disembark::~Disembark() = default;

// Linux XP2 RVA 0x2d9ccb0
Embark::~Embark() = default;

// Linux XP2 RVA 0x2da51a0
MoveToUnit::~MoveToUnit() = default;

// Linux XP2 RVA 0x2dab6c0
RouteTo::~RouteTo() = default;

// Linux XP2 RVA 0x2db7e90
SwapUnits::~SwapUnits() = default;

// Linux XP2 RVA 0x2dba4a0
WaitFor::~WaitFor() = default;

} // namespace GameCore::Unit::Operations
