#include "c6/skip_turn.hpp"

#include "c6/fortify.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::skip_turn {

// Linux XP2 RVA 0x293d8e0
void PathCache::ClearPathCache() {
    path.clear();
    location = {-9999, -9999};
}

// Linux XP2 RVA 0x2da30b0
Node::Node() = default;

// Linux XP2 RVA 0x2da30a0
StartData::StartData() : remove(false), action(false) {}

// Linux XP2 RVA 0x2c2c2c0
std::int32_t Operations::GetOperationTimer() const {
    return timer;
}

// Linux XP2 RVA 0x2c2c4b0
std::int32_t Operations::GetAutomateType() const {
    return automation;
}

// Linux XP2 RVA 0x2c43a70
bool Operations::GetNeedsMovementCompletion() const {
    return needs_movement_completion;
}

// Linux XP2 RVA 0x2c439b0
void Operations::SetNeedsMovementCompletion(bool value) {
    needs_movement_completion = value;
}

// Linux XP2 RVA 0x2004610
bool Operations::IsDelayedDeath() const {
    return delayed_death;
}

// Linux XP2 RVA 0x2c27360
bool Operations::IsBusy() const {
    return GetOperationTimer() > 0;
}

// Linux XP2 RVA 0x294aee0
bool Operations::IsAutomated() const {
    return automation != -1;
}

// Linux XP2 RVA 0x2da30d0
void FormationState::SetEvaluatingOperation(bool value) {
    evaluating = value;
}

// Linux XP2 RVA 0x2c438f0
void FormationState::CompleteMovement() {
    const auto count = formation.members.size();
    for (std::size_t i = 0; i < count; ++i) {
        if (auto* member = find(formation.members.at(i))) {
            member->CompleteMovement();
        }
    }
}

// Linux XP2 RVA 0x2c42ab0
void Manager::CompleteMovement() {
    if (operations.GetNeedsMovementCompletion()) {
        operations.SetNeedsMovementCompletion(false);
        Send({EventType::movement_completed, 0, {}, {}, operations.location});
    }
}

// Linux XP2 RVA 0x2d956c0
bool BaseHandler::CheckInsert(Manager&, Request&) const {
    return true;
}

// Linux XP2 RVA 0x2d95660
bool BaseHandler::CanBeInterrupted() const {
    return true;
}

// Linux XP2 RVA 0x2d95690
void BaseHandler::Start(Manager&, const Node&, StartData&) const {}

// Linux XP2 RVA 0x2d96890
bool BaseHandler::Update(Manager&, const Node&, ProcessingData&) const {
    return false;
}

// Linux XP2 RVA 0x2d95670
bool BaseHandler::CheckComplete(Manager&, const Node&, ProcessingData& data) const {
    data.done = true;
    return false;
}

// Linux XP2 RVA 0x2d956a0
bool BaseHandler::TimerComplete(Manager&, const Node&, ProcessingData&) const {
    return false;
}

// Linux XP2 RVA 0x2d956b0
std::int32_t BaseHandler::CalculateTimer(const Manager&, const Node&, std::int32_t base,
                                         std::int32_t) const {
    return base;
}

// Linux XP2 RVA 0x2d964c0
bool BaseHandler::Deactivate(Manager& manager, const Node&) const {
    manager.Send({EventType::deactivated, 0, static_cast<std::int32_t>(hash),
                  manager.IsReadyToSelect()});
    return false;
}

// Linux XP2 RVA 0x2daca50
std::uint32_t SkipTurn::GetOperationHash() {
    return skip_hash;
}

// Linux XP2 RVA 0x2dac950
bool SkipTurn::CanStart(const Manager& manager, const Operation&, std::optional<PlotCoord>,
                        bool) const {
    const auto& unit = manager.unit;
    const auto& context = manager.context;
    const auto& operations = manager.operations;
    if (context.unit_human) {
        if (operations.fortify_turns > 0 || unit.activity == hold || unit.activity == sleep) {
            return false;
        }
        if (context.friendly_count > context.plot_unit_limit) {
            return false;
        }
    }
    return unit.activity != intercept && operations.espionage_operation == -1;
}

