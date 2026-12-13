#include "c6/skip_turn.hpp"
#include "c6/unit_operations.hpp"

#include "c6/fortify.hpp"
#include "unit_placement.hpp"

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

namespace node_queue {

// Linux XP2 RVA 0x2702f00
std::uint32_t GetSize(const std::vector<Node>& nodes) {
    return static_cast<std::uint32_t>(nodes.size());
}

// Linux XP2 RVA 0x2704a40
bool IsEmpty(const std::vector<Node>& nodes) {
    return nodes.empty();
}

// Linux XP2 RVA 0x2af4a10
const Node* Front(const std::vector<Node>& nodes) {
    return nodes.empty() ? nullptr : &nodes.front();
}

// Linux XP2 RVA 0x2da3150
Node* Front(std::vector<Node>& nodes) {
    return nodes.empty() ? nullptr : &nodes.front();
}

// Linux XP2 RVA 0x2da3140
void PushBack(std::vector<Node>& nodes, const Node& node) {
    nodes.push_back(node);
}

// Linux XP2 RVA 0x2dba400
void PushFront(std::vector<Node>& nodes, const Node& node) {
    nodes.insert(nodes.begin(), node);
}

// Linux XP2 RVA 0x2da3170
void Remove(std::vector<Node>& nodes, const Node* slot) {
    const auto found = std::find_if(nodes.begin(), nodes.end(),
        [slot](const Node& node) { return &node == slot; });
    if (found != nodes.end()) nodes.erase(found);
}

} // namespace node_queue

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

// Linux XP2 RVA 0x2d95650
std::uint32_t BaseHandler::GetHash() const {
    return hash;
}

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

