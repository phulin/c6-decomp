#include "GameCore/Utilities/Queue.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Movement.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "Simulation/UnitPlacement.hpp"

#include <algorithm>
#include <stdexcept>

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x293d8e0
void ResultNodeArray::ClearPathCache() {
    path.clear();
    location = {-9999, -9999};
}

} // namespace GameCore::Pathfinder

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da30b0
Node::Node() = default;

} // namespace GameCore::Unit::Operations

namespace Simulation::SkipTurn {

namespace NodeQueue {

// Linux XP2 RVA 0x2702f00
std::uint32_t GetSize(const std::vector<GameCore::Unit::Operations::Node>& nodes) {
    return GameCore::Utilities::Queue<GameCore::Unit::Operations::Node>::GetSize(nodes);
}

// Linux XP2 RVA 0x2704a40
bool IsEmpty(const std::vector<GameCore::Unit::Operations::Node>& nodes) {
    return GameCore::Utilities::Queue<GameCore::Unit::Operations::Node>::IsEmpty(nodes);
}

// Linux XP2 RVA 0x2af4a10
const GameCore::Unit::Operations::Node* Front(const std::vector<GameCore::Unit::Operations::Node>& nodes) {
    return GameCore::Utilities::Queue<GameCore::Unit::Operations::Node>::Front(nodes);
}

// Linux XP2 RVA 0x2da3150
GameCore::Unit::Operations::Node* Front(std::vector<GameCore::Unit::Operations::Node>& nodes) {
    return GameCore::Utilities::Queue<GameCore::Unit::Operations::Node>::Front(nodes);
}

// Linux XP2 RVA 0x2da3140
void PushBack(std::vector<GameCore::Unit::Operations::Node>& nodes, const GameCore::Unit::Operations::Node& node) {
    GameCore::Utilities::Queue<GameCore::Unit::Operations::Node>::PushBack(nodes, node);
}

// Linux XP2 RVA 0x2dba400
void PushFront(std::vector<GameCore::Unit::Operations::Node>& nodes, const GameCore::Unit::Operations::Node& node) {
    GameCore::Utilities::Queue<GameCore::Unit::Operations::Node>::PushFront(nodes, node);
}

// Linux XP2 RVA 0x2da3170
void Remove(std::vector<GameCore::Unit::Operations::Node>& nodes, const GameCore::Unit::Operations::Node* slot) {
    GameCore::Utilities::Queue<GameCore::Unit::Operations::Node>::Remove(nodes, slot);
}

} // namespace NodeQueue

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

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2c42ab0
void Manager::CompleteMovement() {
    if (operations.GetNeedsMovementCompletion()) {
        operations.SetNeedsMovementCompletion(false);
        Send({Simulation::SkipTurn::EventType::movement_completed, 0, {}, {}, operations.location});
    }
}

// Linux XP2 RVA 0x2d95650
std::uint32_t BaseHandler::GetHash() const {
    return hash;
}

} // namespace GameCore::Unit::Operations

namespace Simulation::SkipTurn {

// Linux XP2 RVA 0x2da1720
std::int32_t Context::GetHandlerIDFromHash(std::uint32_t hash) const {
    if (registry) return registry->GetHandlerIDFromHash(hash);
    // Invert the live registrations. Each hash and index must be unique.
    if (hash == skip_hash) return skip_id;
    if (hash == move_to_hash) return move_to_id;
    for (const auto& [id, handler] : handlers) {
        if (handler && handler->GetHash() == hash) return id;
    }
    return -1;
}

}

namespace GameCore::Unit::Operations {

std::uint32_t Manager::FormationFriendlyCount() const {
    if (moves && moves->placement_rules) {
        const auto& rules = *moves->placement_rules;
        return rules.GetFriendlyUnitsOfTypeCount(
            rules.occupants(operations.location, unit.layer), false);
    }
    return moves && moves->formation_friendly_count
        ? moves->formation_friendly_count(*this) : context.friendly_count;
}

// Linux XP2 RVA 0x2d956c0
bool BaseHandler::CheckInsert(Manager&, Simulation::SkipTurn::Request&) const {
    return true;
}

// Linux XP2 RVA 0x2d95660
bool BaseHandler::CanBeInterrupted() const {
    return true;
}

// Linux XP2 RVA 0x2d95690
void BaseHandler::Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const {}

// Linux XP2 RVA 0x2d96890
bool BaseHandler::Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const {
    return false;
}

// Linux XP2 RVA 0x2d95670
bool BaseHandler::CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData& data) const {
    data.done = true;
    return false;
}

// Linux XP2 RVA 0x2d956a0
bool BaseHandler::TimerComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const {
    return false;
}

// Linux XP2 RVA 0x2d956b0
std::int32_t BaseHandler::CalculateTimer(const Manager&, const Node&, std::int32_t base,
                                         std::int32_t) const {
    return base;
}

// Linux XP2 RVA 0x2d964c0
bool BaseHandler::Deactivate(Manager& manager, const Node&) const {
    manager.Send({Simulation::SkipTurn::EventType::deactivated, 0, static_cast<std::int32_t>(hash),
                  manager.IsReadyToSelect()});
    return false;
}

// Linux XP2 RVA 0x2daca50
std::uint32_t SkipTurn::GetOperationHash() {
    return Simulation::SkipTurn::skip_hash;
}

// Linux XP2 RVA 0x2dac950
bool SkipTurn::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>,
                        bool) const {
    const auto& unit = manager.unit;
    const auto& context = manager.context;
    const auto& operations = manager.operations;
    if (context.unit_human) {
        if (operations.fortify_turns > 0 || unit.activity == Simulation::SkipTurn::hold || unit.activity == Simulation::SkipTurn::sleep) {
            return false;
        }
        if (manager.FormationFriendlyCount() > context.plot_unit_limit) {
            return false;
        }
    }
    return unit.activity != Simulation::SkipTurn::intercept && operations.espionage_operation == -1;
}

// Linux XP2 RVA 0x2dac8e0
void SkipTurn::Start(Manager& manager, const Node&, Simulation::SkipTurn::StartData& data) const {
    manager.Send({Simulation::SkipTurn::EventType::started, hash, 0});
    manager.SetActivityType(Simulation::SkipTurn::hold);
    data.remove = true;
}

// Linux XP2 RVA 0x2da4dc0
std::uint32_t MoveTo::GetOperationHash() {
    return Simulation::SkipTurn::move_to_hash;
}

// Linux XP2 RVA 0x2da4b70
Simulation::SkipTurn::Request MoveTo::MakeRequest(const Simulation::SkipTurn::Context& context, std::int32_t x, std::int32_t y,
                            std::int32_t flags) {
    const auto* handler = context.registry
        ? context.registry->GetHandlerFromHash(Simulation::SkipTurn::move_to_hash) : nullptr;
    if (context.registry ? !handler : context.move_to_id < 0) return {};
    Simulation::SkipTurn::Request request{{GetOperationType(context)}};
    request.parameters = handler ? handler->MakeParameters() : MoveTo{}.MakeParameters();
    request.parameters->target = {x, y};
    request.parameters->modifiers = request.flags = flags;
    return request;
}

// Linux XP2 RVA 0x2da4970
const GameCore::Map::IInstance::Plot* MoveTo::GetTargetPlot(const Manager& manager, const Node& node) const {
    if (!manager.context.map || !node.parameters) {
        throw std::invalid_argument("Move To requires a map and target parameters");
    }
    return manager.context.map->GetPlot(node.parameters->target);
}

namespace {

// Detached operation fixtures supply resolved flags. A roster-backed manager
// reads the unit slot again at each query, including after script callbacks.
const GameCore::Unit::Instance* roster_unit(const Manager& actor) {
    const auto* player = actor.unit.movement_owner;
    if (!player) return nullptr;
    const auto it = player->units.find(actor.context.unit_id);
    if (it == player->units.end() || &it->second.operations != &actor.operations) return nullptr;
    return &it->second;
}

bool is_spy(const Manager& actor) {
    const auto* unit = roster_unit(actor);
    if (!unit || !unit->roster) return actor.context.spy;
    const auto* type = unit->GetDefinition(*unit->roster);
    return type && Simulation::TeleportOperations::IsSpy(*type);
}

} // namespace

// Linux XP2 RVA 0x2da4a50
bool MoveTo::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation& request,
                      std::optional<Simulation::PlotCoord> plot, bool visible_only) const {
    if (!plot || (Simulation::MovementOperations::IsImmobile(manager) && manager.unit.GetDomain() != 1))
        return false;
    if (const auto* unit = roster_unit(manager); unit && unit->roster) {
        const auto* type = unit->roster->At(unit->GetType());
        if (type && (Simulation::TeleportOperations::IsSpy(*type) || type->IsMakeTradeRoute())) return false;
    } else if (manager.context.spy || manager.context.makes_trade_routes) {
        return false;
    }
    if (manager.unit.GetDomain() == 1) return false;
    return visible_only || *plot != (request.parameters ? request.parameters->target
                                                        : Simulation::PlotCoord{-9999, -9999});
}

