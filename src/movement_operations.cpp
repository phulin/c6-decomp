#include "c6/unit_operations.hpp"
#include "c6/movement_operations.hpp"

#include "c6/fortify.hpp"
#include "c6/plot_yield.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::skip_turn {

// Linux XP2 RVA 0x2d9c430
std::int32_t Parameters::GetModifiers() const {
    return modifiers;
}

// Linux XP2 RVA 0x2da4960
bool MoveTo::ChangeSelectionCycle(Manager&) {
    return false;
}

} // namespace c6::skip_turn

namespace c6::unit_operations {

// Linux XP2 RVA 0x2705c50
PlotCoord SingleLocation::AsLocation() const {
    return target;
}

// Linux XP2 RVA 0x2d9c9c0
void SingleLocation::SetAsLocation(Id x, Id y) {
    target = {x, y};
}

} // namespace c6::unit_operations

namespace c6::movement_operations {

// Linux XP2 RVA 0x2d95da0
bool AutomateExplore::Register(Registry& registry, const Exploration& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2d95dd0
std::unique_ptr<AutomateExplore> AutomateExplore::Create(const Exploration& world) {
    return std::make_unique<AutomateExplore>(world);
}

// Linux XP2 RVA 0x2d95e10
Id AutomateExplore::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d95e40
AutomateExplore::AutomateExplore(const Exploration& world) : PreviewHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2d96440
Hash AutomateExplore::GetOperationHash() {
    return 0x9c0b44c6;
}

// Linux XP2 RVA 0x2d963b0
std::shared_ptr<ops::Parameters> AutomateExplore::MakeParameters() const {
    return std::make_shared<unit_operations::SingleLocation>();
}

// Linux XP2 RVA 0x2d96470
unit_operations::SingleLocation* AutomateExplore::EditParameters(ops::Parameters* params) const {
    return dynamic_cast<unit_operations::SingleLocation*>(params);
}

// Linux XP2 RVA 0x2d96480
const unit_operations::SingleLocation* AutomateExplore::GetParameters(const ops::Parameters* params) const {
    return dynamic_cast<const unit_operations::SingleLocation*>(params);
}

// Linux XP2 RVA 0x2d95e70
bool AutomateExplore::Update(ops::Manager& actor, const ops::Node&, ops::ProcessingData& data) const {
    std::vector<PlotCoord> points;
    points.reserve(actor.unit.GetMovesRemaining() >> 8);
    const auto owner = actor.context.owner;
    bool first = true;
    while (!actor.operations.IsDelayedDeath() && actor.unit.CanMove() &&
           world.get_influence(owner, actor.operations.location) == 0 && !world.can_promote(actor)) {
        if (!actor.formation) throw std::invalid_argument("exploration requires a formation");
        if (formation_commands::GetUnitCount(actor.formation->formation) != 1) break;
        constexpr Hash flags = 0x1042;
        const auto target = world.find_exploration_point(actor, flags, points, first);
        if (!target.IsValid()) {
            if (!first) actor.moves->player.FinishUnitMoves(actor.context.unit_id, actor.moves->reports);
            break;
        }
        const auto origin = actor.operations.location;
        if (actor.formation->formation.HasMovedIntoZOC()) break;
        ops::MoveExecution movement(actor);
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
bool AutomateExplore::CanStart(const ops::Manager& actor, const ops::Operation&,
                               std::optional<PlotCoord>, bool visible_only,
                               unit_operations::Results* results) const {
    const auto& unit = actor.unit;
    if (unit.formation_class != 0 && unit.formation_class != 3) return false;
    if (unit.GetDomain() != 2 && unit.GetDomain() != 0) return false;
    if (visible_only) return actor.context.player_human;

    std::vector<PlotCoord> points;
    points.reserve(unit.GetMovesRemaining() >> 8);
    const auto target = world.find_exploration_point(actor, 0x42, points, true);
    // Activation passes a null result map, skipping all four diagnostic checks.
    if (results) {
        using Reason = unit_operations::Results::Report::Reason;
        if (!world.plots) throw std::invalid_argument("exploration preview requires plot rules");
        const auto& plots = *world.plots;
        if (const auto* location = plots.map.GetPlot(target)) {
            const auto& plot = plots.plots.at(location->index);
            if (plot.IsGoodyHut(plots.defs)) {
                results->reports[0x87150719].push_back({Reason::goody_hut, plot.GetImprovementType()});
                return false;
            }
        }
        if (actor.formation && formation_commands::GetUnitCount(actor.formation->formation) >= 2) {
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
bool AutomateExplore::CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const {
    return false;
}

// Linux XP2 RVA 0x2d9cca0
Hash Embark::GetOperationHash() {
    return 0x1124b3d3;
}

// Linux XP2 RVA 0x2d9cc20
Id Embark::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9cc50
Embark::Embark() : MoveTo(GetOperationHash()) {}

// Linux XP2 RVA 0x2d9cbb0
std::unique_ptr<Embark> Embark::Create() {
    return std::make_unique<Embark>();
}

// Linux XP2 RVA 0x2d9cb80
bool Embark::Register(Registry& registry) {
    return registry.Register(Create());
}

// Linux XP2 RVA 0x2d9cc80
bool Embark::CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const {
    return false;
}

// Linux XP2 RVA 0x2d9cc90
void Embark::Start(ops::Manager&, const ops::Node&, ops::StartData& data) const {
    data.action = true;
}

// Linux XP2 RVA 0x2d9cb30
Hash Disembark::GetOperationHash() {
    return 0x324e52e7;
}

// Linux XP2 RVA 0x2d9cab0
Id Disembark::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9cae0
Disembark::Disembark() : MoveTo(GetOperationHash()) {}

// Linux XP2 RVA 0x2d9ca40
std::unique_ptr<Disembark> Disembark::Create() {
    return std::make_unique<Disembark>();
}

// Linux XP2 RVA 0x2d9ca10
bool Disembark::Register(Registry& registry) {
    return registry.Register(Create());
}

// Linux XP2 RVA 0x2d9cb10
bool Disembark::CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const {
    return false;
}

// Linux XP2 RVA 0x2d9cb20
void Disembark::Start(ops::Manager&, const ops::Node&, ops::StartData& data) const {
    data.action = true;
}

// Linux XP2 RVA 0x2c12c50
bool IsImmobile(const ops::Manager& actor) {
    return actor.unit.domain == 3 || actor.unit.immobile || actor.context.immobile;
}

// Local adapters for the shared command-side SingleUnit reader and codec.
void UnitTarget::WriteStream(std::ostream& out) const {
    unit_commands::Codec::WriteUnit(out, unit.target, modifiers);
}

void UnitTarget::ReadStream(std::istream& in) {
    unit_commands::Codec::ReadUnit(in, unit.target, modifiers);
}

bool UnitTarget::Read(const unit_operations::Arguments& args) {
    unit_commands::Values values;
    for (auto [key, value] : args) values.scalars.emplace(key, Id(value));
    return unit.Read(values);
}

namespace {

auto unit_id(const ops::Operation& order) {
    if (!order.parameters) throw std::invalid_argument("Move To Unit requires target parameters");
    return MoveToUnit::GetParameters(order.parameters.get())->unit.AsUnitID();
}

// The live player/roster provider is reached only for valid component IDs.
const ops::Manager* lookup_target(const World& world, const ops::Operation& order) {
    const auto id = unit_id(order);
    return id.IsValid() ? world.find(id.owner, id.id) : nullptr;
}

} // namespace

// Linux XP2 RVA 0x2da5190
Hash MoveToUnit::GetOperationHash() {
    return 0x59047564;
}

// Linux XP2 RVA 0x2da4e80
Id MoveToUnit::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da4eb0
MoveToUnit::MoveToUnit(const World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2da4e40
std::unique_ptr<MoveToUnit> MoveToUnit::Create(const World& world) {
    return std::make_unique<MoveToUnit>(world);
}

// Linux XP2 RVA 0x2da4e10
bool MoveToUnit::Register(Registry& registry, const World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2da5100
std::shared_ptr<ops::Parameters> MoveToUnit::MakeParameters() const {
    return std::make_shared<UnitTarget>();
}

// IsImmobile runs before the native target-null guard. Refuse that invalid read.
// Linux XP2 RVA 0x2da5040
bool MoveToUnit::CanStart(const ops::Manager&, const ops::Operation& order,
                          std::optional<PlotCoord> plot, bool) const {
    if (!order.parameters || !unit_id(order).IsValid()) return false;
    const auto* target = lookup_target(world, order);
    if (!target) throw std::invalid_argument("Move To Unit mobility requires a live target");
    if (IsImmobile(*target)) return false;
    if (!plot) throw std::invalid_argument("Move To Unit requires a comparison plot");
    return target->operations.location != *plot;
}

// Linux XP2 RVA 0x2da4ee0
bool MoveToUnit::Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const {
    return false;
}

// XP2 skips the location comparison for every live target. On the null
// branch, comparing the target's location would read through address 0x100.
// Linux XP2 RVA 0x2da4ef0
bool MoveToUnit::CheckComplete(ops::Manager&, const ops::Node& node, ops::ProcessingData& data) const {
    const auto* target = lookup_target(world, node);
    if (!target) throw std::invalid_argument("Move To Unit completion requires a live target");
    data.done = true;
    return false;
}

// Linux XP2 RVA 0x2da4f60
const Map::Plot* MoveToUnit::GetTargetPlot(const ops::Manager&, const ops::Node& node) const {
    const auto* target = lookup_target(world, node);
    if (!target || !target->context.has_plot) return nullptr;
    if (!target->context.map) throw std::invalid_argument("Move To Unit needs a map");
    return target->context.map->GetPlot(target->operations.location);
}

// Linux XP2 RVA 0x2da4fb0
Id MoveToUnit::CalculateTimer(const ops::Manager& actor, const ops::Node& node, Id base, Id steps) const {
    const auto* plot = GetTargetPlot(actor, node);
    if (plot && actor.operations.location == plot->location) return Id(Hash(base) + steps);
    return std::min(base, 2);
}

// Linux XP2 RVA 0x2da5030
bool MoveToUnit::TimerComplete(ops::Manager& actor, const ops::Node&, ops::ProcessingData&) const {
    return ops::MoveTo::ChangeSelectionCycle(actor);
}

// Linux XP2 RVA 0x2dab6b0
Hash RouteTo::GetOperationHash() {
    return 0x411ac6df;
}

// Linux XP2 RVA 0x2dab3d0
Id RouteTo::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dab400
RouteTo::RouteTo() : BaseHandler(GetOperationHash()) {}

// Linux XP2 RVA 0x2dab390
std::unique_ptr<RouteTo> RouteTo::Create() {
    return std::make_unique<RouteTo>();
}

// Linux XP2 RVA 0x2dab360
bool RouteTo::Register(Registry& registry) {
    return registry.Register(Create());
}

// Linux XP2 RVA 0x2dab620
std::shared_ptr<ops::Parameters> RouteTo::MakeParameters() const {
    return std::make_shared<unit_operations::SingleLocation>();
}

// Linux XP2 RVA 0x2dab6e0
unit_operations::SingleLocation* RouteTo::EditParameters(ops::Parameters* params) const {
    return dynamic_cast<unit_operations::SingleLocation*>(params);
}

// Linux XP2 RVA 0x2dab6f0
const unit_operations::SingleLocation* RouteTo::GetParameters(const ops::Parameters* params) const {
    return dynamic_cast<const unit_operations::SingleLocation*>(params);
}

// Linux XP2 RVA 0x2dab580
bool RouteTo::CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const {
    return false;
}

// Linux XP2 RVA 0x2dab590
void RouteTo::Start(ops::Manager& actor, const ops::Node&, ops::StartData&) const {
    if (!actor.unit.CanMove()) return;
    actor.Send({ops::EventType::started, GetHash(), 0});
    actor.Send({ops::EventType(0x4b28bc37)});
}

// Linux XP2 RVA 0x2dab420
bool RouteTo::Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const {
    return false;
}

// Linux XP2 RVA 0x2dab430
bool RouteTo::CheckComplete(ops::Manager& actor, const ops::Node& node, ops::ProcessingData&) const {
    const auto* params = GetParameters(node.parameters.get());
    if (!params) throw std::invalid_argument("Route To requires location parameters");
    // XP2 calls operator== and discards the result, even at the destination.
    (void)(actor.operations.location == params->AsLocation());
    return false;
}

// Linux XP2 RVA 0x2dab490
bool RouteTo::TimerComplete(ops::Manager& actor, const ops::Node&, ops::ProcessingData&) const {
    return ops::MoveTo::ChangeSelectionCycle(actor);
}

// Linux XP2 RVA 0x2dab4a0
const Map::Plot* RouteTo::GetTargetPlot(const ops::Manager& actor, const ops::Node& node) const {
    if (!actor.context.map) throw std::invalid_argument("Route To requires a map");
    const auto* params = GetParameters(node.parameters.get());
    if (!params) throw std::invalid_argument("Route To requires location parameters");
    return actor.context.map->GetPlot(params->AsLocation());
}

// Linux XP2 RVA 0x2dab500
Id RouteTo::CalculateTimer(const ops::Manager& actor, const ops::Node& node, Id base, Id steps) const {
    const auto* plot = GetTargetPlot(actor, node);
    if (plot && actor.operations.location == plot->location) return Id(Hash(base) + steps);
    return std::min(base, 2);
}

// Linux XP2 RVA 0x2c28e30
bool HasMovedIntoZOC(const ops::Manager& actor) {
    return actor.formation && actor.formation->formation.HasMovedIntoZOC();
}

// Linux XP2 RVA 0x26af9f0
bool AreSameFormationClass(const movement::Placement& placement, Id first, Id second) {
    const auto lookup = [&](Id type) -> const movement::UnitDefinition* {
        const auto row = placement.definitions.find(type);
        return row == placement.definitions.end() ? nullptr : &row->second;
    };
    return movement::AreSameFormationClass(lookup(first), lookup(second));
}

// Linux XP2 RVA 0x2db7e80
Hash SwapUnits::GetOperationHash() {
    return 0x7fa205d1;
}

// Linux XP2 RVA 0x2db7740
Id SwapUnits::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db7770
SwapUnits::SwapUnits(const World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2db7700
std::unique_ptr<SwapUnits> SwapUnits::Create(const World& world) {
    return std::make_unique<SwapUnits>(world);
}

// Linux XP2 RVA 0x2db76d0
bool SwapUnits::Register(Registry& registry, const World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2db7b30
std::shared_ptr<ops::Parameters> SwapUnits::MakeParameters() const {
    return std::make_shared<unit_operations::SingleLocation>();
}

// Linux XP2 RVA 0x2db7a20
ops::Request SwapUnits::MakeRequest(const Registry& registry, Id x, Id y, Id flags) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return {};
    ops::Request request{{handler->GetType()}};
    request.parameters = handler->MakeParameters();
    SwapUnits::EditParameters(request.parameters.get())->SetAsLocation(x, y);
    request.parameters->modifiers = request.flags = flags;
    return request;
}

// Linux XP2 RVA 0x2db7bc0
ops::Manager* SwapUnits::GetSwapUnit(const ops::Manager* actor, PlotCoord dest) const {
    if (!actor || !actor->unit.CanMove() || HasMovedIntoZOC(*actor)) return nullptr;
    const auto origin = actor->operations.location;
    if (!actor->context.map) throw std::invalid_argument("Swap Units requires a map");
    const auto& map = *actor->context.map;
    if (!map.GetPlot(dest) || Map::GetPlotDistance(origin, dest, map.GetGridWidth(),
            map.GetGridHeight(), map.IsWrapX(), map.IsWrapY()) != 1) return nullptr;
    if (actor->unit.HasMoved()) {
        const ops::MoveExecution preview(*actor);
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
            !AreSameFormationClass(rules, other->unit.type, actor->unit.type) ||
            !other->unit.CanMove() || HasMovedIntoZOC(*other)) continue;
        const auto remaining = other->unit.GetMovesRemaining();
        const auto cost = rules.plot(home->location).GetMovementCost(world.city_cost);
        if (remaining < Id(Hash(cost) << 8) && other->unit.HasMoved()) continue;
        // Both mutable checks populate the respective formation caches.
        if (ops::MoveExecution(*actor).TestMoveTo(dest, 4) &&
            ops::MoveExecution(*other).TestMoveTo(origin, 4)) return other;
    }
    return nullptr;
}

namespace {

PlotCoord destination(const ops::Operation& order) {
    return order.parameters
        ? SwapUnits::GetParameters(order.parameters.get())->AsLocation()
        : PlotCoord{-9999, -9999};
}

} // namespace

// Linux XP2 RVA 0x2db77a0
bool SwapUnits::CanStart(const ops::Manager& actor, const ops::Operation& order,
                         std::optional<PlotCoord>, bool) const {
    return GetSwapUnit(&actor, destination(order)) != nullptr;
}

// Linux XP2 RVA 0x2db7800
void SwapUnits::Start(ops::Manager& actor, const ops::Node& node, ops::StartData& data) const {
    data.remove = true;
    const auto dest = destination(node);
    auto* other = GetSwapUnit(&actor, dest);
    if (!other) return;
    const auto parameters = node.parameters;
    std::vector<ops::Manager*> members;
    (void)actor.formation->GetUnits(members);
    for (auto* member : members) {
        if (&member->unit == &actor.unit) continue;
        member->Clear();
        member->SetActivityType(ops::awake);
    }
    const auto origin = actor.operations.location;
    // The second attempt runs even if the first failed. Read modifiers again
    // after the first placement and queue callbacks, as in the native handler.
    ops::MoveExecution(actor).MoveTo(dest, parameters->GetModifiers() | 4);
    (void)other->formation->GetUnits(members);
    for (auto* member : members) {
        member->Clear();
        member->SetActivityType(ops::awake);
    }
    ops::MoveExecution(*other).MoveTo(origin, parameters->GetModifiers());
}

// Linux XP2 RVA 0x2dba3f0
Hash WaitFor::GetOperationHash() {
    return 0xcbb2f941;
}

// Linux XP2 RVA 0x2dba110
Id WaitFor::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dba140
WaitFor::WaitFor(const World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2dba0d0
std::unique_ptr<WaitFor> WaitFor::Create(const World& world) {
    return std::make_unique<WaitFor>(world);
}

// Linux XP2 RVA 0x2dba0a0
bool WaitFor::Register(Registry& registry, const World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dba360
std::shared_ptr<ops::Parameters> WaitFor::MakeParameters() const {
    return std::make_shared<UnitTarget>();
}

// Linux XP2 RVA 0x2dba4d0
UnitTarget* WaitFor::EditParameters(ops::Parameters* params) const {
    return dynamic_cast<UnitTarget*>(params);
}

// Linux XP2 RVA 0x2dba4e0
const UnitTarget* WaitFor::GetParameters(const ops::Parameters* params) const {
    return dynamic_cast<const UnitTarget*>(params);
}

// Linux XP2 RVA 0x2dba4c0
bool WaitFor::CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const {
    return true;
}

// Linux XP2 RVA 0x2dba170
bool WaitFor::CheckComplete(ops::Manager& actor, const ops::Node& node, ops::ProcessingData& data) const {
    const auto* params = GetParameters(node.parameters.get());
    if (!params) throw std::invalid_argument("Wait For requires unit parameters");
    const auto id = params->unit.AsUnitID();
    const auto* target = id.IsValid() ? world.find(id.owner, id.id) : nullptr;
    if (target && target->operations.IsBusy()) actor.SetTimer(1);
    else data.done = true;
    return false;
}

// Linux XP2 RVA 0x2dba1f0
void WaitFor::Insert(ops::Manager& actor, const ops::Manager& target) {
    const auto* registry = actor.context.registry;
    if (!registry) return;
    const auto* handler = dynamic_cast<const WaitFor*>(registry->GetHandlerFromHash(GetOperationHash()));
    if (!handler) return;
    ops::Node node;
    node.runtime_id = handler->GetType();
    node.parameters = handler->MakeParameters();
    handler->EditParameters(node.parameters.get())->unit.SetAsUnitID(
        {static_cast<std::int16_t>(target.context.owner), 1, target.context.unit_id});
    node.flags = 0;
    actor.GetPushNodeDefaults(node);
    ops::node_queue::PushFront(actor.GetQueue(), node);
    actor.Send({ops::EventType::inserted, 0, node.runtime_id});
}

} // namespace c6::movement_operations

namespace c6 {

// Linux XP2 RVA 0x2da51c0
movement_operations::UnitTarget* movement_operations::MoveToUnit::EditParameters(skip_turn::Parameters* parameters) {
    return static_cast<movement_operations::UnitTarget*>(parameters);
}

// Linux XP2 RVA 0x2da51d0
const movement_operations::UnitTarget* movement_operations::MoveToUnit::GetParameters(const skip_turn::Parameters* parameters) {
    return static_cast<const movement_operations::UnitTarget*>(parameters);
}

// Linux XP2 RVA 0x2db7eb0
unit_operations::SingleLocation* movement_operations::SwapUnits::EditParameters(skip_turn::Parameters* parameters) {
    return static_cast<unit_operations::SingleLocation*>(parameters);
}

// Linux XP2 RVA 0x2db7ec0
const unit_operations::SingleLocation* movement_operations::SwapUnits::GetParameters(const skip_turn::Parameters* parameters) {
    return static_cast<const unit_operations::SingleLocation*>(parameters);
}

}  // namespace c6

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::AutomateExplore
// XP2 pending 0x2d96450
c6::movement_operations::AutomateExplore::~AutomateExplore() {
    /* XP2 assembly
    0x2d96450: push   rbx
    0x2d96451: mov    rbx,rdi
    0x2d96454: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d96459: mov    rdi,rbx
    0x2d9645c: pop    rbx
    0x2d9645d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d96450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Disembark
// XP2 pending 0x2d9cb40
c6::movement_operations::Disembark::~Disembark() {
    /* XP2 assembly
    0x2d9cb40: push   rbx
    0x2d9cb41: mov    rbx,rdi
    0x2d9cb44: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9cb49: mov    rdi,rbx
    0x2d9cb4c: pop    rbx
    0x2d9cb4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d9cb40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Embark
// XP2 pending 0x2d9ccb0
c6::movement_operations::Embark::~Embark() {
    /* XP2 assembly
    0x2d9ccb0: push   rbx
    0x2d9ccb1: mov    rbx,rdi
    0x2d9ccb4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9ccb9: mov    rdi,rbx
    0x2d9ccbc: pop    rbx
    0x2d9ccbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d9ccb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::MoveToUnit
// XP2 pending 0x2da51a0
c6::movement_operations::MoveToUnit::~MoveToUnit() {
    /* XP2 assembly
    0x2da51a0: push   rbx
    0x2da51a1: mov    rbx,rdi
    0x2da51a4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2da51a9: mov    rdi,rbx
    0x2da51ac: pop    rbx
    0x2da51ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2da51a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::RouteTo
// XP2 pending 0x2dab6c0
c6::movement_operations::RouteTo::~RouteTo() {
    /* XP2 assembly
    0x2dab6c0: push   rbx
    0x2dab6c1: mov    rbx,rdi
    0x2dab6c4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dab6c9: mov    rdi,rbx
    0x2dab6cc: pop    rbx
    0x2dab6cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dab6c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SwapUnits
// XP2 pending 0x2db7e90
c6::movement_operations::SwapUnits::~SwapUnits() {
    /* XP2 assembly
    0x2db7e90: push   rbx
    0x2db7e91: mov    rbx,rdi
    0x2db7e94: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db7e99: mov    rdi,rbx
    0x2db7e9c: pop    rbx
    0x2db7e9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2db7e90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::WaitFor
// XP2 pending 0x2dba4a0
c6::movement_operations::WaitFor::~WaitFor() {
    /* XP2 assembly
    0x2dba4a0: push   rbx
    0x2dba4a1: mov    rbx,rdi
    0x2dba4a4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dba4a9: mov    rdi,rbx
    0x2dba4ac: pop    rbx
    0x2dba4ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dba4a0";
}
#endif // XP2 scaffold