// Linux XP2 RVA 0x2dac8e0
void SkipTurn::Start(Manager& manager, const Node&, StartData& data) const {
    manager.Send({EventType::started, hash, 0});
    manager.SetActivityType(hold);
    data.remove = true;
}

// Linux XP2 RVA 0x2da4dc0
std::uint32_t MoveTo::GetOperationHash() {
    return move_to_hash;
}

// Linux XP2 RVA 0x2da4b70
Request MoveTo::MakeRequest(const Context& context, std::int32_t x, std::int32_t y,
                            std::int32_t flags) {
    if (context.move_to_id < 0) {
        return {};
    }
    return {{context.move_to_id, -1, std::make_shared<Parameters>(PlotCoord{x, y}, flags), flags}};
}

// Linux XP2 RVA 0x2da4970
const Map::Plot* MoveTo::GetTargetPlot(const Manager& manager, const Node& node) const {
    if (!manager.context.map || !node.parameters) {
        throw std::invalid_argument("Move To requires a map and target parameters");
    }
    return manager.context.map->GetPlot(node.parameters->target);
}

// Linux XP2 RVA 0x2da4a50
bool MoveTo::CanStart(const Manager& manager, const Operation& request,
                      std::optional<PlotCoord> plot, bool visible_only) const {
    const auto& context = manager.context;
    if (!plot || (context.immobile && manager.unit.domain != 1)) {
        return false;
    }
    if (context.spy || context.makes_trade_routes || manager.unit.domain == 1) {
        return false;
    }
    return visible_only || *plot != (request.parameters ? request.parameters->target
                                                        : PlotCoord{-9999, -9999});
}

// Linux XP2 RVA 0x2da4310
void MoveTo::Start(Manager& manager, const Node& node, StartData&) const {
    const auto* target = GetTargetPlot(manager, node);
    if (target && !manager.context.visible_to_owner(*target)) {
        node.parameters->modifiers &= ~0x10;
    }
}

// Partial. Move To's path execution is supplied by the caller.
// Linux XP2 RVA 0x2da4380
bool MoveTo::Update(Manager& manager, const Node& node, ProcessingData& data) const {
    if (!manager.update_move) {
        throw std::invalid_argument("Move To requires an Update callback");
    }
    return manager.update_move(manager.unit, node, data);
}

// Linux XP2 RVA 0x2da48f0
bool MoveTo::CheckComplete(Manager& manager, const Node& node, ProcessingData& data) const {
    if (!node.parameters) {
        throw std::invalid_argument("Move To requires target parameters");
    }
    if (manager.operations.location == node.parameters->target) {
        data.done = true;
    }
    return false;
}

// Linux XP2 RVA 0x2da4950
bool MoveTo::TimerComplete(Manager&, const Node&, ProcessingData&) const {
    return false;
}

// Linux XP2 RVA 0x2da49d0
std::int32_t MoveTo::CalculateTimer(const Manager& manager, const Node& node,
                                   std::int32_t base, std::int32_t steps) const {
    const auto* target = GetTargetPlot(manager, node);
    if (target && manager.operations.location == target->location) {
        return static_cast<std::int32_t>(static_cast<std::uint32_t>(base) + steps);
    }
    return std::min(base, 2);
}

// Linux XP2 RVA 0x2da4b40
bool MoveTo::Deactivate(Manager& manager, const Node& node) const {
    manager.CompleteMovement();
    return BaseHandler::Deactivate(manager, node);
}

const BaseHandler* Manager::FindHandler(std::int32_t id) const {
    static const SkipTurn skip;
    static const MoveTo move;
    if (id < 0) {
        return nullptr;
    }
    if (id == context.skip_id) {
        return &skip;
    }
    if (id == context.move_to_id) {
        return &move;
    }
    const auto it = context.handlers.find(id);
    return it == context.handlers.end() ? nullptr : it->second;
}