// Linux XP2 RVA 0x2da4310
void MoveTo::Start(Manager& manager, const Node& node, Simulation::SkipTurn::StartData&) const {
    const auto* target = GetTargetPlot(manager, node);
    if (target && !manager.context.visible_to_owner(*target)) {
        node.parameters->modifiers &= ~0x10;
    }
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x26b17f0
void ResultNode::Clear() {
    x = y = -1;
    data1_q8 = data2 = flags = 0;
}

// Linux XP2 RVA 0x26b17d0
ResultNode::ResultNode() { Clear(); }

// Linux XP2 RVA 0x2a52740
ResultNode& ResultNode::operator=(const WorkingNode& working) {
    x = working.x;
    y = working.y;
    data1_q8 = working.remaining_q8;
    data2 = working.turn;
    flags = 0;
    return *this;
}

// Linux XP2 RVA 0x26b1010
Simulation::PlotCoord ResultNode::GetLocation() const {
    return {x, y};
}

// Linux XP2 RVA 0x2da4de0
std::int32_t ResultNode::GetTurn() const {
    return data2;
}

// Linux XP2 RVA 0x27b3af0
std::int32_t ResultNode::GetTurns() const {
    return data2;
}

// Linux XP2 RVA 0x294ac10
bool ResultNode::GetFlag(std::int32_t mask) const {
    return (flags & mask) != 0;
}

// Linux XP2 RVA 0x294af90
void ResultNode::SetFlag(std::int32_t mask) {
    flags |= mask;
}

// Linux XP2 RVA 0x2a51c90
void ResultNodeArray::CopyPath(const WorkingNode* last) {
    std::size_t length = 0;
    for (auto* n = last; n; n = n->parent) {
        ++length;
    }
    path.resize(length);
    for (auto& result : path) {
        result = *last;
        last = last->parent;
    }
}

// Linux XP2 RVA 0x293da30
const std::vector<ResultNode>& ResultNodeArray::GetPathNodeArray() const { return path; }

// Linux XP2 RVA 0x293da00
const ResultNode* ResultNodeArray::GetPathLastNode() const {
    return path.empty() ? nullptr : &path.front();
}

// Linux XP2 RVA 0x293d970
const GameCore::Map::IInstance::Plot* ResultNodeArray::GetPathLastPlot(const GameCore::Map::IInstance& map) const {
    if (path.empty()) return nullptr;
    return map.GetPlot(path.front().x, path.front().y);
}

// Linux XP2 RVA 0x293d9c0
const ResultNode* ResultNodeArray::GetPathFirstNode() const {
    if (path.empty()) {
        return nullptr;
    }
    return path.size() == 1 ? &path.front() : &path[path.size() - 2];
}

// Linux XP2 RVA 0x293d910
const GameCore::Map::IInstance::Plot* ResultNodeArray::GetPathFirstPlot(const GameCore::Map::IInstance& map) const {
    const auto* node = GetPathFirstNode();
    return node ? map.GetPlot(node->x, node->y) : nullptr;
}

// Linux XP2 RVA 0x2a51d40
const ResultNode* ResultNodeArray::GetTurnDest(std::int32_t turn) const {
    for (std::size_t i = path.size(); i > 0; --i) {
        if (path[i - 1].data2 == turn && (i == 1 || path[i - 2].data2 > turn)) {
            return &path[i - 1];
        }
    }
    return nullptr;
}

} // namespace GameCore::Pathfinder