std::uint32_t Manager::FormationFriendlyCount() const {
    return moves && moves->formation_friendly_count
        ? moves->formation_friendly_count(*this) : context.friendly_count;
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
        if (manager.FormationFriendlyCount() > context.plot_unit_limit) {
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
    const auto* handler = context.registry
        ? context.registry->GetHandlerFromHash(move_to_hash) : nullptr;
    if (context.registry ? !handler : context.move_to_id < 0) return {};
    Request request{{GetOperationType(context)}};
    request.parameters = handler ? handler->MakeParameters() : MoveTo{}.MakeParameters();
    request.parameters->target = {x, y};
    request.parameters->modifiers = request.flags = flags;
    return request;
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

// Linux XP2 RVA 0x26b17f0
void PathNode::Clear() {
    x = y = -1;
    data1_q8 = data2 = flags = 0;
}

// Linux XP2 RVA 0x26b17d0
PathNode::PathNode() { Clear(); }

// Linux XP2 RVA 0x2a52740
PathNode& PathNode::operator=(const movement::PathNode& working) {
    x = working.x;
    y = working.y;
    data1_q8 = working.remaining_q8;
    data2 = working.turn;
    flags = 0;
    return *this;
}

// Linux XP2 RVA 0x26b1010
PlotCoord PathNode::GetLocation() const {
    return {x, y};
}

// Linux XP2 RVA 0x2da4de0
std::int32_t PathNode::GetTurn() const {
    return data2;
}

// Linux XP2 RVA 0x27b3af0
std::int32_t PathNode::GetTurns() const {
    return data2;
}

// Linux XP2 RVA 0x294ac10
bool PathNode::GetFlag(std::int32_t mask) const {
    return (flags & mask) != 0;
}

// Linux XP2 RVA 0x294af90
void PathNode::SetFlag(std::int32_t mask) {
    flags |= mask;
}

// Linux XP2 RVA 0x2a51c90
void PathCache::CopyPath(const movement::PathNode* last) {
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
const std::vector<PathNode>& PathCache::GetPathNodeArray() const { return path; }

// Linux XP2 RVA 0x293da00
const PathNode* PathCache::GetPathLastNode() const {
    return path.empty() ? nullptr : &path.front();
}

// Linux XP2 RVA 0x293d970
const Map::Plot* PathCache::GetPathLastPlot(const Map& map) const {
    if (path.empty()) return nullptr;
    return map.GetPlot(path.front().x, path.front().y);
}

// Linux XP2 RVA 0x293d9c0
const PathNode* PathCache::GetPathFirstNode() const {
    if (path.empty()) {
        return nullptr;
    }
    return path.size() == 1 ? &path.front() : &path[path.size() - 2];
}

// Linux XP2 RVA 0x293d910
const Map::Plot* PathCache::GetPathFirstPlot(const Map& map) const {
    const auto* node = GetPathFirstNode();
    return node ? map.GetPlot(node->x, node->y) : nullptr;
}

// Linux XP2 RVA 0x2a51d40
const PathNode* PathCache::GetTurnDest(std::int32_t turn) const {
    for (std::size_t i = path.size(); i > 0; --i) {
        if (path[i - 1].data2 == turn && (i == 1 || path[i - 2].data2 > turn)) {
            return &path[i - 1];
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c439a0
void Operations::SetLocation(PlotCoord value) {
    location = value;
}

// Linux XP2 RVA 0x294ac00
bool FormationState::IsEvaluatingOperation() const {
    return evaluating;
}

namespace {

Manager* first_combat_unit(const FormationState& group) {
    for (auto id : group.formation.members) {
        auto* member = group.find(id);
        if (!member) {
            throw std::invalid_argument("combat lookup requires all formation members");
        }
        if (fortify::IsCombat(member->unit)) {
            return member;
        }
    }
    return nullptr;
}

}  // namespace

// Linux XP2 RVA 0x293cc70
const Manager* FormationState::GetCombatUnit() const {
    return first_combat_unit(*this);
}

// Linux XP2 RVA 0x293ccf0
Manager* FormationState::EditCombatUnit() {
    return first_combat_unit(*this);
}

// Linux XP2 RVA 0x293cbd0
std::size_t FormationState::GetUnits(std::vector<Manager*>& out) const {
    out.clear();
    for (const auto member : formation.members) {
        if (auto* manager = find(member)) {
            out.push_back(manager);
        }
    }
    return out.size();
}

namespace {

MoveServices& require_services(const Manager& actor) {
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

void MoveServices::BindPlacement(const movement::Placement& rules) {
    if (!finder || &rules.units != &player.units) {
        throw std::invalid_argument("placement needs a finder and the same live unit map");
    }
    rules.BindPath(finder->path);
    placement_rules = &rules;
    slowed_by_zoc = [&rules](auto from, auto to, auto dest) {
        return rules.IsSlowedByZOC(from, to, dest);
    };
    in_zoc = [&rules](auto pos) { return rules.IsSlowedByZOC(pos, pos, std::nullopt); };
    validate = rules.Validator();
    water = finder->path.queries.water;
    friendly_count = [&rules](const Manager& actor) {
        const auto list = rules.occupants(actor.operations.location, actor.unit.layer);
        return rules.GetFriendlyUnitsOfTypeCount(actor.unit, list, false);
    };
    formation_friendly_count = [&rules](const Manager& actor) {
        const auto list = rules.occupants(actor.operations.location, actor.unit.layer);
        return rules.GetFriendlyUnitsOfTypeCount(list, false);
    };
    best_defender = [&rules](auto dest) {
        return rules.GetBestDefender(dest, -1, rules.owner, nullptr, 0x101) != nullptr;
    };
    enemy_city = [&rules](auto dest) { return rules.IsEnemyCity(dest, rules.owner); };
    enemy_at = [&rules](const Manager& actor, auto dest) {
        return rules.IsEnemyAt(actor.unit, dest);
    };
}

MoveExecution::MoveExecution(const Manager& actor)
    : world(require_services(actor)), group(*actor.formation), cache(*actor.cache),
      context(actor.context), id(*actor.unit.formation) {}

std::int32_t MoveExecution::Valid(PlotCoord location, std::uint32_t options) const {
    return group.formation.IsValidLocation(world.player.units, location, options, nullptr,
                                           INT32_MAX, {}, world.validate);
}

// Linux XP2 RVA 0x294a150
SearchResult MoveExecution::GeneratePathTo(PlotCoord dest, std::uint32_t flags, bool reuse) const {
    if (!world.finder) {
        throw std::invalid_argument("Move To requires a formation pathfinder");
    }
    const movement::PathFormation input{&group.formation, world.player.units, context.owner,
                                        world.tribe, context.player_human, context.plot_unit_limit};
    const bool found = world.finder->GeneratePath(input, group.location, dest, flags, reuse);
    return {found, world.finder->last_node};
}

// Linux XP2 RVA 0x2948e60
void MoveExecution::AddPathMetaData(PathCache* output) const {
    auto& path = output ? output->path : cache.path;
    const auto hidden = [&](const PathNode& node) {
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
std::int32_t MoveExecution::GetPathTurns(const movement::PathNode* last) {
    return last ? last->turn : INT32_MAX;
}

// Linux XP2 RVA 0x2948b90
bool MoveExecution::GeneratePath(PathCache* output, PlotCoord dest, std::uint32_t flags,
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

// Linux XP2 RVA 0x2948a30
std::int32_t MoveExecution::TestMoveTo(PathCache* output, PlotCoord dest, std::uint32_t flags) const {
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
std::int32_t MoveExecution::TestMoveTo(const Map::Plot* dest, std::uint32_t flags) {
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
std::int32_t MoveExecution::SetUnit(Manager& member, PlotCoord dest, std::uint32_t options,
                                   std::uint32_t validate) {
    if (world.placement) return world.placement(member, dest, options, validate);
    return initialization::UnitPlacement(member, world).Set(dest, options, validate);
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
    return plot && world.in_zoc(plot->location);
}

// Local extraction of the reverse occupant loop in Formation::Movement::MoveTo.
void MoveExecution::ResolveCaptures(PlotCoord entered, PlotCoord target) {
    auto& combat = world.captures;
    const auto& occupants = combat.occupants(entered);
    for (auto i = occupants.size(); i > 0; --i) {
        auto* other = occupants.at(i - 1);
        if (!other || other->operations.IsDelayedDeath() || fortify::IsCombat(other->unit) ||
            other->context.spy || !combat.at_war(context.owner, other->context.owner)) {
            continue;
        }
        auto* attacker = group.EditCombatUnit();
        if (!attacker || combat.try_capture(*other, *attacker, other->operations.location)) {
            continue;
        }
        combat.kill(*other, true, context.owner);
        combat.notify(*other, *attacker, 0x3f11d594, target);
        if (combat.religious_strength(*other) > 0) {
            const auto religion = combat.religion(*other);
            combat.impact(-1, religion, group.location, context.owner, true);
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
            !world.best_defender(dest) && !world.enemy_city(dest) && Valid(dest, 1) == 1) {
            flags |= 0x10;
        }
        const auto option = (flags >> 4) & 1u;
        // A naval member can separate on land when the relaxed check succeeds.
        if (Valid(to, option) != 1 && formation.GetMovesRemaining() > 0 &&
            formation.IncludesUnitOfDomain(player.units, 0) && !world.water(to) &&
            Valid(to, option | 0x80) == 1) {
            std::vector<Manager*> members;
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
            std::vector<Manager*> members;
            if (group.GetUnits(members)) {
                members.front()->Add(skip_turn::MoveTo::MakeRequest(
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
        step.MovementCost(!(flags & 0x800) && world.slowed_by_zoc(from, to, dest), flags);
    if (formation.HasMoved() && cost > formation.GetMovesRemaining()) {
        group.CompleteMovement();
        resume();
        return -1;
    }
    auto validation = movement::MoveOptionsToPlacementValidateOptions(flags);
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

// Linux XP2 RVA 0x2da4380
bool MoveTo::Update(Manager& manager, const Node& node, ProcessingData& data) const {
    MoveExecution execution(manager);
    const auto& context = manager.context;
    auto& world = *manager.moves;
    if (node.push_turn == context.turn) {
        std::vector<Manager*> members;
        (void)manager.formation->GetUnits(members);
        for (auto* member : members) {
            if (&member->unit != &manager.unit) {
                member->Clear();
                member->SetActivityType(awake);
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
                } else if (world.enemy_at(manager, next->GetLocation())) {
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
    } else if ((world.friendly_count(manager) <= context.plot_unit_limit &&
               world.validate(manager.unit, here, 0, nullptr, INT32_MAX, {})) || data.teleported) {
        data.last_valid_location = here;
    } else if (data.done && data.last_valid_location.IsValid()) {
        execution.SetUnit(manager, data.last_valid_location, 1, 0);
    }
    return false;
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
    if (!node_queue::GetSize(queue) || operations.GetAt(0)->runtime_id == requested) {
        return true;
    }
    const auto* handler = FindHandler(operations.GetAt(0)->runtime_id);
    return !handler || handler->CanBeInterrupted();
}

// Linux XP2 RVA 0x2da20f0
bool Manager::CanStart(const Operation& request, std::optional<PlotCoord> plot,
                       bool visible_only, unit_operations::Results* results) const {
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
    if (context.disabled_operations
            ? context.disabled_operations->IsOperationDisabled(request.runtime_id)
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
    // A handler can shift or empty the queue before returning false. XP2
    // removes by slot address, which no longer matches anything when empty.
    if (index < queue.size()) {
        const auto* slot = &queue[index];
        if (slot == node_queue::Front(queue)) Deactivate();
        node_queue::Remove(queue, slot);
    } else if (index != 0) {
        throw std::out_of_range("expected a queued operation");
    }
    if (!node_queue::GetSize(queue) && cache) {
        cache->ClearPathCache();
    }
}

// Linux XP2 RVA 0x2da1cc0
void Manager::PopFront() {
    const auto& queue = operations.queue;
    const auto* front = node_queue::Front(queue);
    if (!front) return;
    if (!FrontHandler().Deactivate(*this, *front)) {
        DeleteNode(0);
    }
    if (!node_queue::GetSize(queue)) {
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
    node_queue::PushBack(operations.queue, node);
    Send({EventType::inserted, 0, id});
    return node_queue::GetSize(operations.queue) == 1 && activate ? Activate() : Result::queued;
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
        if (node_queue::IsEmpty(queue)) {
            SetActivityType(awake);
            break;
        }
        if (data.steps >= 100) {
            break;
        }
        if ((unit.CanMove() || formation_can_move()) && !IsDoingPartialMove() &&
            FrontHandler().Update(*this, *node_queue::Front(queue), data)) {
            break;
        }
        if (!data.done && !data.segment_done && !node_queue::IsEmpty(queue)) {
            FrontHandler().CheckComplete(*this, *node_queue::Front(queue), data);
        }
        if (node_queue::IsEmpty(queue)) {
            break;
        }
        if (data.action && (data.done || data.segment_done || !formation_can_move()) &&
            context.visible_to_any_human(operations.location)) {
            UpdateTimer(data.steps);
            // ShouldShowMoves always returns false in this build.
        }
        if (data.done) {
            FrontHandler().TimerComplete(*this, *node_queue::Front(queue), data);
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

// Linux XP2 RVA 0x2702cd0
bool Operations::HasPendingOperations() const {
    return node_queue::GetSize(queue) != 0;
}

// Linux XP2 RVA 0x2c28180
bool Manager::IsFormationMemberReadyToMove(const Manager* member) {
    if (!member) return true;
    const auto& ops = member->operations;
    return !ops.IsDelayedDeath() && member->unit.CanMove() && !ops.HasPendingOperations() &&
           member->unit.activity == awake && ops.GetAutomateType() == -1 && !ops.IsBusy();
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
bool BaseHandler::CheckAutoStart(Manager&, const Node&, StartData&) const {
    return true;
}

// Linux XP2 RVA 0x2da18b0
void Manager::UpdateAutomation() {
    SetTimer(0);
    if (operations.queue.empty() || operations.IsDelayedDeath()) return;
    StartData data;
    if (FrontHandler().CheckAutoStart(*this, operations.queue.front(), data)) {
        Activate();
    } else if (data.remove) {
        Clear();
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
    return Execute(SkipTurn::MakeRequest(context));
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

#if 0 // XP2 scaffold
// GameCore::Messages::UnitOperation
// XP2 pending 0x28079d0
c6::skip_turn::UnitOperation::~UnitOperation() {
    throw "TODO: reconstruct 0x28079d0";
}
// XP2 pending 0x2d28d70
c6::skip_turn::UnitOperation::~UnitOperation() {
    throw "TODO: reconstruct 0x2d28d70";
}
// XP2 pending 0x2d28b30
void c6::skip_turn::UnitOperation::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    throw "TODO: reconstruct 0x2d28b30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::CInstance
// XP2 pending 0x2c12ad0
GameCore::Unit::CInstance::~CInstance() {
    throw "TODO: reconstruct 0x2c12ad0";
}
// XP2 pending 0x2c12b40
GameCore::Unit::CInstance::~CInstance() {
    throw "TODO: reconstruct 0x2c12b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::BaseHandler
// XP2 pending 0x2d95600
c6::skip_turn::BaseHandler::BaseHandler() {
    throw "TODO: reconstruct 0x2d95600";
}
// XP2 pending 0x2d95620
c6::skip_turn::BaseHandler::~BaseHandler() {
    throw "TODO: reconstruct 0x2d95620";
}
// XP2 pending 0x2d96880
c6::skip_turn::BaseHandler::~BaseHandler() {
    throw "TODO: reconstruct 0x2d96880";
}
// XP2 pending 0x2d95d10
GameCore::SharedParameters::Instance * c6::skip_turn::BaseHandler::EditParameters(GameCore::SharedParameters::Instance * pkParameters) const {
    throw "TODO: reconstruct 0x2d95d10";
}
// XP2 pending 0x2d95d20
const GameCore::SharedParameters::Instance * c6::skip_turn::BaseHandler::GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const {
    throw "TODO: reconstruct 0x2d95d20";
}
// XP2 pending 0x2d96840
Localization::String c6::skip_turn::BaseHandler::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    throw "TODO: reconstruct 0x2d96840";
}
// XP2 pending 0x2d96860
Localization::String c6::skip_turn::BaseHandler::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    throw "TODO: reconstruct 0x2d96860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Manager
// XP2 pending 0x2da2e10
c6::skip_turn::Manager::Manager() {
    throw "TODO: reconstruct 0x2da2e10";
}
// XP2 pending 0x2da3230
c6::skip_turn::Manager::~Manager() {
    throw "TODO: reconstruct 0x2da3230";
}
// XP2 pending 0x2da3260
c6::skip_turn::Manager::~Manager() {
    throw "TODO: reconstruct 0x2da3260";
}
// XP2 pending 0x2da1260
const GameCore::Unit::Operations::Manager & c6::skip_turn::Manager::Get() {
    throw "TODO: reconstruct 0x2da1260";
}
// XP2 pending 0x2da1280
GameCore::Unit::Operations::Manager & c6::skip_turn::Manager::Edit() {
    throw "TODO: reconstruct 0x2da1280";
}
// XP2 pending 0x2da12a0
void c6::skip_turn::Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    throw "TODO: reconstruct 0x2da12a0";
}
// XP2 pending 0x2da1320
GameCore::Unit::Operations::Manager * c6::skip_turn::Manager::CreateComponent() {
    throw "TODO: reconstruct 0x2da1320";
}
// XP2 pending 0x2da16b0
const char * c6::skip_turn::Manager::GetHandlerName(GameCore::UnitOperationTypes eOperation) const {
    throw "TODO: reconstruct 0x2da16b0";
}
// XP2 pending 0x2da2d40
Localization::String c6::skip_turn::Manager::GetOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkUnit) const {
    throw "TODO: reconstruct 0x2da2d40";
}
// XP2 pending 0x2da2da0
Localization::String c6::skip_turn::Manager::GetOperationDetailText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    throw "TODO: reconstruct 0x2da2da0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::MoveTo
// XP2 pending 0x2da4df0
c6::skip_turn::MoveTo::~MoveTo() {
    throw "TODO: reconstruct 0x2da4df0";
}
// XP2 pending 0x2d9cb60
c6::skip_turn::MoveTo::ClassParameters * c6::skip_turn::MoveTo::EditParameters(GameCore::SharedParameters::Instance * pkParameters) const {
    throw "TODO: reconstruct 0x2d9cb60";
}
// XP2 pending 0x2d9cb70
const c6::skip_turn::MoveTo::ClassParameters * c6::skip_turn::MoveTo::GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const {
    throw "TODO: reconstruct 0x2d9cb70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Node
// XP2 pending 0x2bea5d0
GameCore::Unit::Operations::Node & c6::skip_turn::Node::operator=(GameCore::Unit::Operations::Node &&) {
    throw "TODO: reconstruct 0x2bea5d0";
}
// XP2 pending 0x2c3eef0
c6::skip_turn::Node::Node(GameCore::Unit::Operations::Node &&) {
    throw "TODO: reconstruct 0x2c3eef0";
}
// XP2 pending 0x2da4200
c6::skip_turn::Node::Node(const GameCore::Unit::Operations::Node &) {
    throw "TODO: reconstruct 0x2da4200";
}
// XP2 pending 0x2dba540
GameCore::Unit::Operations::Node & c6::skip_turn::Node::operator=(const GameCore::Unit::Operations::Node &) {
    throw "TODO: reconstruct 0x2dba540";
}
// XP2 pending 0x2da6a40
AutoVariableString c6::skip_turn::Node::toString() const {
    throw "TODO: reconstruct 0x2da6a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SkipTurn
// XP2 pending 0x2daca60
c6::skip_turn::SkipTurn::~SkipTurn() {
    throw "TODO: reconstruct 0x2daca60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>
// XP2 pending 0x2c3eb40
GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::~Queue() {
    throw "TODO: reconstruct 0x2c3eb40";
}
// XP2 pending 0x2c3ec10
GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> & GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::operator=(GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4> &&) {
    throw "TODO: reconstruct 0x2c3ec10";
}
// XP2 pending 0x2da6a30
GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Queue() {
    throw "TODO: reconstruct 0x2da6a30";
}
// XP2 pending 0x20e0720
GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::NodeArrayIterator GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Begin() const {
    throw "TODO: reconstruct 0x20e0720";
}
// XP2 pending 0x20e0730
GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::NodeArrayIterator GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::End() const {
    throw "TODO: reconstruct 0x20e0730";
}
// XP2 pending 0x21a3a70
void GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Clear() {
    throw "TODO: reconstruct 0x21a3a70";
}
// XP2 pending 0x2da6ad0
AutoVariableString GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::toString() const {
    throw "TODO: reconstruct 0x2da6ad0";
}
#endif // XP2 scaffold