const BaseHandler& Manager::FrontHandler() const {
    const auto* handler = FindHandler(operations.queue.at(0).runtime_id);
    if (!handler) {
        throw std::invalid_argument("unregistered operation in queue");
    }
    return *handler;
}

void Manager::CheckQueue() const {
    if (context.skip_id == context.move_to_id && context.skip_id >= 0) {
        throw std::invalid_argument("expected distinct Skip Turn and Move To IDs");
    }
    if (unit.formation.has_value() != (cache != nullptr)) {
        throw std::invalid_argument("expected the unit's formation path cache");
    }
    for (const auto& node : operations.queue) {
        if (!FindHandler(node.runtime_id)) {
            throw std::invalid_argument("unregistered operation in queue");
        }
    }
}

std::optional<PlotCoord> Manager::CurrentPlot() const {
    if (context.has_plot) {
        return operations.location;
    }
    return {};
}

// Local adapters for the parameter-free Skip Turn API.
bool Manager::HandlerCanStart() const {
    return SkipTurn{}.CanStart(*this, Operation{context.skip_id}, CurrentPlot(), false);
}

bool Manager::CanStart(bool visible_only, bool supplied_plot) const {
    return CanStart(Operation{context.skip_id},
                    supplied_plot ? std::optional{operations.location} : std::nullopt, visible_only);
}

void Manager::Send(Event event) {
    effects.Send(context.owner, context.unit_id, event);
}

// Linux XP2 RVA 0x2da2a60
bool Manager::CanCurrentOperationBeInterrupted(std::int32_t requested) const {
    const auto& queue = operations.queue;
    if (queue.empty() || queue.front().runtime_id == requested) {
        return true;
    }
    const auto* handler = FindHandler(queue.front().runtime_id);
    return !handler || handler->CanBeInterrupted();
}

// Linux XP2 RVA 0x2da20f0
bool Manager::CanStart(const Operation& request, std::optional<PlotCoord> plot,
                       bool visible_only) const {
    if (operations.IsBusy()) {
        return false;
    }
    if (!visible_only && (!context.tactical_commands ||
            (!context.turn_active && context.automation_player != context.owner) ||
            (context.player_human && context.paused))) {
        return false;
    }
    if (!operations.queue.empty() && !CanCurrentOperationBeInterrupted(request.runtime_id)) {
        return false;
    }
    if (request.runtime_id == context.move_to_id ? context.move_disabled : context.disabled) {
        return false;
    }
    const auto script = effects.CanStartOperation(context.owner,
        static_cast<std::int32_t>(context.unit_id), request.runtime_id);
    if (script == false) {
        return false;
    }
    if (!plot) {
        plot = CurrentPlot();
        if (!plot) {
            return false;
        }
    }
    const auto* handler = FindHandler(request.runtime_id);
    if (!handler) {
        throw std::invalid_argument("CanStart requires a registered handler");
    }
    return handler->CanStart(*this, request, plot, visible_only);
}

// Linux XP2 RVA 0x2da1840
void Manager::SetActivityType(std::uint32_t activity) {
    if (unit.activity != activity) {
        unit.activity = activity;
        Send({EventType::activity, 0, static_cast<std::int32_t>(activity)});
    }
}

// Linux XP2 RVA 0x2da17e0
void Manager::SetAutomateType(std::int32_t automation) {
    if (operations.GetAutomateType() != automation) {
        operations.automation = automation;
        Clear();
        SetActivityType(awake);
    }
}

// Linux XP2 RVA 0x2d96520
bool Manager::IsReadyToSelect() const {
    return context.owner == context.local_player && !operations.IsAutomated() &&
        unit.CanMove() && operations.queue.size() <= 1 &&
        (unit.activity == operation || unit.activity == awake);
}

// Linux XP2 RVA 0x2da2ae0
bool Manager::IsDoingPartialMove() const {
    return false;
}

// Linux XP2 RVA 0x2da24d0
bool Manager::ShouldShowMoves() const {
    // XP2 reads the quick-movement option but always returns false.
    return false;
}

