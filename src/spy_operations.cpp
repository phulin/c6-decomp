#include "c6/spy_operations.hpp"

#include "c6/contact.hpp"
#include "c6/fortify.hpp"
#include "c6/pillage.hpp"
#include "c6/teleport_operations.hpp"
#include "c6/unit_activation.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6 {

// Linux XP2 RVA 0x2af5120
MissionHistoryRecord::MissionHistoryRecord()
    : name(-1), operation(-1), city(0), target(-1), plot(-1), turn(-1), result(-1),
      escape_result(-1), level(1), extra(-1) {}

// Linux XP2 RVA 0x27cf250
const std::vector<MissionHistoryRecord>& PlayerEspionage::GetMissionHistories() const {
    return history;
}

// Linux XP2 RVA 0x2af39e0
void PlayerEspionage::AddSpyMission(const spy_operations::Types& types, std::int32_t turn,
        std::int32_t name, std::uint32_t operation, WorkerCityID city, std::int32_t plot,
        std::int32_t result, std::int32_t level, std::int32_t extra) {
    MissionHistoryRecord row;
    row.name = name;
    row.operation = types.GetIndex(operation);
    row.target = city.owner;
    row.plot = plot;
    row.city = city.id;
    row.result = result;
    row.level = level;
    row.extra = extra;
    row.turn = turn;
    history.push_back(row);
    if (result != 2 && result != 4 && report_mission)
        report_mission(0x19087a58, 0x81c5bd7e, owner, static_cast<std::int32_t>(history.size() - 1));
}

// Linux XP2 RVA 0x2af3ae0
void PlayerEspionage::UpdateWithEscapeResult(std::int32_t name, std::int32_t operation,
        WorkerCityID city, std::int32_t result, std::int32_t level) {
    for (auto index = history.size(); index > 0; --index) {
        auto& row = history[index - 1];
        if (row.name != name || row.operation != operation ||
            row.target != city.owner || row.city != city.id) continue;
        row.escape_result = result;
        row.level = std::max(row.level, level);
        if (report_mission)
            report_mission(0x19087a58, 0x81c5bd7e, owner, static_cast<std::int32_t>(index - 1));
        return;
    }
}

