#include "c6/spy_operations.hpp"

#include "c6/contact.hpp"
#include "c6/city_yield.hpp"
#include "c6/diplomatic_collections.hpp"
#include "c6/disaster_damage.hpp"
#include "c6/elimination.hpp"
#include "c6/envoy_orders.hpp"
#include "c6/eras.hpp"
#include "c6/fortify.hpp"
#include "c6/governors.hpp"
#include "c6/pillage.hpp"
#include "c6/relics.hpp"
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

// Linux XP2 RVA 0x2af3190
std::int32_t PlayerEspionage::GetCounterSpyYieldAwardPerLevel(std::int32_t yield) const {
    std::uint32_t total = 0;
    for (const auto& award : counter_yields) {
        if (award.yield != yield || award.divisor <= 0) continue;
        const auto amount = std::int32_t(std::uint32_t(award.amount) << 8);
        const auto divisor = std::int32_t(std::uint32_t(award.divisor) << 8);
        if (!divisor) throw std::invalid_argument("counter yield divisor overflows Q8");
        total += (std::int64_t(amount) * 256) / divisor;
    }
    return std::int32_t(total);
}

// Linux XP2 RVA 0x2db58c0
std::int32_t PlayerEspionage::GetExtraStealTechBoosts() const { return extra_boosts; }