// Linux XP2 RVA 0x2da24f0
std::int32_t Manager::CalculateTimer(std::int32_t steps) const {
    if ((!context.unit_human && !ShouldShowMoves()) || operations.queue.empty()) {
        return 0;
    }
    const auto timer = FrontHandler().CalculateTimer(*this, operations.queue.front(), 1, steps);
    return context.unit_human && operations.IsAutomated() ? std::min(timer, 1) : timer;
}

// Linux XP2 RVA 0x2da25a0
void Manager::UpdateTimer(std::int32_t steps) {
    SetTimer(CalculateTimer(steps));
}

// Linux XP2 RVA 0x2da2a20
void Manager::SetTimer(std::int32_t timer) {
    operations.timer = timer;
}

// Linux XP2 RVA 0x2da29c0
void Manager::Deactivate() {
    if (operations.queue.empty()) {
        return;
    }
    if (unit.activity == operation) {
        SetActivityType(awake);
    }
    SetTimer(0);
}

// Linux XP2 RVA 0x2da2680
void Manager::DeleteNode(std::size_t index) {
    auto& queue = operations.queue;
    if (index >= queue.size()) {
        throw std::out_of_range("expected a queued operation");
    }
    if (index == 0) {
        Deactivate();
    }
    queue.erase(queue.begin() + index);
    if (queue.empty() && cache) {
        cache->ClearPathCache();
    }
}

// Linux XP2 RVA 0x2da1cc0
void Manager::PopFront() {
    auto& queue = operations.queue;
    if (queue.empty()) {
        return;
    }
    if (!FrontHandler().Deactivate(*this, queue.front())) {
        DeleteNode(0);
    }
    if (queue.empty()) {
        Send({EventType::emptied});
    }
}

// Linux XP2 RVA 0x2da2710
void Manager::Clear() {
    if (operations.queue.empty()) {
        return;
    }
    Deactivate();
    while (!operations.queue.empty()) {
        PopFront();
    }
    if (cache) {
        cache->ClearPathCache();
    }
}

// Linux XP2 RVA 0x2da19e0
void Manager::GetPushNodeDefaults(Node& node, bool has_unit) const {
    node.push_turn = context.turn;
    if (has_unit) {
        node.previous_activity = unit.activity;
        node.previous_automation = operations.GetAutomateType();
    }
}

// Linux XP2 RVA 0x2da25e0
Result Manager::InsertAtEnd(const Node& node, bool activate) {
    const auto id = node.runtime_id;
    operations.queue.push_back(node);
    Send({EventType::inserted, 0, id});
    return operations.queue.size() == 1 && activate ? Activate() : Result::queued;
}

// Linux XP2 RVA 0x2da1a20
Result Manager::Add(const Request& request, InsertMode mode) {
    CheckQueue();
    Node node;
    const bool clear = mode == InsertMode::clear ||
        (mode == InsertMode::use_request && !request.append);
    if (clear) {
        Clear();
    }
    if (request.from_user) {
        SetAutomateType(-1);
    }
    const auto* handler = FindHandler(request.runtime_id);
    if (!handler) {
        return Result::missing_handler;
    }
    auto copy = request;
    if (!handler->CheckInsert(*this, copy)) {
        return Result::insertion_vetoed;
    }
    static_cast<Operation&>(node) = copy;
    GetPushNodeDefaults(node);
    const auto result = InsertAtEnd(node, clear);
    if (copy.from_user && context.owner == context.local_player) {
        Send({EventType::user_operation});
    }
    return result;
}

// Linux XP2 RVA 0x2da2340
void Manager::Start(StartData& data) {
    const auto origin = operations.location;
    SetActivityType(unit.CanMove() ? operation : hold);
    FrontHandler().Start(*this, operations.queue.front(), data);
    if (!operations.queue.empty() && data.action && context.unit_human && origin.IsValid() &&
        context.visible_to_any_human(origin)) {
        UpdateTimer(0);
    }
}