namespace spy_operations {

// Linux XP2 RVA 0x29588b0
Id Types::GetTypeIndex(Hash value) const {
    if (value < definitions.size()) return Id(value);
    return IsHash(value) ? Id(definitions.FindIndex(value)) : -1;
}

// Linux XP2 RVA 0x2952c30
Id Types::GetIndex(Hash value) const {
    return GetTypeIndex(value);
}

// Linux XP2 RVA 0x20b3e00
Id Types::GetTurns(Hash index) const {
    return turns.at(index);
}

// Linux XP2 RVA 0x2c160b0
void UnitEspionage::SetOperation(Hash value) {
    spy.experience.unit.operations.espionage_operation = types.GetIndex(value);
}

// Linux XP2 RVA 0x2c162c0
void UnitEspionage::AddEspionageTimeReduction(Hash value, Id amount) {
    const auto operation = types.GetIndex(value);
    auto it = std::ranges::find(reductions, operation, &Reduction::operation);
    if (it == reductions.end()) reductions.push_back({operation, amount});
    else it->amount = Id(Hash(it->amount) + amount);
}

// Linux XP2 RVA 0x2c16340
void UnitEspionage::RemoveEspionageTimeReduction(Hash value, Id amount) {
    const auto operation = types.GetIndex(value);
    auto old = std::move(reductions);
    reductions.clear();
    for (auto row : old) {
        if (row.operation == operation) {
            row.amount = Id(Hash(row.amount) - amount);
            if (!row.amount) continue;
        }
        reductions.push_back(row);
    }
}

// Linux XP2 RVA 0x2c16420
Id UnitEspionage::GetEspionageTimeReduction(Hash value) const {
    const auto operation = types.GetIndex(value);
    // The equality branch at 0x2c16475 advances the iterator.
    for (auto row : reductions) if (row.operation != operation) return row.amount;
    return 0;
}

// Linux XP2 RVA 0x2bea320
void UnitEspionage::SetOperationEndTurn(Id value) { end_turn = value; }

// Linux XP2 RVA 0x27048f0
Id UnitEspionage::GetOperationEndTurn() const { return end_turn; }

// Linux XP2 RVA 0x2bea330
void UnitEspionage::SetOperationEndDestination(PlotCoord value) { destination = value; }

// Linux XP2 RVA 0x27048d0
PlotCoord UnitEspionage::GetOperationEndDestination() const { return destination; }

// Linux XP2 RVA 0x2bea2a0
void UnitEspionage::SetIsEscaping(bool value) { escaping = value; }

// Linux XP2 RVA 0x2704940
bool UnitEspionage::IsEscapingSpy() const { return escaping; }

// Linux XP2 RVA 0x2b59760
void UnitEspionage::SetEscapeRoute(Id value) { escape_route = value; }

// Linux XP2 RVA 0x2bea2b0
Id UnitEspionage::GetEscapeRoute() const { return escape_route; }

// Linux XP2 RVA 0x2bea2f0
void UnitEspionage::ChangeSiphonedGold(Id amount) { gold = Id(Hash(gold) + amount); }

// Linux XP2 RVA 0x2bea2c0
Id UnitEspionage::GetSiphonedGold() const { return gold; }

// Linux XP2 RVA 0x2bea300
void UnitEspionage::SetStolenBoost(Id value) { stolen_boost = value; }

// Linux XP2 RVA 0x2bea2d0
Id UnitEspionage::GetStolenBoost() const { return stolen_boost; }

// Linux XP2 RVA 0x2bea310
void UnitEspionage::SetStolenGreatWork(Id value) { great_work = value; }

// Linux XP2 RVA 0x2bea2e0
Id UnitEspionage::GetStolenGreatWork() const { return great_work; }

namespace {
using teleport_operations::GetOperation;
using teleport_operations::IsSpy;

auto& grants(const World& world) { return world.placement.terrain.builder.game.grants; }
const auto& plots(const World& world) { return world.placement.terrain.builder.yields; }

const plot_yield::Plot* tile(const World& world, PlotCoord p) {
    const auto& rules = plots(world);
    const auto* plot = rules.map.GetPlot(p);
    return plot ? &rules.plots.at(plot->index) : nullptr;
}

Id plot_owner(const World& world, const ops::Manager& actor) {
    const auto* plot = tile(world, actor.operations.location);
    if (!plot) throw std::invalid_argument("mission requires a deployed spy");
    return plot->owner;
}

const found_city::Record* owning_city(const World& world, const plot_yield::Plot* plot) {
    if (!plot) return nullptr;
    const auto id = teleport_operations::GetOwningCity(*plot);
    return world.placement.GetCity(id.owner, id.id);
}

const initialization::StartingUnit* listening(const World& world, Id player, Id other, bool level) {
    const auto& state = grants(world);
    for (const auto& [id, unit] : state.players.at(player).units) {
        const auto& queue = unit.operations;
        if (queue.IsDelayedDeath() || (level && unit.type == -1) ||
            !IsSpy(state.types.at(unit.type)) || (level && !queue.location.IsValid())) continue;
        const auto* plot = tile(world, queue.location);
        if (!plot || plot->owner != other || !queue.HasPendingOperations()) continue;
        if (queue.queue.front().runtime_id == SpyListeningPost::GetOperationType(world.registry))
            return &unit;
    }
    return nullptr;
}

void visibility(World& world, const ops::Manager& actor, Id target) {
    world.contacts.relations.player(actor.context.owner).RecheckVisibilityOn(target, world.contacts);
}

void notify(World& world, const ops::Manager& actor, Hash type, bool by_location) {
    const auto& context = actor.context;
    const auto& player = world.players.at(context.owner);
    if (!player.notify) return;
    Notification note{.type = type};
    if (by_location) note.location = actor.operations.location;
    else note.target = {static_cast<std::int16_t>(context.owner), 1, context.unit_id};
    player.notify(context.owner, note);
}
} // namespace

void World::BindVisibility() const {
    contacts.spying_level = [this](Id owner, Id target) { return GetSpyingOnLevel(owner, target); };
}

UnitEspionage& World::unit(const ops::Manager& actor) {
    auto& state = units.at(actor.context.owner).at(actor.context.unit_id);
    if (&state.spy.experience.unit.operations != &actor.operations)
        throw std::invalid_argument("spy and manager must share the operation queue");
    return state;
}

void BindTurnStart(UnitStart& start) {
    start.other_handler = [previous = std::move(start.other_handler)](UnitStartActor& actor, Hash hash) {
        auto& manager = actor.operations;
        const auto index = manager.operations.queue.front().runtime_id;
        const auto* handler = dynamic_cast<const SpyBaseHandler*>(manager.context.handlers.at(index));
        if (handler) return handler->TurnStartCheck(&manager);
        if (previous) return previous(actor, hash);
        throw std::invalid_argument("unsupported turn start handler");
    };
}

// Linux XP2 RVA 0x2af1f90
Id World::GetSpyingOnLevel(Id player, Id target) const {
    const auto* spy = listening(*this, player, target, true);
    return spy ? units.at(player).at(spy->id).spy.experience.GetLevel() : 0;
}

// Linux XP2 RVA 0x2af2440
Id World::GetSpyNameIndex(Id player, Id target) const {
    const auto* spy = listening(*this, player, target, false);
    return spy ? spy->citizen_name : -1;
}

// Linux XP2 RVA 0x2be9ff0
bool World::DoesPlayerHaveMissionUnderwayAt(Id player, Id operation, PlotCoord where) const {
    const auto& state = grants(*this);
    for (const auto& [id, spy] : state.players.at(player).units) {
        const auto& queue = spy.operations;
        if (queue.IsDelayedDeath() || !IsSpy(state.types.at(spy.type))) continue;
        const auto* plot = plots(*this).map.GetPlot(queue.location);
        if (plot && plot->location == where && GetOperation(queue) == operation) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2be7bd0
bool World::IsCityCenterContaminated(const found_city::Record* city) const {
    if (!city) return false;
    const auto& rows = plots(*this).defs.districts;
    const auto it = std::ranges::find(rows, plot_yield::city_center, &plot_yield::District::hash);
    if (it == rows.end()) return false;
    const auto* districts = city->queue.effects.districts;
    if (!districts) throw std::invalid_argument("missing city district manager");
    return districts->IsContaminated(Id(it - rows.begin()));
}

// Linux XP2 RVA 0x2be6760
Id World::GetTimeToComplete(Hash value, const ops::Manager& actor) const {
    const auto* def = types.definitions.Find(value);
    if (!def) return 0;
    auto turns = types.GetTurns(def->GetCollectionIndex());
    const auto owner = actor.context.owner;
    auto reduction = units.at(owner).at(actor.context.unit_id).GetEspionageTimeReduction(value);
    const auto& state = grants(*this);
    const auto target = plot_owner(*this, actor);
    if (state.players.at(owner).culture.IsDominantOver(target))
        reduction = Id(Hash(reduction) + dominance_reduction);
    if (reduction > 0) turns = Id((100u - reduction) * Hash(turns)) / 100;
    return AdjustWholeForGameSpeed(state.economic, turns);
}

// Linux XP2 RVA 0x2be75c0
void World::JumpToCityCenter(ops::Manager& actor, Hash operation) const {
    const auto* plot = tile(*this, actor.operations.location);
    if (!plot) return;
    if (const auto* city = owning_city(*this, plot))
        placement.SetUnit(actor, city->identity.location, 0, 0);
    else kill(operation, actor);
}

// Linux XP2 RVA 0x2be7f20
void World::ResetSpyData(ops::Manager& actor) {
    auto& state = unit(actor);
    state.ChangeSiphonedGold(Id(0u - state.GetSiphonedGold()));
    state.SetStolenBoost(-1);
    state.SetStolenGreatWork(-1);
    state.SetOperation(UINT32_MAX);
    state.SetOperationEndTurn(0);
    state.SetOperationEndDestination({-9999, -9999});
    state.SetIsEscaping(false);
    state.SetEscapeRoute(-1);
}

// Linux XP2 RVA 0x2be7c90
void World::AbortMission(Hash /*operation*/, ops::Manager& actor) {
    if (!tile(*this, actor.operations.location)) return;
    JumpToCityCenter(actor, UINT32_MAX);
    actor.SetActivityType(ops::awake);
    ResetSpyData(actor);
    actor.Send({ops::EventType(0xfa75d2aa)});
    actor.Send({ops::EventType(0x3b38bbc1), 0xeed2453f});
    notify(*this, actor, PlayerEspionage::mission_aborted, false);
}

// Linux XP2 RVA 0x2bea220
void PopFront(std::vector<ops::Node>& queue) {
    if (queue.size() < 2) queue.clear();
    else queue.erase(queue.begin());
}

// Linux XP2 RVA 0x2dadb00
SpyBaseHandler::SpyBaseHandler(World& state, Hash value) : BaseHandler(value), world(state) {}

bool SpyBaseHandler::CanStart(const ops::Manager* actor, const ops::Operation& request,
        std::optional<PlotCoord> plot, bool visible) const {
    return !actor || CanStart(*actor, request, plot, visible);
}

namespace {
const plot_yield::Plot* eligible_plot(const World& world, const ops::Manager& actor,
                                      std::optional<PlotCoord> target) {
    const auto& types = grants(world).types;
    const auto type = Hash(actor.unit.type);
    if (type < types.size() && !IsSpy(types[type])) return nullptr;
    if (!actor.operations.location.IsValid() || !target || !target->IsValid()) return nullptr;
    const auto* plot = tile(world, *target);
    return plot && teleport_operations::IsCity(*plot, plots(world).defs) ? plot : nullptr;
}

bool allied(const World& world, Id player, Id other) {
    const auto& relations = world.contacts.relations;
    return relations.player(player).HasAllied(other, relations);
}

bool has_sources(const World& world, const ops::Manager& actor, const found_city::Record* city) {
    const auto& player = world.players.at(actor.context.owner);
    return player.GetSourceTurnsRemaining(city ? &city->key : nullptr, actor.context.turn) > 0;
}

void begin_mission(World& world, Hash hash, ops::Manager& actor, ops::StartData& start) {
    const auto turns = world.GetTimeToComplete(hash, actor);
    auto& state = world.unit(actor);
    state.SetOperation(hash);
    state.SetOperationEndTurn(Id(Hash(actor.context.turn) + turns));
    visibility(world, actor, plot_owner(world, actor));
    start.action = true;
    actor.Send({ops::EventType::started, hash});
}

void finish_moves(ops::Manager& actor) {
    if (!actor.moves) throw std::invalid_argument("spy mission requires movement services");
    actor.moves->player.FinishUnitMoves(actor.context.unit_id, actor.moves->reports);
}

void end_mission(UnitEspionage& state) {
    state.SetOperation(UINT32_MAX);
    state.SetOperationEndTurn(0);
}
} // namespace

// Linux XP2 RVA 0x2daf710
bool SpyGainSources::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2daf740
std::unique_ptr<SpyGainSources> SpyGainSources::Create(World& world) {
    return std::make_unique<SpyGainSources>(world);
}

// Linux XP2 RVA 0x2daf7b0
Id SpyGainSources::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2daf7e0
SpyGainSources::SpyGainSources(World& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x2db0090
Hash SpyGainSources::GetOperationHash() { return 0xed72b77d; }

// Linux XP2 RVA 0x2db1380
bool SpyListeningPost::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2db13b0
std::unique_ptr<SpyListeningPost> SpyListeningPost::Create(World& world) {
    return std::make_unique<SpyListeningPost>(world);
}

// Linux XP2 RVA 0x2db1420
Id SpyListeningPost::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db1450
SpyListeningPost::SpyListeningPost(World& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x2db1c10
Hash SpyListeningPost::GetOperationHash() { return 0xc70c4768; }

// Linux XP2 RVA 0x2dbde90
bool xp1::SpyGainSources::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dbdec0
std::unique_ptr<xp1::SpyGainSources> xp1::SpyGainSources::Create(World& world) {
    return std::make_unique<SpyGainSources>(world);
}

// Linux XP2 RVA 0x2dbdf30
Id xp1::SpyGainSources::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbdf60
xp1::SpyGainSources::SpyGainSources(World& state) : spy_operations::SpyGainSources(state) {}

// Linux XP2 RVA 0x2dbe160
Hash xp1::SpyGainSources::GetOperationHash() { return 0xed72b77d; }

// Linux XP2 RVA 0x2dbe600
bool xp1::SpyListeningPost::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dbe630
std::unique_ptr<xp1::SpyListeningPost> xp1::SpyListeningPost::Create(World& world) {
    return std::make_unique<SpyListeningPost>(world);
}

// Linux XP2 RVA 0x2dbe6a0
Id xp1::SpyListeningPost::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbe6d0
xp1::SpyListeningPost::SpyListeningPost(World& state) : spy_operations::SpyListeningPost(state) {}

// Linux XP2 RVA 0x2dbe8a0
Hash xp1::SpyListeningPost::GetOperationHash() { return 0xc70c4768; }

// Linux XP2 RVA 0x2daf810
bool SpyGainSources::CanStart(const ops::Manager& actor, const ops::Operation&,
        std::optional<PlotCoord> target, bool) const {
    const auto* plot = eligible_plot(world, actor, target);
    const auto owner = actor.context.owner;
    if (!plot || plot->owner == owner || allied(world, plot->owner, owner)) return false;
    const auto* city = owning_city(world, plot);
    return !has_sources(world, actor, city) && !world.IsCityCenterContaminated(city);
}

// Linux XP2 RVA 0x2dbdf90
bool xp1::SpyGainSources::CanStart(const ops::Manager& actor, const ops::Operation&,
        std::optional<PlotCoord> target, bool) const {
    const auto* plot = eligible_plot(world, actor, target);
    const auto owner = actor.context.owner;
    if (!plot || GetOperation(actor.operations) != -1 || plot->owner == owner ||
        allied(world, plot->owner, owner) ||
        world.contacts.game.config.slots.at(plot->owner).level == contact::minor) return false;
    const auto* city = owning_city(world, plot);
    if (!city || has_sources(world, actor, city) || world.IsCityCenterContaminated(city)) return false;
    return !world.DoesPlayerHaveMissionUnderwayAt(owner, GetOperationType(world.registry),
                                                   city->identity.location);
}

// Linux XP2 RVA 0x2daf960
void SpyGainSources::Start(ops::Manager& actor, const ops::Node&, ops::StartData& data) const {
    begin_mission(world, GetHash(), actor, data);
}

// Linux XP2 RVA 0x2dafa50
bool SpyGainSources::Update(ops::Manager& actor, const ops::Node&, ops::ProcessingData& data) const {
    finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2dafa70
bool SpyGainSources::CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2dafa80
bool SpyGainSources::TurnStartCheck(ops::Manager* actor) const {
    if (!actor) return false;
    const auto* city = owning_city(world, tile(world, actor->operations.location));
    if (!city) return false;
    if (allied(world, actor->context.owner, city->key.owner)) {
        world.AbortMission(GetHash(), *actor);
        return true;
    }
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2dafb60
Id SpyGainSources::GetTimeToComplete(const ops::Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2dafd50
void SpyGainSources::ResolveOperation(ops::Manager& actor) const {
    const auto* city = owning_city(world, tile(world, actor.operations.location));
    const auto* def = world.types.definitions.Find(GetHash());
    actor.SetActivityType(ops::awake);
    if (city && def) {
        auto& player = world.players.at(actor.context.owner);
        player.AddCityWithSources(city->key, actor.context.turn, world.types.GetTurns(def->index),
                                  world.duration_multiplier, grants(world).economic);
        notify(world, actor, 0xb0314391, true);
    }
    end_mission(world.unit(actor));
}

// Linux XP2 RVA 0x2db0020
bool SpyGainSources::Deactivate(ops::Manager& actor, const ops::Node& node) const {
    world.JumpToCityCenter(actor, GetHash());
    actor.SetActivityType(ops::awake);
    world.ResetSpyData(actor);
    return BaseHandler::Deactivate(actor, node);
}

// Linux XP2 RVA 0x2db1480
bool SpyListeningPost::CanStart(const ops::Manager& actor, const ops::Operation&,
        std::optional<PlotCoord> target, bool) const {
    const auto* plot = eligible_plot(world, actor, target);
    const auto owner = actor.context.owner;
    if (!plot || plot->owner == owner || allied(world, plot->owner, owner)) return false;
    return !world.IsCityCenterContaminated(world.placement.GetCityAt(*target));
}

// Linux XP2 RVA 0x2dbe700
bool xp1::SpyListeningPost::CanStart(const ops::Manager& actor, const ops::Operation&,
        std::optional<PlotCoord> target, bool) const {
    const auto* plot = eligible_plot(world, actor, target);
    const auto owner = actor.context.owner;
    if (!plot || GetOperation(actor.operations) != -1 || plot->owner == owner ||
        world.contacts.game.config.slots.at(plot->owner).level == contact::minor ||
        allied(world, plot->owner, owner)) return false;
    const auto* city = world.placement.GetCityAt(*target);
    if (!city || world.IsCityCenterContaminated(city)) return false;
    return !world.DoesPlayerHaveMissionUnderwayAt(owner, GetOperationType(world.registry),
                                                   city->identity.location);
}

// Linux XP2 RVA 0x2db1590
void SpyListeningPost::Start(ops::Manager& actor, const ops::Node&, ops::StartData& data) const {
    begin_mission(world, GetHash(), actor, data);
}

// Linux XP2 RVA 0x2db1680
bool SpyListeningPost::Update(ops::Manager& actor, const ops::Node&, ops::ProcessingData& data) const {
    finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2db16a0
bool SpyListeningPost::CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2db16b0
bool SpyListeningPost::TurnStartCheck(ops::Manager* actor) const {
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2db1700
void SpyListeningPost::ResolveOperation(ops::Manager& actor) const {
    const auto* city = owning_city(world, tile(world, actor.operations.location));
    if (!city) {
        actor.SetActivityType(ops::awake);
        end_mission(world.unit(actor));
        return;
    }
    const auto index = plots(world).map.GetPlotIndex(city->identity.location);
    notify(world, actor, 0xb391ca56, false);
    end_mission(world.unit(actor));
    PopFront(actor.GetQueue());
    world.ResetSpyData(actor);
    actor.SetActivityType(ops::awake);
    visibility(world, actor, plot_owner(world, actor));
    const auto& xp = world.unit(actor).spy.experience;
    world.players.at(actor.context.owner).AddSpyMission(world.types, actor.context.turn,
        xp.unit.citizen_name, GetHash(), city->key, index, 5, xp.GetLevel(), -1);
}

// Linux XP2 RVA 0x2db1a60
Id SpyListeningPost::GetTimeToComplete(const ops::Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2db1b10
bool SpyListeningPost::Deactivate(ops::Manager& actor, const ops::Node& node) const {
    const auto saved = node;
    world.JumpToCityCenter(actor, UINT32_MAX);
    actor.SetActivityType(ops::awake);
    world.ResetSpyData(actor);
    PopFront(actor.GetQueue());
    const auto* plot = tile(world, actor.operations.location);
    const auto& players = plots(world).players;
    if (plot && players.IsValid(actor.context.owner) && players.IsValid(plot->owner))
        visibility(world, actor, plot->owner);
    return BaseHandler::Deactivate(actor, saved);
}

} // namespace spy_operations
} // namespace c6
