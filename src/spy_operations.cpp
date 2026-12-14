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

// Linux XP2 RVA 0x2be6270
EspionageRules* EspionageRules::Get(const components::RuleManager& rules) {
    return dynamic_cast<EspionageRules*>(rules.GetRules(initialization::MakeHash("ESPIONAGE")));
}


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

// Linux XP2 RVA 0x2c15f80
UnitEspionage::UnitEspionage(SpyUnit& owner, const Types& rows)
    : spy(owner), types(rows), destination(PlotCoord::Default()) {}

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
    /* XP2 assembly
    0x2bea4f0: push   rbx
    0x2bea4f1: mov    rbx,rdi
    0x2bea4f4: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2bea4f9: mov    rdi,rbx
    0x2bea4fc: pop    rbx
    0x2bea4fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2bea4f0";
}
// XP2 pending 0x2be62b0
c6::spy_operations::World::World() {
    /* XP2 assembly
    0x2be62b0: push   rbx
    0x2be62b1: mov    rbx,rdi
    0x2be62b4: call   1f16b10 <GameCore::Rules::Espionage::Shared::Instance::Instance()@plt>
    0x2be62b9: mov    rdi,rbx
    0x2be62bc: call   1ec32e0 <GameCore::Rules::IInstance::IInstance()@plt>
    0x2be62c1: mov    rax,QWORD PTR [rip+0xf228f8]        # 3b08bc0 <vtable for GameCore::Rules::Espionage::Instance+0x25640>
    0x2be62c8: add    rax,0x10
    0x2be62cc: mov    QWORD PTR [rbx],rax
    0x2be62cf: mov    DWORD PTR [rbx+0x8],0x0
    0x2be62d6: pop    rbx
    0x2be62d7: ret
    */
    throw "TODO: reconstruct 0x2be62b0";
}
// XP2 pending 0x2be6280
bool c6::spy_operations::World::IsKindOf(uint uiType) const {
    /* XP2 assembly
    0x2be6280: mov    al,0x1
    0x2be6282: test   esi,esi
    0x2be6284: je     2be628e
    0x2be6286: cmp    esi,0x34668093
    0x2be628c: jne    2be628f
    0x2be628e: ret
    0x2be628f: xor    eax,eax
    0x2be6291: ret
    */
    throw "TODO: reconstruct 0x2be6280";
}
// XP2 pending 0x2be62a0
bool c6::spy_operations::World::IsFinalKindOf(uint uiType) const {
    /* XP2 assembly
    0x2be62a0: cmp    esi,0x34668093
    0x2be62a6: sete   al
    0x2be62a9: ret
    */
    throw "TODO: reconstruct 0x2be62a0";
}
// XP2 pending 0x2be6320
void c6::spy_operations::World::Uninitialize() {
    /* XP2 assembly
    0x2be6320: mov    rdi,QWORD PTR [rip+0x1020461]        # 3c06788 <GameCore::Rules::Espionage::ms_pkInstance>
    0x2be6327: test   rdi,rdi
    0x2be632a: je     2be6337
    0x2be632c: push   rax
    0x2be632d: mov    rax,QWORD PTR [rdi]
    0x2be6330: call   QWORD PTR [rax+0x8]
    0x2be6333: add    rsp,0x8
    0x2be6337: mov    QWORD PTR [rip+0x1020446],0x0        # 3c06788 <GameCore::Rules::Espionage::ms_pkInstance>
    0x2be6342: ret
    */
    throw "TODO: reconstruct 0x2be6320";
}
// XP2 pending 0x2be62e0
void c6::spy_operations::World::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2be62e0: lea    rax,[rdi+0x8]
    0x2be62e4: mov    rdi,rsi
    0x2be62e7: mov    rsi,rax
    0x2be62ea: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    throw "TODO: reconstruct 0x2be62e0";
}
// XP2 pending 0x2be62f0
void c6::spy_operations::World::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2be62f0: ret
    */
    throw "TODO: reconstruct 0x2be62f0";
}
// XP2 pending 0x2be6a80
Localization::String c6::spy_operations::World::BuildOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkSpy, Localization::String szRewardText) {
    /* XP2 assembly
    0x2be6a80: push   rbp
    0x2be6a81: push   r15
    0x2be6a83: push   r14
    0x2be6a85: push   r13
    0x2be6a87: push   r12
    0x2be6a89: push   rbx
    0x2be6a8a: sub    rsp,0xab8
    0x2be6a91: mov    QWORD PTR [rsp+0xb0],r8
    0x2be6a99: mov    r14,rcx
    0x2be6a9c: mov    ebp,edx
    0x2be6a9e: mov    r13,rsi
    0x2be6aa1: mov    r15,rdi
    0x2be6aa4: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2be6aa9: mov    rbx,rax
    0x2be6aac: mov    rdi,r15
    0x2be6aaf: call   1eeb740 <Localization::String::String()@plt>
    0x2be6ab4: mov    rdi,rbx
    0x2be6ab7: mov    esi,ebp
    0x2be6ab9: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x2be6abe: mov    r12,rax
    0x2be6ac1: test   r12,r12
    0x2be6ac4: je     2be7195
    0x2be6aca: lea    rdi,[rsp+0xb8]
    0x2be6ad2: mov    QWORD PTR [rsp+0x8],r15
    0x2be6ad7: call   1eeb740 <Localization::String::String()@plt>
    0x2be6adc: lea    rdi,[rsp+0x438]
    0x2be6ae4: call   1eeb740 <Localization::String::String()@plt>
    0x2be6ae9: lea    rdi,[rsp+0x4b8]
    0x2be6af1: call   1eeb740 <Localization::String::String()@plt>
    0x2be6af6: lea    rdi,[rsp+0x3b8]
    0x2be6afe: call   1eeb740 <Localization::String::String()@plt>
    0x2be6b03: lea    rdi,[rsp+0x338]
    0x2be6b0b: call   1eeb740 <Localization::String::String()@plt>
    0x2be6b10: lea    rdi,[rsp+0x2b8]
    0x2be6b18: call   1eeb740 <Localization::String::String()@plt>
    0x2be6b1d: lea    rdi,[rsp+0x238]
    0x2be6b25: call   1eeb740 <Localization::String::String()@plt>
    0x2be6b2a: lea    rdi,[rsp+0x1b8]
    0x2be6b32: call   1eeb740 <Localization::String::String()@plt>
    0x2be6b37: lea    rdi,[rsp+0x138]
    0x2be6b3f: call   1eeb740 <Localization::String::String()@plt>
    0x2be6b44: mov    esi,ebp
    0x2be6b46: mov    rdx,r14
    0x2be6b49: call   1f71080 <GameCore::Rules::Espionage::Instance::GetTimeToComplete(GameCore::UnitOperationTypes, GameCore::Unit::Instance const*)@plt>
    0x2be6b4e: mov    r15d,eax
    0x2be6b51: mov    rdi,r14
    0x2be6b54: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2be6b59: lea    rdi,[rsp+0x10]
    0x2be6b5e: mov    rsi,rax
    0x2be6b61: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2be6b66: lea    rdi,[rsp+0x90]
    0x2be6b6e: lea    r9,[rsp+0x10]
    0x2be6b73: xor    r8d,r8d
    0x2be6b76: mov    rsi,r13
    0x2be6b79: mov    edx,ebp
    0x2be6b7b: mov    rcx,r14
    0x2be6b7e: call   1e25210 <GameCore::Rules::Espionage::Instance::GetResultsArray(GameCore::UnitOperationTypes, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord const&)@plt>
    0x2be6b83: lea    rsi,[rip+0x386a06]        # 2f6d590 <typeinfo name for GameCore::Rules::Era::Shared::Instance+0x90>
    0x2be6b8a: lea    rdi,[rsp+0x10]
    0x2be6b8f: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be6b94: lea    rdi,[rsp+0xb8]
    0x2be6b9c: lea    rsi,[rsp+0x10]
    0x2be6ba1: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2be6ba6: lea    rdi,[rsp+0x10]
    0x2be6bab: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6bb0: mov    rdi,r12
    0x2be6bb3: call   1ee2310 <GameCore::Definition::UnitOperation::GetDescription() const@plt>
    0x2be6bb8: lea    rdi,[rsp+0xa38]
    0x2be6bc0: mov    rsi,rax
    0x2be6bc3: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be6bc8: lea    rdi,[rsp+0xb8]
    0x2be6bd0: lea    rsi,[rsp+0xa38]
    0x2be6bd8: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2be6bdd: lea    rdi,[rsp+0xa38]
    0x2be6be5: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6bea: lea    rdi,[rsp+0xb8]
    0x2be6bf2: mov    esi,r15d
    0x2be6bf5: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2be6bfa: lea    rsi,[rip+0x3869ac]        # 2f6d5ad <typeinfo name for GameCore::Rules::Era::Shared::Instance+0xad>
    0x2be6c01: lea    rdi,[rsp+0x10]
    0x2be6c06: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be6c0b: lea    rdi,[rsp+0x438]
    0x2be6c13: lea    rsi,[rsp+0x10]
    0x2be6c18: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2be6c1d: lea    rdi,[rsp+0x10]
    0x2be6c22: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6c27: lea    rdi,[rsp+0x9b8]
    0x2be6c2f: mov    rsi,QWORD PTR [rsp+0xb0]
    0x2be6c37: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2be6c3c: lea    rdi,[rsp+0x438]
    0x2be6c44: lea    rsi,[rsp+0x9b8]
    0x2be6c4c: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2be6c51: lea    rdi,[rsp+0x9b8]
    0x2be6c59: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6c5e: lea    rsi,[rip+0x386966]        # 2f6d5cb <typeinfo name for GameCore::Rules::Era::Shared::Instance+0xcb>
    0x2be6c65: lea    rdi,[rsp+0x10]
    0x2be6c6a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be6c6f: lea    rdi,[rsp+0x4b8]
    0x2be6c77: lea    rsi,[rsp+0x10]
    0x2be6c7c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2be6c81: lea    rdi,[rsp+0x10]
    0x2be6c86: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6c8b: lea    rdi,[rsp+0x90]
    0x2be6c93: mov    esi,0x5
    0x2be6c98: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2be6c9d: imul   ebx,DWORD PTR [rax],0x64
    0x2be6ca0: lea    rsi,[rip+0x386944]        # 2f6d5eb <typeinfo name for GameCore::Rules::Era::Shared::Instance+0xeb>
    0x2be6ca7: lea    rdi,[rsp+0x10]
    0x2be6cac: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be6cb1: lea    rdi,[rsp+0x3b8]
    0x2be6cb9: lea    rsi,[rsp+0x10]
    0x2be6cbe: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2be6cc3: add    ebx,0x6c
    0x2be6cc6: movsxd rax,ebx
    0x2be6cc9: imul   rbx,rax,0x4bda12f7
    0x2be6cd0: mov    rax,rbx
    0x2be6cd3: shr    rax,0x3f
    0x2be6cd7: sar    rbx,0x26
    0x2be6cdb: add    ebx,eax
    0x2be6cdd: lea    rdi,[rsp+0x10]
    0x2be6ce2: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6ce7: lea    rdi,[rsp+0x3b8]
    0x2be6cef: mov    esi,ebx
    0x2be6cf1: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2be6cf6: lea    rdi,[rsp+0x90]
    0x2be6cfe: mov    esi,0x4
    0x2be6d03: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2be6d08: imul   ebx,DWORD PTR [rax],0x64
    0x2be6d0b: lea    rsi,[rip+0x3868ef]        # 2f6d601 <typeinfo name for GameCore::Rules::Era::Shared::Instance+0x101>
    0x2be6d12: lea    rdi,[rsp+0x10]
    0x2be6d17: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be6d1c: lea    rdi,[rsp+0x338]
    0x2be6d24: lea    rsi,[rsp+0x10]
    0x2be6d29: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2be6d2e: add    ebx,0x6c
    0x2be6d31: movsxd rax,ebx
    0x2be6d34: imul   rbx,rax,0x4bda12f7
    0x2be6d3b: mov    rax,rbx
    0x2be6d3e: shr    rax,0x3f
    0x2be6d42: sar    rbx,0x26
    0x2be6d46: add    ebx,eax
    0x2be6d48: lea    rdi,[rsp+0x10]
    0x2be6d4d: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6d52: lea    rdi,[rsp+0x338]
    0x2be6d5a: mov    esi,ebx
    0x2be6d5c: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2be6d61: lea    rdi,[rsp+0x90]
    0x2be6d69: mov    esi,0x3
    0x2be6d6e: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2be6d73: imul   ebx,DWORD PTR [rax],0x64
    0x2be6d76: lea    rsi,[rip+0x3868a1]        # 2f6d61e <typeinfo name for GameCore::Rules::Era::Shared::Instance+0x11e>
    0x2be6d7d: lea    rdi,[rsp+0x10]
    0x2be6d82: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be6d87: lea    rdi,[rsp+0x2b8]
    0x2be6d8f: lea    rsi,[rsp+0x10]
    0x2be6d94: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2be6d99: add    ebx,0x6c
    0x2be6d9c: movsxd rax,ebx
    0x2be6d9f: imul   rbx,rax,0x4bda12f7
    0x2be6da6: mov    rax,rbx
    0x2be6da9: shr    rax,0x3f
    0x2be6dad: sar    rbx,0x26
    0x2be6db1: add    ebx,eax
    0x2be6db3: lea    rdi,[rsp+0x10]
    0x2be6db8: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6dbd: lea    rdi,[rsp+0x2b8]
    0x2be6dc5: mov    esi,ebx
    0x2be6dc7: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2be6dcc: lea    rdi,[rsp+0x90]
    0x2be6dd4: mov    esi,0x2
    0x2be6dd9: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2be6dde: imul   ebx,DWORD PTR [rax],0x64
    0x2be6de1: lea    rsi,[rip+0x38684c]        # 2f6d634 <typeinfo name for GameCore::Rules::Era::Shared::Instance+0x134>
    0x2be6de8: lea    rdi,[rsp+0x10]
    0x2be6ded: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be6df2: lea    rdi,[rsp+0x238]
    0x2be6dfa: lea    rsi,[rsp+0x10]
    0x2be6dff: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2be6e04: add    ebx,0x6c
    0x2be6e07: movsxd rax,ebx
    0x2be6e0a: imul   rbx,rax,0x4bda12f7
    0x2be6e11: mov    rax,rbx
    0x2be6e14: shr    rax,0x3f
    0x2be6e18: sar    rbx,0x26
    0x2be6e1c: add    ebx,eax
    0x2be6e1e: lea    rdi,[rsp+0x10]
    0x2be6e23: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6e28: lea    rdi,[rsp+0x238]
    0x2be6e30: mov    esi,ebx
    0x2be6e32: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2be6e37: lea    rdi,[rsp+0x90]
    0x2be6e3f: mov    esi,0x1
    0x2be6e44: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2be6e49: imul   ebx,DWORD PTR [rax],0x64
    0x2be6e4c: lea    rsi,[rip+0x3867fe]        # 2f6d651 <typeinfo name for GameCore::Rules::Era::Shared::Instance+0x151>
    0x2be6e53: lea    rdi,[rsp+0x10]
    0x2be6e58: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be6e5d: lea    rdi,[rsp+0x1b8]
    0x2be6e65: lea    rsi,[rsp+0x10]
    0x2be6e6a: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2be6e6f: add    ebx,0x6c
    0x2be6e72: movsxd rax,ebx
    0x2be6e75: imul   rbx,rax,0x4bda12f7
    0x2be6e7c: mov    rax,rbx
    0x2be6e7f: shr    rax,0x3f
    0x2be6e83: sar    rbx,0x26
    0x2be6e87: add    ebx,eax
    0x2be6e89: lea    rdi,[rsp+0x10]
    0x2be6e8e: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6e93: lea    rdi,[rsp+0x1b8]
    0x2be6e9b: mov    esi,ebx
    0x2be6e9d: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2be6ea2: lea    rdi,[rsp+0x90]
    0x2be6eaa: xor    esi,esi
    0x2be6eac: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2be6eb1: imul   ebx,DWORD PTR [rax],0x64
    0x2be6eb4: lea    rsi,[rip+0x3867ad]        # 2f6d668 <typeinfo name for GameCore::Rules::Era::Shared::Instance+0x168>
    0x2be6ebb: lea    rdi,[rsp+0x10]
    0x2be6ec0: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be6ec5: lea    rdi,[rsp+0x138]
    0x2be6ecd: lea    rsi,[rsp+0x10]
    0x2be6ed2: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2be6ed7: add    ebx,0x6c
    0x2be6eda: movsxd rax,ebx
    0x2be6edd: imul   rbx,rax,0x4bda12f7
    0x2be6ee4: mov    rax,rbx
    0x2be6ee7: shr    rax,0x3f
    0x2be6eeb: sar    rbx,0x26
    0x2be6eef: add    ebx,eax
    0x2be6ef1: lea    rdi,[rsp+0x10]
    0x2be6ef6: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6efb: lea    rdi,[rsp+0x138]
    0x2be6f03: mov    esi,ebx
    0x2be6f05: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2be6f0a: lea    rsi,[rip+0x38676c]        # 2f6d67d <typeinfo name for GameCore::Rules::Era::Shared::Instance+0x17d>
    0x2be6f11: lea    rdi,[rsp+0x10]
    0x2be6f16: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be6f1b: lea    rsi,[rsp+0x10]
    0x2be6f20: mov    rdi,QWORD PTR [rsp+0x8]
    0x2be6f25: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2be6f2a: lea    rdi,[rsp+0x10]
    0x2be6f2f: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6f34: lea    rdi,[rsp+0x938]
    0x2be6f3c: lea    rsi,[rsp+0xb8]
    0x2be6f44: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2be6f49: lea    rsi,[rsp+0x938]
    0x2be6f51: mov    r15,QWORD PTR [rsp+0x8]
    0x2be6f56: mov    rdi,r15
    0x2be6f59: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2be6f5e: mov    rbx,rax
    0x2be6f61: lea    rdi,[rsp+0x8b8]
    0x2be6f69: lea    rsi,[rsp+0x438]
    0x2be6f71: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2be6f76: lea    rsi,[rsp+0x8b8]
    0x2be6f7e: mov    rdi,rbx
    0x2be6f81: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2be6f86: mov    rbx,rax
    0x2be6f89: lea    rdi,[rsp+0x838]
    0x2be6f91: lea    rsi,[rsp+0x4b8]
    0x2be6f99: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2be6f9e: lea    rsi,[rsp+0x838]
    0x2be6fa6: mov    rdi,rbx
    0x2be6fa9: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2be6fae: mov    rbx,rax
    0x2be6fb1: lea    rdi,[rsp+0x7b8]
    0x2be6fb9: lea    rsi,[rsp+0x3b8]
    0x2be6fc1: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2be6fc6: lea    rsi,[rsp+0x7b8]
    0x2be6fce: mov    rdi,rbx
    0x2be6fd1: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2be6fd6: mov    rbx,rax
    0x2be6fd9: lea    rdi,[rsp+0x738]
    0x2be6fe1: lea    rsi,[rsp+0x338]
    0x2be6fe9: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2be6fee: lea    rsi,[rsp+0x738]
    0x2be6ff6: mov    rdi,rbx
    0x2be6ff9: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2be6ffe: mov    rbx,rax
    0x2be7001: lea    rdi,[rsp+0x6b8]
    0x2be7009: lea    rsi,[rsp+0x2b8]
    0x2be7011: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2be7016: lea    rsi,[rsp+0x6b8]
    0x2be701e: mov    rdi,rbx
    0x2be7021: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2be7026: mov    rbx,rax
    0x2be7029: lea    rdi,[rsp+0x638]
    0x2be7031: lea    rsi,[rsp+0x238]
    0x2be7039: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2be703e: lea    rsi,[rsp+0x638]
    0x2be7046: mov    rdi,rbx
    0x2be7049: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2be704e: mov    rbx,rax
    0x2be7051: lea    rdi,[rsp+0x5b8]
    0x2be7059: lea    rsi,[rsp+0x1b8]
    0x2be7061: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2be7066: lea    rsi,[rsp+0x5b8]
    0x2be706e: mov    rdi,rbx
    0x2be7071: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2be7076: mov    rbx,rax
    0x2be7079: lea    rdi,[rsp+0x538]
    0x2be7081: lea    rsi,[rsp+0x138]
    0x2be7089: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2be708e: lea    rsi,[rsp+0x538]
    0x2be7096: mov    rdi,rbx
    0x2be7099: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2be709e: lea    rdi,[rsp+0x538]
    0x2be70a6: call   1e2f960 <Localization::String::~String()@plt>
    0x2be70ab: lea    rdi,[rsp+0x5b8]
    0x2be70b3: call   1e2f960 <Localization::String::~String()@plt>
    0x2be70b8: lea    rdi,[rsp+0x638]
    0x2be70c0: call   1e2f960 <Localization::String::~String()@plt>
    0x2be70c5: lea    rdi,[rsp+0x6b8]
    0x2be70cd: call   1e2f960 <Localization::String::~String()@plt>
    0x2be70d2: lea    rdi,[rsp+0x738]
    0x2be70da: call   1e2f960 <Localization::String::~String()@plt>
    0x2be70df: lea    rdi,[rsp+0x7b8]
    0x2be70e7: call   1e2f960 <Localization::String::~String()@plt>
    0x2be70ec: lea    rdi,[rsp+0x838]
    0x2be70f4: call   1e2f960 <Localization::String::~String()@plt>
    0x2be70f9: lea    rdi,[rsp+0x8b8]
    0x2be7101: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7106: lea    rdi,[rsp+0x938]
    0x2be710e: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7113: lea    rdi,[rsp+0x90]
    0x2be711b: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2be7120: lea    rdi,[rsp+0x138]
    0x2be7128: call   1e2f960 <Localization::String::~String()@plt>
    0x2be712d: lea    rdi,[rsp+0x1b8]
    0x2be7135: call   1e2f960 <Localization::String::~String()@plt>
    0x2be713a: lea    rdi,[rsp+0x238]
    0x2be7142: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7147: lea    rdi,[rsp+0x2b8]
    0x2be714f: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7154: lea    rdi,[rsp+0x338]
    0x2be715c: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7161: lea    rdi,[rsp+0x3b8]
    0x2be7169: call   1e2f960 <Localization::String::~String()@plt>
    0x2be716e: lea    rdi,[rsp+0x4b8]
    0x2be7176: call   1e2f960 <Localization::String::~String()@plt>
    0x2be717b: lea    rdi,[rsp+0x438]
    0x2be7183: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7188: lea    rdi,[rsp+0xb8]
    0x2be7190: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7195: mov    rax,r15
    0x2be7198: add    rsp,0xab8
    0x2be719f: pop    rbx
    0x2be71a0: pop    r12
    0x2be71a2: pop    r13
    0x2be71a4: pop    r14
    0x2be71a6: pop    r15
    0x2be71a8: pop    rbp
    0x2be71a9: ret
    0x2be71aa: mov    r14,rax
    0x2be71ad: lea    rdi,[rsp+0x538]
    0x2be71b5: call   1e2f960 <Localization::String::~String()@plt>
    0x2be71ba: jmp    2be7290
    0x2be71bf: jmp    2be721e
    0x2be71c1: jmp    2be7322
    0x2be71c6: jmp    2be721e
    0x2be71c8: jmp    2be7322
    0x2be71cd: jmp    2be721e
    0x2be71cf: jmp    2be7322
    0x2be71d4: jmp    2be721e
    0x2be71d6: jmp    2be7322
    0x2be71db: jmp    2be721e
    0x2be71dd: jmp    2be7322
    0x2be71e2: jmp    2be721e
    0x2be71e4: jmp    2be7322
    0x2be71e9: jmp    2be721e
    0x2be71eb: jmp    2be7322
    0x2be71f0: jmp    2be721e
    0x2be71f2: jmp    2be7322
    0x2be71f7: mov    r14,rax
    0x2be71fa: lea    rdi,[rsp+0x9b8]
    0x2be7202: jmp    2be7302
    0x2be7207: jmp    2be721e
    0x2be7209: jmp    2be7322
    0x2be720e: mov    r14,rax
    0x2be7211: lea    rdi,[rsp+0xa38]
    0x2be7219: jmp    2be7302
    0x2be721e: mov    r14,rax
    0x2be7221: lea    rdi,[rsp+0x10]
    0x2be7226: jmp    2be7302
    0x2be722b: jmp    2be7322
    0x2be7230: mov    r14,rax
    0x2be7233: jmp    2be7332
    0x2be7238: mov    r14,rax
    0x2be723b: jmp    2be733f
    0x2be7240: mov    r14,rax
    0x2be7243: jmp    2be734c
    0x2be7248: mov    r14,rax
    0x2be724b: jmp    2be7359
    0x2be7250: mov    r14,rax
    0x2be7253: jmp    2be7366
    0x2be7258: mov    r14,rax
    0x2be725b: jmp    2be7373
    0x2be7260: mov    r14,rax
    0x2be7263: jmp    2be7380
    0x2be7268: mov    r14,rax
    0x2be726b: jmp    2be738d
    0x2be7270: mov    r14,rax
    0x2be7273: jmp    2be739a
    0x2be7278: mov    r14,rax
    0x2be727b: jmp    2be73a7
    0x2be7280: mov    QWORD PTR [rsp+0x8],r15
    0x2be7285: mov    r14,rax
    0x2be7288: jmp    2be73a7
    0x2be728d: mov    r14,rax
    0x2be7290: lea    rdi,[rsp+0x5b8]
    0x2be7298: call   1e2f960 <Localization::String::~String()@plt>
    0x2be729d: jmp    2be72a2
    0x2be729f: mov    r14,rax
    0x2be72a2: lea    rdi,[rsp+0x638]
    0x2be72aa: call   1e2f960 <Localization::String::~String()@plt>
    0x2be72af: jmp    2be72b4
    0x2be72b1: mov    r14,rax
    0x2be72b4: lea    rdi,[rsp+0x6b8]
    0x2be72bc: call   1e2f960 <Localization::String::~String()@plt>
    0x2be72c1: jmp    2be72c6
    0x2be72c3: mov    r14,rax
    0x2be72c6: lea    rdi,[rsp+0x738]
    0x2be72ce: call   1e2f960 <Localization::String::~String()@plt>
    0x2be72d3: lea    rdi,[rsp+0x7b8]
    0x2be72db: call   1e2f960 <Localization::String::~String()@plt>
    0x2be72e0: lea    rdi,[rsp+0x838]
    0x2be72e8: call   1e2f960 <Localization::String::~String()@plt>
    0x2be72ed: lea    rdi,[rsp+0x8b8]
    0x2be72f5: call   1e2f960 <Localization::String::~String()@plt>
    0x2be72fa: lea    rdi,[rsp+0x938]
    0x2be7302: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7307: jmp    2be7325
    0x2be7309: mov    r14,rax
    0x2be730c: jmp    2be72d3
    0x2be730e: mov    r14,rax
    0x2be7311: jmp    2be72e0
    0x2be7313: mov    r14,rax
    0x2be7316: jmp    2be72ed
    0x2be7318: mov    r14,rax
    0x2be731b: jmp    2be72fa
    0x2be731d: mov    r14,rax
    0x2be7320: jmp    2be7332
    0x2be7322: mov    r14,rax
    0x2be7325: lea    rdi,[rsp+0x90]
    0x2be732d: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2be7332: lea    rdi,[rsp+0x138]
    0x2be733a: call   1e2f960 <Localization::String::~String()@plt>
    0x2be733f: lea    rdi,[rsp+0x1b8]
    0x2be7347: call   1e2f960 <Localization::String::~String()@plt>
    0x2be734c: lea    rdi,[rsp+0x238]
    0x2be7354: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7359: lea    rdi,[rsp+0x2b8]
    0x2be7361: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7366: lea    rdi,[rsp+0x338]
    0x2be736e: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7373: lea    rdi,[rsp+0x3b8]
    0x2be737b: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7380: lea    rdi,[rsp+0x4b8]
    0x2be7388: call   1e2f960 <Localization::String::~String()@plt>
    0x2be738d: lea    rdi,[rsp+0x438]
    0x2be7395: call   1e2f960 <Localization::String::~String()@plt>
    0x2be739a: lea    rdi,[rsp+0xb8]
    0x2be73a2: call   1e2f960 <Localization::String::~String()@plt>
    0x2be73a7: mov    rdi,QWORD PTR [rsp+0x8]
    0x2be73ac: call   1e2f960 <Localization::String::~String()@plt>
    0x2be73b1: mov    rdi,r14
    0x2be73b4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2be6a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Espionage::Shared::Instance
// XP2 pending 0x26ae230
c6::spy_operations::World::World() {
    /* XP2 assembly
    0x26ae230: ret
    */
    throw "TODO: reconstruct 0x26ae230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Espionage
// XP2 pending 0x2c2d440
GameCore::Unit::Espionage & c6::spy_operations::UnitEspionage::operator=(const GameCore::Unit::Espionage &) {
    /* XP2 assembly
    0x2c2d440: push   r14
    0x2c2d442: push   rbx
    0x2c2d443: push   rax
    0x2c2d444: mov    r14,rsi
    0x2c2d447: mov    rbx,rdi
    0x2c2d44a: call   1fb0b50 <GameCore::ParentPtr<GameCore::Unit::Instance>::operator=(GameCore::ParentPtr<GameCore::Unit::Instance> const&)@plt>
    0x2c2d44f: lea    rdi,[rbx+0x8]
    0x2c2d453: lea    rsi,[r14+0x8]
    0x2c2d457: call   1e10870 <eastl::vector<GameCore::Unit::EspionageBonus, eastl::allocator>::operator=(eastl::vector<GameCore::Unit::EspionageBonus, eastl::allocator> const&)@plt>
    0x2c2d45c: lea    rdi,[rbx+0x28]
    0x2c2d460: lea    rsi,[r14+0x28]
    0x2c2d464: call   1e0bbf0 <eastl::vector<GameCore::Unit::EspionageTimeReduction, eastl::allocator>::operator=(eastl::vector<GameCore::Unit::EspionageTimeReduction, eastl::allocator> const&)@plt>
    0x2c2d469: movups xmm0,XMMWORD PTR [r14+0x48]
    0x2c2d46e: movups xmm1,XMMWORD PTR [r14+0x58]
    0x2c2d473: movups xmm2,XMMWORD PTR [r14+0x68]
    0x2c2d478: movups xmm3,XMMWORD PTR [r14+0x72]
    0x2c2d47d: movups XMMWORD PTR [rbx+0x48],xmm0
    0x2c2d481: movups XMMWORD PTR [rbx+0x58],xmm1
    0x2c2d485: movups XMMWORD PTR [rbx+0x68],xmm2
    0x2c2d489: movups XMMWORD PTR [rbx+0x72],xmm3
    0x2c2d48d: mov    rax,rbx
    0x2c2d490: add    rsp,0x8
    0x2c2d494: pop    rbx
    0x2c2d495: pop    r14
    0x2c2d497: ret
    */
    throw "TODO: reconstruct 0x2c2d440";
}
// XP2 pending 0x2c15fe0
c6::spy_operations::UnitEspionage::~UnitEspionage() {
    /* XP2 assembly
    0x2c15fe0: push   rbx
    0x2c15fe1: mov    rbx,rdi
    0x2c15fe4: lea    rdi,[rbx+0x28]
    0x2c15fe8: call   1e51c90 <eastl::vector<GameCore::Unit::EspionageTimeReduction, eastl::allocator>::~vector()@plt>
    0x2c15fed: lea    rdi,[rbx+0x8]
    0x2c15ff1: call   1eabe40 <eastl::vector<GameCore::Unit::EspionageBonus, eastl::allocator>::~vector()@plt>
    0x2c15ff6: mov    rdi,rbx
    0x2c15ff9: pop    rbx
    0x2c15ffa: jmp    1f88790 <GameCore::ParentPtr<GameCore::Unit::Instance>::~ParentPtr()@plt>
    */
    throw "TODO: reconstruct 0x2c15fe0";
}
// XP2 pending 0x2c16680
AutoVariableString c6::spy_operations::UnitEspionage::toString() const {
    /* XP2 assembly
    0x2c16680: push   rbp
    0x2c16681: push   r15
    0x2c16683: push   r14
    0x2c16685: push   r13
    0x2c16687: push   r12
    0x2c16689: push   rbx
    0x2c1668a: sub    rsp,0x18
    0x2c1668e: mov    rbx,rsi
    0x2c16691: mov    r14,rdi
    0x2c16694: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c16699: mov    esi,0x200
    0x2c1669e: mov    rdi,r14
    0x2c166a1: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c166a6: mov    edx,DWORD PTR [rbx+0x48]
    0x2c166a9: mov    ecx,DWORD PTR [rbx+0x4c]
    0x2c166ac: mov    r8d,DWORD PTR [rbx+0x58]
    0x2c166b0: mov    r9d,DWORD PTR [rbx+0x5c]
    0x2c166b4: mov    eax,DWORD PTR [rbx+0x60]
    0x2c166b7: mov    QWORD PTR [rsp+0x10],rax
    0x2c166bc: mov    eax,DWORD PTR [rbx+0x64]
    0x2c166bf: mov    QWORD PTR [rsp+0x8],rax
    0x2c166c4: mov    eax,DWORD PTR [rbx+0x68]
    0x2c166c7: mov    QWORD PTR [rsp],rax
    0x2c166cb: movzx  r12d,BYTE PTR [rbx+0x80]
    0x2c166d3: mov    r13d,DWORD PTR [rbx+0x6c]
    0x2c166d7: mov    ebp,DWORD PTR [rbx+0x70]
    0x2c166da: movzx  r10d,BYTE PTR [rbx+0x81]
    0x2c166e2: mov    r11d,DWORD PTR [rbx+0x74]
    0x2c166e6: mov    r15d,DWORD PTR [rbx+0x78]
    0x2c166ea: mov    ebx,DWORD PTR [rbx+0x7c]
    0x2c166ed: lea    rsi,[rip+0x35a704]        # 2f70df8 <Serialization::CurrentVersion+0x64>
    0x2c166f4: mov    eax,0x0
    0x2c166f9: mov    rdi,r14
    0x2c166fc: push   rbx
    0x2c166fd: push   r15
    0x2c166ff: push   r11
    0x2c16701: push   r10
    0x2c16703: push   rbp
    0x2c16704: push   r13
    0x2c16706: push   r12
    0x2c16708: push   QWORD PTR [rsp+0x38]
    0x2c1670c: push   QWORD PTR [rsp+0x48]
    0x2c16710: push   QWORD PTR [rsp+0x58]
    0x2c16714: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c16719: add    rsp,0x50
    0x2c1671d: mov    rax,r14
    0x2c16720: add    rsp,0x18
    0x2c16724: pop    rbx
    0x2c16725: pop    r12
    0x2c16727: pop    r13
    0x2c16729: pop    r14
    0x2c1672b: pop    r15
    0x2c1672d: pop    rbp
    0x2c1672e: ret
    0x2c1672f: mov    rbx,rax
    0x2c16732: mov    rdi,r14
    0x2c16735: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c1673a: mov    rdi,rbx
    0x2c1673d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c16680";
}
// XP2 pending 0x2c16490
Localization::String c6::spy_operations::UnitEspionage::GetLootName() const {
    /* XP2 assembly
    0x2c16490: push   r15
    0x2c16492: push   r14
    0x2c16494: push   r12
    0x2c16496: push   rbx
    0x2c16497: sub    rsp,0x88
    0x2c1649e: mov    rbx,rsi
    0x2c164a1: mov    r14,rdi
    0x2c164a4: call   1f25880 <GameCore::Definitions::GetGreatWorkDefinitions()@plt>
    0x2c164a9: mov    r15,rax
    0x2c164ac: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2c164b1: mov    r12,rax
    0x2c164b4: lea    rsi,[rip+0x35a8dd]        # 2f70d98 <Serialization::CurrentVersion+0x4>
    0x2c164bb: mov    rdi,r14
    0x2c164be: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c164c3: mov    rdi,rbx
    0x2c164c6: call   1fb6340 <GameCore::Unit::Espionage::GetSiphonedGold() const@plt>
    0x2c164cb: test   eax,eax
    0x2c164cd: jle    2c1650e
    0x2c164cf: lea    rsi,[rip+0x35a8d8]        # 2f70dae <Serialization::CurrentVersion+0x1a>
    0x2c164d6: lea    rdi,[rsp+0x8]
    0x2c164db: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c164e0: lea    rsi,[rsp+0x8]
    0x2c164e5: mov    rdi,r14
    0x2c164e8: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2c164ed: lea    rdi,[rsp+0x8]
    0x2c164f2: call   1e2f960 <Localization::String::~String()@plt>
    0x2c164f7: mov    rdi,rbx
    0x2c164fa: call   1fb6340 <GameCore::Unit::Espionage::GetSiphonedGold() const@plt>
    0x2c164ff: mov    rdi,r14
    0x2c16502: mov    esi,eax
    0x2c16504: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2c16509: jmp    2c165be
    0x2c1650e: mov    rdi,rbx
    0x2c16511: call   1f58a30 <GameCore::Unit::Espionage::GetStolenBoost() const@plt>
    0x2c16516: cmp    eax,0xffffffff
    0x2c16519: je     2c1656a
    0x2c1651b: lea    rsi,[rip+0x35a8b6]        # 2f70dd8 <Serialization::CurrentVersion+0x44>
    0x2c16522: lea    rdi,[rsp+0x8]
    0x2c16527: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2c1652c: lea    rsi,[rsp+0x8]
    0x2c16531: mov    rdi,r14
    0x2c16534: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2c16539: lea    rdi,[rsp+0x8]
    0x2c1653e: call   1e2f960 <Localization::String::~String()@plt>
    0x2c16543: mov    rdi,rbx
    0x2c16546: call   1f58a30 <GameCore::Unit::Espionage::GetStolenBoost() const@plt>
    0x2c1654b: mov    rdi,r12
    0x2c1654e: mov    esi,eax
    0x2c16550: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x2c16555: mov    rdi,rax
    0x2c16558: call   1f8af50 <GameCore::Definition::Technology::GetName() const@plt>
    0x2c1655d: mov    rdi,r14
    0x2c16560: mov    rsi,rax
    0x2c16563: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2c16568: jmp    2c165be
    0x2c1656a: mov    rdi,rbx
    0x2c1656d: call   1e0e9b0 <GameCore::Unit::Espionage::GetStolenGreatWork() const@plt>
    0x2c16572: cmp    eax,0xffffffff
    0x2c16575: je     2c165be
    0x2c16577: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x2c1657c: mov    rdi,rax
    0x2c1657f: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x2c16584: mov    r12,rax
    0x2c16587: mov    rdi,rbx
    0x2c1658a: call   1e0e9b0 <GameCore::Unit::Espionage::GetStolenGreatWork() const@plt>
    0x2c1658f: mov    rdi,r12
    0x2c16592: mov    esi,eax
    0x2c16594: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2c16599: mov    rdi,rbx
    0x2c1659c: call   1e0e9b0 <GameCore::Unit::Espionage::GetStolenGreatWork() const@plt>
    0x2c165a1: mov    rdi,r15
    0x2c165a4: mov    esi,eax
    0x2c165a6: call   1edea40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::At(unsigned int) const@plt>
    0x2c165ab: mov    rdi,rax
    0x2c165ae: call   1e56e60 <GameCore::Definition::GreatWork::GetName() const@plt>
    0x2c165b3: mov    rdi,r14
    0x2c165b6: mov    rsi,rax
    0x2c165b9: call   1f507a0 <Localization::String::operator=(char const*)@plt>
    0x2c165be: mov    rax,r14
    0x2c165c1: add    rsp,0x88
    0x2c165c8: pop    rbx
    0x2c165c9: pop    r12
    0x2c165cb: pop    r14
    0x2c165cd: pop    r15
    0x2c165cf: ret
    0x2c165d0: jmp    2c165e9
    0x2c165d2: jmp    2c165d8
    0x2c165d4: jmp    2c165e9
    0x2c165d6: jmp    2c165e9
    0x2c165d8: mov    rbx,rax
    0x2c165db: lea    rdi,[rsp+0x8]
    0x2c165e0: call   1e2f960 <Localization::String::~String()@plt>
    0x2c165e5: jmp    2c165ec
    0x2c165e7: jmp    2c165e9
    0x2c165e9: mov    rbx,rax
    0x2c165ec: mov    rdi,r14
    0x2c165ef: call   1e2f960 <Localization::String::~String()@plt>
    0x2c165f4: mov    rdi,rbx
    0x2c165f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c16490";
}
// XP2 pending 0x2c16600
Localization::String c6::spy_operations::UnitEspionage::GetPursuingSpyName() const {
    /* XP2 assembly
    0x2c16600: push   r15
    0x2c16602: push   r14
    0x2c16604: push   rbx
    0x2c16605: sub    rsp,0x10
    0x2c16609: mov    rbx,rsi
    0x2c1660c: mov    r14,rdi
    0x2c1660f: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2c16614: mov    r15,rax
    0x2c16617: mov    rdi,rbx
    0x2c1661a: call   1e25ba0 <GameCore::ParentPtr<GameCore::Unit::Instance>::operator->() const@plt>
    0x2c1661f: mov    rdi,rax
    0x2c16622: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2c16627: lea    rbx,[rsp+0x8]
    0x2c1662c: mov    rdi,rbx
    0x2c1662f: mov    rsi,rax
    0x2c16632: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2c16637: mov    rdi,r15
    0x2c1663a: mov    rsi,rbx
    0x2c1663d: call   1e8dbc0 <GameCore::Rules::Espionage::Instance::GetCounterSpy(GameCore::PlotCoord)@plt>
    0x2c16642: test   rax,rax
    0x2c16645: je     2c16658
    0x2c16647: mov    rcx,QWORD PTR [rax]
    0x2c1664a: mov    rdi,rax
    0x2c1664d: call   QWORD PTR [rcx+0x30]
    0x2c16650: mov    rdi,r14
    0x2c16653: mov    rsi,rax
    0x2c16656: jmp    2c16662
    0x2c16658: lea    rsi,[rip+0x1e66f3]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c1665f: mov    rdi,r14
    0x2c16662: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2c16667: mov    rax,r14
    0x2c1666a: add    rsp,0x10
    0x2c1666e: pop    rbx
    0x2c1666f: pop    r14
    0x2c16671: pop    r15
    0x2c16673: ret
    */
    throw "TODO: reconstruct 0x2c16600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyBaseHandler
// XP2 pending 0x2dadb20
c6::spy_operations::SpyBaseHandler::~SpyBaseHandler() {
    /* XP2 assembly
    0x2dadb20: ud2
    */
    throw "TODO: reconstruct 0x2dadb20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyCounterspy
// XP2 pending 0x2dae5a0
c6::spy_operations::SpyCounterspy::~SpyCounterspy() {
    /* XP2 assembly
    0x2dae5a0: push   rbx
    0x2dae5a1: mov    rbx,rdi
    0x2dae5a4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dae5a9: mov    rdi,rbx
    0x2dae5ac: pop    rbx
    0x2dae5ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dae5a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyDisruptRocketry
// XP2 pending 0x2daf6f0
c6::spy_operations::SpyDisruptRocketry::~SpyDisruptRocketry() {
    /* XP2 assembly
    0x2daf6f0: push   rbx
    0x2daf6f1: mov    rbx,rdi
    0x2daf6f4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2daf6f9: mov    rdi,rbx
    0x2daf6fc: pop    rbx
    0x2daf6fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2daf6f0";
}
// XP2 pending 0x2daec10
Localization::String c6::spy_operations::SpyDisruptRocketry::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2daec10: push   rbp
    0x2daec11: push   r15
    0x2daec13: push   r14
    0x2daec15: push   rbx
    0x2daec16: sub    rsp,0x108
    0x2daec1d: mov    r14,rdx
    0x2daec20: mov    rbp,rsi
    0x2daec23: mov    r15,rdi
    0x2daec26: lea    rsi,[rip+0x1e8fc2]        # 2f97bef <typeinfo name for GameCore::Unit::Operations::SpyDisruptRocketry+0x9f>
    0x2daec2d: lea    rdi,[rsp+0x88]
    0x2daec35: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2daec3a: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2daec3f: mov    rbx,rax
    0x2daec42: mov    rax,QWORD PTR [rbp+0x0]
    0x2daec46: mov    rdi,rbp
    0x2daec49: call   QWORD PTR [rax+0x10]
    0x2daec4c: mov    ebp,eax
    0x2daec4e: lea    rdi,[rsp+0x8]
    0x2daec53: lea    rsi,[rsp+0x88]
    0x2daec5b: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2daec60: lea    r8,[rsp+0x8]
    0x2daec65: mov    rdi,r15
    0x2daec68: mov    rsi,rbx
    0x2daec6b: mov    edx,ebp
    0x2daec6d: mov    rcx,r14
    0x2daec70: call   1f210c0 <GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, Localization::String)@plt>
    0x2daec75: lea    rdi,[rsp+0x8]
    0x2daec7a: call   1e2f960 <Localization::String::~String()@plt>
    0x2daec7f: lea    rdi,[rsp+0x88]
    0x2daec87: call   1e2f960 <Localization::String::~String()@plt>
    0x2daec8c: mov    rax,r15
    0x2daec8f: add    rsp,0x108
    0x2daec96: pop    rbx
    0x2daec97: pop    r14
    0x2daec99: pop    r15
    0x2daec9b: pop    rbp
    0x2daec9c: ret
    0x2daec9d: mov    rbx,rax
    0x2daeca0: lea    rdi,[rsp+0x8]
    0x2daeca5: call   1e2f960 <Localization::String::~String()@plt>
    0x2daecaa: jmp    2daecaf
    0x2daecac: mov    rbx,rax
    0x2daecaf: lea    rdi,[rsp+0x88]
    0x2daecb7: call   1e2f960 <Localization::String::~String()@plt>
    0x2daecbc: mov    rdi,rbx
    0x2daecbf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2daec10";
}
// XP2 pending 0x2daecd0
Localization::String c6::spy_operations::SpyDisruptRocketry::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2daecd0: push   rbx
    0x2daecd1: mov    rbx,rdi
    0x2daecd4: lea    rsi,[rip+0x4e077]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2daecdb: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2daece0: mov    rax,rbx
    0x2daece3: pop    rbx
    0x2daece4: ret
    */
    throw "TODO: reconstruct 0x2daecd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyGainSources
// XP2 pending 0x2db00a0
c6::spy_operations::SpyGainSources::~SpyGainSources() {
    /* XP2 assembly
    0x2db00a0: push   rbx
    0x2db00a1: mov    rbx,rdi
    0x2db00a4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db00a9: mov    rdi,rbx
    0x2db00ac: pop    rbx
    0x2db00ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2db00a0";
}
// XP2 pending 0x2dafb90
Localization::String c6::spy_operations::SpyGainSources::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2dafb90: push   rbp
    0x2dafb91: push   r15
    0x2dafb93: push   r14
    0x2dafb95: push   rbx
    0x2dafb96: push   rax
    0x2dafb97: mov    rbp,rdx
    0x2dafb9a: mov    r15,rdi
    0x2dafb9d: mov    rax,QWORD PTR [rsi]
    0x2dafba0: mov    rdi,rsi
    0x2dafba3: call   QWORD PTR [rax+0x10]
    0x2dafba6: mov    ebx,eax
    0x2dafba8: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2dafbad: mov    rdi,rax
    0x2dafbb0: mov    esi,ebx
    0x2dafbb2: mov    rdx,rbp
    0x2dafbb5: call   1f71080 <GameCore::Rules::Espionage::Instance::GetTimeToComplete(GameCore::UnitOperationTypes, GameCore::Unit::Instance const*)@plt>
    0x2dafbba: mov    r14d,eax
    0x2dafbbd: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2dafbc2: mov    rdi,rax
    0x2dafbc5: mov    esi,ebx
    0x2dafbc7: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x2dafbcc: test   rax,rax
    0x2dafbcf: je     2dafc24
    0x2dafbd1: mov    rdi,rax
    0x2dafbd4: call   1e278c0 <GameCore::Definition::UnitOperation::GetTurns() const@plt>
    0x2dafbd9: mov    ebx,eax
    0x2dafbdb: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2dafbe0: mov    rdi,rax
    0x2dafbe3: call   1f4aa40 <GameCore::Game::GlobalParameters::ESPIONAGE_GAIN_SOURCES_DURATION_MULTIPLIER() const@plt>
    0x2dafbe8: mov    ebp,eax
    0x2dafbea: imul   ebp,ebx
    0x2dafbed: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2dafbf2: mov    rdi,rax
    0x2dafbf5: mov    esi,ebp
    0x2dafbf7: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x2dafbfc: mov    ebp,eax
    0x2dafbfe: lea    rsi,[rip+0x1e813e]        # 2f97d43 <typeinfo name for GameCore::Unit::Operations::SpyDisruptRocketry+0x1f3>
    0x2dafc05: mov    rdi,r15
    0x2dafc08: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dafc0d: mov    rdi,r15
    0x2dafc10: mov    esi,r14d
    0x2dafc13: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dafc18: mov    rdi,r15
    0x2dafc1b: mov    esi,ebp
    0x2dafc1d: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dafc22: jmp    2dafc2c
    0x2dafc24: mov    rdi,r15
    0x2dafc27: call   1eeb740 <Localization::String::String()@plt>
    0x2dafc2c: mov    rax,r15
    0x2dafc2f: add    rsp,0x8
    0x2dafc33: pop    rbx
    0x2dafc34: pop    r14
    0x2dafc36: pop    r15
    0x2dafc38: pop    rbp
    0x2dafc39: ret
    0x2dafc3a: mov    rbx,rax
    0x2dafc3d: mov    rdi,r15
    0x2dafc40: call   1e2f960 <Localization::String::~String()@plt>
    0x2dafc45: mov    rdi,rbx
    0x2dafc48: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2dafb90";
}
// XP2 pending 0x2dafc50
Localization::String c6::spy_operations::SpyGainSources::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2dafc50: push   rbp
    0x2dafc51: push   r15
    0x2dafc53: push   r14
    0x2dafc55: push   rbx
    0x2dafc56: sub    rsp,0x88
    0x2dafc5d: mov    rbp,rsi
    0x2dafc60: mov    r15,rdi
    0x2dafc63: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2dafc68: mov    rbx,rax
    0x2dafc6b: mov    rax,QWORD PTR [rbp+0x0]
    0x2dafc6f: mov    rdi,rbp
    0x2dafc72: call   QWORD PTR [rax+0x10]
    0x2dafc75: mov    rdi,rbx
    0x2dafc78: mov    esi,eax
    0x2dafc7a: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x2dafc7f: mov    rbp,rax
    0x2dafc82: test   rbp,rbp
    0x2dafc85: je     2dafd0f
    0x2dafc8b: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2dafc90: mov    rdi,rax
    0x2dafc93: call   1e2d3a0 <GameCore::Game::GlobalParameters::ESPIONAGE_BONUS_GAIN_SOURCES() const@plt>
    0x2dafc98: mov    r14d,eax
    0x2dafc9b: mov    rdi,rbp
    0x2dafc9e: call   1e278c0 <GameCore::Definition::UnitOperation::GetTurns() const@plt>
    0x2dafca3: mov    ebx,eax
    0x2dafca5: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2dafcaa: mov    rdi,rax
    0x2dafcad: call   1f4aa40 <GameCore::Game::GlobalParameters::ESPIONAGE_GAIN_SOURCES_DURATION_MULTIPLIER() const@plt>
    0x2dafcb2: mov    ebp,eax
    0x2dafcb4: imul   ebp,ebx
    0x2dafcb7: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2dafcbc: mov    rdi,rax
    0x2dafcbf: mov    esi,ebp
    0x2dafcc1: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x2dafcc6: mov    ebp,eax
    0x2dafcc8: mov    rdi,r15
    0x2dafccb: call   1eeb740 <Localization::String::String()@plt>
    0x2dafcd0: lea    rsi,[rip+0x1e8087]        # 2f97d5e <typeinfo name for GameCore::Unit::Operations::SpyDisruptRocketry+0x20e>
    0x2dafcd7: lea    rdi,[rsp+0x8]
    0x2dafcdc: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dafce1: lea    rsi,[rsp+0x8]
    0x2dafce6: mov    rdi,r15
    0x2dafce9: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2dafcee: lea    rdi,[rsp+0x8]
    0x2dafcf3: call   1e2f960 <Localization::String::~String()@plt>
    0x2dafcf8: mov    rdi,r15
    0x2dafcfb: mov    esi,r14d
    0x2dafcfe: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dafd03: mov    rdi,r15
    0x2dafd06: mov    esi,ebp
    0x2dafd08: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dafd0d: jmp    2dafd17
    0x2dafd0f: mov    rdi,r15
    0x2dafd12: call   1eeb740 <Localization::String::String()@plt>
    0x2dafd17: mov    rax,r15
    0x2dafd1a: add    rsp,0x88
    0x2dafd21: pop    rbx
    0x2dafd22: pop    r14
    0x2dafd24: pop    r15
    0x2dafd26: pop    rbp
    0x2dafd27: ret
    0x2dafd28: mov    rbp,rax
    0x2dafd2b: lea    rdi,[rsp+0x8]
    0x2dafd30: call   1e2f960 <Localization::String::~String()@plt>
    0x2dafd35: jmp    2dafd3c
    0x2dafd37: jmp    2dafd39
    0x2dafd39: mov    rbp,rax
    0x2dafd3c: mov    rdi,r15
    0x2dafd3f: call   1e2f960 <Localization::String::~String()@plt>
    0x2dafd44: mov    rdi,rbp
    0x2dafd47: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2dafc50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyGreatWorkHeist
// XP2 pending 0x2db1360
c6::spy_operations::SpyGreatWorkHeist::~SpyGreatWorkHeist() {
    /* XP2 assembly
    0x2db1360: push   rbx
    0x2db1361: mov    rbx,rdi
    0x2db1364: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db1369: mov    rdi,rbx
    0x2db136c: pop    rbx
    0x2db136d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2db1360";
}
// XP2 pending 0x2db0730
Localization::String c6::spy_operations::SpyGreatWorkHeist::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2db0730: push   rbp
    0x2db0731: push   r15
    0x2db0733: push   r14
    0x2db0735: push   rbx
    0x2db0736: sub    rsp,0x108
    0x2db073d: mov    r14,rdx
    0x2db0740: mov    rbp,rsi
    0x2db0743: mov    r15,rdi
    0x2db0746: lea    rsi,[rip+0x1e77c5]        # 2f97f12 <typeinfo name for GameCore::Unit::Operations::SpyGreatWorkHeist+0xc2>
    0x2db074d: lea    rdi,[rsp+0x88]
    0x2db0755: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db075a: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db075f: mov    rbx,rax
    0x2db0762: mov    rax,QWORD PTR [rbp+0x0]
    0x2db0766: mov    rdi,rbp
    0x2db0769: call   QWORD PTR [rax+0x10]
    0x2db076c: mov    ebp,eax
    0x2db076e: lea    rdi,[rsp+0x8]
    0x2db0773: lea    rsi,[rsp+0x88]
    0x2db077b: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2db0780: lea    r8,[rsp+0x8]
    0x2db0785: mov    rdi,r15
    0x2db0788: mov    rsi,rbx
    0x2db078b: mov    edx,ebp
    0x2db078d: mov    rcx,r14
    0x2db0790: call   1f210c0 <GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, Localization::String)@plt>
    0x2db0795: lea    rdi,[rsp+0x8]
    0x2db079a: call   1e2f960 <Localization::String::~String()@plt>
    0x2db079f: lea    rdi,[rsp+0x88]
    0x2db07a7: call   1e2f960 <Localization::String::~String()@plt>
    0x2db07ac: mov    rax,r15
    0x2db07af: add    rsp,0x108
    0x2db07b6: pop    rbx
    0x2db07b7: pop    r14
    0x2db07b9: pop    r15
    0x2db07bb: pop    rbp
    0x2db07bc: ret
    0x2db07bd: mov    rbx,rax
    0x2db07c0: lea    rdi,[rsp+0x8]
    0x2db07c5: call   1e2f960 <Localization::String::~String()@plt>
    0x2db07ca: jmp    2db07cf
    0x2db07cc: mov    rbx,rax
    0x2db07cf: lea    rdi,[rsp+0x88]
    0x2db07d7: call   1e2f960 <Localization::String::~String()@plt>
    0x2db07dc: mov    rdi,rbx
    0x2db07df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2db0730";
}
// XP2 pending 0x2db07f0
Localization::String c6::spy_operations::SpyGreatWorkHeist::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2db07f0: push   r15
    0x2db07f2: push   r14
    0x2db07f4: push   r13
    0x2db07f6: push   r12
    0x2db07f8: push   rbx
    0x2db07f9: sub    rsp,0x10
    0x2db07fd: mov    rbx,rcx
    0x2db0800: mov    r15,rdx
    0x2db0803: mov    r13,rsi
    0x2db0806: mov    r12,rdi
    0x2db0809: test   rbx,rbx
    0x2db080c: je     2db0887
    0x2db080e: call   1f25880 <GameCore::Definitions::GetGreatWorkDefinitions()@plt>
    0x2db0813: mov    r14,rax
    0x2db0816: mov    rax,QWORD PTR [rbx]
    0x2db0819: mov    rdi,rbx
    0x2db081c: call   QWORD PTR [rax+0x38]
    0x2db081f: lea    rbx,[rsp+0x8]
    0x2db0824: mov    rdi,rbx
    0x2db0827: mov    rsi,rax
    0x2db082a: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2db082f: mov    rdi,rbx
    0x2db0832: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2db0837: test   rax,rax
    0x2db083a: je     2db0887
    0x2db083c: mov    rcx,QWORD PTR [r13+0x0]
    0x2db0840: mov    rdi,r13
    0x2db0843: mov    rsi,r15
    0x2db0846: mov    rdx,rax
    0x2db0849: call   QWORD PTR [rcx+0xd0]
    0x2db084f: mov    ebx,eax
    0x2db0851: cmp    ebx,0xffffffff
    0x2db0854: je     2db0887
    0x2db0856: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x2db085b: mov    rdi,rax
    0x2db085e: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x2db0863: mov    rdi,rax
    0x2db0866: mov    esi,ebx
    0x2db0868: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2db086d: mov    esi,DWORD PTR [rax]
    0x2db086f: mov    rdi,r14
    0x2db0872: call   1edea40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::At(unsigned int) const@plt>
    0x2db0877: mov    rdi,rax
    0x2db087a: call   1e56e60 <GameCore::Definition::GreatWork::GetName() const@plt>
    0x2db087f: mov    rdi,r12
    0x2db0882: mov    rsi,rax
    0x2db0885: jmp    2db0891
    0x2db0887: lea    rsi,[rip+0x4c4c4]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2db088e: mov    rdi,r12
    0x2db0891: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2db0896: mov    rax,r12
    0x2db0899: add    rsp,0x10
    0x2db089d: pop    rbx
    0x2db089e: pop    r12
    0x2db08a0: pop    r13
    0x2db08a2: pop    r14
    0x2db08a4: pop    r15
    0x2db08a6: ret
    */
    throw "TODO: reconstruct 0x2db07f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyListeningPost
// XP2 pending 0x2db1c20
c6::spy_operations::SpyListeningPost::~SpyListeningPost() {
    /* XP2 assembly
    0x2db1c20: push   rbx
    0x2db1c21: mov    rbx,rdi
    0x2db1c24: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db1c29: mov    rdi,rbx
    0x2db1c2c: pop    rbx
    0x2db1c2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2db1c20";
}
// XP2 pending 0x2db1a90
Localization::String c6::spy_operations::SpyListeningPost::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2db1a90: push   rbp
    0x2db1a91: push   r14
    0x2db1a93: push   rbx
    0x2db1a94: mov    r14,rdx
    0x2db1a97: mov    rbx,rdi
    0x2db1a9a: mov    rax,QWORD PTR [rsi]
    0x2db1a9d: mov    rdi,rsi
    0x2db1aa0: call   QWORD PTR [rax+0x10]
    0x2db1aa3: mov    ebp,eax
    0x2db1aa5: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db1aaa: mov    rdi,rax
    0x2db1aad: mov    esi,ebp
    0x2db1aaf: mov    rdx,r14
    0x2db1ab2: call   1f71080 <GameCore::Rules::Espionage::Instance::GetTimeToComplete(GameCore::UnitOperationTypes, GameCore::Unit::Instance const*)@plt>
    0x2db1ab7: mov    ebp,eax
    0x2db1ab9: lea    rsi,[rip+0x1e65f5]        # 2f980b5 <typeinfo name for GameCore::Unit::Operations::SpyGreatWorkHeist+0x265>
    0x2db1ac0: mov    rdi,rbx
    0x2db1ac3: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db1ac8: mov    rdi,rbx
    0x2db1acb: mov    esi,ebp
    0x2db1acd: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2db1ad2: mov    rax,rbx
    0x2db1ad5: pop    rbx
    0x2db1ad6: pop    r14
    0x2db1ad8: pop    rbp
    0x2db1ad9: ret
    0x2db1ada: mov    rbp,rax
    0x2db1add: mov    rdi,rbx
    0x2db1ae0: call   1e2f960 <Localization::String::~String()@plt>
    0x2db1ae5: mov    rdi,rbp
    0x2db1ae8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2db1a90";
}
// XP2 pending 0x2db1af0
Localization::String c6::spy_operations::SpyListeningPost::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2db1af0: push   rbx
    0x2db1af1: mov    rbx,rdi
    0x2db1af4: lea    rsi,[rip+0x4b257]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2db1afb: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2db1b00: mov    rax,rbx
    0x2db1b03: pop    rbx
    0x2db1b04: ret
    */
    throw "TODO: reconstruct 0x2db1af0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyRecruitPartisans
// XP2 pending 0x2db2490
c6::spy_operations::SpyRecruitPartisans::~SpyRecruitPartisans() {
    /* XP2 assembly
    0x2db2490: push   rbx
    0x2db2491: mov    rbx,rdi
    0x2db2494: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db2499: mov    rdi,rbx
    0x2db249c: pop    rbx
    0x2db249d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2db2490";
}
// XP2 pending 0x2db2210
Localization::String c6::spy_operations::SpyRecruitPartisans::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2db2210: push   rbp
    0x2db2211: push   r15
    0x2db2213: push   r14
    0x2db2215: push   rbx
    0x2db2216: sub    rsp,0x108
    0x2db221d: mov    r14,rdx
    0x2db2220: mov    rbp,rsi
    0x2db2223: mov    r15,rdi
    0x2db2226: lea    rsi,[rip+0x1e5f51]        # 2f9817e <typeinfo name for GameCore::Unit::Operations::SpyListeningPost+0x9e>
    0x2db222d: lea    rdi,[rsp+0x88]
    0x2db2235: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db223a: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db223f: mov    rbx,rax
    0x2db2242: mov    rax,QWORD PTR [rbp+0x0]
    0x2db2246: mov    rdi,rbp
    0x2db2249: call   QWORD PTR [rax+0x10]
    0x2db224c: mov    ebp,eax
    0x2db224e: lea    rdi,[rsp+0x8]
    0x2db2253: lea    rsi,[rsp+0x88]
    0x2db225b: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2db2260: lea    r8,[rsp+0x8]
    0x2db2265: mov    rdi,r15
    0x2db2268: mov    rsi,rbx
    0x2db226b: mov    edx,ebp
    0x2db226d: mov    rcx,r14
    0x2db2270: call   1f210c0 <GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, Localization::String)@plt>
    0x2db2275: lea    rdi,[rsp+0x8]
    0x2db227a: call   1e2f960 <Localization::String::~String()@plt>
    0x2db227f: lea    rdi,[rsp+0x88]
    0x2db2287: call   1e2f960 <Localization::String::~String()@plt>
    0x2db228c: mov    rax,r15
    0x2db228f: add    rsp,0x108
    0x2db2296: pop    rbx
    0x2db2297: pop    r14
    0x2db2299: pop    r15
    0x2db229b: pop    rbp
    0x2db229c: ret
    0x2db229d: mov    rbx,rax
    0x2db22a0: lea    rdi,[rsp+0x8]
    0x2db22a5: call   1e2f960 <Localization::String::~String()@plt>
    0x2db22aa: jmp    2db22af
    0x2db22ac: mov    rbx,rax
    0x2db22af: lea    rdi,[rsp+0x88]
    0x2db22b7: call   1e2f960 <Localization::String::~String()@plt>
    0x2db22bc: mov    rdi,rbx
    0x2db22bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2db2210";
}
// XP2 pending 0x2db22d0
Localization::String c6::spy_operations::SpyRecruitPartisans::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2db22d0: push   rbx
    0x2db22d1: mov    rbx,rdi
    0x2db22d4: lea    rsi,[rip+0x4aa77]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2db22db: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2db22e0: mov    rax,rbx
    0x2db22e3: pop    rbx
    0x2db22e4: ret
    */
    throw "TODO: reconstruct 0x2db22d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpySabotageProduction
// XP2 pending 0x2db35a0
c6::spy_operations::SpySabotageProduction::~SpySabotageProduction() {
    /* XP2 assembly
    0x2db35a0: push   rbx
    0x2db35a1: mov    rbx,rdi
    0x2db35a4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db35a9: mov    rdi,rbx
    0x2db35ac: pop    rbx
    0x2db35ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2db35a0";
}
// XP2 pending 0x2db2ac0
Localization::String c6::spy_operations::SpySabotageProduction::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2db2ac0: push   rbp
    0x2db2ac1: push   r15
    0x2db2ac3: push   r14
    0x2db2ac5: push   rbx
    0x2db2ac6: sub    rsp,0x108
    0x2db2acd: mov    r14,rdx
    0x2db2ad0: mov    rbp,rsi
    0x2db2ad3: mov    r15,rdi
    0x2db2ad6: lea    rsi,[rip+0x1e57c8]        # 2f982a5 <typeinfo name for GameCore::Unit::Operations::SpySabotageProduction+0xa5>
    0x2db2add: lea    rdi,[rsp+0x88]
    0x2db2ae5: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db2aea: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db2aef: mov    rbx,rax
    0x2db2af2: mov    rax,QWORD PTR [rbp+0x0]
    0x2db2af6: mov    rdi,rbp
    0x2db2af9: call   QWORD PTR [rax+0x10]
    0x2db2afc: mov    ebp,eax
    0x2db2afe: lea    rdi,[rsp+0x8]
    0x2db2b03: lea    rsi,[rsp+0x88]
    0x2db2b0b: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2db2b10: lea    r8,[rsp+0x8]
    0x2db2b15: mov    rdi,r15
    0x2db2b18: mov    rsi,rbx
    0x2db2b1b: mov    edx,ebp
    0x2db2b1d: mov    rcx,r14
    0x2db2b20: call   1f210c0 <GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, Localization::String)@plt>
    0x2db2b25: lea    rdi,[rsp+0x8]
    0x2db2b2a: call   1e2f960 <Localization::String::~String()@plt>
    0x2db2b2f: lea    rdi,[rsp+0x88]
    0x2db2b37: call   1e2f960 <Localization::String::~String()@plt>
    0x2db2b3c: mov    rax,r15
    0x2db2b3f: add    rsp,0x108
    0x2db2b46: pop    rbx
    0x2db2b47: pop    r14
    0x2db2b49: pop    r15
    0x2db2b4b: pop    rbp
    0x2db2b4c: ret
    0x2db2b4d: mov    rbx,rax
    0x2db2b50: lea    rdi,[rsp+0x8]
    0x2db2b55: call   1e2f960 <Localization::String::~String()@plt>
    0x2db2b5a: jmp    2db2b5f
    0x2db2b5c: mov    rbx,rax
    0x2db2b5f: lea    rdi,[rsp+0x88]
    0x2db2b67: call   1e2f960 <Localization::String::~String()@plt>
    0x2db2b6c: mov    rdi,rbx
    0x2db2b6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2db2ac0";
}
// XP2 pending 0x2db2b80
Localization::String c6::spy_operations::SpySabotageProduction::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2db2b80: push   rbx
    0x2db2b81: mov    rbx,rdi
    0x2db2b84: lea    rsi,[rip+0x4a1c7]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2db2b8b: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2db2b90: mov    rax,rbx
    0x2db2b93: pop    rbx
    0x2db2b94: ret
    */
    throw "TODO: reconstruct 0x2db2b80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpySiphonFunds
// XP2 pending 0x2db4590
c6::spy_operations::SpySiphonFunds::~SpySiphonFunds() {
    /* XP2 assembly
    0x2db4590: push   rbx
    0x2db4591: mov    rbx,rdi
    0x2db4594: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db4599: mov    rdi,rbx
    0x2db459c: pop    rbx
    0x2db459d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2db4590";
}
// XP2 pending 0x2db3c60
Localization::String c6::spy_operations::SpySiphonFunds::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2db3c60: push   r15
    0x2db3c62: push   r14
    0x2db3c64: push   r12
    0x2db3c66: push   rbx
    0x2db3c67: sub    rsp,0x108
    0x2db3c6e: mov    r15,rdx
    0x2db3c71: mov    rbx,rsi
    0x2db3c74: mov    r14,rdi
    0x2db3c77: lea    rsi,[rip+0x1e47d9]        # 2f98457 <typeinfo name for GameCore::Unit::Operations::SpySiphonFunds+0x97>
    0x2db3c7e: lea    rdi,[rsp+0x8]
    0x2db3c83: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db3c88: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db3c8d: mov    r12,rax
    0x2db3c90: mov    rax,QWORD PTR [rbx]
    0x2db3c93: mov    rdi,rbx
    0x2db3c96: call   QWORD PTR [rax+0x10]
    0x2db3c99: mov    rdi,r12
    0x2db3c9c: mov    esi,eax
    0x2db3c9e: mov    rdx,r15
    0x2db3ca1: call   1f71080 <GameCore::Rules::Espionage::Instance::GetTimeToComplete(GameCore::UnitOperationTypes, GameCore::Unit::Instance const*)@plt>
    0x2db3ca6: lea    rdi,[rsp+0x8]
    0x2db3cab: mov    esi,eax
    0x2db3cad: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2db3cb2: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db3cb7: mov    r12,rax
    0x2db3cba: mov    rax,QWORD PTR [rbx]
    0x2db3cbd: mov    rdi,rbx
    0x2db3cc0: call   QWORD PTR [rax+0x10]
    0x2db3cc3: mov    ebx,eax
    0x2db3cc5: lea    rdi,[rsp+0x88]
    0x2db3ccd: lea    rsi,[rsp+0x8]
    0x2db3cd2: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2db3cd7: lea    r8,[rsp+0x88]
    0x2db3cdf: mov    rdi,r14
    0x2db3ce2: mov    rsi,r12
    0x2db3ce5: mov    edx,ebx
    0x2db3ce7: mov    rcx,r15
    0x2db3cea: call   1f210c0 <GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, Localization::String)@plt>
    0x2db3cef: lea    rdi,[rsp+0x88]
    0x2db3cf7: call   1e2f960 <Localization::String::~String()@plt>
    0x2db3cfc: lea    rdi,[rsp+0x8]
    0x2db3d01: call   1e2f960 <Localization::String::~String()@plt>
    0x2db3d06: mov    rax,r14
    0x2db3d09: add    rsp,0x108
    0x2db3d10: pop    rbx
    0x2db3d11: pop    r12
    0x2db3d13: pop    r14
    0x2db3d15: pop    r15
    0x2db3d17: ret
    0x2db3d18: mov    rbx,rax
    0x2db3d1b: lea    rdi,[rsp+0x88]
    0x2db3d23: call   1e2f960 <Localization::String::~String()@plt>
    0x2db3d28: jmp    2db3d2d
    0x2db3d2a: mov    rbx,rax
    0x2db3d2d: lea    rdi,[rsp+0x8]
    0x2db3d32: call   1e2f960 <Localization::String::~String()@plt>
    0x2db3d37: mov    rdi,rbx
    0x2db3d3a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2db3c60";
}
// XP2 pending 0x2db3d40
Localization::String c6::spy_operations::SpySiphonFunds::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2db3d40: push   rbp
    0x2db3d41: push   r15
    0x2db3d43: push   r14
    0x2db3d45: push   r12
    0x2db3d47: push   rbx
    0x2db3d48: sub    rsp,0x10
    0x2db3d4c: mov    rbp,rcx
    0x2db3d4f: mov    r14,rdx
    0x2db3d52: mov    r12,rdi
    0x2db3d55: test   rbp,rbp
    0x2db3d58: je     2db3de8
    0x2db3d5e: mov    rax,QWORD PTR [rsi]
    0x2db3d61: mov    rdi,rsi
    0x2db3d64: call   QWORD PTR [rax+0x10]
    0x2db3d67: mov    r15d,eax
    0x2db3d6a: mov    rax,QWORD PTR [rbp+0x0]
    0x2db3d6e: mov    rdi,rbp
    0x2db3d71: call   QWORD PTR [rax+0x38]
    0x2db3d74: lea    rbp,[rsp+0x8]
    0x2db3d79: mov    rdi,rbp
    0x2db3d7c: mov    rsi,rax
    0x2db3d7f: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2db3d84: mov    rdi,rbp
    0x2db3d87: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2db3d8c: test   rax,rax
    0x2db3d8f: je     2db3de8
    0x2db3d91: mov    rcx,QWORD PTR [rip+0xd58c68]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x2db3d98: mov    edx,DWORD PTR [rcx]
    0x2db3d9a: mov    rbp,rsp
    0x2db3d9d: mov    rdi,rbp
    0x2db3da0: mov    rsi,rax
    0x2db3da3: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x2db3da8: mov    rdi,rbp
    0x2db3dab: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2db3db0: mov    ebp,eax
    0x2db3db2: add    ebp,0x1
    0x2db3db5: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db3dba: mov    rdi,rax
    0x2db3dbd: mov    esi,r15d
    0x2db3dc0: mov    rdx,r14
    0x2db3dc3: call   1f71080 <GameCore::Rules::Espionage::Instance::GetTimeToComplete(GameCore::UnitOperationTypes, GameCore::Unit::Instance const*)@plt>
    0x2db3dc8: mov    ebx,eax
    0x2db3dca: imul   ebx,ebp
    0x2db3dcd: lea    rsi,[rip+0x1e469f]        # 2f98473 <typeinfo name for GameCore::Unit::Operations::SpySiphonFunds+0xb3>
    0x2db3dd4: mov    rdi,r12
    0x2db3dd7: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db3ddc: mov    rdi,r12
    0x2db3ddf: mov    esi,ebx
    0x2db3de1: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2db3de6: jmp    2db3df7
    0x2db3de8: lea    rsi,[rip+0x48f63]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2db3def: mov    rdi,r12
    0x2db3df2: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2db3df7: mov    rax,r12
    0x2db3dfa: add    rsp,0x10
    0x2db3dfe: pop    rbx
    0x2db3dff: pop    r12
    0x2db3e01: pop    r14
    0x2db3e03: pop    r15
    0x2db3e05: pop    rbp
    0x2db3e06: ret
    0x2db3e07: mov    rbx,rax
    0x2db3e0a: mov    rdi,r12
    0x2db3e0d: call   1e2f960 <Localization::String::~String()@plt>
    0x2db3e12: mov    rdi,rbx
    0x2db3e15: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2db3d40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyStealTechBoost
// XP2 pending 0x2db58d0
c6::spy_operations::SpyStealTechBoost::~SpyStealTechBoost() {
    /* XP2 assembly
    0x2db58d0: push   rbx
    0x2db58d1: mov    rbx,rdi
    0x2db58d4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db58d9: mov    rdi,rbx
    0x2db58dc: pop    rbx
    0x2db58dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2db58d0";
}
// XP2 pending 0x2db4c80
Localization::String c6::spy_operations::SpyStealTechBoost::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2db4c80: push   rbp
    0x2db4c81: push   r15
    0x2db4c83: push   r14
    0x2db4c85: push   rbx
    0x2db4c86: sub    rsp,0x108
    0x2db4c8d: mov    r14,rdx
    0x2db4c90: mov    rbp,rsi
    0x2db4c93: mov    r15,rdi
    0x2db4c96: lea    rsi,[rip+0x1e3995]        # 2f98632 <typeinfo name for GameCore::Unit::Operations::SpyStealTechBoost+0xc2>
    0x2db4c9d: lea    rdi,[rsp+0x88]
    0x2db4ca5: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db4caa: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db4caf: mov    rbx,rax
    0x2db4cb2: mov    rax,QWORD PTR [rbp+0x0]
    0x2db4cb6: mov    rdi,rbp
    0x2db4cb9: call   QWORD PTR [rax+0x10]
    0x2db4cbc: mov    ebp,eax
    0x2db4cbe: lea    rdi,[rsp+0x8]
    0x2db4cc3: lea    rsi,[rsp+0x88]
    0x2db4ccb: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2db4cd0: lea    r8,[rsp+0x8]
    0x2db4cd5: mov    rdi,r15
    0x2db4cd8: mov    rsi,rbx
    0x2db4cdb: mov    edx,ebp
    0x2db4cdd: mov    rcx,r14
    0x2db4ce0: call   1f210c0 <GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, Localization::String)@plt>
    0x2db4ce5: lea    rdi,[rsp+0x8]
    0x2db4cea: call   1e2f960 <Localization::String::~String()@plt>
    0x2db4cef: lea    rdi,[rsp+0x88]
    0x2db4cf7: call   1e2f960 <Localization::String::~String()@plt>
    0x2db4cfc: mov    rax,r15
    0x2db4cff: add    rsp,0x108
    0x2db4d06: pop    rbx
    0x2db4d07: pop    r14
    0x2db4d09: pop    r15
    0x2db4d0b: pop    rbp
    0x2db4d0c: ret
    0x2db4d0d: mov    rbx,rax
    0x2db4d10: lea    rdi,[rsp+0x8]
    0x2db4d15: call   1e2f960 <Localization::String::~String()@plt>
    0x2db4d1a: jmp    2db4d1f
    0x2db4d1c: mov    rbx,rax
    0x2db4d1f: lea    rdi,[rsp+0x88]
    0x2db4d27: call   1e2f960 <Localization::String::~String()@plt>
    0x2db4d2c: mov    rdi,rbx
    0x2db4d2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2db4c80";
}
// XP2 pending 0x2db4d40
Localization::String c6::spy_operations::SpyStealTechBoost::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2db4d40: push   rbp
    0x2db4d41: push   r15
    0x2db4d43: push   r14
    0x2db4d45: push   r13
    0x2db4d47: push   r12
    0x2db4d49: push   rbx
    0x2db4d4a: sub    rsp,0x88
    0x2db4d51: mov    rbx,rcx
    0x2db4d54: mov    rbp,rdx
    0x2db4d57: mov    r13,rsi
    0x2db4d5a: mov    r15,rdi
    0x2db4d5d: test   rbx,rbx
    0x2db4d60: je     2db4e4e
    0x2db4d66: mov    rdi,rbp
    0x2db4d69: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2db4d6e: mov    edi,eax
    0x2db4d70: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2db4d75: mov    r12,rax
    0x2db4d78: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2db4d7d: mov    QWORD PTR [rsp],rax
    0x2db4d81: mov    rax,QWORD PTR [rbx]
    0x2db4d84: mov    rdi,rbx
    0x2db4d87: call   QWORD PTR [rax+0x38]
    0x2db4d8a: lea    rbx,[rsp+0x8]
    0x2db4d8f: mov    rdi,rbx
    0x2db4d92: mov    rsi,rax
    0x2db4d95: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2db4d9a: mov    rdi,rbx
    0x2db4d9d: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2db4da2: mov    rbx,rax
    0x2db4da5: test   rbx,rbx
    0x2db4da8: je     2db4e4e
    0x2db4dae: mov    rdi,r12
    0x2db4db1: call   1f9f390 <GameCore::Player::Instance::GetEspionage() const@plt>
    0x2db4db6: mov    rdi,rax
    0x2db4db9: call   1f7f810 <GameCore::Player::Espionage::GetExtraStealTechBoosts() const@plt>
    0x2db4dbe: mov    r12d,eax
    0x2db4dc1: mov    rax,QWORD PTR [r13+0x0]
    0x2db4dc5: mov    r14,QWORD PTR [rax+0xc8]
    0x2db4dcc: mov    rdi,rbp
    0x2db4dcf: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2db4dd4: mov    ebp,eax
    0x2db4dd6: mov    rdi,rbx
    0x2db4dd9: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2db4dde: mov    rdi,r13
    0x2db4de1: mov    esi,ebp
    0x2db4de3: mov    edx,eax
    0x2db4de5: call   r14
    0x2db4de8: mov    ebx,eax
    0x2db4dea: cmp    ebx,0xffffffff
    0x2db4ded: je     2db4e4e
    0x2db4def: mov    rdi,r15
    0x2db4df2: call   1eeb740 <Localization::String::String()@plt>
    0x2db4df7: lea    rsi,[rip+0x1e384e]        # 2f9864c <typeinfo name for GameCore::Unit::Operations::SpyStealTechBoost+0xdc>
    0x2db4dfe: lea    rdi,[rsp+0x8]
    0x2db4e03: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db4e08: lea    rsi,[rsp+0x8]
    0x2db4e0d: mov    rdi,r15
    0x2db4e10: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2db4e15: add    r12d,0x1
    0x2db4e19: lea    rdi,[rsp+0x8]
    0x2db4e1e: call   1e2f960 <Localization::String::~String()@plt>
    0x2db4e23: mov    rdi,r15
    0x2db4e26: mov    esi,r12d
    0x2db4e29: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2db4e2e: mov    rdi,QWORD PTR [rsp]
    0x2db4e32: mov    esi,ebx
    0x2db4e34: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x2db4e39: mov    rdi,rax
    0x2db4e3c: call   1f8af50 <GameCore::Definition::Technology::GetName() const@plt>
    0x2db4e41: mov    rdi,r15
    0x2db4e44: mov    rsi,rax
    0x2db4e47: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2db4e4c: jmp    2db4e5d
    0x2db4e4e: lea    rsi,[rip+0x47efd]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2db4e55: mov    rdi,r15
    0x2db4e58: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2db4e5d: mov    rax,r15
    0x2db4e60: add    rsp,0x88
    0x2db4e67: pop    rbx
    0x2db4e68: pop    r12
    0x2db4e6a: pop    r13
    0x2db4e6c: pop    r14
    0x2db4e6e: pop    r15
    0x2db4e70: pop    rbp
    0x2db4e71: ret
    0x2db4e72: mov    rbx,rax
    0x2db4e75: lea    rdi,[rsp+0x8]
    0x2db4e7a: call   1e2f960 <Localization::String::~String()@plt>
    0x2db4e7f: jmp    2db4e86
    0x2db4e81: jmp    2db4e83
    0x2db4e83: mov    rbx,rax
    0x2db4e86: mov    rdi,r15
    0x2db4e89: call   1e2f960 <Localization::String::~String()@plt>
    0x2db4e8e: mov    rdi,rbx
    0x2db4e91: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2db4d40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyTravelNewCity
// XP2 pending 0x2db6370
c6::spy_operations::SpyTravelNewCity::~SpyTravelNewCity() {
    /* XP2 assembly
    0x2db6370: push   rbx
    0x2db6371: mov    rbx,rdi
    0x2db6374: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db6379: mov    rdi,rbx
    0x2db637c: pop    rbx
    0x2db637d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2db6370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyCounterspy
// XP2 pending 0x2dbaa30
c6::spy_operations::xp1::SpyCounterspy::~SpyCounterspy() {
    /* XP2 assembly
    0x2dbaa30: push   rbx
    0x2dbaa31: mov    rbx,rdi
    0x2dbaa34: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dbaa39: mov    rdi,rbx
    0x2dbaa3c: pop    rbx
    0x2dbaa3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dbaa30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyDisruptRocketry
// XP2 pending 0x2dbae50
c6::spy_operations::xp1::SpyDisruptRocketry::~SpyDisruptRocketry() {
    /* XP2 assembly
    0x2dbae50: push   rbx
    0x2dbae51: mov    rbx,rdi
    0x2dbae54: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dbae59: mov    rdi,rbx
    0x2dbae5c: pop    rbx
    0x2dbae5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dbae50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyFabricateScandal
// XP2 pending 0x2dbce40
c6::spy_operations::xp1::SpyFabricateScandal::~SpyFabricateScandal() {
    /* XP2 assembly
    0x2dbce40: push   rbx
    0x2dbce41: mov    rbx,rdi
    0x2dbce44: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dbce49: mov    rdi,rbx
    0x2dbce4c: pop    rbx
    0x2dbce4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dbce40";
}
// XP2 pending 0x2dbb2e0
Localization::String c6::spy_operations::xp1::SpyFabricateScandal::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2dbb2e0: push   rbp
    0x2dbb2e1: push   r15
    0x2dbb2e3: push   r14
    0x2dbb2e5: push   rbx
    0x2dbb2e6: sub    rsp,0x108
    0x2dbb2ed: mov    r14,rdx
    0x2dbb2f0: mov    rbp,rsi
    0x2dbb2f3: mov    r15,rdi
    0x2dbb2f6: lea    rsi,[rip+0x1ddf3b]        # 2f99238 <typeinfo name for GameCore::Unit::Operations::XP1::SpyFabricateScandal+0xa8>
    0x2dbb2fd: lea    rdi,[rsp+0x88]
    0x2dbb305: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dbb30a: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2dbb30f: mov    rbx,rax
    0x2dbb312: mov    rax,QWORD PTR [rbp+0x0]
    0x2dbb316: mov    rdi,rbp
    0x2dbb319: call   QWORD PTR [rax+0x10]
    0x2dbb31c: mov    ebp,eax
    0x2dbb31e: lea    rdi,[rsp+0x8]
    0x2dbb323: lea    rsi,[rsp+0x88]
    0x2dbb32b: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2dbb330: lea    r8,[rsp+0x8]
    0x2dbb335: mov    rdi,r15
    0x2dbb338: mov    rsi,rbx
    0x2dbb33b: mov    edx,ebp
    0x2dbb33d: mov    rcx,r14
    0x2dbb340: call   1f210c0 <GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, Localization::String)@plt>
    0x2dbb345: lea    rdi,[rsp+0x8]
    0x2dbb34a: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbb34f: lea    rdi,[rsp+0x88]
    0x2dbb357: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbb35c: mov    rax,r15
    0x2dbb35f: add    rsp,0x108
    0x2dbb366: pop    rbx
    0x2dbb367: pop    r14
    0x2dbb369: pop    r15
    0x2dbb36b: pop    rbp
    0x2dbb36c: ret
    0x2dbb36d: mov    rbx,rax
    0x2dbb370: lea    rdi,[rsp+0x8]
    0x2dbb375: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbb37a: jmp    2dbb37f
    0x2dbb37c: mov    rbx,rax
    0x2dbb37f: lea    rdi,[rsp+0x88]
    0x2dbb387: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbb38c: mov    rdi,rbx
    0x2dbb38f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2dbb2e0";
}
// XP2 pending 0x2dbb3a0
Localization::String c6::spy_operations::xp1::SpyFabricateScandal::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2dbb3a0: push   r15
    0x2dbb3a2: push   r14
    0x2dbb3a4: push   rbx
    0x2dbb3a5: mov    rbx,rdx
    0x2dbb3a8: mov    r14,rdi
    0x2dbb3ab: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2dbb3b0: mov    rdi,rax
    0x2dbb3b3: call   1f72800 <GameCore::Game::GlobalParameters::ESPIONAGE_FABRICATE_SCANDAL_BASE_ENVOYS_REMOVED() const@plt>
    0x2dbb3b8: mov    r15d,eax
    0x2dbb3bb: mov    rdi,rbx
    0x2dbb3be: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x2dbb3c3: mov    rdi,rax
    0x2dbb3c6: call   1f5d1b0 <GameCore::Unit::Experience::GetLevel() const@plt>
    0x2dbb3cb: mov    ebx,eax
    0x2dbb3cd: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2dbb3d2: mov    rdi,rax
    0x2dbb3d5: call   1f749a0 <GameCore::Game::GlobalParameters::ESPIONAGE_FABRICATE_SCANDAL_LEVEL_ENVOYS_REMOVED() const@plt>
    0x2dbb3da: imul   eax,ebx
    0x2dbb3dd: lea    ebx,[rax+r15*1]
    0x2dbb3e1: lea    rsi,[rip+0x1dde77]        # 2f9925f <typeinfo name for GameCore::Unit::Operations::XP1::SpyFabricateScandal+0xcf>
    0x2dbb3e8: mov    rdi,r14
    0x2dbb3eb: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dbb3f0: mov    rdi,r14
    0x2dbb3f3: mov    esi,ebx
    0x2dbb3f5: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dbb3fa: mov    rax,r14
    0x2dbb3fd: pop    rbx
    0x2dbb3fe: pop    r14
    0x2dbb400: pop    r15
    0x2dbb402: ret
    0x2dbb403: mov    rbx,rax
    0x2dbb406: mov    rdi,r14
    0x2dbb409: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbb40e: mov    rdi,rbx
    0x2dbb411: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2dbb3a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyFomentUnrest
// XP2 pending 0x2dbde70
c6::spy_operations::xp1::SpyFomentUnrest::~SpyFomentUnrest() {
    /* XP2 assembly
    0x2dbde70: push   rbx
    0x2dbde71: mov    rbx,rdi
    0x2dbde74: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dbde79: mov    rdi,rbx
    0x2dbde7c: pop    rbx
    0x2dbde7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dbde70";
}
// XP2 pending 0x2dbd2c0
Localization::String c6::spy_operations::xp1::SpyFomentUnrest::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2dbd2c0: push   rbp
    0x2dbd2c1: push   r15
    0x2dbd2c3: push   r14
    0x2dbd2c5: push   rbx
    0x2dbd2c6: sub    rsp,0x108
    0x2dbd2cd: mov    r14,rdx
    0x2dbd2d0: mov    rbp,rsi
    0x2dbd2d3: mov    r15,rdi
    0x2dbd2d6: lea    rsi,[rip+0x1dc163]        # 2f99440 <typeinfo name for GameCore::Unit::Operations::XP1::SpyFomentUnrest+0xa0>
    0x2dbd2dd: lea    rdi,[rsp+0x88]
    0x2dbd2e5: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dbd2ea: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2dbd2ef: mov    rbx,rax
    0x2dbd2f2: mov    rax,QWORD PTR [rbp+0x0]
    0x2dbd2f6: mov    rdi,rbp
    0x2dbd2f9: call   QWORD PTR [rax+0x10]
    0x2dbd2fc: mov    ebp,eax
    0x2dbd2fe: lea    rdi,[rsp+0x8]
    0x2dbd303: lea    rsi,[rsp+0x88]
    0x2dbd30b: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2dbd310: lea    r8,[rsp+0x8]
    0x2dbd315: mov    rdi,r15
    0x2dbd318: mov    rsi,rbx
    0x2dbd31b: mov    edx,ebp
    0x2dbd31d: mov    rcx,r14
    0x2dbd320: call   1f210c0 <GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, Localization::String)@plt>
    0x2dbd325: lea    rdi,[rsp+0x8]
    0x2dbd32a: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbd32f: lea    rdi,[rsp+0x88]
    0x2dbd337: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbd33c: mov    rax,r15
    0x2dbd33f: add    rsp,0x108
    0x2dbd346: pop    rbx
    0x2dbd347: pop    r14
    0x2dbd349: pop    r15
    0x2dbd34b: pop    rbp
    0x2dbd34c: ret
    0x2dbd34d: mov    rbx,rax
    0x2dbd350: lea    rdi,[rsp+0x8]
    0x2dbd355: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbd35a: jmp    2dbd35f
    0x2dbd35c: mov    rbx,rax
    0x2dbd35f: lea    rdi,[rsp+0x88]
    0x2dbd367: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbd36c: mov    rdi,rbx
    0x2dbd36f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2dbd2c0";
}
// XP2 pending 0x2dbd380
Localization::String c6::spy_operations::xp1::SpyFomentUnrest::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2dbd380: push   rbp
    0x2dbd381: push   r15
    0x2dbd383: push   r14
    0x2dbd385: push   rbx
    0x2dbd386: push   rax
    0x2dbd387: mov    r14,rdx
    0x2dbd38a: mov    rbx,rdi
    0x2dbd38d: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2dbd392: mov    rdi,rax
    0x2dbd395: call   1f2bdb0 <GameCore::Game::GlobalParameters::ESPIONAGE_FOMENT_UNREST_BASE_LOYALTY_CHANGE() const@plt>
    0x2dbd39a: mov    r15d,eax
    0x2dbd39d: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2dbd3a2: mov    rdi,rax
    0x2dbd3a5: call   1ef0460 <GameCore::Game::GlobalParameters::ESPIONAGE_FOMENT_UNREST_LEVEL_LOYALTY_CHANGE() const@plt>
    0x2dbd3aa: mov    ebp,eax
    0x2dbd3ac: mov    rdi,r14
    0x2dbd3af: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x2dbd3b4: mov    rdi,rax
    0x2dbd3b7: call   1f5d1b0 <GameCore::Unit::Experience::GetLevel() const@plt>
    0x2dbd3bc: imul   eax,ebp
    0x2dbd3bf: lea    esi,[rax+r15*1]
    0x2dbd3c3: mov    rbp,rsp
    0x2dbd3c6: mov    rdi,rbp
    0x2dbd3c9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2dbd3ce: lea    rsi,[rip+0x1dc08e]        # 2f99463 <typeinfo name for GameCore::Unit::Operations::XP1::SpyFomentUnrest+0xc3>
    0x2dbd3d5: mov    rdi,rbx
    0x2dbd3d8: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dbd3dd: mov    rdi,rbp
    0x2dbd3e0: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2dbd3e5: mov    rdi,rbx
    0x2dbd3e8: mov    esi,eax
    0x2dbd3ea: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dbd3ef: mov    rax,rbx
    0x2dbd3f2: add    rsp,0x8
    0x2dbd3f6: pop    rbx
    0x2dbd3f7: pop    r14
    0x2dbd3f9: pop    r15
    0x2dbd3fb: pop    rbp
    0x2dbd3fc: ret
    0x2dbd3fd: mov    rbp,rax
    0x2dbd400: mov    rdi,rbx
    0x2dbd403: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbd408: mov    rdi,rbp
    0x2dbd40b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2dbd380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyGainSources
// XP2 pending 0x2dbe170
c6::spy_operations::xp1::SpyGainSources::~SpyGainSources() {
    /* XP2 assembly
    0x2dbe170: push   rbx
    0x2dbe171: mov    rbx,rdi
    0x2dbe174: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dbe179: mov    rdi,rbx
    0x2dbe17c: pop    rbx
    0x2dbe17d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dbe170";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyGreatWorkHeist
// XP2 pending 0x2dbe5e0
c6::spy_operations::xp1::SpyGreatWorkHeist::~SpyGreatWorkHeist() {
    /* XP2 assembly
    0x2dbe5e0: push   rbx
    0x2dbe5e1: mov    rbx,rdi
    0x2dbe5e4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dbe5e9: mov    rdi,rbx
    0x2dbe5ec: pop    rbx
    0x2dbe5ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dbe5e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyListeningPost
// XP2 pending 0x2dbe8b0
c6::spy_operations::xp1::SpyListeningPost::~SpyListeningPost() {
    /* XP2 assembly
    0x2dbe8b0: push   rbx
    0x2dbe8b1: mov    rbx,rdi
    0x2dbe8b4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dbe8b9: mov    rdi,rbx
    0x2dbe8bc: pop    rbx
    0x2dbe8bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dbe8b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyNeutralizeGovernor
// XP2 pending 0x2dbf9c0
c6::spy_operations::xp1::SpyNeutralizeGovernor::~SpyNeutralizeGovernor() {
    /* XP2 assembly
    0x2dbf9c0: push   rbx
    0x2dbf9c1: mov    rbx,rdi
    0x2dbf9c4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dbf9c9: mov    rdi,rbx
    0x2dbf9cc: pop    rbx
    0x2dbf9cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dbf9c0";
}
// XP2 pending 0x2dbed80
Localization::String c6::spy_operations::xp1::SpyNeutralizeGovernor::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2dbed80: push   rbp
    0x2dbed81: push   r15
    0x2dbed83: push   r14
    0x2dbed85: push   rbx
    0x2dbed86: sub    rsp,0x108
    0x2dbed8d: mov    r14,rdx
    0x2dbed90: mov    rbp,rsi
    0x2dbed93: mov    r15,rdi
    0x2dbed96: lea    rsi,[rip+0x1daa7f]        # 2f9981c <typeinfo name for GameCore::Unit::Operations::XP1::SpyNeutralizeGovernor+0xac>
    0x2dbed9d: lea    rdi,[rsp+0x88]
    0x2dbeda5: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dbedaa: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2dbedaf: mov    rbx,rax
    0x2dbedb2: mov    rax,QWORD PTR [rbp+0x0]
    0x2dbedb6: mov    rdi,rbp
    0x2dbedb9: call   QWORD PTR [rax+0x10]
    0x2dbedbc: mov    ebp,eax
    0x2dbedbe: lea    rdi,[rsp+0x8]
    0x2dbedc3: lea    rsi,[rsp+0x88]
    0x2dbedcb: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2dbedd0: lea    r8,[rsp+0x8]
    0x2dbedd5: mov    rdi,r15
    0x2dbedd8: mov    rsi,rbx
    0x2dbeddb: mov    edx,ebp
    0x2dbeddd: mov    rcx,r14
    0x2dbede0: call   1f210c0 <GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, Localization::String)@plt>
    0x2dbede5: lea    rdi,[rsp+0x8]
    0x2dbedea: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbedef: lea    rdi,[rsp+0x88]
    0x2dbedf7: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbedfc: mov    rax,r15
    0x2dbedff: add    rsp,0x108
    0x2dbee06: pop    rbx
    0x2dbee07: pop    r14
    0x2dbee09: pop    r15
    0x2dbee0b: pop    rbp
    0x2dbee0c: ret
    0x2dbee0d: mov    rbx,rax
    0x2dbee10: lea    rdi,[rsp+0x8]
    0x2dbee15: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbee1a: jmp    2dbee1f
    0x2dbee1c: mov    rbx,rax
    0x2dbee1f: lea    rdi,[rsp+0x88]
    0x2dbee27: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbee2c: mov    rdi,rbx
    0x2dbee2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2dbed80";
}
// XP2 pending 0x2dbee40
Localization::String c6::spy_operations::xp1::SpyNeutralizeGovernor::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2dbee40: push   rbp
    0x2dbee41: push   rbx
    0x2dbee42: push   rax
    0x2dbee43: mov    rbx,rdi
    0x2dbee46: mov    rax,QWORD PTR [rsi]
    0x2dbee49: mov    rdi,rsi
    0x2dbee4c: mov    rsi,rdx
    0x2dbee4f: call   QWORD PTR [rax+0xe0]
    0x2dbee55: mov    ebp,eax
    0x2dbee57: lea    rsi,[rip+0x1da9e7]        # 2f99845 <typeinfo name for GameCore::Unit::Operations::XP1::SpyNeutralizeGovernor+0xd5>
    0x2dbee5e: mov    rdi,rbx
    0x2dbee61: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dbee66: mov    rdi,rbx
    0x2dbee69: mov    esi,ebp
    0x2dbee6b: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dbee70: mov    rax,rbx
    0x2dbee73: add    rsp,0x8
    0x2dbee77: pop    rbx
    0x2dbee78: pop    rbp
    0x2dbee79: ret
    0x2dbee7a: mov    rbp,rax
    0x2dbee7d: mov    rdi,rbx
    0x2dbee80: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbee85: mov    rdi,rbp
    0x2dbee88: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2dbee40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyRecruitPartisans
// XP2 pending 0x2dc08b0
c6::spy_operations::xp1::SpyRecruitPartisans::~SpyRecruitPartisans() {
    /* XP2 assembly
    0x2dc08b0: push   rbx
    0x2dc08b1: mov    rbx,rdi
    0x2dc08b4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc08b9: mov    rdi,rbx
    0x2dc08bc: pop    rbx
    0x2dc08bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dc08b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpySabotageProduction
// XP2 pending 0x2dc0cc0
c6::spy_operations::xp1::SpySabotageProduction::~SpySabotageProduction() {
    /* XP2 assembly
    0x2dc0cc0: push   rbx
    0x2dc0cc1: mov    rbx,rdi
    0x2dc0cc4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc0cc9: mov    rdi,rbx
    0x2dc0ccc: pop    rbx
    0x2dc0ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dc0cc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpySiphonFunds
// XP2 pending 0x2dc10d0
c6::spy_operations::xp1::SpySiphonFunds::~SpySiphonFunds() {
    /* XP2 assembly
    0x2dc10d0: push   rbx
    0x2dc10d1: mov    rbx,rdi
    0x2dc10d4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc10d9: mov    rdi,rbx
    0x2dc10dc: pop    rbx
    0x2dc10dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dc10d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyStealTechBoost
// XP2 pending 0x2dc15c0
c6::spy_operations::xp1::SpyStealTechBoost::~SpyStealTechBoost() {
    /* XP2 assembly
    0x2dc15c0: push   rbx
    0x2dc15c1: mov    rbx,rdi
    0x2dc15c4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc15c9: mov    rdi,rbx
    0x2dc15cc: pop    rbx
    0x2dc15cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dc15c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyTravelNewCity
// XP2 pending 0x2dc1bf0
c6::spy_operations::xp1::SpyTravelNewCity::~SpyTravelNewCity() {
    /* XP2 assembly
    0x2dc1bf0: push   rbx
    0x2dc1bf1: mov    rbx,rdi
    0x2dc1bf4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc1bf9: mov    rdi,rbx
    0x2dc1bfc: pop    rbx
    0x2dc1bfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dc1bf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::SpyBreachDam
// XP2 pending 0x2dc9ef0
c6::spy_operations::xp2::SpyBreachDam::~SpyBreachDam() {
    /* XP2 assembly
    0x2dc9ef0: push   rbx
    0x2dc9ef1: mov    rbx,rdi
    0x2dc9ef4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc9ef9: mov    rdi,rbx
    0x2dc9efc: pop    rbx
    0x2dc9efd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dc9ef0";
}
// XP2 pending 0x2dc9290
Localization::String c6::spy_operations::xp2::SpyBreachDam::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2dc9290: push   rbp
    0x2dc9291: push   r15
    0x2dc9293: push   r14
    0x2dc9295: push   rbx
    0x2dc9296: sub    rsp,0x108
    0x2dc929d: mov    r14,rdx
    0x2dc92a0: mov    rbp,rsi
    0x2dc92a3: mov    r15,rdi
    0x2dc92a6: lea    rsi,[rip+0x1d196d]        # 2f9ac1a <typeinfo name for GameCore::Unit::Operations::XP2::SpyBreachDam+0x9a>
    0x2dc92ad: lea    rdi,[rsp+0x88]
    0x2dc92b5: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dc92ba: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2dc92bf: mov    rbx,rax
    0x2dc92c2: mov    rax,QWORD PTR [rbp+0x0]
    0x2dc92c6: mov    rdi,rbp
    0x2dc92c9: call   QWORD PTR [rax+0x10]
    0x2dc92cc: mov    ebp,eax
    0x2dc92ce: lea    rdi,[rsp+0x8]
    0x2dc92d3: lea    rsi,[rsp+0x88]
    0x2dc92db: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2dc92e0: lea    r8,[rsp+0x8]
    0x2dc92e5: mov    rdi,r15
    0x2dc92e8: mov    rsi,rbx
    0x2dc92eb: mov    edx,ebp
    0x2dc92ed: mov    rcx,r14
    0x2dc92f0: call   1f210c0 <GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, Localization::String)@plt>
    0x2dc92f5: lea    rdi,[rsp+0x8]
    0x2dc92fa: call   1e2f960 <Localization::String::~String()@plt>
    0x2dc92ff: lea    rdi,[rsp+0x88]
    0x2dc9307: call   1e2f960 <Localization::String::~String()@plt>
    0x2dc930c: mov    rax,r15
    0x2dc930f: add    rsp,0x108
    0x2dc9316: pop    rbx
    0x2dc9317: pop    r14
    0x2dc9319: pop    r15
    0x2dc931b: pop    rbp
    0x2dc931c: ret
    0x2dc931d: mov    rbx,rax
    0x2dc9320: lea    rdi,[rsp+0x8]
    0x2dc9325: call   1e2f960 <Localization::String::~String()@plt>
    0x2dc932a: jmp    2dc932f
    0x2dc932c: mov    rbx,rax
    0x2dc932f: lea    rdi,[rsp+0x88]
    0x2dc9337: call   1e2f960 <Localization::String::~String()@plt>
    0x2dc933c: mov    rdi,rbx
    0x2dc933f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2dc9290";
}
// XP2 pending 0x2dc9350
Localization::String c6::spy_operations::xp2::SpyBreachDam::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2dc9350: push   rbx
    0x2dc9351: mov    rbx,rdi
    0x2dc9354: lea    rsi,[rip+0x339f7]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2dc935b: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2dc9360: mov    rax,rbx
    0x2dc9363: pop    rbx
    0x2dc9364: ret
    */
    throw "TODO: reconstruct 0x2dc9350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBoostAllSpies
// XP2 pending 0x2437510
c6::spy_operations::AdjustBoostAllSpies::~AdjustBoostAllSpies() {
    /* XP2 assembly
    0x2437510: push   rbx
    0x2437511: mov    rbx,rdi
    0x2437514: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437519: mov    rdi,rbx
    0x243751c: pop    rbx
    0x243751d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437510";
}
// XP2 pending 0x25e79e0
c6::spy_operations::AdjustBoostAllSpies::AdjustBoostAllSpies() {
    /* XP2 assembly
    0x25e79e0: push   rbx
    0x25e79e1: mov    rbx,rdi
    0x25e79e4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x25e79e9: mov    rax,QWORD PTR [rip+0x152a1c0]        # 3b11bb0 <vtable for GameEffects::Effects::AdjustBoostAllSpies+0xb9628>
    0x25e79f0: add    rax,0x10
    0x25e79f4: mov    QWORD PTR [rbx],rax
    0x25e79f7: pop    rbx
    0x25e79f8: ret
    */
    throw "TODO: reconstruct 0x25e79e0";
}
// XP2 pending 0x23ce190
const char * c6::spy_operations::AdjustBoostAllSpies::GetTypeName() {
    /* XP2 assembly
    0x23ce190: lea    rax,[rip+0xad4010]        # 2ea21a7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xca77>
    0x23ce197: ret
    */
    throw "TODO: reconstruct 0x23ce190";
}
// XP2 pending 0x23ce1a0
void c6::spy_operations::AdjustBoostAllSpies::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ce1a0: ret
    */
    throw "TODO: reconstruct 0x23ce1a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCitySpyBonus
// XP2 pending 0x24314a0
c6::spy_operations::AdjustCitySpyBonus::~AdjustCitySpyBonus() {
    /* XP2 assembly
    0x24314a0: push   rbx
    0x24314a1: mov    rbx,rdi
    0x24314a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24314a9: mov    rdi,rbx
    0x24314ac: pop    rbx
    0x24314ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24314a0";
}
// XP2 pending 0x24789f0
c6::spy_operations::AdjustCitySpyBonus::AdjustCitySpyBonus() {
    /* XP2 assembly
    0x24789f0: push   rbx
    0x24789f1: mov    rbx,rdi
    0x24789f4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24789f9: mov    rax,QWORD PTR [rip+0x16a8ba0]        # 3b215a0 <vtable for GameEffects::Effects::AdjustCitySpyBonus+0xe5f08>
    0x2478a00: add    rax,0x10
    0x2478a04: mov    QWORD PTR [rbx],rax
    0x2478a07: pop    rbx
    0x2478a08: ret
    */
    throw "TODO: reconstruct 0x24789f0";
}
// XP2 pending 0x2347b30
const char * c6::spy_operations::AdjustCitySpyBonus::GetTypeName() {
    /* XP2 assembly
    0x2347b30: lea    rax,[rip+0xaca59e]        # 2e120d5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x625>
    0x2347b37: ret
    */
    throw "TODO: reconstruct 0x2347b30";
}
// XP2 pending 0x2347b40
void c6::spy_operations::AdjustCitySpyBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2347b40: ret
    */
    throw "TODO: reconstruct 0x2347b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus
// XP2 pending 0x24319e0
c6::spy_operations::AdjustDistrictWithinOneHexEspionageDefenseBonus::~AdjustDistrictWithinOneHexEspionageDefenseBonus() {
    /* XP2 assembly
    0x24319e0: push   rbx
    0x24319e1: mov    rbx,rdi
    0x24319e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24319e9: mov    rdi,rbx
    0x24319ec: pop    rbx
    0x24319ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24319e0";
}
// XP2 pending 0x2484ed0
c6::spy_operations::AdjustDistrictWithinOneHexEspionageDefenseBonus::AdjustDistrictWithinOneHexEspionageDefenseBonus() {
    /* XP2 assembly
    0x2484ed0: push   rbx
    0x2484ed1: mov    rbx,rdi
    0x2484ed4: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2484ed9: mov    rax,QWORD PTR [rip+0x168f200]        # 3b140e0 <vtable for GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus+0xd73b8>
    0x2484ee0: add    rax,0x10
    0x2484ee4: mov    QWORD PTR [rbx],rax
    0x2484ee7: pop    rbx
    0x2484ee8: ret
    */
    throw "TODO: reconstruct 0x2484ed0";
}
// XP2 pending 0x234add0
const char * c6::spy_operations::AdjustDistrictWithinOneHexEspionageDefenseBonus::GetTypeName() {
    /* XP2 assembly
    0x234add0: lea    rax,[rip+0xb4cc08]        # 2e979df <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x22af>
    0x234add7: ret
    */
    throw "TODO: reconstruct 0x234add0";
}
// XP2 pending 0x234ade0
void c6::spy_operations::AdjustDistrictWithinOneHexEspionageDefenseBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234ade0: ret
    */
    throw "TODO: reconstruct 0x234ade0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustEscapeBoost
// XP2 pending 0x2431ae0
c6::spy_operations::AdjustEscapeBoost::~AdjustEscapeBoost() {
    /* XP2 assembly
    0x2431ae0: push   rbx
    0x2431ae1: mov    rbx,rdi
    0x2431ae4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431ae9: mov    rdi,rbx
    0x2431aec: pop    rbx
    0x2431aed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431ae0";
}
// XP2 pending 0x24879d0
c6::spy_operations::AdjustEscapeBoost::AdjustEscapeBoost() {
    /* XP2 assembly
    0x24879d0: push   rbx
    0x24879d1: mov    rbx,rdi
    0x24879d4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24879d9: mov    rax,QWORD PTR [rip+0x168d7a8]        # 3b15188 <vtable for GameEffects::Effects::AdjustEscapeBoost+0xd7f60>
    0x24879e0: add    rax,0x10
    0x24879e4: mov    QWORD PTR [rbx],rax
    0x24879e7: pop    rbx
    0x24879e8: ret
    */
    throw "TODO: reconstruct 0x24879d0";
}
// XP2 pending 0x234b5c0
const char * c6::spy_operations::AdjustEscapeBoost::GetTypeName() {
    /* XP2 assembly
    0x234b5c0: lea    rax,[rip+0xb4c517]        # 2e97ade <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x23ae>
    0x234b5c7: ret
    */
    throw "TODO: reconstruct 0x234b5c0";
}
// XP2 pending 0x234b5d0
void c6::spy_operations::AdjustEscapeBoost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234b5d0: ret
    */
    throw "TODO: reconstruct 0x234b5d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel
// XP2 pending 0x2432000
c6::spy_operations::AdjustPlayerCounterSpyYieldAwardPerLevel::~AdjustPlayerCounterSpyYieldAwardPerLevel() {
    /* XP2 assembly
    0x2432000: push   rbx
    0x2432001: mov    rbx,rdi
    0x2432004: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432009: mov    rdi,rbx
    0x243200c: pop    rbx
    0x243200d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432000";
}
// XP2 pending 0x2493c20
c6::spy_operations::AdjustPlayerCounterSpyYieldAwardPerLevel::AdjustPlayerCounterSpyYieldAwardPerLevel() {
    /* XP2 assembly
    0x2493c20: push   rbx
    0x2493c21: mov    rbx,rdi
    0x2493c24: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2493c29: mov    rax,QWORD PTR [rip+0x1685040]        # 3b18c70 <vtable for GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel+0xda3d8>
    0x2493c30: add    rax,0x10
    0x2493c34: mov    QWORD PTR [rbx],rax
    0x2493c37: pop    rbx
    0x2493c38: ret
    */
    throw "TODO: reconstruct 0x2493c20";
}
// XP2 pending 0x234e360
const char * c6::spy_operations::AdjustPlayerCounterSpyYieldAwardPerLevel::GetTypeName() {
    /* XP2 assembly
    0x234e360: lea    rax,[rip+0xb49b68]        # 2e97ecf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x279f>
    0x234e367: ret
    */
    throw "TODO: reconstruct 0x234e360";
}
// XP2 pending 0x234e370
void c6::spy_operations::AdjustPlayerCounterSpyYieldAwardPerLevel::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234e370: ret
    */
    throw "TODO: reconstruct 0x234e370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerSpyBonus
// XP2 pending 0x2432350
c6::spy_operations::AdjustPlayerSpyBonus::~AdjustPlayerSpyBonus() {
    /* XP2 assembly
    0x2432350: push   rbx
    0x2432351: mov    rbx,rdi
    0x2432354: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432359: mov    rdi,rbx
    0x243235c: pop    rbx
    0x243235d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432350";
}
// XP2 pending 0x249c4d0
c6::spy_operations::AdjustPlayerSpyBonus::AdjustPlayerSpyBonus() {
    /* XP2 assembly
    0x249c4d0: push   rbx
    0x249c4d1: mov    rbx,rdi
    0x249c4d4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249c4d9: mov    rax,QWORD PTR [rip+0x1684ab0]        # 3b20f90 <vtable for GameEffects::Effects::AdjustPlayerSpyBonus+0xe1758>
    0x249c4e0: add    rax,0x10
    0x249c4e4: mov    QWORD PTR [rbx],rax
    0x249c4e7: pop    rbx
    0x249c4e8: ret
    */
    throw "TODO: reconstruct 0x249c4d0";
}
// XP2 pending 0x2350050
const char * c6::spy_operations::AdjustPlayerSpyBonus::GetTypeName() {
    /* XP2 assembly
    0x2350050: lea    rax,[rip+0xac2aeb]        # 2e12b42 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1092>
    0x2350057: ret
    */
    throw "TODO: reconstruct 0x2350050";
}
// XP2 pending 0x2350060
void c6::spy_operations::AdjustPlayerSpyBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2350060: ret
    */
    throw "TODO: reconstruct 0x2350060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerStealTechBoosts
// XP2 pending 0x2432370
c6::spy_operations::AdjustPlayerStealTechBoosts::~AdjustPlayerStealTechBoosts() {
    /* XP2 assembly
    0x2432370: push   rbx
    0x2432371: mov    rbx,rdi
    0x2432374: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432379: mov    rdi,rbx
    0x243237c: pop    rbx
    0x243237d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432370";
}
// XP2 pending 0x249ca30
c6::spy_operations::AdjustPlayerStealTechBoosts::AdjustPlayerStealTechBoosts() {
    /* XP2 assembly
    0x249ca30: push   rbx
    0x249ca31: mov    rbx,rdi
    0x249ca34: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249ca39: mov    rax,QWORD PTR [rip+0x1671398]        # 3b0ddd8 <vtable for GameEffects::Effects::AdjustPlayerStealTechBoosts+0xce500>
    0x249ca40: add    rax,0x10
    0x249ca44: mov    QWORD PTR [rbx],rax
    0x249ca47: pop    rbx
    0x249ca48: ret
    */
    throw "TODO: reconstruct 0x249ca30";
}
// XP2 pending 0x23501a0
const char * c6::spy_operations::AdjustPlayerStealTechBoosts::GetTypeName() {
    /* XP2 assembly
    0x23501a0: lea    rax,[rip+0xac29ba]        # 2e12b61 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x10b1>
    0x23501a7: ret
    */
    throw "TODO: reconstruct 0x23501a0";
}
// XP2 pending 0x23501b0
void c6::spy_operations::AdjustPlayerStealTechBoosts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23501b0: ret
    */
    throw "TODO: reconstruct 0x23501b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent
// XP2 pending 0x24323f0
c6::spy_operations::AdjustPlayerTargetCitySpyYieldPercent::~AdjustPlayerTargetCitySpyYieldPercent() {
    /* XP2 assembly
    0x24323f0: push   rbx
    0x24323f1: mov    rbx,rdi
    0x24323f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24323f9: mov    rdi,rbx
    0x24323fc: pop    rbx
    0x24323fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24323f0";
}
// XP2 pending 0x249d560
c6::spy_operations::AdjustPlayerTargetCitySpyYieldPercent::AdjustPlayerTargetCitySpyYieldPercent() {
    /* XP2 assembly
    0x249d560: push   rbx
    0x249d561: mov    rbx,rdi
    0x249d564: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249d569: mov    rax,QWORD PTR [rip+0x166d970]        # 3b0aee0 <vtable for GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent+0xcb4d8>
    0x249d570: add    rax,0x10
    0x249d574: mov    QWORD PTR [rbx],rax
    0x249d577: pop    rbx
    0x249d578: ret
    */
    throw "TODO: reconstruct 0x249d560";
}
// XP2 pending 0x2350990
const char * c6::spy_operations::AdjustPlayerTargetCitySpyYieldPercent::GetTypeName() {
    /* XP2 assembly
    0x2350990: lea    rax,[rip+0xac2218]        # 2e12baf <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x10ff>
    0x2350997: ret
    */
    throw "TODO: reconstruct 0x2350990";
}
// XP2 pending 0x23509a0
void c6::spy_operations::AdjustPlayerTargetCitySpyYieldPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23509a0: ret
    */
    throw "TODO: reconstruct 0x23509a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost
// XP2 pending 0x2438320
c6::spy_operations::AdjustSpyCounterspyAdjacentLevelBoost::~AdjustSpyCounterspyAdjacentLevelBoost() {
    /* XP2 assembly
    0x2438320: push   rbx
    0x2438321: mov    rbx,rdi
    0x2438324: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438329: mov    rdi,rbx
    0x243832c: pop    rbx
    0x243832d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438320";
}
// XP2 pending 0x260cd20
c6::spy_operations::AdjustSpyCounterspyAdjacentLevelBoost::AdjustSpyCounterspyAdjacentLevelBoost() {
    /* XP2 assembly
    0x260cd20: push   rbx
    0x260cd21: mov    rbx,rdi
    0x260cd24: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260cd29: mov    rax,QWORD PTR [rip+0x150b250]        # 3b17f80 <vtable for GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost+0xbb538>
    0x260cd30: add    rax,0x10
    0x260cd34: mov    QWORD PTR [rbx],rax
    0x260cd37: pop    rbx
    0x260cd38: ret
    */
    throw "TODO: reconstruct 0x260cd20";
}
// XP2 pending 0x23d6c20
const char * c6::spy_operations::AdjustSpyCounterspyAdjacentLevelBoost::GetTypeName() {
    /* XP2 assembly
    0x23d6c20: lea    rax,[rip+0xaccd99]        # 2ea39c0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe290>
    0x23d6c27: ret
    */
    throw "TODO: reconstruct 0x23d6c20";
}
// XP2 pending 0x23d6c30
void c6::spy_operations::AdjustSpyCounterspyAdjacentLevelBoost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d6c30: ret
    */
    throw "TODO: reconstruct 0x23d6c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustSpyCounterspyEntireCity
// XP2 pending 0x2438340
c6::spy_operations::AdjustSpyCounterspyEntireCity::~AdjustSpyCounterspyEntireCity() {
    /* XP2 assembly
    0x2438340: push   rbx
    0x2438341: mov    rbx,rdi
    0x2438344: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438349: mov    rdi,rbx
    0x243834c: pop    rbx
    0x243834d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438340";
}
// XP2 pending 0x260d280
c6::spy_operations::AdjustSpyCounterspyEntireCity::AdjustSpyCounterspyEntireCity() {
    /* XP2 assembly
    0x260d280: push   rbx
    0x260d281: mov    rbx,rdi
    0x260d284: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260d289: mov    rax,QWORD PTR [rip+0x14fe900]        # 3b0bb90 <vtable for GameEffects::Effects::AdjustSpyCounterspyEntireCity+0xaf0a8>
    0x260d290: add    rax,0x10
    0x260d294: mov    QWORD PTR [rbx],rax
    0x260d297: pop    rbx
    0x260d298: ret
    */
    throw "TODO: reconstruct 0x260d280";
}
// XP2 pending 0x23d6d20
const char * c6::spy_operations::AdjustSpyCounterspyEntireCity::GetTypeName() {
    /* XP2 assembly
    0x23d6d20: lea    rax,[rip+0xacccd0]        # 2ea39f7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe2c7>
    0x23d6d27: ret
    */
    throw "TODO: reconstruct 0x23d6d20";
}
// XP2 pending 0x23d6d30
void c6::spy_operations::AdjustSpyCounterspyEntireCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d6d30: ret
    */
    throw "TODO: reconstruct 0x23d6d30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustSpyEstablishTime
// XP2 pending 0x24329c0
c6::spy_operations::AdjustSpyEstablishTime::~AdjustSpyEstablishTime() {
    /* XP2 assembly
    0x24329c0: push   rbx
    0x24329c1: mov    rbx,rdi
    0x24329c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24329c9: mov    rdi,rbx
    0x24329cc: pop    rbx
    0x24329cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24329c0";
}
// XP2 pending 0x24abf40
c6::spy_operations::AdjustSpyEstablishTime::AdjustSpyEstablishTime() {
    /* XP2 assembly
    0x24abf40: push   rbx
    0x24abf41: mov    rbx,rdi
    0x24abf44: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24abf49: mov    rax,QWORD PTR [rip+0x16607c0]        # 3b0c710 <vtable for GameEffects::Effects::AdjustSpyEstablishTime+0xcb2e8>
    0x24abf50: add    rax,0x10
    0x24abf54: mov    QWORD PTR [rbx],rax
    0x24abf57: pop    rbx
    0x24abf58: ret
    */
    throw "TODO: reconstruct 0x24abf40";
}
// XP2 pending 0x2354250
const char * c6::spy_operations::AdjustSpyEstablishTime::GetTypeName() {
    /* XP2 assembly
    0x2354250: lea    rax,[rip+0xb4465a]        # 2e988b1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3181>
    0x2354257: ret
    */
    throw "TODO: reconstruct 0x2354250";
}
// XP2 pending 0x2354260
void c6::spy_operations::AdjustSpyEstablishTime::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2354260: ret
    */
    throw "TODO: reconstruct 0x2354260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustSpyOffensiveOperationTime
// XP2 pending 0x2436410
c6::spy_operations::AdjustSpyOffensiveOperationTime::~AdjustSpyOffensiveOperationTime() {
    /* XP2 assembly
    0x2436410: push   rbx
    0x2436411: mov    rbx,rdi
    0x2436414: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436419: mov    rdi,rbx
    0x243641c: pop    rbx
    0x243641d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436410";
}
// XP2 pending 0x2592210
c6::spy_operations::AdjustSpyOffensiveOperationTime::AdjustSpyOffensiveOperationTime() {
    /* XP2 assembly
    0x2592210: push   rbx
    0x2592211: mov    rbx,rdi
    0x2592214: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2592219: mov    rax,QWORD PTR [rip+0x157c4e0]        # 3b0e700 <vtable for GameEffects::Effects::AdjustSpyOffensiveOperationTime+0xbb068>
    0x2592220: add    rax,0x10
    0x2592224: mov    QWORD PTR [rbx],rax
    0x2592227: pop    rbx
    0x2592228: ret
    */
    throw "TODO: reconstruct 0x2592210";
}
// XP2 pending 0x23a8720
const char * c6::spy_operations::AdjustSpyOffensiveOperationTime::GetTypeName() {
    /* XP2 assembly
    0x23a8720: lea    rax,[rip+0xaf663d]        # 2e9ed64 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9634>
    0x23a8727: ret
    */
    throw "TODO: reconstruct 0x23a8720";
}
// XP2 pending 0x23a8730
void c6::spy_operations::AdjustSpyOffensiveOperationTime::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a8730: ret
    */
    throw "TODO: reconstruct 0x23a8730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustSpyOperationChance
// XP2 pending 0x24329e0
c6::spy_operations::AdjustSpyOperationChance::~AdjustSpyOperationChance() {
    /* XP2 assembly
    0x24329e0: push   rbx
    0x24329e1: mov    rbx,rdi
    0x24329e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24329e9: mov    rdi,rbx
    0x24329ec: pop    rbx
    0x24329ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24329e0";
}
// XP2 pending 0x24ac4a0
c6::spy_operations::AdjustSpyOperationChance::AdjustSpyOperationChance() {
    /* XP2 assembly
    0x24ac4a0: push   rbx
    0x24ac4a1: mov    rbx,rdi
    0x24ac4a4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24ac4a9: mov    rax,QWORD PTR [rip+0x1672b40]        # 3b1eff0 <vtable for GameEffects::Effects::AdjustSpyOperationChance+0xddb28>
    0x24ac4b0: add    rax,0x10
    0x24ac4b4: mov    QWORD PTR [rbx],rax
    0x24ac4b7: pop    rbx
    0x24ac4b8: ret
    */
    throw "TODO: reconstruct 0x24ac4a0";
}
// XP2 pending 0x2354350
const char * c6::spy_operations::AdjustSpyOperationChance::GetTypeName() {
    /* XP2 assembly
    0x2354350: lea    rax,[rip+0xb44580]        # 2e988d7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x31a7>
    0x2354357: ret
    */
    throw "TODO: reconstruct 0x2354350";
}
// XP2 pending 0x2354360
void c6::spy_operations::AdjustSpyOperationChance::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2354360: ret
    */
    throw "TODO: reconstruct 0x2354360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustSpyOperationTime
// XP2 pending 0x2432a00
c6::spy_operations::AdjustSpyOperationTime::~AdjustSpyOperationTime() {
    /* XP2 assembly
    0x2432a00: push   rbx
    0x2432a01: mov    rbx,rdi
    0x2432a04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432a09: mov    rdi,rbx
    0x2432a0c: pop    rbx
    0x2432a0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432a00";
}
// XP2 pending 0x24aca00
c6::spy_operations::AdjustSpyOperationTime::AdjustSpyOperationTime() {
    /* XP2 assembly
    0x24aca00: push   rbx
    0x24aca01: mov    rbx,rdi
    0x24aca04: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24aca09: mov    rax,QWORD PTR [rip+0x1668668]        # 3b15078 <vtable for GameEffects::Effects::AdjustSpyOperationTime+0xd3b10>
    0x24aca10: add    rax,0x10
    0x24aca14: mov    QWORD PTR [rbx],rax
    0x24aca17: pop    rbx
    0x24aca18: ret
    */
    throw "TODO: reconstruct 0x24aca00";
}
// XP2 pending 0x23544c0
const char * c6::spy_operations::AdjustSpyOperationTime::GetTypeName() {
    /* XP2 assembly
    0x23544c0: lea    rax,[rip+0xabee96]        # 2e1335d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x18ad>
    0x23544c7: ret
    */
    throw "TODO: reconstruct 0x23544c0";
}
// XP2 pending 0x23544d0
void c6::spy_operations::AdjustSpyOperationTime::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23544d0: ret
    */
    throw "TODO: reconstruct 0x23544d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantSpy
// XP2 pending 0x2434880
c6::spy_operations::GrantSpy::~GrantSpy() {
    /* XP2 assembly
    0x2434880: push   rbx
    0x2434881: mov    rbx,rdi
    0x2434884: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434889: mov    rdi,rbx
    0x243488c: pop    rbx
    0x243488d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434880";
}
// XP2 pending 0x24eef40
c6::spy_operations::GrantSpy::GrantSpy() {
    /* XP2 assembly
    0x24eef40: push   rbx
    0x24eef41: mov    rbx,rdi
    0x24eef44: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24eef49: mov    rax,QWORD PTR [rip+0x162b898]        # 3b1a7e8 <vtable for GameEffects::Effects::GrantSpy+0xd14e0>
    0x24eef50: add    rax,0x10
    0x24eef54: mov    QWORD PTR [rbx],rax
    0x24eef57: pop    rbx
    0x24eef58: ret
    */
    throw "TODO: reconstruct 0x24eef40";
}
// XP2 pending 0x236d170
const char * c6::spy_operations::GrantSpy::GetTypeName() {
    /* XP2 assembly
    0x236d170: lea    rax,[rip+0xaa6968]        # 2e13adf <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x202f>
    0x236d177: ret
    */
    throw "TODO: reconstruct 0x236d170";
}
// XP2 pending 0x236d180
void c6::spy_operations::GrantSpy::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236d180: push   rax
    0x236d181: lea    rsi,[rip+0xb2ba2e]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x236d188: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236d18d: lea    rsi,[rip+0xc13358]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x236d194: mov    rdi,rax
    0x236d197: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236d19c: mov    rdi,rax
    0x236d19f: pop    rax
    0x236d1a0: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x236d180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::KillEmergencyTargetSpyInCity
// XP2 pending 0x2436dc0
c6::spy_operations::KillEmergencyTargetSpyInCity::~KillEmergencyTargetSpyInCity() {
    /* XP2 assembly
    0x2436dc0: push   rbx
    0x2436dc1: mov    rbx,rdi
    0x2436dc4: mov    rax,QWORD PTR [rip+0x16e508d]        # 3b1be58 <vtable for GameEffects::Effects::KillEmergencyTargetSpyInCity+0xc6920>
    0x2436dcb: add    rax,0x10
    0x2436dcf: mov    QWORD PTR [rbx],rax
    0x2436dd2: lea    rdi,[rbx+0x8]
    0x2436dd6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2436ddb: mov    rdi,rbx
    0x2436dde: pop    rbx
    0x2436ddf: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2436dc0";
}
// XP2 pending 0x2436df0
c6::spy_operations::KillEmergencyTargetSpyInCity::~KillEmergencyTargetSpyInCity() {
    /* XP2 assembly
    0x2436df0: push   rbx
    0x2436df1: mov    rbx,rdi
    0x2436df4: call   1f52c90 <GameEffects::Effects::KillEmergencyTargetSpyInCity::~KillEmergencyTargetSpyInCity()@plt>
    0x2436df9: mov    rdi,rbx
    0x2436dfc: pop    rbx
    0x2436dfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436df0";
}
// XP2 pending 0x25a1f70
c6::spy_operations::KillEmergencyTargetSpyInCity::KillEmergencyTargetSpyInCity() {
    /* XP2 assembly
    0x25a1f70: push   rbx
    0x25a1f71: mov    rbx,rdi
    0x25a1f74: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25a1f79: mov    rax,QWORD PTR [rip+0x1579ed8]        # 3b1be58 <vtable for GameEffects::Effects::KillEmergencyTargetSpyInCity+0xc6920>
    0x25a1f80: add    rax,0x10
    0x25a1f84: mov    QWORD PTR [rbx],rax
    0x25a1f87: xorps  xmm0,xmm0
    0x25a1f8a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x25a1f8e: pop    rbx
    0x25a1f8f: ret
    */
    throw "TODO: reconstruct 0x25a1f70";
}
// XP2 pending 0x23aea40
const char * c6::spy_operations::KillEmergencyTargetSpyInCity::GetTypeName() {
    /* XP2 assembly
    0x23aea40: lea    rax,[rip+0xaf0af2]        # 2e9f539 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9e09>
    0x23aea47: ret
    */
    throw "TODO: reconstruct 0x23aea40";
}
// XP2 pending 0x23aea50
void c6::spy_operations::KillEmergencyTargetSpyInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aea50: ret
    */
    throw "TODO: reconstruct 0x23aea50";
}
#endif // XP2 scaffold