// Linux XP2 RVA 0x2da1d70
void Manager::Continue(ProcessingData& data) {
    auto& queue = operations.queue;
    data.steps = 0;
    data.eta = -1;
    data.done = data.action = false;
    auto* group = formation;
    if (unit.formation.has_value() != (group != nullptr) || (group && !cache)) {
        throw std::invalid_argument("Continue requires the formation and its path cache");
    }
    if (group) {
        cache->ClearPathCache();
        data.last_valid_location = group->location;
    }

    const auto formation_can_move = [group] {
        if (!group) {
            throw std::invalid_argument("formation movement queried without a formation");
        }
        return group->formation.CanMove();
    };

    for (;; ++data.steps) {
        data.done = data.action = false;
        if (group) {
            group->SetEvaluatingOperation(true);
        }
        if (queue.empty()) {
            SetActivityType(awake);
            break;
        }
        if (data.steps >= 100) {
            break;
        }
        if ((unit.CanMove() || formation_can_move()) && !IsDoingPartialMove() &&
            FrontHandler().Update(*this, queue.front(), data)) {
            break;
        }
        if (!data.done && !data.segment_done && !queue.empty()) {
            FrontHandler().CheckComplete(*this, queue.front(), data);
        }
        if (queue.empty()) {
            break;
        }
        if (data.action && (data.done || data.segment_done || !formation_can_move()) &&
            context.visible_to_any_human(operations.location)) {
            UpdateTimer(data.steps);
            // ShouldShowMoves always returns false in this build.
        }
        if (data.done) {
            FrontHandler().TimerComplete(*this, queue.front(), data);
            CompleteMovement();
            break;
        }
        if (data.segment_done || !formation_can_move() || IsDoingPartialMove()) {
            if (!formation) {
                throw std::invalid_argument("segment completion requires the current formation");
            }
            formation->CompleteMovement();
            Send({EventType::segment_ended, 0, static_cast<std::int32_t>(FrontHandler().hash), 0});
            break;
        }
    }
    if (group) {
        group->SetEvaluatingOperation(false);
    }
}

// Linux XP2 RVA 0x2da2790
Result Manager::Activate() {
    auto& queue = operations.queue;
    if (queue.empty()) {
        return Result::empty;
    }
    if (operations.IsBusy()) {
        return Result::busy;
    }
    CheckQueue();
    Result result;
    // Only the initial entry tests busy. A successful start can continue immediately.
    do {
        bool pop = true;
        if (unit.activity == operation) {
            ProcessingData data;
            Continue(data);
            result = Result::continued;
            if (!data.done) {
                return result;
            }
        } else if (CanStart(queue.front(), CurrentPlot())) {
            StartData data;
            Start(data);
            result = Result::started;
            pop = data.remove;
            if (!pop && unit.activity != operation) {
                return result;
            }
        } else {
            if (unit.HasMoved() && queue.front().push_turn >= context.turn) {
                return Result::rejected_retained;
            }
            result = Result::rejected_removed;
        }
        if (pop) {
            PopFront();
        }
    } while (!operations.IsDelayedDeath() && !queue.empty());
    return result;
}

Result Manager::Execute() {
    return Execute(Request{{context.skip_id}});
}

// Local convenience for an already resolved actor.
Result Manager::Execute(const Request& request, InsertMode mode) {
    return UnitOperation{context.owner, context.unit_id, request, mode}.Execute(
        [](auto) { return true; }, [this](auto, auto) { return this; });
}

// Linux XP2 RVA 0x2d28a00
Result UnitOperation::Execute(const std::function<bool(std::int32_t)>& valid_owner,
                              const std::function<Manager*(std::int32_t, movement::Id)>& find) const {
    if (!valid_owner(owner)) {
        return Result::missing_actor;
    }
    auto* manager = find(owner, unit);
    if (!manager) {
        return Result::missing_actor;
    }
    const auto result = manager->Add(request, mode);
    manager->effects.ProcessPending();
    manager->effects.UpdateEndTurnBlockingState(owner);
    return result;
}

}  // namespace c6::skip_turn