namespace Simulation::SkipTurn {

// Linux XP2 RVA 0x2c439a0
void Operations::SetLocation(PlotCoord value) {
    location = value;
}

// Linux XP2 RVA 0x294ac00
bool FormationState::IsEvaluatingOperation() const {
    return evaluating;
}

namespace {

GameCore::Unit::Operations::Manager* first_combat_unit(const FormationState& group) {
    for (auto id : group.formation.members) {
        auto* member = group.find(id);
        if (!member) {
            throw std::invalid_argument("combat lookup requires all formation members");
        }
        if (Fortify::IsCombat(member->unit)) {
            return member;
        }
    }
    return nullptr;
}

}  // namespace

// Linux XP2 RVA 0x293cc70
const GameCore::Unit::Operations::Manager* FormationState::GetCombatUnit() const {
    return first_combat_unit(*this);
}

// Linux XP2 RVA 0x293ccf0
GameCore::Unit::Operations::Manager* FormationState::EditCombatUnit() {
    return first_combat_unit(*this);
}

// Linux XP2 RVA 0x293cbd0
std::size_t FormationState::GetUnits(std::vector<GameCore::Unit::Operations::Manager*>& out) const {
    out.clear();
    for (const auto member : formation.members) {
        if (auto* manager = find(member)) {
            out.push_back(manager);
        }
    }
    return out.size();
}

namespace {

MoveServices& require_services(const GameCore::Unit::Operations::Manager& actor) {
    if (!actor.moves || !actor.context.map || !actor.formation || !actor.cache ||
        !actor.unit.formation) {
        throw std::invalid_argument("Move To requires live formation, cache, map and movement services");
    }
    const auto& owner = actor.moves->player;
    if (&owner.units.at(actor.context.unit_id) != &actor.unit ||
        &owner.formations.at(*actor.unit.formation) != &actor.formation->formation) {
        throw std::invalid_argument("Move To must use the owner's live unit and formation");
    }
    return *actor.moves;
}

}  // namespace

void MoveServices::BindPlacement(const GameCore::Rules::Players::Shared::Instance& rules) {
    if (!finder || &rules.units != &player.units) {
        throw std::invalid_argument("placement needs a finder and the same live unit map");
    }
    rules.BindPath(finder->path);
    placement_rules = &rules;
}

MoveExecution::MoveExecution(const GameCore::Unit::Operations::Manager& actor)
    : world(require_services(actor)), group(*actor.formation), cache(*actor.cache),
      context(actor.context), id(*actor.unit.formation) {}

std::int32_t MoveExecution::Valid(PlotCoord location, std::uint32_t options) const {
    if (world.placement_rules) {
        const auto& rules = *world.placement_rules;
        return group.formation.IsValidLocation(world.player.units, location, options, nullptr,
                                               INT32_MAX, {}, rules.Validator());
    }
    return group.formation.IsValidLocation(world.player.units, location, options, nullptr,
                                           INT32_MAX, {}, world.validate);
}

// Linux XP2 RVA 0x294a150
SearchResult MoveExecution::GeneratePathTo(PlotCoord dest, std::uint32_t flags, bool reuse) const {
    if (!world.finder) {
        throw std::invalid_argument("Move To requires a formation pathfinder");
    }
    const Simulation::Movement::PathFormation input{&group.formation, world.player.units, context.owner,
                                        world.tribe, context.player_human, context.plot_unit_limit};
    const bool found = world.finder->GeneratePath(input, group.location, dest, flags, reuse);
    return {found, world.finder->last_node};
}

// Linux XP2 RVA 0x2948e60
void MoveExecution::AddPathMetaData(GameCore::Pathfinder::ResultNodeArray* output) const {
    auto& path = output ? output->path : cache.path;
    const auto hidden = [&](const GameCore::Pathfinder::ResultNode& node) {
        return context.map->IsPlot(node.GetLocation()) &&
               !context.visible_to_owner(*context.map->GetPlot(node.GetLocation()));
    };
    for (auto i = path.size(); i > 0; --i) {
        if (hidden(path[i - 1])) {
            path[i - 1].SetFlag(1);
            if (i + 1 < path.size()) {
                path[i].SetFlag(2);
            }
            if (hidden(path.front())) {
                path.front().SetFlag(1);
            }
            break;
        }
    }
}

std::uint32_t MoveExecution::SearchFlags(std::uint32_t flags) const {
    const auto& formation = group.formation;
    if (!formation.HasMoved()) {
        flags |= 0x100;
    }
    const auto& units = world.player.units;
    if (formation.GetDomain() == 0 && formation.members.size() >= 2 &&
        (formation.IncludesUnitOfDomain(units, 2) || formation.IncludesUnitOfDomain(units, 4))) {
        flags |= 0x2000;
    }
    return flags;
}

// Linux XP2 RVA 0x2a51d30
std::int32_t MoveExecution::GetPathTurns(const GameCore::Pathfinder::WorkingNode* last) {
    return last ? last->turn : INT32_MAX;
}

// Linux XP2 RVA 0x2948b90
bool MoveExecution::GeneratePath(GameCore::Pathfinder::ResultNodeArray* output, PlotCoord dest, std::uint32_t flags,
                                 bool reuse, std::int32_t* turns) const {
    const auto result = GeneratePathTo(dest, SearchFlags(flags), reuse);
    if (output) {
        output->CopyPath(result.last);
        AddPathMetaData(output);
    }
    if (turns) {
        *turns = INT32_MAX;
        if (result.found) {
            if (!output) {
                *turns = GetPathTurns(result.last);
            } else if (!output->path.empty()) {
                *turns = output->path.front().data2;
            }
        }
    }
    return result.found;
}

// Linux XP2 RVA 0x2948d20
bool MoveExecution::GeneratePath(PlotCoord dest, std::uint32_t flags, bool reuse,
                                 std::int32_t* turns) {
    const auto result = GeneratePathTo(dest, SearchFlags(flags), reuse);
    cache.location = dest;
    cache.CopyPath(result.last);
    AddPathMetaData();
    if (turns) {
        *turns = result.found && !cache.path.empty() ? cache.path.front().data2 : INT32_MAX;
    }
    return result.found;
}

// Linux XP2 RVA 0x2948820
bool MoveExecution::UpdatePathCache(PlotCoord dest, std::uint32_t flags) {
    if (!group.IsEvaluatingOperation()) {
        return GeneratePath(dest, flags);
    }
    if (cache.path.size() < 2) {
        return cache.location != dest && GeneratePath(dest, flags);
    }
    const auto retry = [&](PlotCoord first) {
        return GeneratePath(first, flags) || (dest != first && GeneratePath(dest, flags));
    };
    if (cache.GetPathLastNode()->GetFlag(1)) {
        const auto* plot = cache.GetPathLastPlot(*context.map);
        if (plot && context.visible_to_owner(*plot)) {
            return retry(plot->location);
        }
    }
    if (!cache.GetPathFirstNode()->GetFlag(1)) {
        return true;
    }
    const auto* end = cache.GetTurnDest(1);
    if (!end) {
        return GeneratePath(dest, flags);
    }
    const auto location = end->GetLocation();
    return context.map->GetPlot(location) && retry(location);
}

// Linux XP2 RVA 0x26b0db0
std::int32_t MoveExecution::TestMoveTo(GameCore::Pathfinder::ResultNodeArray& output, PlotCoord dest, std::uint32_t flags) const {
    return TestMoveTo(&output, dest, flags);
}

// Linux XP2 RVA 0x2948a30
std::int32_t MoveExecution::TestMoveTo(GameCore::Pathfinder::ResultNodeArray* output, PlotCoord dest, std::uint32_t flags) const {
    if (group.location == dest || !context.map->IsPlot(dest)) {
        return 0;
    }
    if (group.formation.IncludesUnitOfDomain(world.player.units, 1)) {
        return Valid(dest, 1) == 1;
    }
    if (!(flags & 0x10) && context.visible_to_owner(*context.map->GetPlot(dest)) &&
        Valid(dest, 0) == 0) {
        return 0;
    }
    std::int32_t turns = INT32_MAX;
    return GeneratePath(output, dest, flags, false, &turns) ? turns : 0;
}

// Linux XP2 RVA 0x2948ce0
std::int32_t MoveExecution::TestMoveTo(PlotCoord dest, std::uint32_t flags) const {
    return TestMoveTo(nullptr, dest, flags);
}

// Linux XP2 RVA 0x21a3bc0
std::int32_t MoveExecution::TestMoveTo(const GameCore::Map::IInstance::Plot* dest, std::uint32_t flags) {
    return dest ? TestMoveTo(dest->location, flags) : 0;
}

// Linux XP2 RVA 0x29482c0
std::int32_t MoveExecution::TestMoveTo(PlotCoord dest, std::uint32_t flags) {
    if (group.location == dest || !context.map->IsPlot(dest)) {
        return 0;
    }
    if (group.formation.IncludesUnitOfDomain(world.player.units, 1)) {
        if (Valid(dest, 1) != 1) {
            return 0;
        }
        cache.ClearPathCache();
        return 1;
    }
    if (!(flags & 0x10) && context.visible_to_owner(*context.map->GetPlot(dest)) &&
        Valid(dest, 0) == 0) {
        cache.ClearPathCache();
        return 0;
    }
    return UpdatePathCache(dest, flags) && !cache.path.empty() ? cache.path.front().data2 : 0;
}

// Linux XP2 RVA 0x2c41520
std::int32_t MoveExecution::SetUnit(GameCore::Unit::Operations::Manager& member, PlotCoord dest, std::uint32_t options,
                                   std::uint32_t validate) {
    if (world.placement) return world.placement(member, dest, options, validate);
    return Initialization::UnitPlacement(member, world).Set(dest, options, validate);
}

// Linux XP2 RVA 0x2c42b10
std::int32_t MoveExecution::SetFormation(PlotCoord dest, std::uint32_t options,
                                        std::uint32_t validate) {
    const auto count = group.formation.members.size();
    for (std::size_t i = 0; i < count; ++i) {
        if (auto* member = group.find(group.formation.members.at(i))) {
            const auto status = SetUnit(*member, dest, options, validate);
            if (status != 1) {
                return status;
            }
        }
    }
    return 1;
}

// Linux XP2 RVA 0x29485a0
bool MoveExecution::MoveChildren(PlotCoord /*from*/, PlotCoord to, bool complete) {
    bool found = false;
    const auto count = group.formation.members.size();
    for (std::size_t i = 0; i < count; ++i) {
        auto* parent = group.find(group.formation.members.at(i));
        if (!parent) {
            continue;
        }
        for (auto child : world.children(*parent)) {
            if (child.type != 1) {
                continue;
            }
            auto* unit = group.find(child.id);
            if (!unit) {
                continue;
            }
            if (unit->unit.activity == intercept) {
                const auto& map = *context.map;
                const auto maximum = unit->unit.GetMaxMoves();
                if (map.GetPlotDistance(map.GetPlotIndex(unit->operations.location),
                                        map.GetPlotIndex(to)) > maximum) {
                    world.rebase_unit(*unit, unit->operations.location,
                                      parent->operations.location, true);
                }
            } else {
                SetUnit(*unit, to, 0xa, 0);
            }
            found = true;
            if (complete) {
                unit->CompleteMovement();
            }
        }
    }
    return found;
}

// Linux XP2 RVA 0x29487d0
bool MoveExecution::IsInZOC() const {
    const auto* plot = context.map->GetPlot(group.location);
    if (!plot) return false;
    return world.placement_rules
        ? world.placement_rules->IsSlowedByZOC(plot->location, plot->location, std::nullopt)
        : world.in_zoc(plot->location);
}

// Local extraction of the reverse occupant loop in Formation::Movement::MoveTo.
void MoveExecution::ResolveCaptures(PlotCoord entered, PlotCoord target) {
    auto& combat = world.captures;
    const auto& occupants = combat.occupants(entered);
    for (auto i = occupants.size(); i > 0; --i) {
        auto* other = occupants.at(i - 1);
        if (!other || other->operations.IsDelayedDeath() || Fortify::IsCombat(other->unit) ||
            GameCore::Unit::Operations::is_spy(*other) || !combat.at_war(context.owner, other->context.owner)) {
            continue;
        }
        auto* attacker = group.EditCombatUnit();
        if (!attacker || combat.try_capture(*other, *attacker, other->operations.location)) {
            continue;
        }
        combat.kill(*other, true, context.owner);
        combat.notify(*other, *attacker, 0x3f11d594, target);
        if (other->unit.religious_strength > 0) {
            combat.impact(-1, other->unit.religion, group.location, context.owner, true);
        }
    }
}

// Linux XP2 RVA 0x2947680
std::int32_t MoveExecution::MoveTo(PlotCoord dest, std::uint32_t flags) {
    if (!TestMoveTo(dest, flags)) {
        return 0;
    }
    auto& player = world.player;
    auto& formation = group.formation;
    const auto* target = context.map->GetPlot(dest);
    const auto from = group.location;
    const bool air = formation.IncludesUnitOfDomain(player.units, 1);
    const auto* first = air ? target : cache.GetPathFirstPlot(*context.map);
    if (!first) {
        return 0;
    }
    const auto to = first->location;
    bool requeue = false;
    if (!cache.path.empty()) {
        if (!air && cache.path.size() > 1 && cache.GetPathFirstNode()->GetTurns() > 1) {
            return -1;
        }
        if (!(flags & 0x10) && cache.path.front().GetTurns() == 1 && Valid(dest, 0) != 1 &&
            !(world.placement_rules
                ? world.placement_rules->GetBestDefender(dest, -1, world.placement_rules->owner,
                                                         nullptr, 0x101) != nullptr
                : world.best_defender(dest)) &&
            !(world.placement_rules
                ? world.placement_rules->IsEnemyCity(dest, world.placement_rules->owner)
                : world.enemy_city(dest)) && Valid(dest, 1) == 1) {
            flags |= 0x10;
        }
        const auto option = (flags >> 4) & 1u;
        // A naval member can separate on land when the relaxed check succeeds.
        if (Valid(to, option) != 1 && formation.GetMovesRemaining() > 0 &&
            formation.IncludesUnitOfDomain(player.units, 0) &&
            !(world.placement_rules ? world.placement_rules->plot(to).water : world.water(to)) &&
            Valid(to, option | 0x80) == 1) {
            std::vector<GameCore::Unit::Operations::Manager*> members;
            (void)group.GetUnits(members);
            for (auto* member : members) {
                if (member->unit.domain == 0) {
                    world.remove_unit(*member);
                    world.create_formation(*member);
                    SetUnit(*member, member->operations.location, 1, 0);
                    requeue |= !member->operations.queue.empty();
                }
            }
        }
    }
    const auto resume = [&] {
        if (requeue) {
            std::vector<GameCore::Unit::Operations::Manager*> members;
            if (group.GetUnits(members)) {
                members.front()->Add(GameCore::Unit::Operations::MoveTo::MakeRequest(
                    context, dest.x, dest.y, static_cast<std::int32_t>(flags)));
            }
        }
    };
    // Cache the old edge's cost before placement callbacks can move members.
    const bool attack = formation.CanAttack();
    auto step = world.edge(from, to);
    step.moves = {formation.GetBaseMoves(player.units, step.to.water ? 0 : -1),
        static_cast<std::int32_t>(static_cast<std::uint32_t>(formation.GetMaxMoves(player.units)) << 8),
        formation.GetMovesRemaining()};
    const auto cost = attack ? step.MovementCostNoZOC() :
        step.MovementCost(!(flags & 0x800) && (world.placement_rules
            ? world.placement_rules->IsSlowedByZOC(from, to, dest)
            : world.slowed_by_zoc(from, to, dest)), flags);
    if (formation.HasMoved() && cost > formation.GetMovesRemaining()) {
        group.CompleteMovement();
        resume();
        return -1;
    }
    auto validation = Simulation::Movement::MoveOptionsToPlacementValidateOptions(flags);
    if (first != target) {
        validation |= 8;
    }
    const auto placed = SetFormation(to, 3, validation);
    if (placed == 1) {
        if (formation.CanCapture()) {
            ResolveCaptures(to, dest);
        }
        player.ChangeFormationMovesRemaining(id, static_cast<std::int32_t>(
            0u - static_cast<std::uint32_t>(cost)), world.reports);
        const bool complete = first == target || cost > formation.GetMovesRemaining();
        MoveChildren(from, to, complete);
        player.UpdateAttributes(id, world.reports);
        formation.SetHasMoved(player.units, true);
        const bool zoc = IsInZOC();
        if (formation.HasMovedIntoZOC() != zoc) {
            player.SetHasMovedIntoZOC(id, zoc, world.reports);
        }
        resume();
        if (complete) {
            group.CompleteMovement();
        }
    }
    if (cache.path.empty()) {
        return 1;
    }
    const auto turns = placed == 1 ? cache.path.front().data2 : 0;
    if (placed == 1 && cache.path.size() >= 3) {
        cache.path.pop_back();
    } else {
        cache.ClearPathCache();
    }
    return turns;
}

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da4380
bool MoveTo::Update(Manager& manager, const Node& node, Simulation::SkipTurn::ProcessingData& data) const {
    Simulation::SkipTurn::MoveExecution execution(manager);
    const auto& context = manager.context;
    auto& world = *manager.moves;
    if (node.push_turn == context.turn) {
        std::vector<Manager*> members;
        (void)manager.formation->GetUnits(members);
        for (auto* member : members) {
            if (&member->unit != &manager.unit) {
                member->Clear();
                member->SetActivityType(Simulation::SkipTurn::awake);
            }
        }
    }
    if (!node.parameters) {
        throw std::invalid_argument("Move To requires target parameters");
    }
    const auto flags = static_cast<std::uint32_t>(node.parameters->modifiers);
    const bool automation = context.automation_player == context.owner;
    if (((flags & 0x10) || node.push_turn == context.turn) &&
        node.runtime_id == context.move_to_id) {
        const auto* target = GetTargetPlot(manager, node);
        if (!target || ((automation || manager.operations.IsAutomated()) &&
                       context.visible_to_owner(*target) && world.test_target_attack(manager, *target))) {
            if (automation && target && node.push_turn == context.turn) {
                data.segment_done = true;
            } else {
                data.done = true;
            }
        } else {
            if (world.tutorial(manager, target->location) == 1) {
                return true;
            }
            if (execution.TestMoveTo(node.parameters->target, flags) <= 0) {
                data.done = true;
            } else if (const auto* next = manager.cache->GetPathFirstNode();
                       next && next->GetTurn() <= 1) {
                if ((flags & 0x10) && !next->GetFlag(1) && world.test_attack(manager, next->GetLocation())) {
                    bool teleported = false;
                    world.attack(manager, next->GetLocation(), teleported);
                    data.teleported = teleported;
                    data.done = true;
                } else if (world.placement_rules
                    ? world.placement_rules->IsEnemyAt(manager.unit, next->GetLocation())
                    : world.enemy_at(manager, next->GetLocation())) {
                    data.done = true;
                }
            }
        }
    }
    if (!data.done) {
        if (manager.unit.domain == 1) {
            execution.MoveTo(node.parameters->target, flags);
            data.done = true;
        } else if (manager.formation->formation.HasMovedIntoZOC()) {
            data.segment_done = true;
        } else {
            const auto turns = execution.MoveTo(node.parameters->target, flags);
            if (turns > 0) {
                data.action = true;
            } else if (turns == 0) {
                data.done = true;
            } else {
                data.segment_done = true;
            }
            if (!data.steps) {
                data.eta = turns;
            }
        }
    }
    const auto here = manager.operations.location;
    if (!here.IsValid()) {
        data.done = true;
    } else if (((world.placement_rules
                ? world.placement_rules->GetFriendlyUnitsOfTypeCount(manager.unit,
                    world.placement_rules->occupants(here, manager.unit.layer), false)
                : world.friendly_count(manager)) <= context.plot_unit_limit &&
               (world.placement_rules
                ? world.placement_rules->IsValidLocation(manager.unit, here, 0)
                : world.validate(manager.unit, here, 0, nullptr, INT32_MAX, {}))) || data.teleported) {
        data.last_valid_location = here;
    } else if (data.done && data.last_valid_location.IsValid()) {
        execution.SetUnit(manager, data.last_valid_location, 1, 0);
    }
    return false;
}

// Linux XP2 RVA 0x2da48f0
bool MoveTo::CheckComplete(Manager& manager, const Node& node, Simulation::SkipTurn::ProcessingData& data) const {
    if (!node.parameters) {
        throw std::invalid_argument("Move To requires target parameters");
    }
    if (manager.operations.location == node.parameters->target) {
        data.done = true;
    }
    return false;
}

// Linux XP2 RVA 0x2da4950
bool MoveTo::TimerComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const {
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
    if (context.registry) return context.registry->GetHandler(id);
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

std::optional<Simulation::PlotCoord> Manager::CurrentPlot() const {
    if (context.has_plot) {
        return operations.location;
    }
    return {};
}

// Local adapters for the parameter-free Skip Turn API.
bool Manager::HandlerCanStart() const {
    return SkipTurn{}.CanStart(*this, Simulation::SkipTurn::Operation{context.skip_id}, CurrentPlot(), false);
}

bool Manager::CanStart(bool visible_only, bool supplied_plot) const {
    return CanStart(Simulation::SkipTurn::Operation{context.skip_id},
                    supplied_plot ? std::optional{operations.location} : std::nullopt, visible_only);
}

void Manager::Send(Simulation::SkipTurn::Event event) {
    effects.Send(context.owner, context.unit_id, event);
}

// Linux XP2 RVA 0x2da2a60
bool Manager::CanCurrentOperationBeInterrupted(std::int32_t requested) const {
    const auto& queue = operations.queue;
    if (!Simulation::SkipTurn::NodeQueue::GetSize(queue) || operations.GetAt(0)->runtime_id == requested) {
        return true;
    }
    const auto* handler = FindHandler(operations.GetAt(0)->runtime_id);
    return !handler || handler->CanBeInterrupted();
}

// Linux XP2 RVA 0x2da20f0
bool Manager::CanStart(const Simulation::SkipTurn::Operation& request, std::optional<Simulation::PlotCoord> plot,
                       bool visible_only, Simulation::UnitOperations::Results* results) const {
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
    const auto* record = roster_unit(*this);
    const auto* disabled = record && record->disabled_operations
        ? &*record->disabled_operations : context.disabled_operations;
    if (disabled
            ? disabled->IsOperationDisabled(request.runtime_id)
            : (request.runtime_id == context.move_to_id ? context.move_disabled : context.disabled)) {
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
    return handler->CanStart(*this, request, plot, visible_only, results);
}

// Linux XP2 RVA 0x2da1840
void Manager::SetActivityType(std::uint32_t activity) {
    if (unit.activity != activity) {
        unit.activity = activity;
        Send({Simulation::SkipTurn::EventType::activity, 0, static_cast<std::int32_t>(activity)});
    }
}

// Linux XP2 RVA 0x2da17e0
void Manager::SetAutomateType(std::int32_t automation) {
    if (operations.GetAutomateType() != automation) {
        operations.automation = automation;
        Clear();
        SetActivityType(Simulation::SkipTurn::awake);
    }
}

// Linux XP2 RVA 0x2d96520
bool Manager::IsReadyToSelect() const {
    return context.owner == context.local_player && !operations.IsAutomated() &&
        unit.CanMove() && operations.queue.size() <= 1 &&
        (unit.activity == Simulation::SkipTurn::operation || unit.activity == Simulation::SkipTurn::awake);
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
    if (unit.activity == Simulation::SkipTurn::operation) {
        SetActivityType(Simulation::SkipTurn::awake);
    }
    SetTimer(0);
}

// Linux XP2 RVA 0x2da2680
void Manager::DeleteNode(std::size_t index) {
    auto& queue = operations.queue;
    // A handler can shift or empty the queue before returning false. XP2
    // removes by slot address, which no longer matches anything when empty.
    if (index < queue.size()) {
        const auto* slot = &queue[index];
        if (slot == Simulation::SkipTurn::NodeQueue::Front(queue)) Deactivate();
        Simulation::SkipTurn::NodeQueue::Remove(queue, slot);
    } else if (index != 0) {
        throw std::out_of_range("expected a queued operation");
    }
    if (!Simulation::SkipTurn::NodeQueue::GetSize(queue) && cache) {
        cache->ClearPathCache();
    }
}

// Linux XP2 RVA 0x2da1cc0
void Manager::PopFront() {
    const auto& queue = operations.queue;
    const auto* front = Simulation::SkipTurn::NodeQueue::Front(queue);
    if (!front) return;
    if (!FrontHandler().Deactivate(*this, *front)) {
        DeleteNode(0);
    }
    if (!Simulation::SkipTurn::NodeQueue::GetSize(queue)) {
        Send({Simulation::SkipTurn::EventType::emptied});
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
Simulation::SkipTurn::Result Manager::InsertAtEnd(const Node& node, bool activate) {
    const auto id = node.runtime_id;
    Simulation::SkipTurn::NodeQueue::PushBack(operations.queue, node);
    Send({Simulation::SkipTurn::EventType::inserted, 0, id});
    return Simulation::SkipTurn::NodeQueue::GetSize(operations.queue) == 1 && activate ? Activate() : Simulation::SkipTurn::Result::queued;
}

// Linux XP2 RVA 0x2da1a20
Simulation::SkipTurn::Result Manager::Add(const Simulation::SkipTurn::Request& request, Simulation::SkipTurn::InsertMode mode) {
    CheckQueue();
    Node node;
    const bool clear = mode == Simulation::SkipTurn::InsertMode::clear ||
        (mode == Simulation::SkipTurn::InsertMode::use_request && !request.append);
    if (clear) {
        Clear();
    }
    if (request.from_user) {
        SetAutomateType(-1);
    }
    const auto* handler = FindHandler(request.runtime_id);
    if (!handler) {
        return Simulation::SkipTurn::Result::missing_handler;
    }
    auto copy = request;
    if (!handler->CheckInsert(*this, copy)) {
        return Simulation::SkipTurn::Result::insertion_vetoed;
    }
    static_cast<Simulation::SkipTurn::Operation&>(node) = copy;
    GetPushNodeDefaults(node);
    const auto result = InsertAtEnd(node, clear);
    if (copy.from_user && context.owner == context.local_player) {
        Send({Simulation::SkipTurn::EventType::user_operation});
    }
    return result;
}

// Linux XP2 RVA 0x2da2340
void Manager::Start(Simulation::SkipTurn::StartData& data) {
    const auto origin = operations.location;
    SetActivityType(unit.CanMove() ? Simulation::SkipTurn::operation : Simulation::SkipTurn::hold);
    FrontHandler().Start(*this, operations.queue.front(), data);
    if (!operations.queue.empty() && data.action && context.unit_human && origin.IsValid() &&
        context.visible_to_any_human(origin)) {
        UpdateTimer(0);
    }
}

// Linux XP2 RVA 0x2da1d70
void Manager::Continue(Simulation::SkipTurn::ProcessingData& data) {
    const auto& queue = operations.queue;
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
        if (Simulation::SkipTurn::NodeQueue::IsEmpty(queue)) {
            SetActivityType(Simulation::SkipTurn::awake);
            break;
        }
        if (data.steps >= 100) {
            break;
        }
        if ((unit.CanMove() || formation_can_move()) && !IsDoingPartialMove() &&
            FrontHandler().Update(*this, *Simulation::SkipTurn::NodeQueue::Front(queue), data)) {
            break;
        }
        if (!data.done && !data.segment_done && !Simulation::SkipTurn::NodeQueue::IsEmpty(queue)) {
            FrontHandler().CheckComplete(*this, *Simulation::SkipTurn::NodeQueue::Front(queue), data);
        }
        if (Simulation::SkipTurn::NodeQueue::IsEmpty(queue)) {
            break;
        }
        if (data.action && (data.done || data.segment_done || !formation_can_move()) &&
            context.visible_to_any_human(operations.location)) {
            UpdateTimer(data.steps);
            // ShouldShowMoves always returns false in this build.
        }
        if (data.done) {
            FrontHandler().TimerComplete(*this, *Simulation::SkipTurn::NodeQueue::Front(queue), data);
            CompleteMovement();
            break;
        }
        if (data.segment_done || !formation_can_move() || IsDoingPartialMove()) {
            if (!formation) {
                throw std::invalid_argument("segment completion requires the current formation");
            }
            formation->CompleteMovement();
            Send({Simulation::SkipTurn::EventType::segment_ended, 0, static_cast<std::int32_t>(FrontHandler().hash), 0});
            break;
        }
    }
    if (group) {
        group->SetEvaluatingOperation(false);
    }
}

} // namespace GameCore::Unit::Operations

namespace Simulation::SkipTurn {

// Linux XP2 RVA 0x2702cd0
bool Operations::HasPendingOperations() const {
    return NodeQueue::GetSize(queue) != 0;
}

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2c28180
bool Manager::IsFormationMemberReadyToMove(const Manager* member) {
    if (!member) return true;
    const auto& ops = member->operations;
    return !ops.IsDelayedDeath() && member->unit.CanMove() && !ops.HasPendingOperations() &&
           member->unit.activity == Simulation::SkipTurn::awake && ops.GetAutomateType() == -1 && !ops.IsBusy();
}

// Linux XP2 RVA 0x2c28020
bool Manager::IsReadyToMove() const {
    if (!IsFormationMemberReadyToMove(this)) return false;
    if (!formation || formation->formation.members.size() < 2) return true;
    for (const auto id : formation->formation.members) {
        if (id != context.unit_id && !IsFormationMemberReadyToMove(formation->find(id))) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2c28200
bool Manager::HasAdjacentMove() const {
    const auto remaining = unit.GetMovesRemaining();
    if (!context.map || !context.adjacent_cost) {
        throw std::logic_error("unit cycling requires map and placement queries");
    }
    for (int direction = 0; direction < 6; ++direction) {
        const auto* plot = context.map->GetAdjacentPlot(operations.location, direction);
        if (!plot || !plot->location.IsValid()) continue;
        const auto cost = context.adjacent_cost(*plot);
        if (cost && (!unit.HasMoved() || *cost <= (remaining >> 8))) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c280f0
bool Manager::CanCyclePast() const {
    if (!operations.location.IsValid() || operations.IsDelayedDeath() || !formation) return true;
    if (unit.NeedsAttention() || HasAdjacentMove()) return false;
    if (context.command_holds_cycling && context.command_holds_cycling()) return false;
    if (context.operation_holds_cycling) return !context.operation_holds_cycling();
    return !context.registry || !context.registry->HoldCycling(*this);
}

// Linux XP2 RVA 0x2d964b0
bool BaseHandler::CheckAutoStart(Manager&, const Node&, Simulation::SkipTurn::StartData&) const {
    return true;
}

// Linux XP2 RVA 0x2da18b0
void Manager::UpdateAutomation() {
    SetTimer(0);
    if (operations.queue.empty() || operations.IsDelayedDeath()) return;
    Simulation::SkipTurn::StartData data;
    if (FrontHandler().CheckAutoStart(*this, operations.queue.front(), data)) {
        Activate();
    } else if (data.remove) {
        Clear();
    }
}

// Linux XP2 RVA 0x2da2790
Simulation::SkipTurn::Result Manager::Activate() {
    auto& queue = operations.queue;
    if (queue.empty()) {
        return Simulation::SkipTurn::Result::empty;
    }
    if (operations.IsBusy()) {
        return Simulation::SkipTurn::Result::busy;
    }
    CheckQueue();
    Simulation::SkipTurn::Result result;
    // Only the initial entry tests busy. A successful start can continue immediately.
    do {
        bool pop = true;
        if (unit.activity == Simulation::SkipTurn::operation) {
            Simulation::SkipTurn::ProcessingData data;
            Continue(data);
            result = Simulation::SkipTurn::Result::continued;
            if (!data.done) {
                return result;
            }
        } else if (CanStart(queue.front(), CurrentPlot())) {
            Simulation::SkipTurn::StartData data;
            Start(data);
            result = Simulation::SkipTurn::Result::started;
            pop = data.remove;
            if (!pop && unit.activity != Simulation::SkipTurn::operation) {
                return result;
            }
        } else {
            if (unit.HasMoved() && queue.front().push_turn >= context.turn) {
                return Simulation::SkipTurn::Result::rejected_retained;
            }
            result = Simulation::SkipTurn::Result::rejected_removed;
        }
        if (pop) {
            PopFront();
        }
    } while (!operations.IsDelayedDeath() && !queue.empty());
    return result;
}

Simulation::SkipTurn::Result Manager::Execute() {
    return Execute(SkipTurn::MakeRequest(context));
}

// Local convenience for an already resolved actor.
Simulation::SkipTurn::Result Manager::Execute(const Simulation::SkipTurn::Request& request, Simulation::SkipTurn::InsertMode mode) {
    return GameCore::Messages::UnitOperation{context.owner, context.unit_id, request, mode}.Execute(
        [](auto) { return true; }, [this](auto, auto) { return this; });
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d28a00
Simulation::SkipTurn::Result UnitOperation::Execute(const std::function<bool(std::int32_t)>& valid_owner,
                              const std::function<GameCore::Unit::Operations::Manager*(std::int32_t, Simulation::Movement::Id)>& find) const {
    if (!valid_owner(owner)) {
        return Simulation::SkipTurn::Result::missing_actor;
    }
    auto* manager = find(owner, unit);
    if (!manager) {
        return Simulation::SkipTurn::Result::missing_actor;
    }
    const auto result = manager->Add(request, mode);
    manager->effects.ProcessPending();
    manager->effects.UpdateEndTurnBlockingState(owner);
    return result;
}

} // namespace GameCore::Messages

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d95d10
Simulation::SkipTurn::Parameters* BaseHandler::EditParameters(Simulation::SkipTurn::Parameters* parameters) {
    return parameters;
}

// Linux XP2 RVA 0x2d95d20
const Simulation::SkipTurn::Parameters* BaseHandler::GetParameters(const Simulation::SkipTurn::Parameters* parameters) {
    return parameters;
}

// Linux XP2 RVA 0x2d9cb60
GameCore::SharedParameters::SingleLocation* MoveTo::EditParameters(Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<GameCore::SharedParameters::SingleLocation*>(parameters);
}

// Linux XP2 RVA 0x2d9cb70
const GameCore::SharedParameters::SingleLocation* MoveTo::GetParameters(const Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<const GameCore::SharedParameters::SingleLocation*>(parameters);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Messages {

// XP2 pending 0x28079d0
// XP2 pending 0x2d28d70
void UnitOperation::Destruct() {
    /* XP2 assembly
    0x28079d0: push   rbx
    0x28079d1: mov    rbx,rdi
    0x28079d4: mov    rax,QWORD PTR [rip+0x130ed85]        # 3b16760 <vtable for GameCore::Messages::UnitOperation+0x22070>
    0x28079db: add    rax,0x10
    0x28079df: mov    QWORD PTR [rbx],rax
    0x28079e2: lea    rdi,[rbx+0x20]
    0x28079e6: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x28079eb: mov    rdi,rbx
    0x28079ee: pop    rbx
    0x28079ef: jmp    1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    */
    /* XP2 assembly
    0x2d28d70: push   rbx
    0x2d28d71: mov    rbx,rdi
    0x2d28d74: call   1ec85f0 <GameCore::Messages::UnitOperation::~UnitOperation()@plt>
    0x2d28d79: mov    rdi,rbx
    0x2d28d7c: pop    rbx
    0x2d28d7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x28079d0);
}

// XP2 pending 0x2d28b30
void UnitOperation::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d28b30: push   rbp
    0x2d28b31: push   r15
    0x2d28b33: push   r14
    0x2d28b35: push   r13
    0x2d28b37: push   r12
    0x2d28b39: push   rbx
    0x2d28b3a: sub    rsp,0x48
    0x2d28b3e: mov    r14,rdx
    0x2d28b41: mov    r15,rsi
    0x2d28b44: mov    r13,rdi
    0x2d28b47: lea    r12,[rsp+0x8]
    0x2d28b4c: mov    rdi,r12
    0x2d28b4f: call   1f84b80 <eastl::basic_string<char, eastl::allocator>::basic_string()@plt>
    0x2d28b54: mov    esi,0x80
    0x2d28b59: mov    rdi,r12
    0x2d28b5c: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2d28b61: lea    rbx,[r13+0x18]
    0x2d28b65: mov    rdi,rbx
    0x2d28b68: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d28b6d: mov    ebp,eax
    0x2d28b6f: mov    rdi,rbx
    0x2d28b72: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2d28b77: mov    ecx,eax
    0x2d28b79: mov    r8d,DWORD PTR [r13+0x40]
    0x2d28b7d: lea    rsi,[rip+0x25cc5c]        # 2f857e0 <typeinfo name for GameCore::Messages::UnitCommand+0x30>
    0x2d28b84: lea    rdi,[rsp+0x8]
    0x2d28b89: xor    eax,eax
    0x2d28b8b: mov    edx,ebp
    0x2d28b8d: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2d28b92: add    r13,0x20
    0x2d28b96: lea    rdi,[rsp+0x28]
    0x2d28b9b: mov    rsi,r13
    0x2d28b9e: call   1e7fff0 <GameCore::Unit::Operations::Request::toString() const@plt>
    0x2d28ba3: lea    rdi,[rsp+0x28]
    0x2d28ba8: call   1f1d630 <eastl::basic_string<char, eastl::allocator>::c_str() const@plt>
    0x2d28bad: lea    rdi,[rsp+0x8]
    0x2d28bb2: mov    rsi,rax
    0x2d28bb5: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x2d28bba: lea    rdi,[rsp+0x28]
    0x2d28bbf: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d28bc4: lea    rsi,[rip+0x16d1ef]        # 2e95dba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x68a>
    0x2d28bcb: lea    rdi,[rsp+0x8]
    0x2d28bd0: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x2d28bd5: lea    rdi,[rsp+0x8]
    0x2d28bda: call   1f1d630 <eastl::basic_string<char, eastl::allocator>::c_str() const@plt>
    0x2d28bdf: mov    rcx,rax
    0x2d28be2: lea    rdx,[rip+0x103ba3]        # 2e2c78c <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32c>
    0x2d28be9: xor    eax,eax
    0x2d28beb: mov    rdi,r15
    0x2d28bee: mov    rsi,r14
    0x2d28bf1: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2d28bf6: lea    rdi,[rsp+0x8]
    0x2d28bfb: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d28c00: add    rsp,0x48
    0x2d28c04: pop    rbx
    0x2d28c05: pop    r12
    0x2d28c07: pop    r13
    0x2d28c09: pop    r14
    0x2d28c0b: pop    r15
    0x2d28c0d: pop    rbp
    0x2d28c0e: ret
    0x2d28c0f: mov    rbx,rax
    0x2d28c12: lea    rdi,[rsp+0x28]
    0x2d28c17: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d28c1c: jmp    2d28c23
    0x2d28c1e: jmp    2d28c20
    0x2d28c20: mov    rbx,rax
    0x2d28c23: lea    rdi,[rsp+0x8]
    0x2d28c28: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d28c2d: mov    rdi,rbx
    0x2d28c30: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2d28b30);
}

} // namespace GameCore::Messages

namespace GameCore::Unit::Operations {

// XP2 pending 0x2d95600
void BaseHandler::Construct() {
    /* XP2 assembly
    0x2d95600: mov    rax,QWORD PTR [rip+0xd81bd9]        # 3b171e0 <vtable for GameCore::Unit::Operations::BaseHandler+0x19398>
    0x2d95607: add    rax,0x10
    0x2d9560b: mov    QWORD PTR [rdi],rax
    0x2d9560e: ret
    */
    ::xp2::unimplemented(0x2d95600);
}

// Linux XP2 RVA 0x2d95620
BaseHandler::~BaseHandler() = default;

// XP2 pending 0x2d96880
void BaseHandler::Destruct() {
    /* XP2 assembly
    0x2d96880: ud2
    */
    ::xp2::unimplemented(0x2d96880);
}

// XP2 pending 0x2d96840
Localization::String BaseHandler::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2d96840: push   rbx
    0x2d96841: mov    rbx,rdi
    0x2d96844: lea    rsi,[rip+0x66507]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2d9684b: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d96850: mov    rax,rbx
    0x2d96853: pop    rbx
    0x2d96854: ret
    */
    ::xp2::unimplemented(0x2d96840);
}

// XP2 pending 0x2d96860
Localization::String BaseHandler::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2d96860: push   rbx
    0x2d96861: mov    rbx,rdi
    0x2d96864: lea    rsi,[rip+0x664e7]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2d9686b: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2d96870: mov    rax,rbx
    0x2d96873: pop    rbx
    0x2d96874: ret
    */
    ::xp2::unimplemented(0x2d96860);
}

// XP2 pending 0x2da12a0
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x2da12a0: push   r15
    0x2da12a2: push   r14
    0x2da12a4: push   r12
    0x2da12a6: push   rbx
    0x2da12a7: sub    rsp,0x38
    0x2da12ab: mov    rbx,rsi
    0x2da12ae: mov    r14,rdi
    0x2da12b1: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2da12b6: mov    r15,rax
    0x2da12b9: mov    r12,rsp
    0x2da12bc: mov    rdi,r12
    0x2da12bf: mov    rsi,rbx
    0x2da12c2: call   1efb520 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()> const&)@plt>
    0x2da12c7: mov    rdi,r15
    0x2da12ca: mov    rsi,r14
    0x2da12cd: mov    rdx,r12
    0x2da12d0: call   1eac6d0 <GameCore::Game::Instance::RegisterComponent(char const*, std::__1::function<GameCore::Game::Component::IInstance* ()>)@plt>
    0x2da12d5: mov    rcx,QWORD PTR [rip+0xd73194]        # 3b14470 <GameCore::Unit::Operations::Manager::ms_uiComponentIndex-0xec214>
    0x2da12dc: mov    DWORD PTR [rcx],eax
    0x2da12de: mov    rdi,rsp
    0x2da12e1: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x2da12e6: mov    rdi,r14
    0x2da12e9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2da12ee: mov    rcx,QWORD PTR [rip+0xd6b3e3]        # 3b0c6d8 <GameCore::Unit::Operations::Manager::ms_uiComponentID-0xfb640>
    0x2da12f5: mov    DWORD PTR [rcx],eax
    0x2da12f7: add    rsp,0x38
    0x2da12fb: pop    rbx
    0x2da12fc: pop    r12
    0x2da12fe: pop    r14
    0x2da1300: pop    r15
    0x2da1302: ret
    0x2da1303: mov    rbx,rax
    0x2da1306: mov    rdi,rsp
    0x2da1309: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x2da130e: mov    rdi,rbx
    0x2da1311: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2da12a0);
}

// XP2 pending 0x2da1320
GameCore::Unit::Operations::Manager * Manager::CreateComponent() {
    /* XP2 assembly
    0x2da1320: push   rbp
    0x2da1321: push   r14
    0x2da1323: push   rbx
    0x2da1324: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2da1329: mov    ebp,eax
    0x2da132b: lea    rdx,[rip+0x1f52c6]        # 2f965f8 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::MakeTradeRoute::ClassParameters>+0x58>
    0x2da1332: mov    edi,0x68
    0x2da1337: mov    ecx,0x25
    0x2da133c: mov    r8d,0x33
    0x2da1342: xor    r9d,r9d
    0x2da1345: mov    esi,ebp
    0x2da1347: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2da134c: mov    rbx,rax
    0x2da134f: xorps  xmm0,xmm0
    0x2da1352: movups XMMWORD PTR [rbx+0x50],xmm0
    0x2da1356: movups XMMWORD PTR [rbx+0x40],xmm0
    0x2da135a: movups XMMWORD PTR [rbx+0x30],xmm0
    0x2da135e: movups XMMWORD PTR [rbx+0x20],xmm0
    0x2da1362: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2da1366: movups XMMWORD PTR [rbx],xmm0
    0x2da1369: mov    QWORD PTR [rbx+0x60],0x0
    0x2da1371: mov    rdi,rbx
    0x2da1374: call   1e96880 <GameCore::Unit::Operations::Manager::Manager()@plt>
    0x2da1379: mov    rax,rbx
    0x2da137c: pop    rbx
    0x2da137d: pop    r14
    0x2da137f: pop    rbp
    0x2da1380: ret
    0x2da1381: mov    r14,rax
    0x2da1384: lea    rdx,[rip+0x1f526d]        # 2f965f8 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::MakeTradeRoute::ClassParameters>+0x58>
    0x2da138b: mov    ecx,0x25
    0x2da1390: mov    r8d,0x33
    0x2da1396: xor    r9d,r9d
    0x2da1399: mov    rdi,rbx
    0x2da139c: mov    esi,ebp
    0x2da139e: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2da13a3: mov    rdi,r14
    0x2da13a6: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2da1320);
}

// XP2 pending 0x2da16b0
const char * Manager::GetHandlerName(GameCore::UnitOperationTypes eOperation) const {
    /* XP2 assembly
    0x2da16b0: mov    edi,esi
    0x2da16b2: jmp    1e74f60 <GameCore::Types::GetName(GameCore::UnitOperationTypes)@plt>
    */
    ::xp2::unimplemented(0x2da16b0);
}

// XP2 pending 0x2da2d40
Localization::String Manager::GetOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2da2d40: push   rbp
    0x2da2d41: push   r15
    0x2da2d43: push   r14
    0x2da2d45: push   r12
    0x2da2d47: push   rbx
    0x2da2d48: mov    r14,rcx
    0x2da2d4b: mov    ebp,edx
    0x2da2d4d: mov    rbx,rsi
    0x2da2d50: mov    r15,rdi
    0x2da2d53: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2da2d58: mov    rcx,QWORD PTR [rbx]
    0x2da2d5b: mov    r12,QWORD PTR [rcx+0x98]
    0x2da2d62: mov    rdi,rax
    0x2da2d65: mov    esi,ebp
    0x2da2d67: call   1fadec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::At(unsigned int) const@plt>
    0x2da2d6c: mov    rdi,rax
    0x2da2d6f: call   1e6c680 <GameCore::Definition::UnitOperation::GetTypeHash() const@plt>
    0x2da2d74: mov    rdi,rbx
    0x2da2d77: mov    esi,eax
    0x2da2d79: call   r12
    0x2da2d7c: mov    rcx,QWORD PTR [rax]
    0x2da2d7f: mov    rdi,r15
    0x2da2d82: mov    rsi,rax
    0x2da2d85: mov    rdx,r14
    0x2da2d88: call   QWORD PTR [rcx+0xa0]
    0x2da2d8e: mov    rax,r15
    0x2da2d91: pop    rbx
    0x2da2d92: pop    r12
    0x2da2d94: pop    r14
    0x2da2d96: pop    r15
    0x2da2d98: pop    rbp
    0x2da2d99: ret
    */
    ::xp2::unimplemented(0x2da2d40);
}

// XP2 pending 0x2da2da0
Localization::String Manager::GetOperationDetailText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2da2da0: push   rbp
    0x2da2da1: push   r15
    0x2da2da3: push   r14
    0x2da2da5: push   r13
    0x2da2da7: push   r12
    0x2da2da9: push   rbx
    0x2da2daa: push   rax
    0x2da2dab: mov    r14,r8
    0x2da2dae: mov    r15,rcx
    0x2da2db1: mov    ebp,edx
    0x2da2db3: mov    rbx,rsi
    0x2da2db6: mov    r12,rdi
    0x2da2db9: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2da2dbe: mov    rcx,QWORD PTR [rbx]
    0x2da2dc1: mov    r13,QWORD PTR [rcx+0x98]
    0x2da2dc8: mov    rdi,rax
    0x2da2dcb: mov    esi,ebp
    0x2da2dcd: call   1fadec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::At(unsigned int) const@plt>
    0x2da2dd2: mov    rdi,rax
    0x2da2dd5: call   1e6c680 <GameCore::Definition::UnitOperation::GetTypeHash() const@plt>
    0x2da2dda: mov    rdi,rbx
    0x2da2ddd: mov    esi,eax
    0x2da2ddf: call   r13
    0x2da2de2: mov    rbp,QWORD PTR [rax]
    0x2da2de5: mov    rdi,r12
    0x2da2de8: mov    rsi,rax
    0x2da2deb: mov    rdx,r15
    0x2da2dee: mov    rcx,r14
    0x2da2df1: call   QWORD PTR [rbp+0xa8]
    0x2da2df7: mov    rax,r12
    0x2da2dfa: add    rsp,0x8
    0x2da2dfe: pop    rbx
    0x2da2dff: pop    r12
    0x2da2e01: pop    r13
    0x2da2e03: pop    r14
    0x2da2e05: pop    r15
    0x2da2e07: pop    rbp
    0x2da2e08: ret
    */
    ::xp2::unimplemented(0x2da2da0);
}

// XP2 pending 0x2da3230
// XP2 pending 0x2da3260
void Manager::Destruct() {
    /* XP2 assembly
    0x2da3230: push   rbx
    0x2da3231: mov    rbx,rdi
    0x2da3234: mov    rax,QWORD PTR [rip+0xd66865]        # 3b09aa0 <vtable for GameCore::Unit::Operations::Manager+0xa230>
    0x2da323b: add    rax,0x10
    0x2da323f: mov    QWORD PTR [rbx],rax
    0x2da3242: lea    rdi,[rbx+0x38]
    0x2da3246: call   1f672a0 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::UnitOperationTypes>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::UnitOperationTypes> >, true, true>::~rbtree()@plt>
    0x2da324b: lea    rdi,[rbx+0x18]
    0x2da324f: call   1eece30 <eastl::vector<GameCore::Unit::Operations::BaseHandler*, eastl::allocator>::~vector()@plt>
    0x2da3254: mov    rdi,rbx
    0x2da3257: pop    rbx
    0x2da3258: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2da3260: push   rbx
    0x2da3261: mov    rbx,rdi
    0x2da3264: call   1f3aef0 <GameCore::Unit::Operations::Manager::~Manager()@plt>
    0x2da3269: mov    rdi,rbx
    0x2da326c: pop    rbx
    0x2da326d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2da3230);
}

// Linux XP2 RVA 0x2da4df0
MoveTo::~MoveTo() = default;

// XP2 pending 0x2bea5d0
GameCore::Unit::Operations::Node & Node::Assign(GameCore::Unit::Operations::Node &&) {
    /* XP2 assembly
    0x2bea5d0: push   r14
    0x2bea5d2: push   rbx
    0x2bea5d3: push   rax
    0x2bea5d4: mov    r14,rsi
    0x2bea5d7: mov    rbx,rdi
    0x2bea5da: call   1e5a040 <GameCore::Unit::Operations::Operation::operator=(GameCore::Unit::Operations::Operation&&)@plt>
    0x2bea5df: mov    rax,QWORD PTR [r14+0x1c]
    0x2bea5e3: mov    QWORD PTR [rbx+0x1c],rax
    0x2bea5e7: mov    eax,DWORD PTR [r14+0x24]
    0x2bea5eb: mov    DWORD PTR [rbx+0x24],eax
    0x2bea5ee: mov    rax,rbx
    0x2bea5f1: add    rsp,0x8
    0x2bea5f5: pop    rbx
    0x2bea5f6: pop    r14
    0x2bea5f8: ret
    */
    ::xp2::unimplemented(0x2bea5d0);
}

// XP2 pending 0x2c3eef0
void Node::Construct(GameCore::Unit::Operations::Node &&) {
    /* XP2 assembly
    0x2c3eef0: push   r14
    0x2c3eef2: push   rbx
    0x2c3eef3: push   rax
    0x2c3eef4: mov    rbx,rsi
    0x2c3eef7: mov    r14,rdi
    0x2c3eefa: call   1e5a990 <GameCore::Unit::Operations::Operation::Operation(GameCore::Unit::Operations::Operation&&)@plt>
    0x2c3eeff: mov    eax,DWORD PTR [rbx+0x24]
    0x2c3ef02: mov    DWORD PTR [r14+0x24],eax
    0x2c3ef06: mov    rax,QWORD PTR [rbx+0x1c]
    0x2c3ef0a: mov    QWORD PTR [r14+0x1c],rax
    0x2c3ef0e: add    rsp,0x8
    0x2c3ef12: pop    rbx
    0x2c3ef13: pop    r14
    0x2c3ef15: ret
    */
    ::xp2::unimplemented(0x2c3eef0);
}

// XP2 pending 0x2da4200
void Node::Construct(const GameCore::Unit::Operations::Node &) {
    /* XP2 assembly
    0x2da4200: push   r14
    0x2da4202: push   rbx
    0x2da4203: push   rax
    0x2da4204: mov    rbx,rsi
    0x2da4207: mov    r14,rdi
    0x2da420a: call   1eb11e0 <GameCore::Unit::Operations::Operation::Operation(GameCore::Unit::Operations::Operation const&)@plt>
    0x2da420f: mov    eax,DWORD PTR [rbx+0x24]
    0x2da4212: mov    DWORD PTR [r14+0x24],eax
    0x2da4216: mov    rax,QWORD PTR [rbx+0x1c]
    0x2da421a: mov    QWORD PTR [r14+0x1c],rax
    0x2da421e: add    rsp,0x8
    0x2da4222: pop    rbx
    0x2da4223: pop    r14
    0x2da4225: ret
    */
    ::xp2::unimplemented(0x2da4200);
}

// XP2 pending 0x2da6a40
AutoVariableString Node::toString() const {
    /* XP2 assembly
    0x2da6a40: push   r14
    0x2da6a42: push   rbx
    0x2da6a43: sub    rsp,0x28
    0x2da6a47: mov    r14,rsi
    0x2da6a4a: mov    rbx,rdi
    0x2da6a4d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2da6a52: mov    esi,0x40
    0x2da6a57: mov    rdi,rbx
    0x2da6a5a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2da6a5f: mov    edx,DWORD PTR [r14+0x1c]
    0x2da6a63: lea    rsi,[rip+0x1f0198]        # 2f96c02 <Serialization::CurrentVersion+0x36>
    0x2da6a6a: xor    eax,eax
    0x2da6a6c: mov    rdi,rbx
    0x2da6a6f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2da6a74: lea    rdi,[rsp+0x8]
    0x2da6a79: mov    rsi,r14
    0x2da6a7c: call   1e07d60 <GameCore::Unit::Operations::Operation::toString() const@plt>
    0x2da6a81: lea    rsi,[rsp+0x8]
    0x2da6a86: mov    rdi,rbx
    0x2da6a89: call   1ef1860 <eastl::basic_string<char, eastl::allocator>::operator+=(eastl::basic_string<char, eastl::allocator> const&)@plt>
    0x2da6a8e: lea    rdi,[rsp+0x8]
    0x2da6a93: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2da6a98: mov    rax,rbx
    0x2da6a9b: add    rsp,0x28
    0x2da6a9f: pop    rbx
    0x2da6aa0: pop    r14
    0x2da6aa2: ret
    0x2da6aa3: mov    r14,rax
    0x2da6aa6: lea    rdi,[rsp+0x8]
    0x2da6aab: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2da6ab0: jmp    2da6ab7
    0x2da6ab2: jmp    2da6ab4
    0x2da6ab4: mov    r14,rax
    0x2da6ab7: mov    rdi,rbx
    0x2da6aba: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2da6abf: mov    rdi,r14
    0x2da6ac2: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2da6a40);
}

// XP2 pending 0x2dba540
GameCore::Unit::Operations::Node & Node::Assign(const GameCore::Unit::Operations::Node &) {
    /* XP2 assembly
    0x2dba540: push   r14
    0x2dba542: push   rbx
    0x2dba543: push   rax
    0x2dba544: mov    r14,rsi
    0x2dba547: mov    rbx,rdi
    0x2dba54a: call   1f153d0 <GameCore::Unit::Operations::Operation::operator=(GameCore::Unit::Operations::Operation const&)@plt>
    0x2dba54f: mov    rax,QWORD PTR [r14+0x1c]
    0x2dba553: mov    QWORD PTR [rbx+0x1c],rax
    0x2dba557: mov    eax,DWORD PTR [r14+0x24]
    0x2dba55b: mov    DWORD PTR [rbx+0x24],eax
    0x2dba55e: mov    rax,rbx
    0x2dba561: add    rsp,0x8
    0x2dba565: pop    rbx
    0x2dba566: pop    r14
    0x2dba568: ret
    */
    ::xp2::unimplemented(0x2dba540);
}

// Linux XP2 RVA 0x2daca60
SkipTurn::~SkipTurn() = default;

} // namespace GameCore::Unit::Operations