namespace spy_operations {

// Linux XP2 RVA 0x2be6300
void EspionageRules::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2be6310
void EspionageRules::InitializePostLoad() {}

// Linux XP2 RVA 0x2bea510
Hash EspionageRules::GetID() const { return 0x34668093; }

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

// Linux XP2 RVA 0x2c16000
void UnitEspionage::Initialize() {
    // The parent is bound at construction.
    Reset();
}

// Linux XP2 RVA 0x2c16040
void UnitEspionage::Reset() {
    bonuses.clear();
    reductions.clear();
    spy.experience.unit.operations.espionage_operation = -1;
    end_turn = 0;
    destination = {-9999, -9999};
    escaping = counterspy_entire_city = false;
    establish_reduction = escape_boost = boost_all = nerf_all_enemies = adjacent_level_boost = 0;
    escape_route = stolen_boost = great_work = -1;
    gold = 0;
}

// Linux XP2 RVA 0x2c160c0
void UnitEspionage::AddEspionageBonus(Hash value, bool offensive, Id amount) {
    const auto operation = types.GetIndex(value);
    for (auto& row : bonuses) {
        if (row.operation != operation || row.offensive != offensive) continue;
        row.amount = Id(Hash(row.amount) + amount);
        return;
    }
    bonuses.push_back({operation, offensive, amount});
}

// Linux XP2 RVA 0x2c16140
void UnitEspionage::RemoveEspionageBonus(Hash value, bool offensive, Id amount) {
    const auto operation = types.GetIndex(value);
    auto old = std::move(bonuses);
    bonuses.clear();
    for (auto row : old) {
        if (row.operation == operation && row.offensive == offensive) {
            row.amount = Id(Hash(row.amount) - amount);
            if (!row.amount) continue;
        }
        bonuses.push_back(row);
    }
}

// Linux XP2 RVA 0x2421040
void UnitEspionage::ChangeEscapeBoost(Id delta) { escape_boost = Id(Hash(escape_boost) + delta); }

// Linux XP2 RVA 0x2bea410
Id UnitEspionage::GetEscapeBoost() const { return escape_boost; }

// Linux XP2 RVA 0x242b1f0
void UnitEspionage::ChangeBoostAllSpies(Id delta) { boost_all = Id(Hash(boost_all) + delta); }

// Linux XP2 RVA 0x2af4a30
Id UnitEspionage::GetBoostAllSpies() const { return boost_all; }

// Linux XP2 RVA 0x242b200
void UnitEspionage::ChangeNerfAllEnemySpies(Id delta) { nerf_all_enemies = Id(Hash(nerf_all_enemies) + delta); }

// Linux XP2 RVA 0x2af4a40
Id UnitEspionage::GetNerfAllEnemySpies() const { return nerf_all_enemies; }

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
        if (plot && plot->location == where && GetOperation(spy.GetEspionage()) == operation) return true;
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
void World::JumpToCityCenter(ops::Manager& actor, Hash operation) {
    const auto* plot = tile(*this, actor.operations.location);
    if (!plot) return;
    if (const auto* city = owning_city(*this, plot))
        placement.SetUnit(actor, city->identity.location, 0, 0);
    else if (kill) kill(operation, actor);
    else KillSpy(operation, actor, nullptr);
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

void World::BindAllianceDisplacement() {
    contacts.relations.effects.displace_spies = [this](WorkerCityID city, Id visitor) {
        const auto& source = contacts.relations.sources.at(city.owner);
        DisplaceSpiesOnAlliance(&source.cities->cities.at(city.id), visitor);
    };
}

// Linux XP2 RVA 0x2be9b90
void World::DisplaceSpiesOnAlliance(const found_city::Record* city, Id player) {
    if (city && player != -1)
        DisplacePlayerSpiesFromCity(city, player, DisplacementReason::alliance);
}

// Linux XP2 RVA 0x2be9bb0
void World::DisplacePlayerSpiesFromCity(const found_city::Record* city, Id player,
                                        DisplacementReason /*only selects localized text*/) {
    if (!city || player == -1) return;
    auto& roster = grants(*this);
    for (auto& [id, spy] : roster.players.at(player).units) {
        if (spy.operations.IsDelayedDeath() || Hash(spy.type) >= roster.types.size() ||
            !IsSpy(roster.types[spy.type])) continue;
        const auto* plot = tile(*this, spy.operations.location);
        if (!plot || teleport_operations::GetOwningCity(*plot) != city->GetComponentID()) continue;

        auto& actor = manager(player, id);
        actor.Clear();
        actor.SetActivityType(ops::awake);
        ResetSpyData(actor);
        auto& owner = players.at(player);
        if (const auto home = owner.capital()) {
            placement.SetUnit(actor, *home, 0, 0);
            notify(*this, actor, 0xb89fc9cc, true);
        } else {
            owner.destroy(unit(actor).spy, true, -1);
        }
    }
}

// Linux XP2 RVA 0x2be9f80
void World::DisplaceSpiesOnCityCapture(const found_city::Record* city) {
    for (const Id player : grants(*this).game.GetAliveMajorIDs())
        DisplacePlayerSpiesFromCity(city, player, DisplacementReason::city_captured);
}

// Linux XP2 RVA 0x2be9fe0
void World::DisplaceSpiesOnCityDestroy(const found_city::Record* city) {
    DisplaceSpiesOnCityCapture(city);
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
    if (!actor) return hash == SpyGainSources::GetOperationHash() || hash == SpyListeningPost::GetOperationHash();
    return CanStart(*actor, request, plot, visible);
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

// Linux XP2 RVA 0x2db24b0
bool SpySabotageProduction::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2db24e0
std::unique_ptr<SpySabotageProduction> SpySabotageProduction::Create(World& world) {
    return std::make_unique<SpySabotageProduction>(world);
}

// Linux XP2 RVA 0x2db2550
Id SpySabotageProduction::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db2580
SpySabotageProduction::SpySabotageProduction(World& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x20b3de0
Hash SpySabotageProduction::GetOperationHash() { return 0x09c1ecc1; }

// Linux XP2 RVA 0x2dae5e0
bool SpyDisruptRocketry::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dae610
std::unique_ptr<SpyDisruptRocketry> SpyDisruptRocketry::Create(World& world) {
    return std::make_unique<SpyDisruptRocketry>(world);
}

// Linux XP2 RVA 0x2dae680
Id SpyDisruptRocketry::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dae6b0
SpyDisruptRocketry::SpyDisruptRocketry(World& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x20b3e20
Hash SpyDisruptRocketry::GetOperationHash() { return 0xc31647e8; }

// Linux XP2 RVA 0x2db00c0
bool SpyGreatWorkHeist::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2db00f0
std::unique_ptr<SpyGreatWorkHeist> SpyGreatWorkHeist::Create(World& world) {
    return std::make_unique<SpyGreatWorkHeist>(world);
}

// Linux XP2 RVA 0x2db0160
Id SpyGreatWorkHeist::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db0190
SpyGreatWorkHeist::SpyGreatWorkHeist(World& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x2db1350
Hash SpyGreatWorkHeist::GetOperationHash() { return 0x1cf0d742; }

// Linux XP2 RVA 0x2db1c40
bool SpyRecruitPartisans::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2db1c70
std::unique_ptr<SpyRecruitPartisans> SpyRecruitPartisans::Create(World& world) {
    return std::make_unique<SpyRecruitPartisans>(world);
}

// Linux XP2 RVA 0x2db1ce0
Id SpyRecruitPartisans::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db1d10
SpyRecruitPartisans::SpyRecruitPartisans(World& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x20b3e10
Hash SpyRecruitPartisans::GetOperationHash() { return 0xd575985b; }

// Linux XP2 RVA 0x2db35c0
bool SpySiphonFunds::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2db35f0
std::unique_ptr<SpySiphonFunds> SpySiphonFunds::Create(World& world) {
    return std::make_unique<SpySiphonFunds>(world);
}

// Linux XP2 RVA 0x2db3660
Id SpySiphonFunds::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db3690
SpySiphonFunds::SpySiphonFunds(World& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x20b3df0
Hash SpySiphonFunds::GetOperationHash() { return 0x223eea54; }

// Linux XP2 RVA 0x2db45b0
bool SpyStealTechBoost::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2db45e0
std::unique_ptr<SpyStealTechBoost> SpyStealTechBoost::Create(World& world) {
    return std::make_unique<SpyStealTechBoost>(world);
}

// Linux XP2 RVA 0x2db4650
Id SpyStealTechBoost::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db4680
SpyStealTechBoost::SpyStealTechBoost(World& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x20b3dc0
Hash SpyStealTechBoost::GetOperationHash() { return 0xd8687469; }

// Linux XP2 RVA 0x2dc08d0
bool xp1::SpySabotageProduction::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dc0900
std::unique_ptr<xp1::SpySabotageProduction> xp1::SpySabotageProduction::Create(World& world) {
    return std::make_unique<SpySabotageProduction>(world);
}

// Linux XP2 RVA 0x2dc0970
Id xp1::SpySabotageProduction::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc09a0
xp1::SpySabotageProduction::SpySabotageProduction(World& state) : spy_operations::SpySabotageProduction(state) {}

// Linux XP2 RVA 0x2dc0cb0
Hash xp1::SpySabotageProduction::GetOperationHash() { return 0x09c1ecc1; }

// Linux XP2 RVA 0x2dbaa50
bool xp1::SpyDisruptRocketry::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dbaa80
std::unique_ptr<xp1::SpyDisruptRocketry> xp1::SpyDisruptRocketry::Create(World& world) {
    return std::make_unique<SpyDisruptRocketry>(world);
}

// Linux XP2 RVA 0x2dbaaf0
Id xp1::SpyDisruptRocketry::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbab20
xp1::SpyDisruptRocketry::SpyDisruptRocketry(World& state) : spy_operations::SpyDisruptRocketry(state) {}

// Linux XP2 RVA 0x2dbae40
Hash xp1::SpyDisruptRocketry::GetOperationHash() { return 0xc31647e8; }

// Linux XP2 RVA 0x2dbe190
bool xp1::SpyGreatWorkHeist::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dbe1c0
std::unique_ptr<xp1::SpyGreatWorkHeist> xp1::SpyGreatWorkHeist::Create(World& world) {
    return std::make_unique<SpyGreatWorkHeist>(world);
}

// Linux XP2 RVA 0x2dbe230
Id xp1::SpyGreatWorkHeist::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbe260
xp1::SpyGreatWorkHeist::SpyGreatWorkHeist(World& state) : spy_operations::SpyGreatWorkHeist(state) {}

// Linux XP2 RVA 0x2dbe5d0
Hash xp1::SpyGreatWorkHeist::GetOperationHash() { return 0x1cf0d742; }

// Linux XP2 RVA 0x2dbf9e0
bool xp1::SpyRecruitPartisans::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dbfa10
std::unique_ptr<xp1::SpyRecruitPartisans> xp1::SpyRecruitPartisans::Create(World& world) {
    return std::make_unique<SpyRecruitPartisans>(world);
}

// Linux XP2 RVA 0x2dbfa80
Id xp1::SpyRecruitPartisans::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbfab0
xp1::SpyRecruitPartisans::SpyRecruitPartisans(World& state) : spy_operations::SpyRecruitPartisans(state) {}

// Linux XP2 RVA 0x2dc08a0
Hash xp1::SpyRecruitPartisans::GetOperationHash() { return 0xd575985b; }

// Linux XP2 RVA 0x2dc0ce0
bool xp1::SpySiphonFunds::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dc0d10
std::unique_ptr<xp1::SpySiphonFunds> xp1::SpySiphonFunds::Create(World& world) {
    return std::make_unique<SpySiphonFunds>(world);
}

// Linux XP2 RVA 0x2dc0d80
Id xp1::SpySiphonFunds::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc0db0
xp1::SpySiphonFunds::SpySiphonFunds(World& state) : spy_operations::SpySiphonFunds(state) {}

// Linux XP2 RVA 0x2dc10c0
Hash xp1::SpySiphonFunds::GetOperationHash() { return 0x223eea54; }

// Linux XP2 RVA 0x2dc10f0
bool xp1::SpyStealTechBoost::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dc1120
std::unique_ptr<xp1::SpyStealTechBoost> xp1::SpyStealTechBoost::Create(World& world) {
    return std::make_unique<SpyStealTechBoost>(world);
}

// Linux XP2 RVA 0x2dc1190
Id xp1::SpyStealTechBoost::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc11c0
xp1::SpyStealTechBoost::SpyStealTechBoost(World& state) : spy_operations::SpyStealTechBoost(state) {}

// Linux XP2 RVA 0x2dc15b0
Hash xp1::SpyStealTechBoost::GetOperationHash() { return 0xd8687469; }

namespace {
const DistrictProduction& district_manager(const found_city::Record& city) {
    if (const auto* districts = city.queue.effects.districts) return *districts;
    throw std::invalid_argument("missing spy target districts");
}

plot_yield::CityState district_view(const found_city::Record& city, const DistrictProduction& manager) {
    plot_yield::CityState view{city.key};
    for (const auto* district : manager.districts)
        view.districts.push_back(district ? &district->state : nullptr);
    return view;
}

bool has_district(const found_city::Record& city, Id type) {
    const auto& manager = district_manager(city);
    return district_view(city, manager).HasDistrict(manager.world.defs, type, true, true);
}

const found_city::Record* current_city(const World& world, const ops::Manager& actor) {
    return owning_city(world, tile(world, actor.operations.location));
}

Id distance(const World& world, PlotCoord a, PlotCoord b) {
    const auto& map = plots(world).map;
    return Map::GetPlotDistance(a, b, map.GetGridWidth(), map.GetGridHeight(), map.IsWrapX(), map.IsWrapY());
}

Id home_bonus(const World& world, Id owner, bool offense) {
    const auto& roster = grants(world);
    Hash total = 0;
    for (const auto& [id, unit] : roster.players.at(owner).units) {
        if (unit.operations.IsDelayedDeath() || !IsSpy(roster.types.at(unit.type))) continue;
        const auto* plot = tile(world, unit.operations.location);
        if (!plot || plot->owner != owner) continue;
        const auto& state = world.units.at(owner).at(id);
        total += offense ? state.GetBoostAllSpies() : state.GetNerfAllEnemySpies();
    }
    return Id(total);
}

void notify_at(World& world, Id player, Hash type, PlotCoord where) {
    const auto& send = world.players.at(player).notify;
    if (send) send(player, Notification{.type = type, .location = where});
}
} // namespace

// Linux XP2 RVA 0x2be7b20
void World::JumpToDistrict(ops::Manager& actor, Id type) {
    const auto* plot = tile(*this, actor.operations.location);
    if (!plot) return;
    const auto* city = owning_city(*this, plot);
    const auto* district = city ? district_manager(*city).GetDistrict(type, true) : nullptr;
    if (district) placement.SetUnit(actor, district->GetLocation(plots(*this).map), 0, 0);
    else if (kill) kill(UINT32_MAX, actor);
    else KillSpy(UINT32_MAX, actor, nullptr);
}

// Linux XP2 RVA 0x2be7c30
bool World::IsRequiredDistrictContaminated(const found_city::Record* city, Id type) const {
    if (!city) return false;
    const auto& districts = district_manager(*city);
    return districts.IsContaminated(districts.player.GetBuildDistrict(type));
}

// Linux XP2 RVA 0x2c16240
Id UnitEspionage::GetEspionageBonus(Hash value, bool offensive) const {
    const auto operation = types.GetIndex(value);
    for (const auto& bonus : bonuses)
        if (bonus.operation == operation && bonus.offensive == offensive) return bonus.amount;
    return 0;
}

// Linux XP2 RVA 0x2be6850
UnitEspionage* World::GetCounterSpy(PlotCoord where) {
    const auto* plot = tile(*this, where);
    if (!plot || plot->owner == -1) return nullptr;
    const auto& roster = grants(*this);
    for (const auto& [id, unit] : roster.players.at(plot->owner).units) {
        const auto& queue = unit.operations;
        if (queue.IsDelayedDeath() || !IsSpy(roster.types.at(unit.type))) continue;
        const auto* origin = tile(*this, queue.location);
        if (!origin || !queue.HasPendingOperations() ||
            queue.queue.front().runtime_id != SpyCounterspy::GetOperationType(registry)) continue;
        auto& state = units.at(plot->owner).at(id);
        if (distance(*this, where, queue.location) < 2 ||
            (state.IsCounterspyEntireCity() && teleport_operations::GetOwningCity(*origin) ==
                                             teleport_operations::GetOwningCity(*plot))) return &state;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2af2160
Id World::GetPromotionGlobalOffenseBonus(Id player) const { return home_bonus(*this, player, true); }

// Linux XP2 RVA 0x2af22d0
Id World::GetPromotionGlobalDefenseBonus(Id player) const { return home_bonus(*this, player, false); }

// Linux XP2 RVA 0x2be9530
Id World::ComputeNeededDieRoll(Hash operation, const ops::Manager& actor,
        const UnitEspionage* counter, PlotCoord where) const {
    const auto* origin = tile(*this, actor.operations.location);
    if (!origin || !types.definitions.Find(operation)) return 0;
    const auto& def = types.missions.at(operation);
    const auto player = actor.context.owner;
    const auto& spy = units.at(player).at(actor.context.unit_id);
    Hash bonus = (Hash(spy.spy.experience.GetLevel()) - 1) * def.level_change;
    bonus += spy.GetEspionageBonus(operation, true);
    const auto* plot = tile(*this, where);
    if (plot && players.at(player).IsCityWithSources({plot->owner, plot->city_id}))
        bonus += source_bonus;
    bonus += players.at(player).GetGlobalOffenseBonus();
    bonus += GetPromotionGlobalOffenseBonus(player);
    if (counter) {
        const auto& xp = counter->spy.experience;
        Hash level = xp.GetLevel();
        const auto boost = counter->GetCounterSpyAdjacentLevelBoost();
        if (boost > 0 && distance(*this, where, xp.unit.operations.location) < 2) level += boost;
        bonus -= def.enemy_change;
        bonus -= counter->GetEspionageBonus(operation, false);
        bonus -= (level - 1) * def.enemy_level_change;
    }
    if (!plots(*this).players.GetValidPlayer(origin->owner)) return 0;
    bonus -= GetPromotionGlobalDefenseBonus(origin->owner);
    if (plot) {
        if (plot->owner != -1) {
            bonus -= players.at(plot->owner).GetGlobalDefenseBonus();
            auto it = districts.find(origin->owner);
            if (it != districts.end()) {
                for (const auto* district : it->second) {
                    const auto amount = district->GetWithinOneHexEspionageDefenseBonus();
                    if (district->state.complete && !district->IsPillaged() && amount > 0 &&
                        distance(*this, where, district->GetLocation(plots(*this).map)) <= 1)
                        bonus -= amount;
                }
            }
        }
        if (const auto* city = owning_city(*this, plot)) bonus -= city->GetEspionageDefenseBonus();
    }
    return Id(Hash(def.base_probability) - bonus);
}

// Linux XP2 RVA 0x2be98f0
Id World::GetNumRollsForResult(Id low, Id high) {
    static constexpr auto counts = [] {
        std::array<Id, 19> rolls{};
        for (Id a = 1; a <= 6; ++a)
            for (Id b = 1; b <= 6; ++b)
                for (Id c = 1; c <= 6; ++c) ++rolls[a + b + c];
        return rolls;
    }();
    Id count = 0;
    for (Id i = low; i <= high; ++i) count += counts.at(i);
    return count;
}

// Linux XP2 RVA 0x2be6470
std::array<Id, 6> World::GetResultsArray(Hash operation, const ops::Manager& actor,
        const UnitEspionage* counter, PlotCoord where) const {
    const Hash roll = ComputeNeededDieRoll(operation, actor, counter, where);
    const Id first[] = {3, std::clamp(Id(roll - 7), 4, 14), std::clamp(Id(roll - 5), 5, 15),
        std::clamp(Id(roll - 3), 6, 16), std::clamp(Id(roll - 2), 7, 17), std::clamp(Id(roll), 8, 18), 19};
    std::array<Id, 6> weights{};
    for (Id i = 5; i >= 0; --i) weights[i] = GetNumRollsForResult(first[i], first[i + 1] - 1);
    return weights;
}

// Linux XP2 RVA 0x2be6620
Id World::GetResultProbability(Id result, Hash operation, const ops::Manager& actor,
        const UnitEspionage* counter, PlotCoord where) const {
    const auto hash = registry.GetHandlerHash(Id(operation));
    switch (hash) {
    case 0xed72b77d: // Gain Sources
    case 0xc70c4768: // Listening Post
        return result == 5 ? 256 : 0;
    case 0x8c676517: // Zombify
    case 0x96b7df5a: // Fabricate Scandal
    case 0xa5d4e1a9: // Foment Unrest
    case 0xc08a9ad9: // Neutralize Governor
    case 0xc31647e8: // Disrupt Rocketry
    case 0xd575985b: // Recruit Partisans
    case 0xd8687469: // Steal Tech Boost
    case 0xf4921fdc: // Breach Dam
    case 0x09c1ecc1: // Sabotage Production
    case 0x1cf0d742: // Great Work Heist
    case 0x223eea54: { // Siphon Funds
        const auto count = GetResultsArray(hash, actor, counter, where).at(result);
        return Id((float(count) / 216.0f) * 256.0f);
    }
    default:
        return 256;
    }
}

// Linux XP2 RVA 0x2be6350
Id World::GetEspionageResult(Hash operation, const ops::Manager& actor, const UnitEspionage* counter) const {
    const auto weights = GetResultsArray(operation, actor, counter, actor.operations.location);
    world::EventChoices choices;
    for (Id i = 0; i < 6; ++i) choices.weights.push_back({i, weights[i]});
    return choices.ChooseByWeight(grants(*this).game.gameplay);
}

// Linux XP2 RVA 0x2bea3f0
Id EscapeRules::BaseChance() const { return base_chance; }

// Linux XP2 RVA 0x2bea400
Id EscapeRules::LevelBoost() const { return level_boost; }

// Linux XP2 RVA 0x2bea420
Id EscapeRules::CounterspyLevelModifier() const { return counterspy_modifier; }

// Linux XP2 RVA 0x2bea430
Id EscapeRules::PoliceCorrectModifier() const { return police_modifier; }

// Linux XP2 RVA 0x2be9920
Id World::ComputeEscapeNeededDieRoll(const UnitEspionage& spy, const UnitEspionage* counter,
                                     bool police) const {
    Hash bonus = (Hash(spy.spy.experience.GetLevel()) - 1) * escape_rules.LevelBoost();
    bonus += spy.GetEscapeBoost();
    if (counter)
        bonus += (Hash(counter->spy.experience.GetLevel()) - 1) * escape_rules.CounterspyLevelModifier();
    if (police) bonus += escape_rules.PoliceCorrectModifier();
    return Id(Hash(escape_rules.BaseChance()) - bonus);
}

// Linux XP2 RVA 0x2be74c0
std::array<Id, 6> World::GetEscapeResultsArray(const UnitEspionage& spy,
                                              const UnitEspionage* counter, bool police) const {
    const Hash roll = ComputeEscapeNeededDieRoll(spy, counter, police);
    std::array<Id, 6> weights{};
    weights[2] = GetNumRollsForResult(Id(roll), 18);
    weights[1] = GetNumRollsForResult(Id(roll - 2), Id(roll - 1));
    weights[0] = GetNumRollsForResult(3, Id(roll - 3));
    return weights;
}

// Linux XP2 RVA 0x2be73c0
Id World::GetEscapeResult(const UnitEspionage& spy, const UnitEspionage* counter, bool police) const {
    const auto weights = GetEscapeResultsArray(spy, counter, police);
    world::EventChoices choices;
    for (Id i = 0; i < 6; ++i) choices.weights.push_back({i, weights[i]});
    return choices.ChooseByWeight(grants(*this).game.gameplay);
}

// Linux XP2 RVA 0x2be8b40
void World::LevelUpSpy(ops::Manager& actor) {
    auto& xp = unit(actor).spy.experience;
    if (xp.GetLevel() < max_level) xp.ChangeExperience(xp.GetExperienceForNextLevel());
}

// Linux XP2 RVA 0x2be8070
void World::ResetFailedSpy(Hash /*operation*/, ops::Manager& actor) {
    if (!tile(*this, actor.operations.location)) return;
    JumpToCityCenter(actor, UINT32_MAX);
    actor.SetActivityType(ops::awake);
    ResetSpyData(actor);
    actor.Send({ops::EventType(0xfa75d2aa)});
    notify(*this, actor, 0xfb7aadb4, false);
}

// Linux XP2 RVA 0x26ae240
void World::AwardCounterYield(const UnitEspionage* spy, Id target) const {
    if (!spy || target == -1) return;
    const auto level = spy->spy.experience.GetLevel();
    auto& state = grants(*this);
    const auto& defender = players.at(target);
    for (Id yield = 0; yield < std::ssize(plots(*this).defs.yields); ++yield) {
        const auto amount = state.economic.AdjustForGameSpeed(defender.GetCounterSpyYieldAwardPerLevel(yield));
        if (amount > 0) state.GrantYield(target, yield, Id(Hash(amount) * level), plots(*this).defs.types);
    }
}

// Linux XP2 RVA 0x2aaf220
void World::AddEspionageIncursion(Id target, Id player, Id turn) {
    if (contacts.relations.IsAtWar(target, player)) return;
    contacts.relations.player(target).AddIncursionData(player, 0xc298a89c, turn);
    if (incursion_signal) incursion_signal(target, player);
}

// Linux XP2 RVA 0x2be7650
void World::KillSpy(Hash /*operation*/, ops::Manager& actor, const UnitEspionage* counter) {
    const auto* plot = tile(*this, actor.operations.location);
    if (!plot) return;
    const auto* city = owning_city(*this, plot);
    const auto owner = actor.context.owner;
    const auto target = city ? city->key.owner : owner;
    actor.Send({ops::EventType(0xc1300ee7)});
    const auto where = actor.operations.location;
    placement.terrain.builder.game.DelayedDestroy(&unit(actor).spy.experience.unit);
    if (casualty_report) casualty_report(0x8282be20, 0x2abc3323, owner,
                                         counter ? counter->spy.experience.unit.owner : -1, -1);
    notify_at(*this, owner, 0x97fde83a, where);
    notify_at(*this, target, 0x303db0e1, where);
    if (city && plots(*this).players.IsValid(city->key.owner))
        AddEspionageIncursion(city->key.owner, owner, actor.context.turn);
}

// Linux XP2 RVA 0x2be82d0
void World::CaptureSpy(Hash /*operation*/, ops::Manager& actor, const UnitEspionage* /*counter*/) {
    const auto* city = current_city(*this, actor);
    if (!city) return;
    const auto where = actor.operations.location;
    const auto owner = actor.context.owner;
    auto& spy = unit(actor).spy;
    auto& player = players.at(owner);
    const auto& state = grants(*this);
    captivity.at(city->key.owner).AddCapturedSpy(spy.experience, state);
    player.MoveSpyOffMap(spy, state.types.at(spy.experience.unit.type).hash, -1, {-9999, -9999});
    if (casualty_report) casualty_report(0x8282be20, 0x71fac12e, owner, city->key.owner,
                                         Id(player.GetNumSpiesOffMap() - 1));
    notify_at(*this, owner, 0xfbfbde2b, where);
    notify_at(*this, city->key.owner, 0xfc87bcf9, where);
    if (capture_signal) capture_signal(owner, city->key, true);
    AddEspionageIncursion(city->key.owner, owner, actor.context.turn);
}

// Linux XP2 RVA 0x2be8800
void World::RewardCounterSpy(Hash /*operation*/, Id /*result*/, ops::Manager& actor) {
    const auto* plot = plots(*this).map.GetPlot(actor.operations.location);
    if (!plot) return;
    const auto* city = current_city(*this, actor);
    if (!city) throw std::invalid_argument("counterspy requires a city");
    JumpToCityCenter(actor, UINT32_MAX);
    LevelUpSpy(actor);
    PopFront(actor.GetQueue());
    ResetSpyData(actor);
    actor.SetActivityType(ops::awake);
    const auto& xp = unit(actor).spy.experience;
    players.at(actor.context.owner).AddSpyMission(types, actor.context.turn, xp.unit.citizen_name,
        SpyCounterspy::GetOperationType(registry), city->key, plot->index, 5, xp.GetLevel(), -1);
    actor.Send({ops::EventType(0xfa75d2aa)});
    notify(*this, actor, 0xdd8850e6, true);
}

namespace {
const plot_yield::Plot* foreign_city(const World& world, const ops::Manager& actor,
        std::optional<PlotCoord> target, bool xp1) {
    const auto* plot = eligible_plot(world, actor, target);
    const auto owner = actor.context.owner;
    if (!plot || plot->owner == owner || allied(world, plot->owner, owner)) return nullptr;
    if (xp1 && (GetOperation(actor.operations) != -1 ||
                world.contacts.game.config.slots.at(plot->owner).level == contact::minor)) return nullptr;
    return plot;
}

Id target_type(const SpyBaseHandler& handler) {
    const auto& types = handler.world.types;
    const auto mission = types.missions.find(handler.GetHash());
    return mission != types.missions.end() && types.definitions.Find(handler.GetHash())
        ? mission->second.district : -1;
}

bool list_target(const SpyBaseHandler& handler, const ops::Manager& actor,
        const DistrictWork* district, bool check_duplicate) {
    const auto& world = handler.world;
    if (!district) return false;
    if (check_duplicate && world.DoesPlayerHaveMissionUnderwayAt(actor.context.owner,
            world.registry.GetHandlerIDFromHash(handler.GetHash()), district->GetLocation(plots(world).map)))
        return false;
    if (world.target_plots) *world.target_plots = {Hash(district->plot)};
    return true;
}

bool district_target(const SpyBaseHandler& handler, const ops::Manager& actor,
        const found_city::Record* city, bool complete, bool check_duplicate) {
    const auto& world = handler.world;
    const auto type = target_type(handler);
    if (!city || type == -1 || (complete && !has_district(*city, type))) return false;
    const auto* district = district_manager(*city).GetDistrict(type, true);
    if (!district || world.IsRequiredDistrictContaminated(city, type)) return false;
    return list_target(handler, actor, district, check_duplicate);
}

bool tech_target(const SpyStealTechBoost& handler, const ops::Manager& actor,
                 std::optional<PlotCoord> target, bool visible, bool xp1) {
    auto& world = handler.world;
    const auto* plot = foreign_city(world, actor, target, xp1);
    if (!plot) return false;
    const auto owner = actor.context.owner;
    const auto& state = grants(world);
    const auto& techs = state.players.at(owner).techs;
    if (techs.GetNumTechsResearched(false) == techs.NumTechs(state.techs)) return false;
    if (visible) return true;
    if (!district_target(handler, actor, owning_city(world, plot), !xp1, xp1)) return false;
    return (xp1 ? SpyStealTechBoost::FindBestBoostToSteal(world.registry, owner, plot->owner)
                : handler.BestBoostToSteal(owner, plot->owner)) != -1;
}

void begin_district_mission(const SpyBaseHandler& handler, ops::Manager& actor, ops::StartData& data) {
    auto& world = handler.world;
    const auto hash = handler.GetHash();
    const auto district = target_type(handler);
    if (district == -1) {
        data.remove = true;
        return;
    }
    const auto turns = world.GetTimeToComplete(hash, actor);
    auto& state = world.unit(actor);
    state.SetOperation(hash);
    state.SetOperationEndTurn(Id(Hash(actor.context.turn) + turns));
    world.JumpToDistrict(actor, district);
    finish_moves(actor);
    visibility(world, actor, plot_owner(world, actor));
    data.action = true;
    actor.Send({ops::EventType::started, hash});
}

void deactivate_mission(World& world, ops::Manager& actor) {
    if (world.unit(actor).IsEscapingSpy()) return;
    world.JumpToCityCenter(actor, UINT32_MAX);
    actor.SetActivityType(ops::awake);
    world.ResetSpyData(actor);
}

void escape(World& world, ops::Manager& actor) {
    world.unit(actor).SetIsEscaping(true);
    actor.SetActivityType(ops::sleep);
    world.players.at(actor.context.owner).CheckNotifications();
}

template<class Success>
void resolve(const SpyBaseHandler& handler, ops::Manager& actor, Id extra, Success success,
             const std::function<void(const found_city::Record&)>& before_roll = {}) {
    auto& world = handler.world;
    const auto operation = handler.GetHash();
    const auto where = actor.operations.location;
    const auto* counter = world.GetCounterSpy(where);
    const auto* city = current_city(world, actor);
    auto& state = world.unit(actor);
    if (!city) {
        actor.SetActivityType(ops::awake);
        end_mission(state);
        return;
    }
    const auto index = plots(world).map.GetPlotIndex(where);
    if (before_roll) before_roll(*city);
    auto result = world.GetEspionageResult(operation, actor, counter);
    if (operation == xp1::SpyFabricateScandal::GetOperationHash() && result == 1) {
        const auto* plot = tile(world, actor.operations.location);
        if (plot && teleport_operations::IsCity(*plot, plots(world).defs) && world.IsMinor(plot->owner))
            result = 0;
    }
    switch (result) {
    case 0:
    case 1:
        world.AwardCounterYield(&state, city->key.owner);
        if (result == 0) world.KillSpy(operation, actor, counter);
        else world.CaptureSpy(operation, actor, counter);
        if (counter) {
            const auto& unit = counter->spy.experience.unit;
            world.RewardCounterSpy(operation, result, world.manager(unit.owner, unit.id));
        }
        break;
    case 2:
        escape(world, actor);
        break;
    case 3:
        world.ResetFailedSpy(operation, actor);
        break;
    case 4:
    case 5:
        extra = success(*city, result == 4);
        break;
    }
    if (!state.IsEscapingSpy()) state.SetOperation(UINT32_MAX);
    state.SetOperationEndTurn(0);
    const auto& xp = state.spy.experience;
    world.players.at(actor.context.owner).AddSpyMission(world.types, actor.context.turn,
        xp.unit.citizen_name, operation, city->key, index, result, Id(Hash(xp.GetLevel()) + xp.can_promote), extra);
}

void return_with_loot(World& world, ops::Manager& actor) {
    world.JumpToCityCenter(actor, UINT32_MAX);
    world.LevelUpSpy(actor);
    actor.SetActivityType(ops::awake);
    world.ResetSpyData(actor);
}

const disaster_damage::Manager& damage_rules(const World& world) {
    if (!world.damage) throw std::invalid_argument("missing building damage rules");
    return *world.damage;
}
} // namespace

// Linux XP2 RVA 0x20b3db0
Id CityMissionRules::ScandalBaseEnvoysRemoved() const { return base_envoys; }

// Linux XP2 RVA 0x2dbcc70
Id CityMissionRules::ScandalLevelEnvoysRemoved() const { return level_envoys; }

// Linux XP2 RVA 0x2dbde30
Id CityMissionRules::UnrestBaseLoyaltyChange() const { return base_loyalty; }

// Linux XP2 RVA 0x2dbde40
Id CityMissionRules::UnrestLevelLoyaltyChange() const { return level_loyalty; }

// Linux XP2 RVA 0x2dbde50
Id CityMissionRules::UnrestBaseIdentityChange() const { return base_identity; }

// Linux XP2 RVA 0x2dbde60
Id CityMissionRules::UnrestLevelIdentityChange() const { return level_identity; }

// Linux XP2 RVA 0x242bd20
Id CityMissionRules::NeutralizeGovernorBaseTurns() const { return base_turns; }

// Linux XP2 RVA 0x2b315d0
bool World::IsMinor(Id player) const {
    return contacts.game.config.slots.at(player).level == contact::minor;
}

// Linux XP2 RVA 0x20b3d90
Hash xp1::SpyFabricateScandal::GetOperationHash() { return 0x96b7df5a; }

// Linux XP2 RVA 0x2dbae70
bool xp1::SpyFabricateScandal::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dbaea0
std::unique_ptr<xp1::SpyFabricateScandal> xp1::SpyFabricateScandal::Create(World& world) {
    return std::make_unique<SpyFabricateScandal>(world);
}

// Linux XP2 RVA 0x2dbaf10
Id xp1::SpyFabricateScandal::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbaf40
xp1::SpyFabricateScandal::SpyFabricateScandal(World& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x2dbaf70
bool xp1::SpyFabricateScandal::CanStart(const ops::Manager& actor, const ops::Operation&,
        std::optional<PlotCoord> target, bool) const {
    const auto* plot = eligible_plot(world, actor, target);
    if (!plot || GetOperation(actor.operations) != -1 || plot->owner == actor.context.owner ||
        !world.IsMinor(plot->owner) || !HasEnvoysToRemove(actor, owning_city(world, plot))) return false;
    return !world.DoesPlayerHaveMissionUnderwayAt(actor.context.owner, GetOperationType(world.registry), *target);
}

// Linux XP2 RVA 0x2dbb0e0
void xp1::SpyFabricateScandal::Start(ops::Manager& actor, const ops::Node&, ops::StartData& data) const {
    begin_mission(world, GetHash(), actor, data);
}

// Linux XP2 RVA 0x2dbb1d0
bool xp1::SpyFabricateScandal::Update(ops::Manager& actor, const ops::Node&, ops::ProcessingData& data) const {
    finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2dbb1f0
bool xp1::SpyFabricateScandal::CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2dbb200
bool xp1::SpyFabricateScandal::TurnStartCheck(ops::Manager* actor) const {
    if (!actor) return false;
    if (!HasEnvoysToRemove(*actor, current_city(world, *actor))) {
        world.AbortMission(GetHash(), *actor);
        return true;
    }
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2dbb2b0
Id xp1::SpyFabricateScandal::GetTimeToComplete(const ops::Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2dbc800
bool xp1::SpyFabricateScandal::Deactivate(ops::Manager& actor, const ops::Node& node) const {
    deactivate_mission(world, actor);
    return BaseHandler::Deactivate(actor, node);
}

// Linux XP2 RVA 0x20b3e30
Hash xp1::SpyFomentUnrest::GetOperationHash() { return 0xa5d4e1a9; }

// Linux XP2 RVA 0x2dbcea0
bool xp1::SpyFomentUnrest::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dbced0
std::unique_ptr<xp1::SpyFomentUnrest> xp1::SpyFomentUnrest::Create(World& world) {
    return std::make_unique<SpyFomentUnrest>(world);
}

// Linux XP2 RVA 0x2dbcf40
Id xp1::SpyFomentUnrest::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbcf70
xp1::SpyFomentUnrest::SpyFomentUnrest(World& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x2dbcfa0
bool xp1::SpyFomentUnrest::CanStart(const ops::Manager& actor, const ops::Operation&,
        std::optional<PlotCoord> target, bool) const {
    if (!foreign_city(world, actor, target, true)) return false;
    return !world.DoesPlayerHaveMissionUnderwayAt(actor.context.owner, GetOperationType(world.registry), *target);
}

// Linux XP2 RVA 0x2dbd0f0
void xp1::SpyFomentUnrest::Start(ops::Manager& actor, const ops::Node&, ops::StartData& data) const {
    begin_mission(world, GetHash(), actor, data);
}

// Linux XP2 RVA 0x2dbd1e0
bool xp1::SpyFomentUnrest::Update(ops::Manager& actor, const ops::Node&, ops::ProcessingData& data) const {
    finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2dbd200
bool xp1::SpyFomentUnrest::CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2dbd210
bool xp1::SpyFomentUnrest::TurnStartCheck(ops::Manager* actor) const {
    if (!actor) return false;
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2dbd290
Id xp1::SpyFomentUnrest::GetTimeToComplete(const ops::Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2dbddb0
bool xp1::SpyFomentUnrest::Deactivate(ops::Manager& actor, const ops::Node& node) const {
    deactivate_mission(world, actor);
    return BaseHandler::Deactivate(actor, node);
}

// Linux XP2 RVA 0x20b3e90
Hash xp1::SpyNeutralizeGovernor::GetOperationHash() { return 0xc08a9ad9; }

// Linux XP2 RVA 0x2dbe8d0
bool xp1::SpyNeutralizeGovernor::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dbe900
std::unique_ptr<xp1::SpyNeutralizeGovernor> xp1::SpyNeutralizeGovernor::Create(World& world) {
    return std::make_unique<SpyNeutralizeGovernor>(world);
}

// Linux XP2 RVA 0x2dbe970
Id xp1::SpyNeutralizeGovernor::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbe9a0
xp1::SpyNeutralizeGovernor::SpyNeutralizeGovernor(World& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x2dbe9d0
bool xp1::SpyNeutralizeGovernor::CanStart(const ops::Manager& actor, const ops::Operation&,
        std::optional<PlotCoord> target, bool) const {
    const auto* city = owning_city(world, foreign_city(world, actor, target, true));
    if (!GetEnemyGovernor(city) || world.IsCityCenterContaminated(city)) return false;
    return !world.DoesPlayerHaveMissionUnderwayAt(actor.context.owner, GetOperationType(world.registry), *target);
}

// Linux XP2 RVA 0x2dbeb80
void xp1::SpyNeutralizeGovernor::Start(ops::Manager& actor, const ops::Node&, ops::StartData& data) const {
    begin_mission(world, GetHash(), actor, data);
}

// Linux XP2 RVA 0x2dbec70
bool xp1::SpyNeutralizeGovernor::Update(ops::Manager& actor, const ops::Node&, ops::ProcessingData& data) const {
    finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2dbec90
bool xp1::SpyNeutralizeGovernor::CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2dbeca0
bool xp1::SpyNeutralizeGovernor::TurnStartCheck(ops::Manager* actor) const {
    if (!actor) return false;
    if (!GetEnemyGovernor(current_city(world, *actor))) {
        world.AbortMission(GetHash(), *actor);
        return true;
    }
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2dbed50
Id xp1::SpyNeutralizeGovernor::GetTimeToComplete(const ops::Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2dbf940
bool xp1::SpyNeutralizeGovernor::Deactivate(ops::Manager& actor, const ops::Node& node) const {
    deactivate_mission(world, actor);
    return BaseHandler::Deactivate(actor, node);
}

namespace {
influence::EnvoyOrders& envoy_orders(World& world) {
    if (!world.envoys) throw std::invalid_argument("missing envoy orders for Fabricate Scandal");
    return *world.envoys;
}

void signal_success(World& world, Hash operation, Id owner, const found_city::Record& city, bool detected) {
    if (world.eras) world.eras->OnSpySuccessfulMission(owner, &city.city, detected);
    if (auto it = world.mission_success.find(operation); it != world.mission_success.end())
        it->second.Emit(owner, &city, detected);
    if (world.signal) world.signal(operation, owner, city.key, detected);
}

void signal_success(const SpyBaseHandler& handler, Id owner, const found_city::Record& city, bool detected) {
    signal_success(handler.world, handler.GetHash(), owner, city, detected);
}

void city_success(const SpyBaseHandler& handler, ops::Manager& actor, const found_city::Record& city,
                  bool detected, Hash owner_notice, Hash target_notice, std::span<const Id> recipients) {
    auto& world = handler.world;
    signal_success(handler, actor.context.owner, city, detected);
    if (!detected) world.JumpToCityCenter(actor, UINT32_MAX);
    world.LevelUpSpy(actor);
    if (!detected) {
        world.ResetSpyData(actor);
        actor.SetActivityType(ops::awake);
    }
    notify(world, actor, owner_notice, false);
    for (auto recipient : recipients) notify_at(world, recipient, target_notice, actor.operations.location);
    if (detected) escape(world, actor);
}
} // namespace

// Linux XP2 RVA 0x2dbbe70
bool xp1::SpyFabricateScandal::HasEnvoysToRemove(const ops::Manager& actor,
        const found_city::Record* city) const {
    return city && envoy_orders(world).GetEnemyNonVirtualTokensReceived(city->key.owner, actor.context.owner) > 0;
}

// Linux XP2 RVA 0x2dbbec0
std::vector<Id> xp1::SpyFabricateScandal::RemoveGovernors(const ops::Manager& actor,
        const found_city::Record& city) const {
    std::vector<Id> removed;
    for (auto owner : grants(world).game.lists.majors) {
        if (owner == actor.context.owner) continue;
        auto& manager = world.governors.at(owner);
        const auto* governor = manager.GetAssignedGovernor(city.key);
        if (!governor || governor->type == -1) continue;
        if (auto* editable = manager.EditGovernor(governor->type)) {
            manager.UnassignGovernor(*editable, false, true);
            removed.push_back(owner);
        }
    }
    return removed;
}

// Linux XP2 RVA 0x2dbbfc0
std::vector<Id> xp1::SpyFabricateScandal::RemoveEnvoys(const ops::Manager& actor,
        const found_city::Record& city) const {
    const auto& rules = world.city_rules;
    const auto level = world.unit(actor).spy.experience.GetLevel();
    const Id amount = Id(Hash(rules.ScandalBaseEnvoysRemoved()) + Hash(level) * rules.ScandalLevelEnvoysRemoved());
    const auto target = city.key.owner;
    const auto owner = actor.context.owner;
    auto& orders = envoy_orders(world);
    const auto total = orders.GetTotalTokensReceived(target);
    if (Id(Hash(total) - orders.GetTokensReceived(target, owner)) > amount)
        return DistributeEnvoyRemoval(target, owner, amount);

    std::vector<Id> removed;
    for (auto player : grants(world).game.lists.majors) {
        if (player == owner) continue;
        const auto count = orders.GetTokensReceived(target, player);
        if (count <= 0) continue;
        orders.ChangeTokensReceived(target, player, -count);
        removed.push_back(player);
    }
    return removed;
}

// Linux XP2 RVA 0x2dbc6f0
Id xp1::SpyFabricateScandal::PlayerEnvoyRecord::GetEnvoys() const {
    return Id(Hash(received) - removed);
}

// Linux XP2 RVA 0x2dbc1b0
std::vector<Id> xp1::SpyFabricateScandal::DistributeEnvoyRemoval(Id target, Id spy_owner, Id amount) const {
    auto& orders = envoy_orders(world);
    auto& game = grants(world).game;
    std::vector<PlayerEnvoyRecord> records;
    for (auto player : game.lists.majors) {
        if (player != spy_owner) records.push_back({orders.GetTokensReceived(target, player), 0, player});
    }

    Id removed = 0;
    while (removed < amount) {
        PlayerEnvoyRecord* leader = nullptr;
        std::vector<PlayerEnvoyRecord*> ties;
        Id highest = 0;
        for (auto& row : records) {
            const auto count = row.GetEnvoys();
            if (count > highest) {
                highest = count;
                leader = &row;
                ties.clear();
            } else if (count == highest) {
                ties.push_back(&row);
            }
        }
        if (!leader) throw std::invalid_argument("envoy budget exceeds active rival holdings");
        if (ties.empty()) {
            Id second = 0;
            for (const auto& row : records)
                if (row.player != leader->player) second = std::max(second, row.GetEnvoys());
            const auto count = std::min(highest - second, amount);
            leader->removed += count;
            removed += count;
            continue;
        }
        // The first maximum follows all later equal entries in the draw pool.
        ties.push_back(leader);
        const Id remaining = amount - removed;
        if (remaining >= std::ssize(ties)) {
            for (auto* row : ties) ++row->removed;
            removed += Id(ties.size());
        } else {
            for (Id i = 0; i < remaining; ++i) {
                const auto index = game.gameplay.Get(static_cast<std::uint16_t>(ties.size()));
                ++ties[index]->removed;
                ties.erase(ties.begin() + index);
            }
            removed += remaining;
        }
    }

    std::vector<Id> affected;
    for (const auto& row : records) {
        if (row.removed <= 0) continue;
        orders.ChangeTokensReceived(target, row.player, -row.removed);
        affected.push_back(row.player);
    }
    return affected;
}

// Linux XP2 RVA 0x2dbb420
void xp1::SpyFabricateScandal::ResolveOperation(ops::Manager& actor) const {
    resolve(*this, actor, -1, [&](const found_city::Record& city, bool detected) {
        RemoveGovernors(actor, city);
        const auto affected = RemoveEnvoys(actor, city);
        city_success(*this, actor, city, detected, 0xb8d11e4b, 0x26235ad5, affected);
        return -1;
    });
}

// Linux XP2 RVA 0x2dbdca0
void xp1::SpyFomentUnrest::ResolveFomentUnrest(const ops::Manager& actor, found_city::Record* city) const {
    if (!city) return;
    const auto* context = world.placement.terrain.builder.game.identities;
    if (!context) throw std::invalid_argument("missing identity context for Foment Unrest");
    const auto& rules = world.city_rules;
    const auto level = Hash(world.unit(actor).spy.experience.GetLevel());
    const auto loyalty = rules.UnrestBaseLoyaltyChange() + level * rules.UnrestLevelLoyaltyChange();
    const auto identity = rules.UnrestBaseIdentityChange() + level * rules.UnrestLevelIdentityChange();
    city->identity.ChangeLoyalty(*context, Id(loyalty << 8));
    city->identity.ChangeAccumulatedIdentity(*context, actor.context.owner, Id(identity << 8));
}

// Linux XP2 RVA 0x2dbd410
void xp1::SpyFomentUnrest::ResolveOperation(ops::Manager& actor) const {
    resolve(*this, actor, -1, [&](const found_city::Record& city, bool detected) {
        auto& owner = world.placement.terrain.builder.game.players.at(city.key.owner);
        ResolveFomentUnrest(actor, &owner.cities.at(city.key.id));
        city_success(*this, actor, city, detected, 0x898b452a, 0xf93b5168, {&city.key.owner, 1});
        return -1;
    });
}

// Linux XP2 RVA 0x2dbf8c0
const governors::Instance* xp1::SpyNeutralizeGovernor::GetEnemyGovernor(const found_city::Record* city) const {
    if (!city) return nullptr;
    return world.governors.at(city->key.owner).GetAssignedGovernor(city->key);
}

// Linux XP2 RVA 0x2dbf8f0
Id xp1::SpyNeutralizeGovernor::GetNeutralizationDuration(const ops::Manager& actor) const {
    const auto base = world.city_rules.NeutralizeGovernorBaseTurns();
    const auto level = world.unit(actor).spy.experience.GetLevel();
    return AdjustWholeForGameSpeed(grants(world).economic, Id(Hash(base) + level));
}

// Linux XP2 RVA 0x2dbf830
const governors::Instance* xp1::SpyNeutralizeGovernor::NeutralizeGovernor(const found_city::Record* city,
        const ops::Manager&, Id turns) const {
    if (!city) return nullptr;
    auto& manager = world.governors.at(city->key.owner);
    const auto* governor = manager.GetAssignedGovernor(city->key);
    if (governor && turns > 0 && governor->type != -1) {
        if (auto* editable = manager.EditGovernor(governor->type)) {
            manager.UnassignGovernor(*editable, false, true);
            editable->ChangeNeutralizedTurns(manager, turns);
        }
    }
    return governor;
}

// Linux XP2 RVA 0x2dbee90
void xp1::SpyNeutralizeGovernor::ResolveOperation(ops::Manager& actor) const {
    const auto duration = GetNeutralizationDuration(actor);
    resolve(*this, actor, -1, [&](const found_city::Record& city, bool detected) {
        NeutralizeGovernor(&city, actor, duration);
        city_success(*this, actor, city, detected, 0x7f306589, 0xe143d966, {&city.key.owner, 1});
        return -1;
    });
}

// Linux XP2 RVA 0x2db25b0
bool SpySabotageProduction::CanStart(const ops::Manager& actor, const ops::Operation&,
        std::optional<PlotCoord> target, bool) const {
    const auto* city = owning_city(world, foreign_city(world, actor, target, false));
    return HasBuildingToPillage(city) && district_target(*this, actor, city, false, false);
}

// Linux XP2 RVA 0x2dc09d0
bool xp1::SpySabotageProduction::CanStart(const ops::Manager& actor, const ops::Operation&,
        std::optional<PlotCoord> target, bool) const {
    const auto* city = owning_city(world, foreign_city(world, actor, target, true));
    return HasBuildingToPillage(city) && district_target(*this, actor, city, false, true);
}

// Linux XP2 RVA 0x2db3420
bool SpySabotageProduction::HasBuildingToPillage(const found_city::Record* city) const {
    if (!city) return false;
    const auto type = target_type(*this);
    if (type == -1 || !has_district(*city, type)) return false;
    const auto* district = district_manager(*city).GetDistrict(type, true);
    return district && damage_rules(world).GetFirstPillagableBuilding(*city, *district) != -1;
}

namespace {
void pillage_buildings(World& world, ops::Manager& actor) {
    const auto* target = current_city(world, actor);
    if (!target) return;
    auto& city = world.placement.terrain.builder.game.players.at(target->key.owner).cities.at(target->key.id);
    const auto* district = district_manager(city).EditDistrictAt(actor.operations.location);
    if (!district) return;
    const auto& damage = damage_rules(world);
    auto type = damage.GetFirstPillagableBuilding(city, *district);
    while (type != -1) {
        const auto cost = damage.building_cost ? damage.building_cost(city, type) : damage.buildings.at(type).cost;
        city.buildings.SetPillaged(type, true, false, -1, city.queue, cost);
        const auto next = damage.GetFirstPillagableBuilding(city, *district);
        if (next == type) throw std::logic_error("building pillage made no progress");
        type = next;
    }
}
} // namespace

// Linux XP2 RVA 0x2db34b0
void SpySabotageProduction::PillageAllBuildingsInTile(ops::Manager& actor) const {
    pillage_buildings(world, actor);
}

// Linux XP2 RVA 0x2db2990
bool SpySabotageProduction::TurnStartCheck(ops::Manager* actor) const {
    if (!actor) return false;
    const auto* city = current_city(world, *actor);
    if (!city) return false;
    if (allied(world, actor->context.owner, city->key.owner) || !HasBuildingToPillage(city)) {
        world.AbortMission(GetHash(), *actor);
        return true;
    }
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2db2ba0
void SpySabotageProduction::ResolveOperation(ops::Manager& actor) const {
    resolve(*this, actor, -1, [&](const found_city::Record& city, bool detected) {
        PillageAllBuildingsInTile(actor);
        signal_success(*this, actor.context.owner, city, detected);
        if (!detected) world.JumpToCityCenter(actor, UINT32_MAX);
        world.LevelUpSpy(actor);
        if (!detected) {
            world.ResetSpyData(actor);
            actor.SetActivityType(ops::awake);
        }
        notify(world, actor, 0x85bb9ff0, false);
        notify_at(world, city.key.owner, 0xb59013a5, actor.operations.location);
        if (detected) escape(world, actor);
        return -1;
    });
}

namespace {
bool rocketry_target(const SpyDisruptRocketry& handler, const ops::Manager& actor,
                     std::optional<PlotCoord> target, bool expansion) {
    auto& world = handler.world;
    const auto* city = owning_city(world, foreign_city(world, actor, target, expansion));
    const auto type = target_type(handler);
    if (!city || type == -1 || !has_district(*city, type) ||
        world.IsRequiredDistrictContaminated(city, type) || district_manager(*city).AreAllPillaged(type))
        return false;
    return !world.target_plots ||
           list_target(handler, actor, district_manager(*city).GetDistrict(type, true), expansion);
}

void pillage_district(World& world, const found_city::Record& target, Id type, PlotCoord where) {
    auto& game = world.placement.terrain.builder.game;
    auto& city = game.players.at(target.key.owner).cities.at(target.key.id);
    if (district_manager(city).EditDistrictAt(where))
        city.queue.effects.districts->SetPillaged(type, where, true, -1, -1, city.queue);
}
} // namespace

// Linux XP2 RVA 0x2dae6e0
bool SpyDisruptRocketry::CanStart(const ops::Manager& actor, const ops::Operation&,
        std::optional<PlotCoord> target, bool) const {
    return rocketry_target(*this, actor, target, false);
}

// Linux XP2 RVA 0x2dbab50
bool xp1::SpyDisruptRocketry::CanStart(const ops::Manager& actor, const ops::Operation&,
        std::optional<PlotCoord> target, bool) const {
    return rocketry_target(*this, actor, target, true);
}

// Linux XP2 RVA 0x2daeab0
bool SpyDisruptRocketry::TurnStartCheck(ops::Manager* actor) const {
    if (!actor) return false;
    const auto* city = current_city(world, *actor);
    const auto type = target_type(*this);
    if (!city || type == -1 || district_manager(*city).AreAllPillaged(type) ||
        allied(world, actor->context.owner, city->key.owner)) {
        world.AbortMission(GetHash(), *actor);
        return true;
    }
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2daecf0
void SpyDisruptRocketry::ResolveOperation(ops::Manager& actor) const {
    resolve(*this, actor, -1, [&](const found_city::Record& city, bool detected) {
        pillage_district(world, city, target_type(*this), actor.operations.location);
        signal_success(*this, actor.context.owner, city, detected);
        if (!detected) world.JumpToCityCenter(actor, UINT32_MAX);
        world.LevelUpSpy(actor);
        if (!detected) {
            world.ResetSpyData(actor);
            actor.SetActivityType(ops::awake);
        }
        notify(world, actor, 0xf133db78, false);
        notify_at(world, city.key.owner, 0xe61a977f, actor.operations.location);
        if (detected) escape(world, actor);
        return -1;
    });
}

// Linux XP2 RVA 0x2a5a830
bool HasSlotForGreatWork(const relics::Player& player, Id work) {
    for (const auto& city : player.cities)
        if (city.CanAddGreatWork(work, player.culture)) return true;
    return false;
}

// Linux XP2 RVA 0x2866a50
Id RemoveGreatWork(relics::Buildings& city, Id work, const relics::Culture& game) {
    for (auto& row : city.works) {
        for (Id index = 0; index < std::ssize(row.slots); ++index) {
            if (row.slots[index].work != work) continue;
            row.slots[index].work = -1;
            city.city.great_works = city.GetNumGreatWorks(game);
            return index;
        }
    }
    return -1;
}

namespace {
relics::Buildings& great_works(World& world, const found_city::Record& city) {
    for (auto& view : world.culture.at(city.key.owner).cities)
        if (&view.city == &city.identity) return view;
    throw std::invalid_argument("missing spy target Great Work slots");
}
} // namespace

// Linux XP2 RVA 0x2db1070
Id SpyGreatWorkHeist::FindBestGreatWorkToSteal(Id owner, const DistrictWork* district) const {
    if (!district) return -1;
    const auto& rules = plots(world);
    const auto* plot = rules.map.GetPlot(district->plot);
    if (!plot) return -1;
    const auto* city = owning_city(world, &rules.plots.at(plot->index));
    if (!city || !city->identity.location.IsValid()) return -1;
    const auto& source = great_works(world, *city);
    std::vector<Id> buildings;
    (void)rules.GetBuildingsAtLocation(city->buildings, plot->index, buildings);
    Id first = -1;
    for (Id building : buildings) {
        const auto slots = source.GetNumGreatWorkSlots(building);
        for (Id slot = 0; slot < slots; ++slot) {
            const auto work = source.GetGreatWorkInSlot(building, slot);
            if (work != -1 && HasSlotForGreatWork(world.culture.at(owner), work) && first == -1)
                first = work;
        }
    }
    return first;
}

// Linux XP2 RVA 0x2db1210
Id SpyGreatWorkHeist::HasGreatWorkToSteal(const ops::Manager& actor, const found_city::Record* city) const {
    const auto type = target_type(*this);
    if (!city || type == -1 || !has_district(*city, type)) return -1;
    return FindBestGreatWorkToSteal(actor.context.owner, district_manager(*city).GetDistrict(type, true));
}

// Linux XP2 RVA 0x2db01c0
bool SpyGreatWorkHeist::CanStart(const ops::Manager& actor, const ops::Operation&,
        std::optional<PlotCoord> target, bool visible) const {
    const auto* plot = foreign_city(world, actor, target, false);
    if (!plot || visible) return plot != nullptr;
    const auto* city = owning_city(world, plot);
    return district_target(*this, actor, city, false, false) && HasGreatWorkToSteal(actor, city) != -1;
}

// Linux XP2 RVA 0x2dbe290
bool xp1::SpyGreatWorkHeist::CanStart(const ops::Manager& actor, const ops::Operation&,
        std::optional<PlotCoord> target, bool visible) const {
    const auto* plot = foreign_city(world, actor, target, false);
    if (!plot || GetOperation(actor.operations) != -1) return false;
    const auto* city = owning_city(world, plot);
    const auto type = target_type(*this);
    if (!city || type == -1) return false;
    const auto* district = district_manager(*city).GetDistrict(type, true);
    if (!district || world.IsRequiredDistrictContaminated(city, type) ||
        world.DoesPlayerHaveMissionUnderwayAt(actor.context.owner, GetOperationType(world.registry),
                                             district->GetLocation(plots(world).map)) ||
        world.contacts.game.config.slots.at(plot->owner).level == contact::minor) return false;
    if (visible) return true;
    if (world.target_plots) *world.target_plots = {Hash(district->plot)};
    return HasGreatWorkToSteal(actor, city) != -1;
}

// Linux XP2 RVA 0x2db0600
bool SpyGreatWorkHeist::TurnStartCheck(ops::Manager* actor) const {
    if (!actor) return false;
    const auto* city = current_city(world, *actor);
    if (!city) return false;
    if (allied(world, actor->context.owner, city->key.owner) || HasGreatWorkToSteal(*actor, city) == -1) {
        world.AbortMission(GetHash(), *actor);
        return true;
    }
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2db08b0
void SpyGreatWorkHeist::ResolveOperation(ops::Manager& actor) const {
    resolve(*this, actor, -1, [&](const found_city::Record& city, bool detected) {
        const auto owner = actor.context.owner;
        const auto* district = district_manager(city).EditDistrictAt(actor.operations.location);
        const auto work = FindBestGreatWorkToSteal(owner, district);
        if (detected) {
            if (work != -1) world.unit(actor).SetStolenGreatWork(work);
            escape(world, actor);
            return work;
        }
        if (work != -1) {
            const auto& recipient = world.culture.at(owner);
            RemoveGreatWork(great_works(world, city), work, recipient.culture);
            recipient.AddGreatWork(work);
            signal_success(*this, owner, city, false);
        }
        return_with_loot(world, actor);
        if (work != -1) {
            notify(world, actor, 0x1bbd151d, false);
            notify_at(world, city.key.owner, 0x8d6c281a, actor.operations.location);
        }
        return work;
    });
}

// Linux XP2 RVA 0x2885a70
bool AreAnyPillaged(const found_city::Record& city, Id type) {
    const auto& manager = district_manager(city);
    for (const auto* district : manager.districts) {
        if (!district || manager.world.plots.at(district->plot).city_id != city.key.id) continue;
        if (district->GetType() == type && district->IsPillaged()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2877900
Id World::SpawnRebelPartisans(const found_city::Record& city, Id level, const Map::Plot* plot) {
    auto& state = grants(*this);
    const auto& barbarians = state.game.lists.barbarians;
    if (barbarians.empty()) return 0;
    const auto center = plot ? plot->location : city.identity.location;
    Hash count = 0;
    for (const auto& row : rebellion_tags) {
        if (row.level != level) continue;
        for (Id i = 0; i < row.num_created; ++i) {
            std::vector<Hash> excluded;
            if (row.forbidden) excluded.push_back(*row.forbidden);
            excluded.push_back(initialization::MakeHash("UNITTYPE_MAJOR_CIV_ONLY"));
            if (!partisan_type) throw std::invalid_argument("missing external partisan unit choice");
            const auto type = partisan_type(city.key.owner, row.tag, excluded);
            if (type == -1) continue;
            auto* unit = state.InitUnit(barbarians.front(), type, center);
            if (!unit) throw std::invalid_argument("invalid partisan unit type");
            PlotCoord destination = initialization::invalid;
            if (state.IsValidLocation(*unit, center, 0x20, &destination, 4) == 2) {
                state.Set(*unit, destination, false);
                state.players.at(unit->owner).movement.FinishUnitMoves(unit->id, state.reports);
                if (partisan_created) partisan_created(*unit, false);
                ++count;
            } else {
                damage_rules(*this).lifetime.Kill(unit, false, -1);
            }
        }
    }
    return Id(count);
}

// Linux XP2 RVA 0x2db2370
bool SpyRecruitPartisans::HasDistrictsToRecruit(const found_city::Record* city) const {
    const auto type = target_type(*this);
    return city && type != -1 && !world.IsRequiredDistrictContaminated(city, type) &&
           !AreAnyPillaged(*city, type) && has_district(*city, type);
}

// Linux XP2 RVA 0x2db1d40
bool SpyRecruitPartisans::CanStart(const ops::Manager& actor, const ops::Operation&,
        std::optional<PlotCoord> target, bool) const {
    const auto* city = owning_city(world, foreign_city(world, actor, target, false));
    const auto type = target_type(*this);
    if (type == -1 || !HasDistrictsToRecruit(city)) return false;
    return !world.target_plots ||
           list_target(*this, actor, district_manager(*city).GetDistrict(type, true), false);
}

// Linux XP2 RVA 0x2dbfae0
bool xp1::SpyRecruitPartisans::CanStart(const ops::Manager& actor, const ops::Operation&,
        std::optional<PlotCoord> target, bool) const {
    const auto* city = owning_city(world, foreign_city(world, actor, target, true));
    const auto type = target_type(*this);
    if (type == -1 || !HasDistrictsToRecruit(city)) return false;
    return !world.target_plots ||
           list_target(*this, actor, district_manager(*city).GetDistrict(type, true), true);
}

// Linux XP2 RVA 0x2db20d0
bool SpyRecruitPartisans::TurnStartCheck(ops::Manager* actor) const {
    if (!actor) return false;
    const auto* city = current_city(world, *actor);
    if (!city) return false;
    // Both calls fall through to the deadline check, even after a reset to turn zero.
    if (allied(world, actor->context.owner, city->key.owner)) world.AbortMission(GetHash(), *actor);
    if (!HasDistrictsToRecruit(city)) world.AbortMission(GetHash(), *actor);
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2db22f0
void SpyRecruitPartisans::ResolveOperation(ops::Manager&) const {}

// Linux XP2 RVA 0x2db2300
void SpyRecruitPartisans::PillageAllBuildingsInTile(ops::Manager& actor) const {
    pillage_buildings(world, actor);
}

// Linux XP2 RVA 0x2dc0830
void xp1::SpyRecruitPartisans::PillageAllBuildingsInTile(ops::Manager& actor) const {
    pillage_buildings(world, actor);
}

// Linux XP2 RVA 0x2dbfda0
void xp1::SpyRecruitPartisans::ResolveOperation(ops::Manager& actor) const {
    Id level = 0;
    const auto check_loyalty = [&](const found_city::Record& city) {
        const auto* identities = world.placement.terrain.builder.game.identities;
        const auto maximum = identities ? identities->rules.maximum : identity::Rules{}.maximum;
        const auto threshold = Id(Hash(maximum / 2) * 256);
        level = 2 - (city.key.owner == city.identity.original_owner) + (city.identity.GetLoyalty() < threshold);
    };
    resolve(*this, actor, -1, [&](const found_city::Record& city, bool detected) {
        world.SpawnRebelPartisans(city, level, plots(world).map.GetPlot(actor.operations.location));
        const auto type = target_type(*this);
        PillageAllBuildingsInTile(actor);
        pillage_district(world, city, type, actor.operations.location);
        signal_success(*this, actor.context.owner, city, detected);
        if (detected) world.LevelUpSpy(actor);
        else return_with_loot(world, actor);
        notify(world, actor, 0xfb13594a, false);
        notify_at(world, city.key.owner, 0x65e11dd4, actor.operations.location);
        if (detected) escape(world, actor);
        return -1;
    }, check_loyalty);
}

// Linux XP2 RVA 0x2db36c0
bool SpySiphonFunds::CanStart(const ops::Manager& actor, const ops::Operation&,
        std::optional<PlotCoord> target, bool) const {
    const auto* city = owning_city(world, foreign_city(world, actor, target, false));
    return district_target(*this, actor, city, true, false);
}

// Linux XP2 RVA 0x2dc0de0
bool xp1::SpySiphonFunds::CanStart(const ops::Manager& actor, const ops::Operation&,
        std::optional<PlotCoord> target, bool) const {
    const auto* city = owning_city(world, foreign_city(world, actor, target, true));
    // XP2 places the duplicate check inside the non-null result-map branch.
    return district_target(*this, actor, city, true, world.target_plots != nullptr);
}

// Linux XP2 RVA 0x2db3a90
bool SpySiphonFunds::TurnStartCheck(ops::Manager* actor) const {
    if (!actor) return false;
    const auto* city = current_city(world, *actor);
    if (!city) return false;
    if (allied(world, actor->context.owner, city->key.owner)) {
        world.AbortMission(GetHash(), *actor);
        return true;
    }
    auto& state = world.unit(*actor);
    const auto end = state.GetOperationEndTurn();
    if (end > 0 && end <= actor->context.turn) {
        ResolveOperation(*actor);
        return true;
    }
    auto& account = world.city_gold.at(city);
    const auto* rates = account.rates;
    const auto yield = rates ? rates->GetYield(rates->rules.defs.types.gold) : account.yield_q8;
    const auto total = Id(Hash(state.GetSiphonedGold()) + (Hash(yield >> 8) + 1) * GetTimeToComplete(*actor));
    if (total >= 2) state.ChangeSiphonedGold(Id(0u - total));
    return false;
}

// Linux XP2 RVA 0x2db3e20
void SpySiphonFunds::ResolveOperation(ops::Manager& actor) const {
    resolve(*this, actor, 0, [&](const found_city::Record& city, bool detected) {
        auto& state = world.unit(actor);
        const auto amount = Id(0u - state.GetSiphonedGold());
        if (detected) {
            state.ChangeSiphonedGold(Id(Hash(amount) * 2));
            escape(world, actor);
        } else {
            const auto owner = actor.context.owner;
            grants(world).players.at(owner).treasury.ChangeGoldBalance(Id(Hash(amount) << 8));
            world.city_gold.at(&city).ChangeSiphonedGold(amount);
            signal_success(*this, owner, city, false);
            return_with_loot(world, actor);
            notify(world, actor, 0x9bb6e2cd, false);
            notify_at(world, city.key.owner, 0x03147265, actor.operations.location);
        }
        return amount;
    });
}

// Linux XP2 RVA 0x2db46b0
bool SpyStealTechBoost::CanStart(const ops::Manager& actor, const ops::Operation&,
        std::optional<PlotCoord> target, bool visible) const {
    return tech_target(*this, actor, target, visible, false);
}

// Linux XP2 RVA 0x2dc11f0
bool xp1::SpyStealTechBoost::CanStart(const ops::Manager& actor, const ops::Operation&,
        std::optional<PlotCoord> target, bool visible) const {
    return tech_target(*this, actor, target, visible, true);
}

// Linux XP2 RVA 0x2db52e0
Id SpyStealTechBoost::FindBestBoostToSteal(const Registry& registry, Id owner, Id target) {
    const auto* handler = dynamic_cast<const SpyStealTechBoost*>(registry.GetHandlerFromHash(GetOperationHash()));
    return handler ? handler->BestBoostToSteal(owner, target) : -1;
}

// Linux XP2 RVA 0x2db5340
Id SpyStealTechBoost::BestBoostToSteal(Id owner, Id target) const {
    if (owner == -1 || target == -1) return -1;
    const auto& state = grants(world);
    const auto& game = state.techs;
    const auto& other = state.players.at(target).techs;
    const auto& self = state.players.at(owner).techs;
    Id critical = -1, ordinary = -1;
    for (Id id = 0; id < game.GetNumTechs(); ++id) {
        if (!other.HasTech(game, id) && !other.HasBoostBeenTriggered(game, id)) continue;
        if (self.HasTech(game, id) || self.HasBoostBeenTriggered(game, id) || game.definitions[id].repeatable)
            continue;
        if (world.contacts.relations.critical_techs.contains(id)) critical = id;
        else ordinary = id;
    }
    return critical == -1 ? ordinary : critical;
}

// Linux XP2 RVA 0x2dc1580
Id xp1::SpyStealTechBoost::BestBoostToSteal(Id owner, Id target) const {
    if (owner == -1 || target == -1) return -1;
    return world.contacts.relations.FindBestTechtoStealFromPlayer(owner, target);
}

// Linux XP2 RVA 0x2db5500
Id SpyStealTechBoost::StealBoosts(ops::Manager& actor) const {
    const auto owner = actor.context.owner;
    const auto* city = current_city(world, actor);
    if (!city) return -1;
    const auto extra = world.players.at(owner).GetExtraStealTechBoosts();
    auto& state = grants(world);
    auto& self = state.players.at(owner);
    Id first = -1;
    for (Id i = -1; i < extra; ++i) {
        const auto tech = FindBestBoostToSteal(world.registry, owner, city->key.owner);
        if (tech == -1) continue;
        if (i == -1) first = tech;
        self.techs.TriggerBoost(state.techs, tech, 4, self.research_effects);
        notify(world, actor, 0x02166460, false);
        notify_at(world, city->key.owner, 0x94c75967, actor.operations.location);
    }
    return first;
}

// Linux XP2 RVA 0x2db4b40
bool SpyStealTechBoost::TurnStartCheck(ops::Manager* actor) const {
    if (!actor) return false;
    const auto* city = current_city(world, *actor);
    if (!city) return false;
    if (allied(world, actor->context.owner, city->key.owner) ||
        BestBoostToSteal(actor->context.owner, plot_owner(world, *actor)) == -1) {
        world.AbortMission(GetHash(), *actor);
        return true;
    }
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2db4ea0
void SpyStealTechBoost::ResolveOperation(ops::Manager& actor) const {
    resolve(*this, actor, -1, [&](const found_city::Record& city, bool detected) {
        if (detected) {
            const auto tech = BestBoostToSteal(actor.context.owner, city.key.owner);
            world.unit(actor).SetStolenBoost(tech);
            escape(world, actor);
            return tech;
        }
        const auto tech = StealBoosts(actor);
        signal_success(*this, actor.context.owner, city, false);
        return_with_loot(world, actor);
        return tech;
    });
}

// Linux XP2 RVA 0x2db2800
void SpySabotageProduction::Start(ops::Manager& actor, const ops::Node&, ops::StartData& data) const {
    begin_district_mission(*this, actor, data);
}

// Linux XP2 RVA 0x2db2960
bool SpySabotageProduction::Update(ops::Manager& actor, const ops::Node&, ops::ProcessingData& data) const {
    finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2db2980
bool SpySabotageProduction::CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2db2a90
Id SpySabotageProduction::GetTimeToComplete(const ops::Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2db3520
bool SpySabotageProduction::Deactivate(ops::Manager& actor, const ops::Node& node) const {
    deactivate_mission(world, actor);
    return BaseHandler::Deactivate(actor, node);
}

// Linux XP2 RVA 0x2dae930
void SpyDisruptRocketry::Start(ops::Manager& actor, const ops::Node&, ops::StartData& data) const {
    begin_district_mission(*this, actor, data);
}

// Linux XP2 RVA 0x2daea80
bool SpyDisruptRocketry::Update(ops::Manager& actor, const ops::Node&, ops::ProcessingData& data) const {
    finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2daeaa0
bool SpyDisruptRocketry::CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2daebe0
Id SpyDisruptRocketry::GetTimeToComplete(const ops::Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2daf670
bool SpyDisruptRocketry::Deactivate(ops::Manager& actor, const ops::Node& node) const {
    deactivate_mission(world, actor);
    return BaseHandler::Deactivate(actor, node);
}

// Linux XP2 RVA 0x2db0490
void SpyGreatWorkHeist::Start(ops::Manager& actor, const ops::Node&, ops::StartData& data) const {
    begin_district_mission(*this, actor, data);
}

// Linux XP2 RVA 0x2db05d0
bool SpyGreatWorkHeist::Update(ops::Manager& actor, const ops::Node&, ops::ProcessingData& data) const {
    finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2db05f0
bool SpyGreatWorkHeist::CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2db0700
Id SpyGreatWorkHeist::GetTimeToComplete(const ops::Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2db12d0
bool SpyGreatWorkHeist::Deactivate(ops::Manager& actor, const ops::Node& node) const {
    deactivate_mission(world, actor);
    return BaseHandler::Deactivate(actor, node);
}

// Linux XP2 RVA 0x2db1f60
void SpyRecruitPartisans::Start(ops::Manager& actor, const ops::Node&, ops::StartData& data) const {
    begin_district_mission(*this, actor, data);
}

// Linux XP2 RVA 0x2db20a0
bool SpyRecruitPartisans::Update(ops::Manager& actor, const ops::Node&, ops::ProcessingData& data) const {
    finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2db20c0
bool SpyRecruitPartisans::CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2db21e0
Id SpyRecruitPartisans::GetTimeToComplete(const ops::Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2db2410
bool SpyRecruitPartisans::Deactivate(ops::Manager& actor, const ops::Node& node) const {
    deactivate_mission(world, actor);
    return BaseHandler::Deactivate(actor, node);
}

// Linux XP2 RVA 0x2db3900
void SpySiphonFunds::Start(ops::Manager& actor, const ops::Node&, ops::StartData& data) const {
    begin_district_mission(*this, actor, data);
}

// Linux XP2 RVA 0x2db3a60
bool SpySiphonFunds::Update(ops::Manager& actor, const ops::Node&, ops::ProcessingData& data) const {
    finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2db3a80
bool SpySiphonFunds::CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2db3c30
Id SpySiphonFunds::GetTimeToComplete(const ops::Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2db4510
bool SpySiphonFunds::Deactivate(ops::Manager& actor, const ops::Node& node) const {
    deactivate_mission(world, actor);
    return BaseHandler::Deactivate(actor, node);
}

// Linux XP2 RVA 0x2db49b0
void SpyStealTechBoost::Start(ops::Manager& actor, const ops::Node&, ops::StartData& data) const {
    begin_district_mission(*this, actor, data);
}

// Linux XP2 RVA 0x2db4b10
bool SpyStealTechBoost::Update(ops::Manager& actor, const ops::Node&, ops::ProcessingData& data) const {
    finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2db4b30
bool SpyStealTechBoost::CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2db4c50
Id SpyStealTechBoost::GetTimeToComplete(const ops::Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2db5840
bool SpyStealTechBoost::Deactivate(ops::Manager& actor, const ops::Node& node) const {
    deactivate_mission(world, actor);
    return BaseHandler::Deactivate(actor, node);
}

// Linux XP2 RVA 0x2be90e0
bool World::ArePoliceInPosition(const ops::Manager& actor) const {
    const auto* city = current_city(*this, actor);
    if (!city) return false;
    const auto route = units.at(actor.context.owner).at(actor.context.unit_id).GetEscapeRoute();
    const auto& defs = plots(*this).defs;
    Id longest = 0;
    for (Id i = 0; i < std::ssize(defs.districts); ++i)
        longest = std::max(longest, types.GetTravelTime(i));
    if (!longest) return false;
    const auto view = district_view(*city, district_manager(*city));
    world::EventChoices choices;
    for (Id i = 0; i < std::ssize(defs.districts); ++i) {
        if (!view.HasDistrict(defs, i, true, true)) continue;
        const auto time = types.GetTravelTime(i);
        if (time > 0) choices.weights.push_back({i, Id(Hash(longest) + 1 - time)});
    }
    // The district specialization at 0x2bea460 also draws with an empty list and returns zero.
    return route == choices.ChooseByWeight(grants(*this).game.gameplay);
}

// Linux XP2 RVA 0x2be92d0
void World::AwardLoot(ops::Manager& actor) {
    const auto* city = current_city(*this, actor);
    if (!city) return;
    const auto& spy = unit(actor);
    const auto owner = actor.context.owner;
    auto& roster = grants(*this);
    Hash operation;
    if (spy.GetSiphonedGold() > 0) {
        roster.players.at(owner).treasury.ChangeGoldBalance(Id(Hash(spy.GetSiphonedGold()) << 8));
        city_gold.at(city).ChangeSiphonedGold(spy.GetSiphonedGold());
        operation = SpySiphonFunds::GetOperationHash();
    } else if (spy.GetStolenBoost() != -1) {
        auto& player = roster.players.at(owner);
        player.techs.TriggerBoost(roster.techs, spy.GetStolenBoost(), 4, player.research_effects);
        operation = SpyStealTechBoost::GetOperationHash();
    } else if (spy.GetStolenGreatWork() != -1) {
        const auto& recipient = culture.at(owner);
        RemoveGreatWork(great_works(*this, *city), spy.GetStolenGreatWork(), recipient.culture);
        recipient.AddGreatWork(spy.GetStolenGreatWork());
        operation = SpyGreatWorkHeist::GetOperationHash();
    } else return;
    signal_success(*this, operation, owner, *city, true);
    LevelUpSpy(actor);
}

// Linux XP2 RVA 0x2be8ba0
void World::ResolveEscape(ops::Manager& actor) {
    const auto* plot = tile(*this, actor.operations.location);
    if (!plot) return;
    const auto* city = owning_city(*this, plot);
    auto& spy = unit(actor);
    auto& xp = spy.spy.experience;
    const auto owner = actor.context.owner;
    auto& player = players.at(owner);
    spy.SetIsEscaping(false);
    auto result = GetEscapeResult(spy, nullptr, ArePoliceInPosition(actor));
    if (teleport_operations::IsCity(*plot, plots(*this).defs) && IsMinor(plot->owner) && result == 1)
        result = 0;
    if (result == 0 || result == 1) {
        if (!city) throw std::invalid_argument("spy escape requires an owning city");
        AwardCounterYield(&spy, city->key.owner);
        const auto operation = GetOperation(actor.operations);
        if (result == 0) KillSpy(operation, actor, nullptr);
        else CaptureSpy(operation, actor, nullptr);
    } else if (result == 2) {
        AwardLoot(actor);
        const auto travel = types.GetTravelTime(spy.GetEscapeRoute());
        notify_at(*this, owner, 0x18051474, actor.operations.location);
        if (!city) throw std::invalid_argument("spy escape requires an owning city");
        notify_at(*this, city->key.owner, 0x18051474, city->identity.location);
        const auto turn = actor.context.turn;
        if (auto home = player.capital()) {
            const auto type = grants(*this).types.at(xp.unit.type).hash;
            player.MoveSpyOffMap(spy.spy, type, Id(Hash(turn) + travel), *home);
        } else {
            player.destroy(spy.spy, true, -1);
        }
    } else {
        JumpToCityCenter(actor, UINT32_MAX);
    }
    actor.SetActivityType(ops::awake);
    if (city) {
        const auto level = Id(Hash(xp.GetLevel()) + xp.can_promote);
        player.UpdateWithEscapeResult(xp.GetVeteranName(), GetOperation(actor.operations),
                                      city->key, result, level);
    }
    spy.SetOperation(UINT32_MAX);
}

// Linux XP2 RVA 0x23aea60
bool KillEmergencyTargetSpyInCity::Initialize(modifiers::Object source) {
    owner = std::move(source);
    return true;
}

// Linux XP2 RVA 0x23aeac0
bool KillEmergencyTargetSpyInCity::Apply(World& world, modifiers::collections::DiplomaticRoster& groups,
                                         const found_city::Record& city) const {
    const auto key = groups.emergency(owner);
    if (!key) return false;
    auto* event = groups.emergencies.EditEmergency(*key);
    if (!event) return true;
    auto& roster = grants(world);
    for (auto entry : roster.occupants.GetUnits(city.identity.location, 2)) {
        if (entry.owner == -1 || entry.id == UINT32_MAX) continue;
        const auto* unit = roster.players.at(entry.owner).FindByID(entry.id);
        if (unit && unit->owner == event->target)
            world.CaptureSpy(GetOperation(unit->GetEspionage()), world.manager(unit->owner, unit->id), nullptr);
    }
    return true;
}

// Linux XP2 RVA 0x23aec60
bool KillEmergencyTargetSpyInCity::Remove() const { return false; }

// Linux XP2 RVA 0x23aec70
bool KillEmergencyTargetSpyInCity::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2704970
Id Types::GetTravelTime(Id district) const { return district_travel.at(district); }

// Linux XP2 RVA 0x24223c0
void UnitEspionage::ChangeEstablishInCityTimeReduction(Id delta) {
    establish_reduction = Id(Hash(establish_reduction) + delta);
}

// Linux XP2 RVA 0x2bea440
Id UnitEspionage::GetEstablishInCityTimeReduction() const { return establish_reduction; }

// Linux XP2 RVA 0x242cc80
void UnitEspionage::ChangeCounterSpyAdjacentLevelBoost(Id delta) {
    adjacent_level_boost = Id(Hash(adjacent_level_boost) + delta);
}

// Linux XP2 RVA 0x2bea390
Id UnitEspionage::GetCounterSpyAdjacentLevelBoost() const { return adjacent_level_boost; }

// Linux XP2 RVA 0x242cca0
void UnitEspionage::SetCounterSpyEntireCity(bool value) { counterspy_entire_city = value; }

// Linux XP2 RVA 0x2bea160
bool UnitEspionage::IsCounterspyEntireCity() const { return counterspy_entire_city; }

// Linux XP2 RVA 0x2347b50
bool AdjustCitySpyBonus::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2347bd0
bool AdjustCitySpyBonus::Apply(found_city::Record& city) const {
    city.ChangeEspionageDefenseBonus(amount);
    return true;
}

// Linux XP2 RVA 0x2347bf0
bool AdjustCitySpyBonus::Remove(found_city::Record& city) const {
    city.ChangeEspionageDefenseBonus(Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x234adf0
bool AdjustDistrictWithinOneHexEspionageDefenseBonus::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234ae70
bool AdjustDistrictWithinOneHexEspionageDefenseBonus::Apply(DistrictWork& district) const {
    district.ChangeWithinOneHexEspionageDefenseBonus(amount);
    return true;
}

// Linux XP2 RVA 0x234ae90
bool AdjustDistrictWithinOneHexEspionageDefenseBonus::Remove(DistrictWork& district) const {
    district.ChangeWithinOneHexEspionageDefenseBonus(Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x236d1b0
bool GrantSpy::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236d230
bool GrantSpy::Apply(PlayerEspionage& player) const {
    if (player.major) player.ChangeSpyCapacity(amount);
    return true;
}

// Linux XP2 RVA 0x236d270
bool GrantSpy::Remove(PlayerEspionage& player) const {
    player.ChangeSpyCapacity(Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x2350070
bool AdjustPlayerSpyBonus::Initialize(Id amount_q8, bool offensive) {
    amount = amount_q8 >> 8;
    offense = offensive;
    return true;
}

// Linux XP2 RVA 0x2350120
bool AdjustPlayerSpyBonus::Apply(PlayerEspionage& player) const {
    if (offense) player.ChangeGlobalOffenseBonus(amount);
    else player.ChangeGlobalDefenseBonus(amount);
    return true;
}

// Linux XP2 RVA 0x2350160
bool AdjustPlayerSpyBonus::Remove(PlayerEspionage& player) const {
    if (offense) player.ChangeGlobalOffenseBonus(Id(0u - amount));
    else player.ChangeGlobalDefenseBonus(Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x23501c0
bool AdjustPlayerStealTechBoosts::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2350240
bool AdjustPlayerStealTechBoosts::Apply(PlayerEspionage& player) const {
    player.ChangeExtraStealTechBoosts(amount);
    return true;
}

// Linux XP2 RVA 0x2350260
bool AdjustPlayerStealTechBoosts::Remove(PlayerEspionage& player) const {
    player.ChangeExtraStealTechBoosts(Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x234b5e0
bool AdjustEscapeBoost::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234b680
bool AdjustEscapeBoost::Apply(UnitEspionage& unit) const {
    unit.ChangeEscapeBoost(amount);
    return true;
}

// Linux XP2 RVA 0x234b6a0
bool AdjustEscapeBoost::Remove(UnitEspionage& unit) const {
    unit.ChangeEscapeBoost(Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x23ce1b0
bool AdjustBoostAllSpies::Initialize(Id amount_q8, bool defensive) {
    amount = amount_q8 >> 8;
    defense = defensive;
    return true;
}

// Linux XP2 RVA 0x23ce270
bool AdjustBoostAllSpies::Apply(UnitEspionage& unit) const {
    if (defense) unit.ChangeNerfAllEnemySpies(amount);
    else unit.ChangeBoostAllSpies(amount);
    return true;
}

// Linux XP2 RVA 0x23ce2b0
bool AdjustBoostAllSpies::Remove(UnitEspionage& unit) const {
    if (defense) unit.ChangeNerfAllEnemySpies(Id(0u - amount));
    else unit.ChangeBoostAllSpies(Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x234e380
bool AdjustPlayerCounterSpyYieldAwardPerLevel::Initialize(Id yield_index, Id amount_q8, Id per_levels_q8) {
    amount = amount_q8 >> 8;
    per_levels = per_levels_q8 >> 8;
    yield = yield_index;
    return true;
}

// Linux XP2 RVA 0x234e480
bool AdjustPlayerCounterSpyYieldAwardPerLevel::Apply(PlayerEspionage& player) const {
    player.AddCounterSpyYieldAwardPerLevel(yield, amount, per_levels);
    return true;
}

// Linux XP2 RVA 0x234e4b0
bool AdjustPlayerCounterSpyYieldAwardPerLevel::Remove(PlayerEspionage& player) const {
    player.RemoveCounterSpyYieldAwardPerLevel(yield, amount, per_levels);
    return true;
}

// Linux XP2 RVA 0x23509b0
bool AdjustPlayerTargetCitySpyYieldPercent::Initialize(Id yield_index, Id percent_q8) {
    percent = percent_q8 >> 8;
    yield = yield_index;
    return true;
}

// Linux XP2 RVA 0x2350a70
bool AdjustPlayerTargetCitySpyYieldPercent::Apply(PlayerEspionage& player) const {
    player.ChangeTargetCitySpyYieldPercent(yield, percent);
    return true;
}

// Linux XP2 RVA 0x2350a90
bool AdjustPlayerTargetCitySpyYieldPercent::Remove(PlayerEspionage& player) const {
    player.ChangeTargetCitySpyYieldPercent(yield, Id(0u - percent));
    return true;
}

// Linux XP2 RVA 0x2354370
bool AdjustSpyOperationChance::Initialize(Hash type, Id amount_q8, bool offense) {
    operation = type;
    offensive = offense;
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2354460
bool AdjustSpyOperationChance::Apply(UnitEspionage& unit) const {
    unit.AddEspionageBonus(operation, offensive, amount);
    return true;
}

// Linux XP2 RVA 0x2354490
bool AdjustSpyOperationChance::Remove(UnitEspionage& unit) const {
    unit.RemoveEspionageBonus(operation, offensive, amount);
    return true;
}

// Linux XP2 RVA 0x23544e0
bool AdjustSpyOperationTime::Initialize(Hash type, Id reduction_percent_q8) {
    operation = type;
    reduction = reduction_percent_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23545a0
bool AdjustSpyOperationTime::Apply(UnitEspionage& unit) const {
    unit.AddEspionageTimeReduction(operation, reduction);
    return true;
}

// Linux XP2 RVA 0x23545c0
bool AdjustSpyOperationTime::Remove(UnitEspionage& unit) const {
    unit.RemoveEspionageTimeReduction(operation, reduction);
    return true;
}

// Linux XP2 RVA 0x23a8740
bool AdjustSpyOffensiveOperationTime::Initialize(Id reduction_percent_q8) {
    reduction = reduction_percent_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a87c0
bool AdjustSpyOffensiveOperationTime::Apply(UnitEspionage& unit) const {
    const auto& definitions = unit.types.definitions;
    for (Hash i = 0; i < definitions.size(); ++i) {
        const auto& row = *definitions.At(i);
        if (row.IsOffensive()) unit.AddEspionageTimeReduction(row.GetCollectionIndex(), reduction);
    }
    return true;
}

// Linux XP2 RVA 0x23a8850
bool AdjustSpyOffensiveOperationTime::Remove(UnitEspionage& unit) const {
    const auto& definitions = unit.types.definitions;
    for (Hash i = 0; i < definitions.size(); ++i) {
        const auto& row = *definitions.At(i);
        if (row.IsOffensive()) unit.RemoveEspionageTimeReduction(row.GetCollectionIndex(), reduction);
    }
    return true;
}

// Linux XP2 RVA 0x2354270
bool AdjustSpyEstablishTime::Initialize(Id reduction_percent_q8) {
    reduction = reduction_percent_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2354310
bool AdjustSpyEstablishTime::Apply(UnitEspionage& unit) const {
    unit.ChangeEstablishInCityTimeReduction(reduction);
    return true;
}

// Linux XP2 RVA 0x2354330
bool AdjustSpyEstablishTime::Remove(UnitEspionage& unit) const {
    unit.ChangeEstablishInCityTimeReduction(Id(0u - reduction));
    return true;
}

// Linux XP2 RVA 0x23d6c40
bool AdjustSpyCounterspyAdjacentLevelBoost::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d6ce0
bool AdjustSpyCounterspyAdjacentLevelBoost::Apply(UnitEspionage& unit) const {
    unit.ChangeCounterSpyAdjacentLevelBoost(amount);
    return true;
}

// Linux XP2 RVA 0x23d6d00
bool AdjustSpyCounterspyAdjacentLevelBoost::Remove(UnitEspionage& unit) const {
    unit.ChangeCounterSpyAdjacentLevelBoost(Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x23d6d40
bool AdjustSpyCounterspyEntireCity::Initialize(bool entire_city) {
    enabled = entire_city;
    return true;
}

// Linux XP2 RVA 0x23d6dc0
bool AdjustSpyCounterspyEntireCity::Apply(UnitEspionage& unit) const {
    unit.SetCounterSpyEntireCity(enabled);
    return true;
}

// Linux XP2 RVA 0x23d6de0
bool AdjustSpyCounterspyEntireCity::Remove(UnitEspionage& unit) const {
    unit.SetCounterSpyEntireCity(!enabled);
    return true;
}

// Linux XP2 RVA 0x2be99f0
Id World::GetTravelTime(const ops::Manager*, const found_city::Record* city) const {
    Id turns = 100;
    if (city) {
        const auto& manager = district_manager(*city);
        const auto view = district_view(*city, manager);
        const auto& defs = manager.world.defs;
        for (Hash i = 0; i < defs.districts.size(); ++i) {
            if (!view.HasDistrict(defs, i, true, true)) continue;
            const auto time = types.GetTravelTime(i);
            if (time >= 0) turns = std::min(turns, time);
        }
    }
    return AdjustWholeForGameSpeed(grants(*this).economic, turns);
}

// Linux XP2 RVA 0x2be9ab0
Id World::GetEstablishInCityTime(const ops::Manager* actor, const found_city::Record* city) const {
    if (!actor || !city || actor->context.owner == city->key.owner) return 0;
    const auto* def = types.definitions.Find(SpyTravelNewCity::GetOperationHash());
    if (!def) return 0;
    auto turns = types.GetTurns(def->GetCollectionIndex());
    const auto& state = units.at(actor->context.owner).at(actor->context.unit_id);
    const auto reduction = std::min(100, state.GetEstablishInCityTimeReduction());
    if (reduction > 0) turns = Id((100u - reduction) * Hash(turns)) / 100;
    return AdjustWholeForGameSpeed(grants(*this).economic, turns);
}

// Linux XP2 RVA 0x2db58f0
bool SpyTravelNewCity::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2db5920
std::unique_ptr<SpyTravelNewCity> SpyTravelNewCity::Create(World& world) {
    return std::make_unique<SpyTravelNewCity>(world);
}

// Linux XP2 RVA 0x2db5990
Id SpyTravelNewCity::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db59c0
SpyTravelNewCity::SpyTravelNewCity(World& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x2db6360
Hash SpyTravelNewCity::GetOperationHash() { return 0xb2cca377; }

// Linux XP2 RVA 0x2dc15e0
bool xp1::SpyTravelNewCity::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dc1610
std::unique_ptr<xp1::SpyTravelNewCity> xp1::SpyTravelNewCity::Create(World& world) {
    return std::make_unique<SpyTravelNewCity>(world);
}

// Linux XP2 RVA 0x2dc1680
Id xp1::SpyTravelNewCity::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc16b0
xp1::SpyTravelNewCity::SpyTravelNewCity(World& state) : spy_operations::SpyTravelNewCity(state) {}

// Linux XP2 RVA 0x2dc1be0
Hash xp1::SpyTravelNewCity::GetOperationHash() { return 0xb2cca377; }

// Linux XP2 RVA 0x2db5ff0
std::shared_ptr<ops::Parameters> SpyTravelNewCity::MakeParameters() const {
    return std::make_shared<unit_operations::SingleLocation>();
}

// Linux XP2 RVA 0x2db6390
unit_operations::SingleLocation* SpyTravelNewCity::EditParameters(ops::Parameters* params) const {
    return dynamic_cast<unit_operations::SingleLocation*>(params);
}

// Linux XP2 RVA 0x2db63a0
const unit_operations::SingleLocation* SpyTravelNewCity::GetParameters(const ops::Parameters* params) const {
    return dynamic_cast<const unit_operations::SingleLocation*>(params);
}

// Linux XP2 RVA 0x2dadb30
bool SpyCounterspy::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dadb60
std::unique_ptr<SpyCounterspy> SpyCounterspy::Create(World& world) {
    return std::make_unique<SpyCounterspy>(world);
}

// Linux XP2 RVA 0x2dadbd0
Id SpyCounterspy::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dadc00
SpyCounterspy::SpyCounterspy(World& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x2dae570
Hash SpyCounterspy::GetOperationHash() { return 0x886ffcd1; }

// Linux XP2 RVA 0x2dba570
bool xp1::SpyCounterspy::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dba5a0
std::unique_ptr<xp1::SpyCounterspy> xp1::SpyCounterspy::Create(World& world) {
    return std::make_unique<SpyCounterspy>(world);
}

// Linux XP2 RVA 0x2dba610
Id xp1::SpyCounterspy::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dba640
xp1::SpyCounterspy::SpyCounterspy(World& state) : spy_operations::SpyCounterspy(state) {}

// Linux XP2 RVA 0x2dbaa20
Hash xp1::SpyCounterspy::GetOperationHash() { return 0x886ffcd1; }

// Linux XP2 RVA 0x2dae0e0
std::shared_ptr<ops::Parameters> SpyCounterspy::MakeParameters() const {
    return std::make_shared<unit_operations::SingleLocation>();
}

// Linux XP2 RVA 0x2dae5c0
unit_operations::SingleLocation* SpyCounterspy::EditParameters(ops::Parameters* params) const {
    return dynamic_cast<unit_operations::SingleLocation*>(params);
}

// Linux XP2 RVA 0x2dae5d0
const unit_operations::SingleLocation* SpyCounterspy::GetParameters(const ops::Parameters* params) const {
    return dynamic_cast<const unit_operations::SingleLocation*>(params);
}

namespace {
bool valid_placement(const World& world, const ops::Manager& actor, PlotCoord target) {
    if (actor.moves && actor.moves->validate)
        return actor.moves->validate(actor.unit, target, 1, nullptr, INT32_MAX, {}) == 1;
    return world.placement.placement(actor).IsValidLocation(actor.unit, target, 1) == 1;
}

bool travel_destination(const SpyTravelNewCity& handler, const ops::Manager* actor,
                        PlotCoord target, bool allow_minor) {
    if (!actor || !target.IsValid() || !handler.CanUnitEverTeleport(actor)) return false;
    const auto& world = handler.world;
    const auto* city = world.placement.GetCityAt(target);
    if (!city) return false;
    const auto& slots = world.contacts.game.config.slots;
    const auto& other = slots.at(city->key.owner);
    const bool eligible = other.IsMajor() || (allow_minor && other.level == contact::minor);
    // These branches return immediately, before comparing locations or validating placement.
    if (city->key.owner == actor->context.owner || other.team == -1) return true;
    const auto team = slots.at(actor->context.owner).team;
    if (team == -1) return true;
    return other.team != team && eligible && city->identity.location != actor->operations.location &&
           valid_placement(world, *actor, target);
}

bool travel_origin(const World& world, const ops::Manager& actor, std::optional<PlotCoord> origin) {
    if (!actor.unit.CanMove() || !origin) return false;
    const auto* plot = tile(world, *origin);
    return plot && teleport_operations::IsCity(*plot, plots(world).defs);
}

bool counter_origin(const World& world, const ops::Manager& actor,
                    std::optional<PlotCoord> origin, bool expansion) {
    const auto& types = grants(world).types;
    if (Hash(actor.unit.type) < types.size() && !IsSpy(types[actor.unit.type])) return false;
    if (!origin || !origin->IsValid()) return false;
    const auto* plot = tile(world, *origin);
    if (!plot || !teleport_operations::IsCity(*plot, plots(world).defs) ||
        (expansion && GetOperation(actor.operations) != -1) || plot->owner != actor.context.owner)
        return false;
    const auto* current = tile(world, actor.operations.location);
    return current && teleport_operations::IsCity(*current, plots(world).defs);
}

bool publish_targets(World& world, std::vector<Hash> targets) {
    if (targets.empty()) return false;
    *world.target_plots = std::move(targets);
    return true;
}
} // namespace

// Linux XP2 RVA 0x2db62a0
bool SpyTravelNewCity::MakeRequest(const Registry& registry, PlotCoord location, ops::Request& out) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return false;
    out.runtime_id = handler->GetType();
    out.parameters = handler->MakeParameters();
    dynamic_cast<unit_operations::SingleLocation&>(*out.parameters).SetAsLocation(location.x, location.y);
    return true;
}

// Linux XP2 RVA 0x2db6080
bool SpyTravelNewCity::CanUnitEverTeleport(const ops::Manager* actor) const {
    const auto& types = grants(world).types;
    return actor && Hash(actor->unit.type) < types.size() && IsSpy(types[actor->unit.type]);
}

// Linux XP2 RVA 0x2db60d0
bool SpyTravelNewCity::IsValidTeleportDestination(const ops::Manager* actor, PlotCoord target) const {
    return travel_destination(*this, actor, target, false);
}

// Linux XP2 RVA 0x2dc1a00
bool xp1::SpyTravelNewCity::IsValidTeleportDestination(const ops::Manager* actor, PlotCoord target) const {
    return travel_destination(*this, actor, target, true);
}

bool SpyTravelNewCity::CheckTargets(const ops::Manager& actor, const ops::Operation& order) const {
    const auto* params = GetParameters(order.parameters.get());
    const auto dest = params ? params->AsLocation() : initialization::invalid;
    if (dest.IsValid()) {
        const auto* plot = tile(world, dest);
        return plot && plot->owner != -1 && !allied(world, plot->owner, actor.context.owner) &&
               IsValidTeleportDestination(&actor, dest);
    }
    if (!world.target_plots) return false;
    const auto& game = grants(world).game;
    std::vector<Hash> targets;
    for (const auto owner : game.lists.alive) {
        for (const auto id : game.players.at(owner).city_order) {
            const auto* city = world.placement.GetCity(owner, id);
            if (!city) continue;
            const auto* plot = plots(world).map.GetPlot(city->identity.location);
            if (plot && IsValidTeleportDestination(&actor, plot->location)) targets.push_back(plot->index);
        }
    }
    return publish_targets(world, std::move(targets));
}

// Linux XP2 RVA 0x2db59f0
bool SpyTravelNewCity::CanStart(const ops::Manager& actor, const ops::Operation& order,
        std::optional<PlotCoord> origin, bool visible_only) const {
    if (!actor.operations.location.IsValid() || !CanUnitEverTeleport(&actor)) return false;
    return visible_only || (travel_origin(world, actor, origin) && CheckTargets(actor, order));
}

// Linux XP2 RVA 0x2dc16e0
bool xp1::SpyTravelNewCity::CanStart(const ops::Manager& actor, const ops::Operation& order,
        std::optional<PlotCoord> origin, bool visible_only) const {
    if (!actor.operations.location.IsValid() || !CanUnitEverTeleport(&actor)) return false;
    return visible_only || (travel_origin(world, actor, origin) && GetOperation(actor.operations) == -1 &&
                            CheckTargets(actor, order));
}

// Linux XP2 RVA 0x2db5d00
void SpyTravelNewCity::Start(ops::Manager& actor, const ops::Node& node, ops::StartData&) const {
    const auto* params = GetParameters(node.parameters.get());
    if (!params) return;
    const auto dest = params->AsLocation();
    if (!dest.IsValid()) return;
    const auto* city = world.placement.GetCityAt(dest);
    if (!city) return;
    const auto previous = plot_owner(world, actor);
    const auto travel = world.GetTravelTime(&actor, city);
    const auto establish = world.GetEstablishInCityTime(&actor, city);
    auto& spy = world.unit(actor).spy;
    const auto type = grants(world).types.at(spy.experience.unit.type).hash;
    const auto arrival = Id(Hash(actor.context.turn) + travel + establish);
    world.players.at(actor.context.owner).MoveSpyOffMap(spy, type, arrival, dest);
    visibility(world, actor, previous);
    actor.Send({ops::EventType::started, GetHash()});
}

// Linux XP2 RVA 0x2db5e50
bool SpyTravelNewCity::TurnStartCheck(ops::Manager* actor) const {
    if (!actor) return false;
    const auto* city = current_city(world, *actor);
    if (!city) return false;
    if (allied(world, actor->context.owner, city->key.owner)) {
        world.AbortMission(GetHash(), *actor);
        return true;
    }
    auto& state = world.unit(*actor);
    if (state.GetOperationEndTurn() > actor->context.turn) return false;
    world.placement.SetUnit(*actor, state.GetOperationEndDestination(), 0, 0);
    end_mission(state);
    state.SetOperationEndDestination(initialization::invalid);
    finish_moves(*actor);
    return true;
}

// Linux XP2 RVA 0x2db5fc0
Id SpyTravelNewCity::GetTimeToComplete(const ops::Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2dae3f0
bool SpyCounterspy::IsValidTeleportDestination(const ops::Manager* actor, PlotCoord target) const {
    if (!actor || !target.IsValid()) return false;
    const auto& districts = world.placement.districts;
    const auto* location = districts.map.GetPlot(target);
    if (!location || Hash(location->index) >= districts.plots.size()) return false;
    const auto* district = districts.GetDistrictAt(target);
    if (!district) return false;
    const auto* origin = tile(world, actor->operations.location);
    const auto& rules = plots(world);
    const auto& site = rules.plots.at(district->plot);
    // The district's owning city ID is mirrored by its plot in the placement view.
    if (!origin || site.city_id != teleport_operations::GetOwningCity(*origin).id ||
        site.wonder != -1 || !site.district || rules.defs.districts.at(site.GetDistrictType()).internal_only)
        return false;
    return valid_placement(world, *actor, target);
}

bool SpyCounterspy::CheckTargets(const ops::Manager& actor, const ops::Operation& order,
                                 PlotCoord origin, bool expansion) const {
    const auto* params = GetParameters(order.parameters.get());
    const auto dest = params ? params->AsLocation() : initialization::invalid;
    if (dest.IsValid()) return IsValidTeleportDestination(&actor, dest);
    if (!world.target_plots) return false;
    const auto* city = world.placement.GetCityAt(origin);
    if (!city) return false;
    const auto& manager = district_manager(*city);
    const auto& rules = manager.world;
    std::vector<Hash> targets;
    for (const auto* district : manager.districts) {
        if (!district || rules.plots.at(district->plot).wonder != -1 || !district->state.complete ||
            manager.IsContaminated(district->GetType())) continue;
        if (expansion && world.DoesPlayerHaveMissionUnderwayAt(actor.context.owner,
                xp1::SpyCounterspy::GetOperationType(world.registry), district->GetLocation(rules.map)))
            continue;
        if (!rules.defs.districts.at(district->GetType()).internal_only) targets.push_back(district->plot);
    }
    return publish_targets(world, std::move(targets));
}

// Linux XP2 RVA 0x2dadc30
bool SpyCounterspy::CanStart(const ops::Manager& actor, const ops::Operation& order,
        std::optional<PlotCoord> origin, bool visible_only) const {
    if (!counter_origin(world, actor, origin, false)) return false;
    return visible_only || CheckTargets(actor, order, *origin, false);
}

// Linux XP2 RVA 0x2dba670
bool xp1::SpyCounterspy::CanStart(const ops::Manager& actor, const ops::Operation& order,
        std::optional<PlotCoord> origin, bool visible_only) const {
    if (!counter_origin(world, actor, origin, true) ||
        world.contacts.game.config.slots.at(actor.context.owner).level == contact::minor) return false;
    return visible_only || CheckTargets(actor, order, *origin, true);
}

// Linux XP2 RVA 0x2dadf30
void SpyCounterspy::Start(ops::Manager& actor, const ops::Node& node, ops::StartData& data) const {
    const auto* params = GetParameters(node.parameters.get());
    if (!params) return;
    const auto dest = params->AsLocation();
    if (!dest.IsValid()) return;
    actor.Send({ops::EventType::started, GetHash()});
    world.placement.SetUnit(actor, dest, 0, 0);
    finish_moves(actor);
    const auto* def = world.types.definitions.Find(GetHash());
    if (!def) {
        data.remove = true;
        return;
    }
    const auto turns = AdjustWholeForGameSpeed(grants(world).economic,
                                                world.types.GetTurns(def->GetCollectionIndex()));
    auto& state = world.unit(actor);
    state.SetOperation(GetHash());
    state.SetOperationEndTurn(Id(Hash(actor.context.turn) + turns));
    visibility(world, actor, plot_owner(world, actor));
    data.action = true;
    actor.Send({ops::EventType::started, GetHash()});
}

// Linux XP2 RVA 0x2dae170
bool SpyCounterspy::Update(ops::Manager& actor, const ops::Node&, ops::ProcessingData& data) const {
    finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2dae190
bool SpyCounterspy::CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2dae1a0
void SpyCounterspy::ResolveOperation(ops::Manager* actor) const {
    if (!actor) return;
    const auto* plot = plots(world).map.GetPlot(actor->operations.location);
    if (!plot) return;
    const auto* city = current_city(world, *actor);
    if (city) world.JumpToCityCenter(*actor, UINT32_MAX);
    actor->SetActivityType(ops::awake);
    if (city) world.ResetSpyData(*actor);
    auto& state = world.unit(*actor);
    end_mission(state);
    if (city) {
        const auto& xp = state.spy.experience;
        world.players.at(actor->context.owner).AddSpyMission(world.types, actor->context.turn,
            xp.unit.citizen_name, GetHash(), city->key, plot->index, 5, xp.GetLevel(), -1);
    }
}

// Linux XP2 RVA 0x2dae370
bool SpyCounterspy::TurnStartCheck(ops::Manager* actor) const {
    if (!actor || world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(actor);
    return true;
}

// Linux XP2 RVA 0x2dae3c0
Id SpyCounterspy::GetTimeToComplete(const ops::Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2dae510
bool SpyCounterspy::Deactivate(ops::Manager& actor, const ops::Node& node) const {
    world.JumpToCityCenter(actor, UINT32_MAX);
    actor.SetActivityType(ops::awake);
    world.ResetSpyData(actor);
    return BaseHandler::Deactivate(actor, node);
}

namespace xp2 {

// Linux XP2 RVA 0x2dc9ee0
Hash SpyBreachDam::GetOperationHash() { return 0xf4921fdc; }

// Linux XP2 RVA 0x2dc8dc0
SpyBreachDam::SpyBreachDam(World& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x2dc8d20
std::unique_ptr<SpyBreachDam> SpyBreachDam::Create(World& world) {
    return std::make_unique<SpyBreachDam>(world);
}

// Linux XP2 RVA 0x2dc8cf0
bool SpyBreachDam::Register(Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dc8d90
Id SpyBreachDam::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc9dc0
bool SpyBreachDam::HasDamToBreach(const ops::Manager&, const found_city::Record* city) const {
    const auto type = target_type(*this);
    if (!city || type == -1) return false;
    const auto& districts = district_manager(*city);
    const auto* district = districts.GetDistrict(type, true);
    if (!district || world.IsRequiredDistrictContaminated(city, type)) return false;
    const auto location = district->GetLocation(districts.world.map);
    return !districts.IsPillaged(type, location) && districts.IsComplete(type, location);
}

// Linux XP2 RVA 0x2dc8df0
bool SpyBreachDam::CanStart(const ops::Manager& actor, const ops::Operation&,
        std::optional<PlotCoord> target, bool) const {
    const auto* city = owning_city(world, foreign_city(world, actor, target, false));
    const auto type = target_type(*this);
    if (!city || type == -1) return false;
    const auto* district = district_manager(*city).GetDistrict(type, true);
    return district && HasDamToBreach(actor, city) && list_target(*this, actor, district, false);
}

// Linux XP2 RVA 0x2dc9020
void SpyBreachDam::Start(ops::Manager& actor, const ops::Node&, ops::StartData& data) const {
    begin_district_mission(*this, actor, data);
}

// Linux XP2 RVA 0x2dc9180
bool SpyBreachDam::Update(ops::Manager& actor, const ops::Node&, ops::ProcessingData& data) const {
    finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2dc91a0
bool SpyBreachDam::CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2dc91b0
bool SpyBreachDam::TurnStartCheck(ops::Manager* actor) const {
    if (!actor) return false;
    if (!HasDamToBreach(*actor, current_city(world, *actor))) {
        world.AbortMission(GetHash(), *actor);
        return true;
    }
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2dc9260
Id SpyBreachDam::GetTimeToComplete(const ops::Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2dc9370
void SpyBreachDam::ResolveOperation(ops::Manager& actor) const {
    resolve(*this, actor, -1, [&](const found_city::Record& city, bool detected) {
        ResolveBreachDam(actor, &city);
        const Id recipient = city.key.owner;
        city_success(*this, actor, city, detected, 0x4d5dfada, 0x5def5a4f, {&recipient, 1});
        return -1;
    });
}

// Linux XP2 RVA 0x2dc9c00
void SpyBreachDam::ResolveBreachDam(ops::Manager& actor, const found_city::Record* city) const {
    if (!city) return;
    if (!world.damage || !world.damage->events.rivers)
        throw std::invalid_argument("missing Breach Dam river damage services");
    pillage_district(world, *city, target_type(*this), actor.operations.location);
    const auto plot = plots(world).map.GetPlotIndex(actor.operations.location);
    const auto& rivers = *world.damage->events.rivers;
    for (const auto type : rivers.GetRiverTypes(plot))
        rivers.DamageAllStructures(type, *world.damage);
}

// Linux XP2 RVA 0x2dc9d40
bool SpyBreachDam::Deactivate(ops::Manager& actor, const ops::Node& node) const {
    deactivate_mission(world, actor);
    return BaseHandler::Deactivate(actor, node);
}

} // namespace xp2
} // namespace spy_operations
} // namespace c6

#if 0 // XP2 scaffold
// GameCore::Rules::Espionage::Instance
// XP2 pending 0x2bea4f0
c6::spy_operations::World::~World() {
    throw "TODO: reconstruct 0x2bea4f0";
}
// XP2 pending 0x2be62b0
c6::spy_operations::World::World() {
    throw "TODO: reconstruct 0x2be62b0";
}
// XP2 pending 0x2be6280
bool c6::spy_operations::World::IsKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2be6280";
}
// XP2 pending 0x2be62a0
bool c6::spy_operations::World::IsFinalKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2be62a0";
}
// XP2 pending 0x2be6320
void c6::spy_operations::World::Uninitialize() {
    throw "TODO: reconstruct 0x2be6320";
}
// XP2 pending 0x2be62e0
void c6::spy_operations::World::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x2be62e0";
}
// XP2 pending 0x2be62f0
void c6::spy_operations::World::Write(Serialization::OStream & stream) {
    throw "TODO: reconstruct 0x2be62f0";
}
// XP2 pending 0x2be6a80
Localization::String c6::spy_operations::World::BuildOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkSpy, Localization::String szRewardText) {
    throw "TODO: reconstruct 0x2be6a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Espionage::Shared::Instance
// XP2 pending 0x26ae230
c6::spy_operations::World::World() {
    throw "TODO: reconstruct 0x26ae230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Espionage
// XP2 pending 0x2c2d440
GameCore::Unit::Espionage & c6::spy_operations::UnitEspionage::operator=(const GameCore::Unit::Espionage &) {
    throw "TODO: reconstruct 0x2c2d440";
}
// XP2 pending 0x2c15f80
c6::spy_operations::UnitEspionage::UnitEspionage() {
    throw "TODO: reconstruct 0x2c15f80";
}
// XP2 pending 0x2c15fe0
c6::spy_operations::UnitEspionage::~UnitEspionage() {
    throw "TODO: reconstruct 0x2c15fe0";
}
// XP2 pending 0x2c16680
AutoVariableString c6::spy_operations::UnitEspionage::toString() const {
    throw "TODO: reconstruct 0x2c16680";
}
// XP2 pending 0x2c16490
Localization::String c6::spy_operations::UnitEspionage::GetLootName() const {
    throw "TODO: reconstruct 0x2c16490";
}
// XP2 pending 0x2c16600
Localization::String c6::spy_operations::UnitEspionage::GetPursuingSpyName() const {
    throw "TODO: reconstruct 0x2c16600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyBaseHandler
// XP2 pending 0x2dadb20
c6::spy_operations::SpyBaseHandler::~SpyBaseHandler() {
    throw "TODO: reconstruct 0x2dadb20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyCounterspy
// XP2 pending 0x2dae5a0
c6::spy_operations::SpyCounterspy::~SpyCounterspy() {
    throw "TODO: reconstruct 0x2dae5a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyDisruptRocketry
// XP2 pending 0x2daf6f0
c6::spy_operations::SpyDisruptRocketry::~SpyDisruptRocketry() {
    throw "TODO: reconstruct 0x2daf6f0";
}
// XP2 pending 0x2daec10
Localization::String c6::spy_operations::SpyDisruptRocketry::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    throw "TODO: reconstruct 0x2daec10";
}
// XP2 pending 0x2daecd0
Localization::String c6::spy_operations::SpyDisruptRocketry::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    throw "TODO: reconstruct 0x2daecd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyGainSources
// XP2 pending 0x2db00a0
c6::spy_operations::SpyGainSources::~SpyGainSources() {
    throw "TODO: reconstruct 0x2db00a0";
}
// XP2 pending 0x2dafb90
Localization::String c6::spy_operations::SpyGainSources::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    throw "TODO: reconstruct 0x2dafb90";
}
// XP2 pending 0x2dafc50
Localization::String c6::spy_operations::SpyGainSources::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    throw "TODO: reconstruct 0x2dafc50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyGreatWorkHeist
// XP2 pending 0x2db1360
c6::spy_operations::SpyGreatWorkHeist::~SpyGreatWorkHeist() {
    throw "TODO: reconstruct 0x2db1360";
}
// XP2 pending 0x2db0730
Localization::String c6::spy_operations::SpyGreatWorkHeist::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    throw "TODO: reconstruct 0x2db0730";
}
// XP2 pending 0x2db07f0
Localization::String c6::spy_operations::SpyGreatWorkHeist::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    throw "TODO: reconstruct 0x2db07f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyListeningPost
// XP2 pending 0x2db1c20
c6::spy_operations::SpyListeningPost::~SpyListeningPost() {
    throw "TODO: reconstruct 0x2db1c20";
}
// XP2 pending 0x2db1a90
Localization::String c6::spy_operations::SpyListeningPost::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    throw "TODO: reconstruct 0x2db1a90";
}
// XP2 pending 0x2db1af0
Localization::String c6::spy_operations::SpyListeningPost::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    throw "TODO: reconstruct 0x2db1af0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyRecruitPartisans
// XP2 pending 0x2db2490
c6::spy_operations::SpyRecruitPartisans::~SpyRecruitPartisans() {
    throw "TODO: reconstruct 0x2db2490";
}
// XP2 pending 0x2db2210
Localization::String c6::spy_operations::SpyRecruitPartisans::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    throw "TODO: reconstruct 0x2db2210";
}
// XP2 pending 0x2db22d0
Localization::String c6::spy_operations::SpyRecruitPartisans::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    throw "TODO: reconstruct 0x2db22d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpySabotageProduction
// XP2 pending 0x2db35a0
c6::spy_operations::SpySabotageProduction::~SpySabotageProduction() {
    throw "TODO: reconstruct 0x2db35a0";
}
// XP2 pending 0x2db2ac0
Localization::String c6::spy_operations::SpySabotageProduction::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    throw "TODO: reconstruct 0x2db2ac0";
}
// XP2 pending 0x2db2b80
Localization::String c6::spy_operations::SpySabotageProduction::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    throw "TODO: reconstruct 0x2db2b80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpySiphonFunds
// XP2 pending 0x2db4590
c6::spy_operations::SpySiphonFunds::~SpySiphonFunds() {
    throw "TODO: reconstruct 0x2db4590";
}
// XP2 pending 0x2db3c60
Localization::String c6::spy_operations::SpySiphonFunds::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    throw "TODO: reconstruct 0x2db3c60";
}
// XP2 pending 0x2db3d40
Localization::String c6::spy_operations::SpySiphonFunds::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    throw "TODO: reconstruct 0x2db3d40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyStealTechBoost
// XP2 pending 0x2db58d0
c6::spy_operations::SpyStealTechBoost::~SpyStealTechBoost() {
    throw "TODO: reconstruct 0x2db58d0";
}
// XP2 pending 0x2db4c80
Localization::String c6::spy_operations::SpyStealTechBoost::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    throw "TODO: reconstruct 0x2db4c80";
}
// XP2 pending 0x2db4d40
Localization::String c6::spy_operations::SpyStealTechBoost::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    throw "TODO: reconstruct 0x2db4d40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyTravelNewCity
// XP2 pending 0x2db6370
c6::spy_operations::SpyTravelNewCity::~SpyTravelNewCity() {
    throw "TODO: reconstruct 0x2db6370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyCounterspy
// XP2 pending 0x2dbaa30
c6::spy_operations::xp1::SpyCounterspy::~SpyCounterspy() {
    throw "TODO: reconstruct 0x2dbaa30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyDisruptRocketry
// XP2 pending 0x2dbae50
c6::spy_operations::xp1::SpyDisruptRocketry::~SpyDisruptRocketry() {
    throw "TODO: reconstruct 0x2dbae50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyFabricateScandal
// XP2 pending 0x2dbce40
c6::spy_operations::xp1::SpyFabricateScandal::~SpyFabricateScandal() {
    throw "TODO: reconstruct 0x2dbce40";
}
// XP2 pending 0x2dbb2e0
Localization::String c6::spy_operations::xp1::SpyFabricateScandal::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    throw "TODO: reconstruct 0x2dbb2e0";
}
// XP2 pending 0x2dbb3a0
Localization::String c6::spy_operations::xp1::SpyFabricateScandal::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    throw "TODO: reconstruct 0x2dbb3a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyFomentUnrest
// XP2 pending 0x2dbde70
c6::spy_operations::xp1::SpyFomentUnrest::~SpyFomentUnrest() {
    throw "TODO: reconstruct 0x2dbde70";
}
// XP2 pending 0x2dbd2c0
Localization::String c6::spy_operations::xp1::SpyFomentUnrest::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    throw "TODO: reconstruct 0x2dbd2c0";
}
// XP2 pending 0x2dbd380
Localization::String c6::spy_operations::xp1::SpyFomentUnrest::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    throw "TODO: reconstruct 0x2dbd380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyGainSources
// XP2 pending 0x2dbe170
c6::spy_operations::xp1::SpyGainSources::~SpyGainSources() {
    throw "TODO: reconstruct 0x2dbe170";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyGreatWorkHeist
// XP2 pending 0x2dbe5e0
c6::spy_operations::xp1::SpyGreatWorkHeist::~SpyGreatWorkHeist() {
    throw "TODO: reconstruct 0x2dbe5e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyListeningPost
// XP2 pending 0x2dbe8b0
c6::spy_operations::xp1::SpyListeningPost::~SpyListeningPost() {
    throw "TODO: reconstruct 0x2dbe8b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyNeutralizeGovernor
// XP2 pending 0x2dbf9c0
c6::spy_operations::xp1::SpyNeutralizeGovernor::~SpyNeutralizeGovernor() {
    throw "TODO: reconstruct 0x2dbf9c0";
}
// XP2 pending 0x2dbed80
Localization::String c6::spy_operations::xp1::SpyNeutralizeGovernor::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    throw "TODO: reconstruct 0x2dbed80";
}
// XP2 pending 0x2dbee40
Localization::String c6::spy_operations::xp1::SpyNeutralizeGovernor::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    throw "TODO: reconstruct 0x2dbee40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyRecruitPartisans
// XP2 pending 0x2dc08b0
c6::spy_operations::xp1::SpyRecruitPartisans::~SpyRecruitPartisans() {
    throw "TODO: reconstruct 0x2dc08b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpySabotageProduction
// XP2 pending 0x2dc0cc0
c6::spy_operations::xp1::SpySabotageProduction::~SpySabotageProduction() {
    throw "TODO: reconstruct 0x2dc0cc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpySiphonFunds
// XP2 pending 0x2dc10d0
c6::spy_operations::xp1::SpySiphonFunds::~SpySiphonFunds() {
    throw "TODO: reconstruct 0x2dc10d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyStealTechBoost
// XP2 pending 0x2dc15c0
c6::spy_operations::xp1::SpyStealTechBoost::~SpyStealTechBoost() {
    throw "TODO: reconstruct 0x2dc15c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyTravelNewCity
// XP2 pending 0x2dc1bf0
c6::spy_operations::xp1::SpyTravelNewCity::~SpyTravelNewCity() {
    throw "TODO: reconstruct 0x2dc1bf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::SpyBreachDam
// XP2 pending 0x2dc9ef0
c6::spy_operations::xp2::SpyBreachDam::~SpyBreachDam() {
    throw "TODO: reconstruct 0x2dc9ef0";
}
// XP2 pending 0x2dc9290
Localization::String c6::spy_operations::xp2::SpyBreachDam::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    throw "TODO: reconstruct 0x2dc9290";
}
// XP2 pending 0x2dc9350
Localization::String c6::spy_operations::xp2::SpyBreachDam::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    throw "TODO: reconstruct 0x2dc9350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBoostAllSpies
// XP2 pending 0x2437510
c6::spy_operations::AdjustBoostAllSpies::~AdjustBoostAllSpies() {
    throw "TODO: reconstruct 0x2437510";
}
// XP2 pending 0x25e79e0
c6::spy_operations::AdjustBoostAllSpies::AdjustBoostAllSpies() {
    throw "TODO: reconstruct 0x25e79e0";
}
// XP2 pending 0x23ce190
const char * c6::spy_operations::AdjustBoostAllSpies::GetTypeName() {
    throw "TODO: reconstruct 0x23ce190";
}
// XP2 pending 0x23ce1a0
void c6::spy_operations::AdjustBoostAllSpies::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ce1a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCitySpyBonus
// XP2 pending 0x24314a0
c6::spy_operations::AdjustCitySpyBonus::~AdjustCitySpyBonus() {
    throw "TODO: reconstruct 0x24314a0";
}
// XP2 pending 0x24789f0
c6::spy_operations::AdjustCitySpyBonus::AdjustCitySpyBonus() {
    throw "TODO: reconstruct 0x24789f0";
}
// XP2 pending 0x2347b30
const char * c6::spy_operations::AdjustCitySpyBonus::GetTypeName() {
    throw "TODO: reconstruct 0x2347b30";
}
// XP2 pending 0x2347b40
void c6::spy_operations::AdjustCitySpyBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2347b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus
// XP2 pending 0x24319e0
c6::spy_operations::AdjustDistrictWithinOneHexEspionageDefenseBonus::~AdjustDistrictWithinOneHexEspionageDefenseBonus() {
    throw "TODO: reconstruct 0x24319e0";
}
// XP2 pending 0x2484ed0
c6::spy_operations::AdjustDistrictWithinOneHexEspionageDefenseBonus::AdjustDistrictWithinOneHexEspionageDefenseBonus() {
    throw "TODO: reconstruct 0x2484ed0";
}
// XP2 pending 0x234add0
const char * c6::spy_operations::AdjustDistrictWithinOneHexEspionageDefenseBonus::GetTypeName() {
    throw "TODO: reconstruct 0x234add0";
}
// XP2 pending 0x234ade0
void c6::spy_operations::AdjustDistrictWithinOneHexEspionageDefenseBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234ade0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustEscapeBoost
// XP2 pending 0x2431ae0
c6::spy_operations::AdjustEscapeBoost::~AdjustEscapeBoost() {
    throw "TODO: reconstruct 0x2431ae0";
}
// XP2 pending 0x24879d0
c6::spy_operations::AdjustEscapeBoost::AdjustEscapeBoost() {
    throw "TODO: reconstruct 0x24879d0";
}
// XP2 pending 0x234b5c0
const char * c6::spy_operations::AdjustEscapeBoost::GetTypeName() {
    throw "TODO: reconstruct 0x234b5c0";
}
// XP2 pending 0x234b5d0
void c6::spy_operations::AdjustEscapeBoost::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234b5d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel
// XP2 pending 0x2432000
c6::spy_operations::AdjustPlayerCounterSpyYieldAwardPerLevel::~AdjustPlayerCounterSpyYieldAwardPerLevel() {
    throw "TODO: reconstruct 0x2432000";
}
// XP2 pending 0x2493c20
c6::spy_operations::AdjustPlayerCounterSpyYieldAwardPerLevel::AdjustPlayerCounterSpyYieldAwardPerLevel() {
    throw "TODO: reconstruct 0x2493c20";
}
// XP2 pending 0x234e360
const char * c6::spy_operations::AdjustPlayerCounterSpyYieldAwardPerLevel::GetTypeName() {
    throw "TODO: reconstruct 0x234e360";
}
// XP2 pending 0x234e370
void c6::spy_operations::AdjustPlayerCounterSpyYieldAwardPerLevel::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234e370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerSpyBonus
// XP2 pending 0x2432350
c6::spy_operations::AdjustPlayerSpyBonus::~AdjustPlayerSpyBonus() {
    throw "TODO: reconstruct 0x2432350";
}
// XP2 pending 0x249c4d0
c6::spy_operations::AdjustPlayerSpyBonus::AdjustPlayerSpyBonus() {
    throw "TODO: reconstruct 0x249c4d0";
}
// XP2 pending 0x2350050
const char * c6::spy_operations::AdjustPlayerSpyBonus::GetTypeName() {
    throw "TODO: reconstruct 0x2350050";
}
// XP2 pending 0x2350060
void c6::spy_operations::AdjustPlayerSpyBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2350060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerStealTechBoosts
// XP2 pending 0x2432370
c6::spy_operations::AdjustPlayerStealTechBoosts::~AdjustPlayerStealTechBoosts() {
    throw "TODO: reconstruct 0x2432370";
}
// XP2 pending 0x249ca30
c6::spy_operations::AdjustPlayerStealTechBoosts::AdjustPlayerStealTechBoosts() {
    throw "TODO: reconstruct 0x249ca30";
}
// XP2 pending 0x23501a0
const char * c6::spy_operations::AdjustPlayerStealTechBoosts::GetTypeName() {
    throw "TODO: reconstruct 0x23501a0";
}
// XP2 pending 0x23501b0
void c6::spy_operations::AdjustPlayerStealTechBoosts::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23501b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent
// XP2 pending 0x24323f0
c6::spy_operations::AdjustPlayerTargetCitySpyYieldPercent::~AdjustPlayerTargetCitySpyYieldPercent() {
    throw "TODO: reconstruct 0x24323f0";
}
// XP2 pending 0x249d560
c6::spy_operations::AdjustPlayerTargetCitySpyYieldPercent::AdjustPlayerTargetCitySpyYieldPercent() {
    throw "TODO: reconstruct 0x249d560";
}
// XP2 pending 0x2350990
const char * c6::spy_operations::AdjustPlayerTargetCitySpyYieldPercent::GetTypeName() {
    throw "TODO: reconstruct 0x2350990";
}
// XP2 pending 0x23509a0
void c6::spy_operations::AdjustPlayerTargetCitySpyYieldPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23509a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost
// XP2 pending 0x2438320
c6::spy_operations::AdjustSpyCounterspyAdjacentLevelBoost::~AdjustSpyCounterspyAdjacentLevelBoost() {
    throw "TODO: reconstruct 0x2438320";
}
// XP2 pending 0x260cd20
c6::spy_operations::AdjustSpyCounterspyAdjacentLevelBoost::AdjustSpyCounterspyAdjacentLevelBoost() {
    throw "TODO: reconstruct 0x260cd20";
}
// XP2 pending 0x23d6c20
const char * c6::spy_operations::AdjustSpyCounterspyAdjacentLevelBoost::GetTypeName() {
    throw "TODO: reconstruct 0x23d6c20";
}
// XP2 pending 0x23d6c30
void c6::spy_operations::AdjustSpyCounterspyAdjacentLevelBoost::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d6c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustSpyCounterspyEntireCity
// XP2 pending 0x2438340
c6::spy_operations::AdjustSpyCounterspyEntireCity::~AdjustSpyCounterspyEntireCity() {
    throw "TODO: reconstruct 0x2438340";
}
// XP2 pending 0x260d280
c6::spy_operations::AdjustSpyCounterspyEntireCity::AdjustSpyCounterspyEntireCity() {
    throw "TODO: reconstruct 0x260d280";
}
// XP2 pending 0x23d6d20
const char * c6::spy_operations::AdjustSpyCounterspyEntireCity::GetTypeName() {
    throw "TODO: reconstruct 0x23d6d20";
}
// XP2 pending 0x23d6d30
void c6::spy_operations::AdjustSpyCounterspyEntireCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d6d30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustSpyEstablishTime
// XP2 pending 0x24329c0
c6::spy_operations::AdjustSpyEstablishTime::~AdjustSpyEstablishTime() {
    throw "TODO: reconstruct 0x24329c0";
}
// XP2 pending 0x24abf40
c6::spy_operations::AdjustSpyEstablishTime::AdjustSpyEstablishTime() {
    throw "TODO: reconstruct 0x24abf40";
}
// XP2 pending 0x2354250
const char * c6::spy_operations::AdjustSpyEstablishTime::GetTypeName() {
    throw "TODO: reconstruct 0x2354250";
}
// XP2 pending 0x2354260
void c6::spy_operations::AdjustSpyEstablishTime::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2354260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustSpyOffensiveOperationTime
// XP2 pending 0x2436410
c6::spy_operations::AdjustSpyOffensiveOperationTime::~AdjustSpyOffensiveOperationTime() {
    throw "TODO: reconstruct 0x2436410";
}
// XP2 pending 0x2592210
c6::spy_operations::AdjustSpyOffensiveOperationTime::AdjustSpyOffensiveOperationTime() {
    throw "TODO: reconstruct 0x2592210";
}
// XP2 pending 0x23a8720
const char * c6::spy_operations::AdjustSpyOffensiveOperationTime::GetTypeName() {
    throw "TODO: reconstruct 0x23a8720";
}
// XP2 pending 0x23a8730
void c6::spy_operations::AdjustSpyOffensiveOperationTime::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a8730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustSpyOperationChance
// XP2 pending 0x24329e0
c6::spy_operations::AdjustSpyOperationChance::~AdjustSpyOperationChance() {
    throw "TODO: reconstruct 0x24329e0";
}
// XP2 pending 0x24ac4a0
c6::spy_operations::AdjustSpyOperationChance::AdjustSpyOperationChance() {
    throw "TODO: reconstruct 0x24ac4a0";
}
// XP2 pending 0x2354350
const char * c6::spy_operations::AdjustSpyOperationChance::GetTypeName() {
    throw "TODO: reconstruct 0x2354350";
}
// XP2 pending 0x2354360
void c6::spy_operations::AdjustSpyOperationChance::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2354360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustSpyOperationTime
// XP2 pending 0x2432a00
c6::spy_operations::AdjustSpyOperationTime::~AdjustSpyOperationTime() {
    throw "TODO: reconstruct 0x2432a00";
}
// XP2 pending 0x24aca00
c6::spy_operations::AdjustSpyOperationTime::AdjustSpyOperationTime() {
    throw "TODO: reconstruct 0x24aca00";
}
// XP2 pending 0x23544c0
const char * c6::spy_operations::AdjustSpyOperationTime::GetTypeName() {
    throw "TODO: reconstruct 0x23544c0";
}
// XP2 pending 0x23544d0
void c6::spy_operations::AdjustSpyOperationTime::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23544d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantSpy
// XP2 pending 0x2434880
c6::spy_operations::GrantSpy::~GrantSpy() {
    throw "TODO: reconstruct 0x2434880";
}
// XP2 pending 0x24eef40
c6::spy_operations::GrantSpy::GrantSpy() {
    throw "TODO: reconstruct 0x24eef40";
}
// XP2 pending 0x236d170
const char * c6::spy_operations::GrantSpy::GetTypeName() {
    throw "TODO: reconstruct 0x236d170";
}
// XP2 pending 0x236d180
void c6::spy_operations::GrantSpy::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236d180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::KillEmergencyTargetSpyInCity
// XP2 pending 0x2436dc0
c6::spy_operations::KillEmergencyTargetSpyInCity::~KillEmergencyTargetSpyInCity() {
    throw "TODO: reconstruct 0x2436dc0";
}
// XP2 pending 0x2436df0
c6::spy_operations::KillEmergencyTargetSpyInCity::~KillEmergencyTargetSpyInCity() {
    throw "TODO: reconstruct 0x2436df0";
}
// XP2 pending 0x25a1f70
c6::spy_operations::KillEmergencyTargetSpyInCity::KillEmergencyTargetSpyInCity() {
    throw "TODO: reconstruct 0x25a1f70";
}
// XP2 pending 0x23aea40
const char * c6::spy_operations::KillEmergencyTargetSpyInCity::GetTypeName() {
    throw "TODO: reconstruct 0x23aea40";
}
// XP2 pending 0x23aea50
void c6::spy_operations::KillEmergencyTargetSpyInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23aea50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold: outside stock definitions
// XP2 pending 0x2be6270
// DWARF Rules_Espionage.cpp:56
GameCore::Rules::Espionage::Instance & GameCore::Rules::Espionage::Get() {
    throw "TODO: reconstruct 0x2be6270";
}
#endif // XP2 scaffold: outside stock definitions
