#include "GameCore/Definition/District.hpp"
#include "GameCore/Unit/Operations/SpyZombify.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Unit/Espionage.hpp"

#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameEffects/Collections/Diplomatic.hpp"
#include "GameCore/Game/RandomEvents/Damage.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/District/Pillage.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Activation.hpp"

#include <algorithm>
#include <stdexcept>

namespace GameCore::Player {

// Linux XP2 RVA 0x2af5120
MissionHistoryRecord::MissionHistoryRecord()
    : name(-1), operation(-1), city(0), target(-1), plot(-1), turn(-1), result(-1),
      escape_result(-1), level(1), extra(-1) {}

// Linux XP2 RVA 0x27cf250
const std::vector<MissionHistoryRecord>& Espionage::GetMissionHistories() const {
    return history;
}

// Linux XP2 RVA 0x2af39e0
void Espionage::AddSpyMission(const Simulation::SpyOperations::Types& types, std::int32_t turn,
        std::int32_t name, std::uint32_t operation, Simulation::WorkerCityID city, std::int32_t plot,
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
void Espionage::UpdateWithEscapeResult(std::int32_t name, std::int32_t operation,
        Simulation::WorkerCityID city, std::int32_t result, std::int32_t level) {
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
std::int32_t Espionage::GetCounterSpyYieldAwardPerLevel(std::int32_t yield) const {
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
std::int32_t Espionage::GetExtraStealTechBoosts() const { return extra_boosts; }

} // namespace GameCore::Player

namespace Simulation::SpyOperations {

// Linux XP2 RVA 0x2be6270
EspionageRules* EspionageRules::Get(const GameCore::Rules::Manager& rules) {
    return dynamic_cast<EspionageRules*>(rules.GetRules(GameCore::Utilities::MakeHash("ESPIONAGE")));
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

Id Types::GetIndex(Hash value) const {
    return GetTypeIndex(value);
}

// Linux XP2 RVA 0x20b3e00
Id Types::GetTurns(Hash index) const {
    if (index < turns.size()) return turns[index];
    const auto* row = definitions.At(index);
    if (!row) throw std::out_of_range("invalid spy operation index");
    return row->turns;
}

} // namespace Simulation::SpyOperations

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c15f80
Espionage::Espionage(Simulation::SpyUnit& owner, const Simulation::SpyOperations::Types& rows)
    : spy(owner), types(rows), destination(Simulation::PlotCoord::Default()) {}

// Linux XP2 RVA 0x2c16000
void Espionage::Initialize() {
    // The parent is bound at construction.
    Reset();
}

// Linux XP2 RVA 0x2c16040
void Espionage::Reset() {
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
void Espionage::AddEspionageBonus(Simulation::SpyOperations::Hash value, bool offensive, Simulation::SpyOperations::Id amount) {
    const auto operation = types.GetIndex(value);
    for (auto& row : bonuses) {
        if (row.operation != operation || row.offensive != offensive) continue;
        row.amount = Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(row.amount) + amount);
        return;
    }
    bonuses.push_back({operation, offensive, amount});
}

// Linux XP2 RVA 0x2c16140
void Espionage::RemoveEspionageBonus(Simulation::SpyOperations::Hash value, bool offensive, Simulation::SpyOperations::Id amount) {
    const auto operation = types.GetIndex(value);
    auto old = std::move(bonuses);
    bonuses.clear();
    for (auto row : old) {
        if (row.operation == operation && row.offensive == offensive) {
            row.amount = Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(row.amount) - amount);
            if (!row.amount) continue;
        }
        bonuses.push_back(row);
    }
}

// Linux XP2 RVA 0x2421040
void Espionage::ChangeEscapeBoost(Simulation::SpyOperations::Id delta) { escape_boost = Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(escape_boost) + delta); }

// Linux XP2 RVA 0x2bea410
Simulation::SpyOperations::Id Espionage::GetEscapeBoost() const { return escape_boost; }

// Linux XP2 RVA 0x242b1f0
void Espionage::ChangeBoostAllSpies(Simulation::SpyOperations::Id delta) { boost_all = Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(boost_all) + delta); }

// Linux XP2 RVA 0x2af4a30
Simulation::SpyOperations::Id Espionage::GetBoostAllSpies() const { return boost_all; }

// Linux XP2 RVA 0x242b200
void Espionage::ChangeNerfAllEnemySpies(Simulation::SpyOperations::Id delta) { nerf_all_enemies = Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(nerf_all_enemies) + delta); }

// Linux XP2 RVA 0x2af4a40
Simulation::SpyOperations::Id Espionage::GetNerfAllEnemySpies() const { return nerf_all_enemies; }

// Linux XP2 RVA 0x2c160b0
void Espionage::SetOperation(Simulation::SpyOperations::Hash value) {
    spy.experience.unit.operations.espionage_operation = types.GetIndex(value);
}

// Linux XP2 RVA 0x2c162c0
void Espionage::AddEspionageTimeReduction(Simulation::SpyOperations::Hash value, Simulation::SpyOperations::Id amount) {
    const auto operation = types.GetIndex(value);
    auto it = std::ranges::find(reductions, operation, &Simulation::SpyOperations::Reduction::operation);
    if (it == reductions.end()) reductions.push_back({operation, amount});
    else it->amount = Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(it->amount) + amount);
}

// Linux XP2 RVA 0x2c16340
void Espionage::RemoveEspionageTimeReduction(Simulation::SpyOperations::Hash value, Simulation::SpyOperations::Id amount) {
    const auto operation = types.GetIndex(value);
    auto old = std::move(reductions);
    reductions.clear();
    for (auto row : old) {
        if (row.operation == operation) {
            row.amount = Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(row.amount) - amount);
            if (!row.amount) continue;
        }
        reductions.push_back(row);
    }
}

// Linux XP2 RVA 0x2c16420
Simulation::SpyOperations::Id Espionage::GetEspionageTimeReduction(Simulation::SpyOperations::Hash value) const {
    const auto operation = types.GetIndex(value);
    // The equality branch at 0x2c16475 advances the iterator.
    for (auto row : reductions) if (row.operation != operation) return row.amount;
    return 0;
}

// Linux XP2 RVA 0x2bea320
void Espionage::SetOperationEndTurn(Simulation::SpyOperations::Id value) { end_turn = value; }

// Linux XP2 RVA 0x27048f0
Simulation::SpyOperations::Id Espionage::GetOperationEndTurn() const { return end_turn; }

// Linux XP2 RVA 0x2bea330
void Espionage::SetOperationEndDestination(Simulation::PlotCoord value) { destination = value; }

// Linux XP2 RVA 0x27048d0
Simulation::PlotCoord Espionage::GetOperationEndDestination() const { return destination; }

// Linux XP2 RVA 0x2bea2a0
void Espionage::SetIsEscaping(bool value) { escaping = value; }

// Linux XP2 RVA 0x2704940
bool Espionage::IsEscapingSpy() const { return escaping; }

// Linux XP2 RVA 0x2b59760
void Espionage::SetEscapeRoute(Simulation::SpyOperations::Id value) { escape_route = value; }

// Linux XP2 RVA 0x2bea2b0
Simulation::SpyOperations::Id Espionage::GetEscapeRoute() const { return escape_route; }

// Linux XP2 RVA 0x2bea2f0
void Espionage::ChangeSiphonedGold(Simulation::SpyOperations::Id amount) { gold = Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(gold) + amount); }

// Linux XP2 RVA 0x2bea2c0
Simulation::SpyOperations::Id Espionage::GetSiphonedGold() const { return gold; }

// Linux XP2 RVA 0x2bea300
void Espionage::SetStolenBoost(Simulation::SpyOperations::Id value) { stolen_boost = value; }

// Linux XP2 RVA 0x2bea2d0
Simulation::SpyOperations::Id Espionage::GetStolenBoost() const { return stolen_boost; }

// Linux XP2 RVA 0x2bea310
void Espionage::SetStolenGreatWork(Simulation::SpyOperations::Id value) { great_work = value; }

// Linux XP2 RVA 0x2bea2e0
Simulation::SpyOperations::Id Espionage::GetStolenGreatWork() const { return great_work; }

} // namespace GameCore::Unit

namespace Simulation::SpyOperations {

namespace {
using TeleportOperations::GetOperation;
using TeleportOperations::IsSpy;

auto& grants(const GameCore::Rules::Espionage::Shared::Instance& world) { return world.placement.terrain.builder.game.grants; }
const auto& plots(const GameCore::Rules::Espionage::Shared::Instance& world) { return world.placement.terrain.builder.yields; }

const PlotYield::Plot* tile(const GameCore::Rules::Espionage::Shared::Instance& world, PlotCoord p) {
    const auto& rules = plots(world);
    const auto* plot = rules.map.GetPlot(p);
    return plot ? &rules.plots.at(plot->index) : nullptr;
}

Id plot_owner(const GameCore::Rules::Espionage::Shared::Instance& world, const GameCore::Unit::Operations::Manager& actor) {
    const auto* plot = tile(world, actor.operations.location);
    if (!plot) throw std::invalid_argument("mission requires a deployed spy");
    return plot->owner;
}

const GameCore::City::Instance* owning_city(const GameCore::Rules::Espionage::Shared::Instance& world, const PlotYield::Plot* plot) {
    if (!plot) return nullptr;
    const auto id = TeleportOperations::GetOwningCity(*plot);
    return world.placement.GetCity(id.owner, id.id);
}

const GameCore::Unit::Instance* listening(const GameCore::Rules::Espionage::Shared::Instance& world, Id player, Id other, bool level) {
    const auto& state = grants(world);
    for (const auto& [id, unit] : state.players.at(player).units) {
        const auto& queue = unit.operations;
        if (queue.IsDelayedDeath() || (level && unit.type == -1) ||
            !IsSpy(state.types.at(unit.type)) || (level && !queue.location.IsValid())) continue;
        const auto* plot = tile(world, queue.location);
        if (!plot || plot->owner != other || !queue.HasPendingOperations()) continue;
        if (queue.queue.front().runtime_id == GameCore::Unit::Operations::SpyListeningPost::GetOperationType(world.registry))
            return &unit;
    }
    return nullptr;
}

void visibility(GameCore::Rules::Espionage::Shared::Instance& world, const GameCore::Unit::Operations::Manager& actor, Id target) {
    world.contacts.relations.player(actor.context.owner).RecheckVisibilityOn(target, world.contacts);
}

void notify(GameCore::Rules::Espionage::Shared::Instance& world, const GameCore::Unit::Operations::Manager& actor, Hash type, bool by_location) {
    const auto& context = actor.context;
    const auto& player = world.players.at(context.owner);
    if (!player.notify) return;
    GameCore::Reporting::Notification::Instance note{.type = type};
    if (by_location) note.location = actor.operations.location;
    else note.target = {static_cast<std::int16_t>(context.owner), 1, context.unit_id};
    player.notify(context.owner, note);
}
} // namespace

} // namespace Simulation::SpyOperations

namespace GameCore::Rules::Espionage::Shared {

void Instance::BindVisibility() const {
    contacts.spying_level = [this](Simulation::SpyOperations::Id owner, Simulation::SpyOperations::Id target) { return GetSpyingOnLevel(owner, target); };
}

GameCore::Unit::Espionage& Instance::unit(const GameCore::Unit::Operations::Manager& actor) {
    auto& state = units.at(actor.context.owner).at(actor.context.unit_id);
    if (&state.spy.experience.unit.operations != &actor.operations)
        throw std::invalid_argument("spy and manager must share the operation queue");
    return state;
}

} // namespace GameCore::Rules::Espionage::Shared

namespace Simulation::SpyOperations {

void BindTurnStart(UnitStart& start) {
    start.other_handler = [previous = std::move(start.other_handler)](UnitStartActor& actor, Hash hash) {
        auto& manager = actor.operations;
        const auto index = manager.operations.queue.front().runtime_id;
        const auto* handler = dynamic_cast<const GameCore::Unit::Operations::SpyBaseHandler*>(manager.context.handlers.at(index));
        if (handler) return handler->TurnStartCheck(&manager);
        if (previous) return previous(actor, hash);
        throw std::invalid_argument("unsupported turn start handler");
    };
}

} // namespace Simulation::SpyOperations

namespace GameCore::Rules::Espionage::Shared {

// Linux XP2 RVA 0x2af1f90
Simulation::SpyOperations::Id Instance::GetSpyingOnLevel(Simulation::SpyOperations::Id player, Simulation::SpyOperations::Id target) const {
    const auto* spy = Simulation::SpyOperations::listening(*this, player, target, true);
    return spy ? units.at(player).at(spy->id).spy.experience.GetLevel() : 0;
}

// Linux XP2 RVA 0x2af2440
Simulation::SpyOperations::Id Instance::GetSpyNameIndex(Simulation::SpyOperations::Id player, Simulation::SpyOperations::Id target) const {
    const auto* spy = Simulation::SpyOperations::listening(*this, player, target, false);
    return spy ? spy->citizen_name : -1;
}

// Linux XP2 RVA 0x2be9ff0
bool Instance::DoesPlayerHaveMissionUnderwayAt(Simulation::SpyOperations::Id player, Simulation::SpyOperations::Id operation, Simulation::PlotCoord where) const {
    const auto& state = Simulation::SpyOperations::grants(*this);
    for (const auto& [id, spy] : state.players.at(player).units) {
        const auto& queue = spy.operations;
        if (queue.IsDelayedDeath() || !Simulation::TeleportOperations::IsSpy(state.types.at(spy.type))) continue;
        const auto* plot = Simulation::SpyOperations::plots(*this).map.GetPlot(queue.location);
        if (plot && plot->location == where && Simulation::TeleportOperations::GetOperation(spy.GetEspionage()) == operation) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2be7bd0
bool Instance::IsCityCenterContaminated(const GameCore::City::Instance* city) const {
    if (!city) return false;
    const auto& rows = Simulation::SpyOperations::plots(*this).defs.districts;
    const auto it = std::ranges::find(rows, Simulation::PlotYield::city_center, &Simulation::PlotYield::District::hash);
    if (it == rows.end()) return false;
    const auto* districts = city->queue.effects.districts;
    if (!districts) throw std::invalid_argument("missing city district manager");
    return districts->IsContaminated(Simulation::SpyOperations::Id(it - rows.begin()));
}

// Linux XP2 RVA 0x2be6760
Simulation::SpyOperations::Id Instance::GetTimeToComplete(Simulation::SpyOperations::Hash value, const GameCore::Unit::Operations::Manager& actor) const {
    const auto* def = types.definitions.Find(value);
    if (!def) return 0;
    auto turns = types.GetTurns(def->GetCollectionIndex());
    const auto owner = actor.context.owner;
    auto reduction = units.at(owner).at(actor.context.unit_id).GetEspionageTimeReduction(value);
    const auto& state = Simulation::SpyOperations::grants(*this);
    const auto target = Simulation::SpyOperations::plot_owner(*this, actor);
    if (state.players.at(owner).culture.IsDominantOver(target))
        reduction = Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(reduction) + dominance_reduction);
    if (reduction > 0) turns = Simulation::SpyOperations::Id((100u - reduction) * Simulation::SpyOperations::Hash(turns)) / 100;
    return Simulation::AdjustWholeForGameSpeed(state.economic, turns);
}

// Linux XP2 RVA 0x2be75c0
void Instance::JumpToCityCenter(GameCore::Unit::Operations::Manager& actor, Simulation::SpyOperations::Hash operation) {
    const auto* plot = Simulation::SpyOperations::tile(*this, actor.operations.location);
    if (!plot) return;
    if (const auto* city = Simulation::SpyOperations::owning_city(*this, plot))
        placement.SetUnit(actor, city->identity.location, 0, 0);
    else if (kill) kill(operation, actor);
    else KillSpy(operation, actor, nullptr);
}

// Linux XP2 RVA 0x2be7f20
void Instance::ResetSpyData(GameCore::Unit::Operations::Manager& actor) {
    auto& state = unit(actor);
    state.ChangeSiphonedGold(Simulation::SpyOperations::Id(0u - state.GetSiphonedGold()));
    state.SetStolenBoost(-1);
    state.SetStolenGreatWork(-1);
    state.SetOperation(UINT32_MAX);
    state.SetOperationEndTurn(0);
    state.SetOperationEndDestination({-9999, -9999});
    state.SetIsEscaping(false);
    state.SetEscapeRoute(-1);
}

void Instance::BindAllianceDisplacement() {
    contacts.relations.effects.displace_spies = [this](Simulation::WorkerCityID city, Simulation::SpyOperations::Id visitor) {
        const auto& source = contacts.relations.sources.at(city.owner);
        DisplaceSpiesOnAlliance(&source.cities->cities.at(city.id), visitor);
    };
}

// Linux XP2 RVA 0x2be9b90
void Instance::DisplaceSpiesOnAlliance(const GameCore::City::Instance* city, Simulation::SpyOperations::Id player) {
    if (city && player != -1)
        DisplacePlayerSpiesFromCity(city, player, Simulation::SpyOperations::DisplacementReason::alliance);
}

// Linux XP2 RVA 0x2be9bb0
void Instance::DisplacePlayerSpiesFromCity(const GameCore::City::Instance* city, Simulation::SpyOperations::Id player,
                                        Simulation::SpyOperations::DisplacementReason /*only selects localized text*/) {
    if (!city || player == -1) return;
    auto& roster = Simulation::SpyOperations::grants(*this);
    for (auto& [id, spy] : roster.players.at(player).units) {
        if (spy.operations.IsDelayedDeath() || Simulation::SpyOperations::Hash(spy.type) >= roster.types.size() ||
            !Simulation::TeleportOperations::IsSpy(roster.types[spy.type])) continue;
        const auto* plot = Simulation::SpyOperations::tile(*this, spy.operations.location);
        if (!plot || Simulation::TeleportOperations::GetOwningCity(*plot) != city->GetComponentID()) continue;

        auto& actor = manager(player, id);
        actor.Clear();
        actor.SetActivityType(Simulation::SkipTurn::awake);
        ResetSpyData(actor);
        auto& owner = players.at(player);
        if (const auto home = owner.capital()) {
            placement.SetUnit(actor, *home, 0, 0);
            Simulation::SpyOperations::notify(*this, actor, 0xb89fc9cc, true);
        } else {
            owner.destroy(unit(actor).spy, true, -1);
        }
    }
}

// Linux XP2 RVA 0x2be9f80
void Instance::DisplaceSpiesOnCityCapture(const GameCore::City::Instance* city) {
    for (const Simulation::SpyOperations::Id player : Simulation::SpyOperations::grants(*this).game.GetAliveMajorIDs())
        DisplacePlayerSpiesFromCity(city, player, Simulation::SpyOperations::DisplacementReason::city_captured);
}

// Linux XP2 RVA 0x2be9fe0
void Instance::DisplaceSpiesOnCityDestroy(const GameCore::City::Instance* city) {
    DisplaceSpiesOnCityCapture(city);
}

// Linux XP2 RVA 0x2be7c90
void Instance::AbortMission(Simulation::SpyOperations::Hash /*operation*/, GameCore::Unit::Operations::Manager& actor) {
    if (!Simulation::SpyOperations::tile(*this, actor.operations.location)) return;
    JumpToCityCenter(actor, UINT32_MAX);
    actor.SetActivityType(Simulation::SkipTurn::awake);
    ResetSpyData(actor);
    actor.Send({Simulation::SkipTurn::EventType(0xfa75d2aa)});
    actor.Send({Simulation::SkipTurn::EventType(0x3b38bbc1), 0xeed2453f});
    Simulation::SpyOperations::notify(*this, actor, GameCore::Player::Espionage::mission_aborted, false);
}

} // namespace GameCore::Rules::Espionage::Shared

namespace Simulation::SpyOperations {

// Linux XP2 RVA 0x2bea220
void PopFront(std::vector<GameCore::Unit::Operations::Node>& queue) {
    GameCore::Utilities::Queue<GameCore::Unit::Operations::Node>::PopFront(queue);
}

} // namespace Simulation::SpyOperations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dadb00
SpyBaseHandler::SpyBaseHandler(GameCore::Rules::Espionage::Shared::Instance& state, Simulation::SpyOperations::Hash value) : BaseHandler(value), world(state) {}

bool SpyBaseHandler::CanStart(const Manager* actor, const Simulation::SkipTurn::Operation& request,
        std::optional<Simulation::PlotCoord> plot, bool visible) const {
    if (!actor) return hash == SpyGainSources::GetOperationHash() || hash == SpyListeningPost::GetOperationHash();
    return CanStart(*actor, request, plot, visible);
}

} // namespace GameCore::Unit::Operations

namespace Simulation::SpyOperations {

namespace {
const PlotYield::Plot* eligible_plot(const GameCore::Rules::Espionage::Shared::Instance& world, const GameCore::Unit::Operations::Manager& actor,
                                      std::optional<PlotCoord> target) {
    const auto& types = grants(world).types;
    const auto type = Hash(actor.unit.type);
    if (type < types.size() && !IsSpy(types[type])) return nullptr;
    if (!actor.operations.location.IsValid() || !target || !target->IsValid()) return nullptr;
    const auto* plot = tile(world, *target);
    return plot && TeleportOperations::IsCity(*plot, plots(world).defs) ? plot : nullptr;
}

bool allied(const GameCore::Rules::Espionage::Shared::Instance& world, Id player, Id other) {
    const auto& relations = world.contacts.relations;
    return relations.player(player).HasAllied(other, relations);
}

bool has_sources(const GameCore::Rules::Espionage::Shared::Instance& world, const GameCore::Unit::Operations::Manager& actor, const GameCore::City::Instance* city) {
    const auto& player = world.players.at(actor.context.owner);
    return player.GetSourceTurnsRemaining(city ? &city->key : nullptr, actor.context.turn) > 0;
}

void begin_mission(GameCore::Rules::Espionage::Shared::Instance& world, Hash hash, GameCore::Unit::Operations::Manager& actor, ops::StartData& start) {
    const auto turns = world.GetTimeToComplete(hash, actor);
    auto& state = world.unit(actor);
    state.SetOperation(hash);
    state.SetOperationEndTurn(Id(Hash(actor.context.turn) + turns));
    visibility(world, actor, plot_owner(world, actor));
    start.action = true;
    actor.Send({ops::EventType::started, hash});
}

void finish_moves(GameCore::Unit::Operations::Manager& actor) {
    if (!actor.moves) throw std::invalid_argument("spy mission requires movement services");
    actor.moves->player.FinishUnitMoves(actor.context.unit_id, actor.moves->reports);
}

void end_mission(GameCore::Unit::Espionage& state) {
    state.SetOperation(UINT32_MAX);
    state.SetOperationEndTurn(0);
}
} // namespace

} // namespace Simulation::SpyOperations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2daf710
bool SpyGainSources::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2daf740
std::unique_ptr<SpyGainSources> SpyGainSources::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpyGainSources>(world);
}

// Linux XP2 RVA 0x2daf7b0
Simulation::SpyOperations::Id SpyGainSources::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2daf7e0
SpyGainSources::SpyGainSources(GameCore::Rules::Espionage::Shared::Instance& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x2db0090
Simulation::SpyOperations::Hash SpyGainSources::GetOperationHash() { return 0xed72b77d; }

// Linux XP2 RVA 0x2db1380
bool SpyListeningPost::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2db13b0
std::unique_ptr<SpyListeningPost> SpyListeningPost::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpyListeningPost>(world);
}

// Linux XP2 RVA 0x2db1420
Simulation::SpyOperations::Id SpyListeningPost::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db1450
SpyListeningPost::SpyListeningPost(GameCore::Rules::Espionage::Shared::Instance& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x2db1c10
Simulation::SpyOperations::Hash SpyListeningPost::GetOperationHash() { return 0xc70c4768; }

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbde90
bool SpyGainSources::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dbdec0
std::unique_ptr<SpyGainSources> SpyGainSources::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpyGainSources>(world);
}

// Linux XP2 RVA 0x2dbdf30
Simulation::SpyOperations::Id SpyGainSources::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbdf60
SpyGainSources::SpyGainSources(GameCore::Rules::Espionage::Shared::Instance& state) : GameCore::Unit::Operations::SpyGainSources(state) {}

// Linux XP2 RVA 0x2dbe160
Simulation::SpyOperations::Hash SpyGainSources::GetOperationHash() { return 0xed72b77d; }

// Linux XP2 RVA 0x2dbe600
bool SpyListeningPost::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dbe630
std::unique_ptr<SpyListeningPost> SpyListeningPost::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpyListeningPost>(world);
}

// Linux XP2 RVA 0x2dbe6a0
Simulation::SpyOperations::Id SpyListeningPost::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbe6d0
SpyListeningPost::SpyListeningPost(GameCore::Rules::Espionage::Shared::Instance& state) : GameCore::Unit::Operations::SpyListeningPost(state) {}

// Linux XP2 RVA 0x2dbe8a0
Simulation::SpyOperations::Hash SpyListeningPost::GetOperationHash() { return 0xc70c4768; }

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2daf810
bool SpyGainSources::CanStart(const Manager& actor, const Simulation::SkipTurn::Operation&,
        std::optional<Simulation::PlotCoord> target, bool) const {
    const auto* plot = Simulation::SpyOperations::eligible_plot(world, actor, target);
    const auto owner = actor.context.owner;
    if (!plot || plot->owner == owner || Simulation::SpyOperations::allied(world, plot->owner, owner)) return false;
    const auto* city = Simulation::SpyOperations::owning_city(world, plot);
    return !Simulation::SpyOperations::has_sources(world, actor, city) && !world.IsCityCenterContaminated(city);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbdf90
bool SpyGainSources::CanStart(const GameCore::Unit::Operations::Manager& actor, const Simulation::SkipTurn::Operation&,
        std::optional<Simulation::PlotCoord> target, bool) const {
    const auto* plot = Simulation::SpyOperations::eligible_plot(world, actor, target);
    const auto owner = actor.context.owner;
    if (!plot || Simulation::TeleportOperations::GetOperation(actor.operations) != -1 || plot->owner == owner ||
        Simulation::SpyOperations::allied(world, plot->owner, owner) ||
        world.contacts.game.config.slots.at(plot->owner).level == Simulation::Contact::minor) return false;
    const auto* city = Simulation::SpyOperations::owning_city(world, plot);
    if (!city || Simulation::SpyOperations::has_sources(world, actor, city) || world.IsCityCenterContaminated(city)) return false;
    return !world.DoesPlayerHaveMissionUnderwayAt(owner, GetOperationType(world.registry),
                                                   city->identity.location);
}

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2daf960
void SpyGainSources::Start(Manager& actor, const Node&, Simulation::SkipTurn::StartData& data) const {
    Simulation::SpyOperations::begin_mission(world, GetHash(), actor, data);
}

// Linux XP2 RVA 0x2dafa50
bool SpyGainSources::Update(Manager& actor, const Node&, Simulation::SkipTurn::ProcessingData& data) const {
    Simulation::SpyOperations::finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2dafa70
bool SpyGainSources::CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2dafa80
bool SpyGainSources::TurnStartCheck(Manager* actor) const {
    if (!actor) return false;
    const auto* city = Simulation::SpyOperations::owning_city(world, Simulation::SpyOperations::tile(world, actor->operations.location));
    if (!city) return false;
    if (Simulation::SpyOperations::allied(world, actor->context.owner, city->key.owner)) {
        world.AbortMission(GetHash(), *actor);
        return true;
    }
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2dafb60
Simulation::SpyOperations::Id SpyGainSources::GetTimeToComplete(const Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2dafd50
void SpyGainSources::ResolveOperation(Manager& actor) const {
    const auto* city = Simulation::SpyOperations::owning_city(world, Simulation::SpyOperations::tile(world, actor.operations.location));
    const auto* def = world.types.definitions.Find(GetHash());
    actor.SetActivityType(Simulation::SkipTurn::awake);
    if (city && def) {
        auto& player = world.players.at(actor.context.owner);
        player.AddCityWithSources(city->key, actor.context.turn, world.types.GetTurns(def->index),
                                  world.duration_multiplier, Simulation::SpyOperations::grants(world).economic);
        Simulation::SpyOperations::notify(world, actor, 0xb0314391, true);
    }
    Simulation::SpyOperations::end_mission(world.unit(actor));
}

// Linux XP2 RVA 0x2db0020
bool SpyGainSources::Deactivate(Manager& actor, const Node& node) const {
    world.JumpToCityCenter(actor, GetHash());
    actor.SetActivityType(Simulation::SkipTurn::awake);
    world.ResetSpyData(actor);
    return BaseHandler::Deactivate(actor, node);
}

// Linux XP2 RVA 0x2db1480
bool SpyListeningPost::CanStart(const Manager& actor, const Simulation::SkipTurn::Operation&,
        std::optional<Simulation::PlotCoord> target, bool) const {
    const auto* plot = Simulation::SpyOperations::eligible_plot(world, actor, target);
    const auto owner = actor.context.owner;
    if (!plot || plot->owner == owner || Simulation::SpyOperations::allied(world, plot->owner, owner)) return false;
    return !world.IsCityCenterContaminated(world.placement.GetCityAt(*target));
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbe700
bool SpyListeningPost::CanStart(const GameCore::Unit::Operations::Manager& actor, const Simulation::SkipTurn::Operation&,
        std::optional<Simulation::PlotCoord> target, bool) const {
    const auto* plot = Simulation::SpyOperations::eligible_plot(world, actor, target);
    const auto owner = actor.context.owner;
    if (!plot || Simulation::TeleportOperations::GetOperation(actor.operations) != -1 || plot->owner == owner ||
        world.contacts.game.config.slots.at(plot->owner).level == Simulation::Contact::minor ||
        Simulation::SpyOperations::allied(world, plot->owner, owner)) return false;
    const auto* city = world.placement.GetCityAt(*target);
    if (!city || world.IsCityCenterContaminated(city)) return false;
    return !world.DoesPlayerHaveMissionUnderwayAt(owner, GetOperationType(world.registry),
                                                   city->identity.location);
}

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db1590
void SpyListeningPost::Start(Manager& actor, const Node&, Simulation::SkipTurn::StartData& data) const {
    Simulation::SpyOperations::begin_mission(world, GetHash(), actor, data);
}

// Linux XP2 RVA 0x2db1680
bool SpyListeningPost::Update(Manager& actor, const Node&, Simulation::SkipTurn::ProcessingData& data) const {
    Simulation::SpyOperations::finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2db16a0
bool SpyListeningPost::CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2db16b0
bool SpyListeningPost::TurnStartCheck(Manager* actor) const {
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2db1700
void SpyListeningPost::ResolveOperation(Manager& actor) const {
    const auto* city = Simulation::SpyOperations::owning_city(world, Simulation::SpyOperations::tile(world, actor.operations.location));
    if (!city) {
        actor.SetActivityType(Simulation::SkipTurn::awake);
        Simulation::SpyOperations::end_mission(world.unit(actor));
        return;
    }
    const auto index = Simulation::SpyOperations::plots(world).map.GetPlotIndex(city->identity.location);
    Simulation::SpyOperations::notify(world, actor, 0xb391ca56, false);
    Simulation::SpyOperations::end_mission(world.unit(actor));
    Simulation::SpyOperations::PopFront(actor.GetQueue());
    world.ResetSpyData(actor);
    actor.SetActivityType(Simulation::SkipTurn::awake);
    Simulation::SpyOperations::visibility(world, actor, Simulation::SpyOperations::plot_owner(world, actor));
    const auto& xp = world.unit(actor).spy.experience;
    world.players.at(actor.context.owner).AddSpyMission(world.types, actor.context.turn,
        xp.unit.citizen_name, GetHash(), city->key, index, 5, xp.GetLevel(), -1);
}

// Linux XP2 RVA 0x2db1a60
Simulation::SpyOperations::Id SpyListeningPost::GetTimeToComplete(const Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2db1b10
bool SpyListeningPost::Deactivate(Manager& actor, const Node& node) const {
    const auto saved = node;
    world.JumpToCityCenter(actor, UINT32_MAX);
    actor.SetActivityType(Simulation::SkipTurn::awake);
    world.ResetSpyData(actor);
    Simulation::SpyOperations::PopFront(actor.GetQueue());
    const auto* plot = Simulation::SpyOperations::tile(world, actor.operations.location);
    const auto& players = Simulation::SpyOperations::plots(world).players;
    if (plot && players.IsValid(actor.context.owner) && players.IsValid(plot->owner))
        Simulation::SpyOperations::visibility(world, actor, plot->owner);
    return BaseHandler::Deactivate(actor, saved);
}

// Linux XP2 RVA 0x2db24b0
bool SpySabotageProduction::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2db24e0
std::unique_ptr<SpySabotageProduction> SpySabotageProduction::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpySabotageProduction>(world);
}

// Linux XP2 RVA 0x2db2550
Simulation::SpyOperations::Id SpySabotageProduction::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db2580
SpySabotageProduction::SpySabotageProduction(GameCore::Rules::Espionage::Shared::Instance& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x20b3de0
Simulation::SpyOperations::Hash SpySabotageProduction::GetOperationHash() { return 0x09c1ecc1; }

// Linux XP2 RVA 0x2dae5e0
bool SpyDisruptRocketry::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dae610
std::unique_ptr<SpyDisruptRocketry> SpyDisruptRocketry::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpyDisruptRocketry>(world);
}

// Linux XP2 RVA 0x2dae680
Simulation::SpyOperations::Id SpyDisruptRocketry::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dae6b0
SpyDisruptRocketry::SpyDisruptRocketry(GameCore::Rules::Espionage::Shared::Instance& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x20b3e20
Simulation::SpyOperations::Hash SpyDisruptRocketry::GetOperationHash() { return 0xc31647e8; }

// Linux XP2 RVA 0x2db00c0
bool SpyGreatWorkHeist::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2db00f0
std::unique_ptr<SpyGreatWorkHeist> SpyGreatWorkHeist::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpyGreatWorkHeist>(world);
}

// Linux XP2 RVA 0x2db0160
Simulation::SpyOperations::Id SpyGreatWorkHeist::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db0190
SpyGreatWorkHeist::SpyGreatWorkHeist(GameCore::Rules::Espionage::Shared::Instance& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x2db1350
Simulation::SpyOperations::Hash SpyGreatWorkHeist::GetOperationHash() { return 0x1cf0d742; }

// Linux XP2 RVA 0x2db1c40
bool SpyRecruitPartisans::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2db1c70
std::unique_ptr<SpyRecruitPartisans> SpyRecruitPartisans::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpyRecruitPartisans>(world);
}

// Linux XP2 RVA 0x2db1ce0
Simulation::SpyOperations::Id SpyRecruitPartisans::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db1d10
SpyRecruitPartisans::SpyRecruitPartisans(GameCore::Rules::Espionage::Shared::Instance& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x20b3e10
Simulation::SpyOperations::Hash SpyRecruitPartisans::GetOperationHash() { return 0xd575985b; }

// Linux XP2 RVA 0x2db35c0
bool SpySiphonFunds::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2db35f0
std::unique_ptr<SpySiphonFunds> SpySiphonFunds::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpySiphonFunds>(world);
}

// Linux XP2 RVA 0x2db3660
Simulation::SpyOperations::Id SpySiphonFunds::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db3690
SpySiphonFunds::SpySiphonFunds(GameCore::Rules::Espionage::Shared::Instance& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x20b3df0
Simulation::SpyOperations::Hash SpySiphonFunds::GetOperationHash() { return 0x223eea54; }

// Linux XP2 RVA 0x2db45b0
bool SpyStealTechBoost::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2db45e0
std::unique_ptr<SpyStealTechBoost> SpyStealTechBoost::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpyStealTechBoost>(world);
}

// Linux XP2 RVA 0x2db4650
Simulation::SpyOperations::Id SpyStealTechBoost::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db4680
SpyStealTechBoost::SpyStealTechBoost(GameCore::Rules::Espionage::Shared::Instance& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x20b3dc0
Simulation::SpyOperations::Hash SpyStealTechBoost::GetOperationHash() { return 0xd8687469; }

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc08d0
bool SpySabotageProduction::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dc0900
std::unique_ptr<SpySabotageProduction> SpySabotageProduction::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpySabotageProduction>(world);
}

// Linux XP2 RVA 0x2dc0970
Simulation::SpyOperations::Id SpySabotageProduction::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc09a0
SpySabotageProduction::SpySabotageProduction(GameCore::Rules::Espionage::Shared::Instance& state) : GameCore::Unit::Operations::SpySabotageProduction(state) {}

// Linux XP2 RVA 0x2dc0cb0
Simulation::SpyOperations::Hash SpySabotageProduction::GetOperationHash() { return 0x09c1ecc1; }

// Linux XP2 RVA 0x2dbaa50
bool SpyDisruptRocketry::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dbaa80
std::unique_ptr<SpyDisruptRocketry> SpyDisruptRocketry::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpyDisruptRocketry>(world);
}

// Linux XP2 RVA 0x2dbaaf0
Simulation::SpyOperations::Id SpyDisruptRocketry::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbab20
SpyDisruptRocketry::SpyDisruptRocketry(GameCore::Rules::Espionage::Shared::Instance& state) : GameCore::Unit::Operations::SpyDisruptRocketry(state) {}

// Linux XP2 RVA 0x2dbae40
Simulation::SpyOperations::Hash SpyDisruptRocketry::GetOperationHash() { return 0xc31647e8; }

// Linux XP2 RVA 0x2dbe190
bool SpyGreatWorkHeist::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dbe1c0
std::unique_ptr<SpyGreatWorkHeist> SpyGreatWorkHeist::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpyGreatWorkHeist>(world);
}

// Linux XP2 RVA 0x2dbe230
Simulation::SpyOperations::Id SpyGreatWorkHeist::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbe260
SpyGreatWorkHeist::SpyGreatWorkHeist(GameCore::Rules::Espionage::Shared::Instance& state) : GameCore::Unit::Operations::SpyGreatWorkHeist(state) {}

// Linux XP2 RVA 0x2dbe5d0
Simulation::SpyOperations::Hash SpyGreatWorkHeist::GetOperationHash() { return 0x1cf0d742; }

// Linux XP2 RVA 0x2dbf9e0
bool SpyRecruitPartisans::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dbfa10
std::unique_ptr<SpyRecruitPartisans> SpyRecruitPartisans::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpyRecruitPartisans>(world);
}

// Linux XP2 RVA 0x2dbfa80
Simulation::SpyOperations::Id SpyRecruitPartisans::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbfab0
SpyRecruitPartisans::SpyRecruitPartisans(GameCore::Rules::Espionage::Shared::Instance& state) : GameCore::Unit::Operations::SpyRecruitPartisans(state) {}

// Linux XP2 RVA 0x2dc08a0
Simulation::SpyOperations::Hash SpyRecruitPartisans::GetOperationHash() { return 0xd575985b; }

// Linux XP2 RVA 0x2dc0ce0
bool SpySiphonFunds::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dc0d10
std::unique_ptr<SpySiphonFunds> SpySiphonFunds::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpySiphonFunds>(world);
}

// Linux XP2 RVA 0x2dc0d80
Simulation::SpyOperations::Id SpySiphonFunds::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc0db0
SpySiphonFunds::SpySiphonFunds(GameCore::Rules::Espionage::Shared::Instance& state) : GameCore::Unit::Operations::SpySiphonFunds(state) {}

// Linux XP2 RVA 0x2dc10c0
Simulation::SpyOperations::Hash SpySiphonFunds::GetOperationHash() { return 0x223eea54; }

// Linux XP2 RVA 0x2dc10f0
bool SpyStealTechBoost::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dc1120
std::unique_ptr<SpyStealTechBoost> SpyStealTechBoost::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpyStealTechBoost>(world);
}

// Linux XP2 RVA 0x2dc1190
Simulation::SpyOperations::Id SpyStealTechBoost::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc11c0
SpyStealTechBoost::SpyStealTechBoost(GameCore::Rules::Espionage::Shared::Instance& state) : GameCore::Unit::Operations::SpyStealTechBoost(state) {}

// Linux XP2 RVA 0x2dc15b0
Simulation::SpyOperations::Hash SpyStealTechBoost::GetOperationHash() { return 0xd8687469; }

} // namespace GameCore::Unit::Operations::XP1

namespace Simulation::SpyOperations {

namespace {
const GameCore::City::Districts& district_manager(const GameCore::City::Instance& city) {
    if (const auto* districts = city.queue.effects.districts) return *districts;
    throw std::invalid_argument("missing spy target districts");
}

PlotYield::CityState district_view(const GameCore::City::Instance& city, const GameCore::City::Districts& manager) {
    PlotYield::CityState view{city.key};
    for (const auto* district : manager.districts)
        view.districts.push_back(district ? &district->state : nullptr);
    return view;
}

bool has_district(const GameCore::City::Instance& city, Id type) {
    const auto& manager = district_manager(city);
    return district_view(city, manager).HasDistrict(manager.world.defs, type, true, true);
}

const GameCore::City::Instance* current_city(const GameCore::Rules::Espionage::Shared::Instance& world, const GameCore::Unit::Operations::Manager& actor) {
    return owning_city(world, tile(world, actor.operations.location));
}

Id distance(const GameCore::Rules::Espionage::Shared::Instance& world, PlotCoord a, PlotCoord b) {
    const auto& map = plots(world).map;
    return GameCore::Map::IInstance::GetPlotDistance(a, b, map.GetGridWidth(), map.GetGridHeight(), map.IsWrapX(), map.IsWrapY());
}

Id home_bonus(const GameCore::Rules::Espionage::Shared::Instance& world, Id owner, bool offense) {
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

void notify_at(GameCore::Rules::Espionage::Shared::Instance& world, Id player, Hash type, PlotCoord where) {
    const auto& send = world.players.at(player).notify;
    if (send) send(player, GameCore::Reporting::Notification::Instance{.type = type, .location = where});
}
} // namespace

} // namespace Simulation::SpyOperations

namespace GameCore::Rules::Espionage::Shared {

// Linux XP2 RVA 0x2be7b20
void Instance::JumpToDistrict(GameCore::Unit::Operations::Manager& actor, Simulation::SpyOperations::Id type) {
    const auto* plot = Simulation::SpyOperations::tile(*this, actor.operations.location);
    if (!plot) return;
    const auto* city = Simulation::SpyOperations::owning_city(*this, plot);
    const auto* district = city ? Simulation::SpyOperations::district_manager(*city).GetDistrict(type, true) : nullptr;
    if (district) placement.SetUnit(actor, district->GetLocation(Simulation::SpyOperations::plots(*this).map), 0, 0);
    else if (kill) kill(UINT32_MAX, actor);
    else KillSpy(UINT32_MAX, actor, nullptr);
}

// Linux XP2 RVA 0x2be7c30
bool Instance::IsRequiredDistrictContaminated(const GameCore::City::Instance* city, Simulation::SpyOperations::Id type) const {
    if (!city) return false;
    const auto& districts = Simulation::SpyOperations::district_manager(*city);
    return districts.IsContaminated(districts.player.GetBuildDistrict(type));
}

} // namespace GameCore::Rules::Espionage::Shared

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c16240
Simulation::SpyOperations::Id Espionage::GetEspionageBonus(Simulation::SpyOperations::Hash value, bool offensive) const {
    const auto operation = types.GetIndex(value);
    for (const auto& bonus : bonuses)
        if (bonus.operation == operation && bonus.offensive == offensive) return bonus.amount;
    return 0;
}

} // namespace GameCore::Unit

namespace GameCore::Rules::Espionage::Shared {

// Linux XP2 RVA 0x2be6850
GameCore::Unit::Espionage* Instance::GetCounterSpy(Simulation::PlotCoord where) {
    const auto* plot = Simulation::SpyOperations::tile(*this, where);
    if (!plot || plot->owner == -1) return nullptr;
    const auto& roster = Simulation::SpyOperations::grants(*this);
    for (const auto& [id, unit] : roster.players.at(plot->owner).units) {
        const auto& queue = unit.operations;
        if (queue.IsDelayedDeath() || !Simulation::TeleportOperations::IsSpy(roster.types.at(unit.type))) continue;
        const auto* origin = Simulation::SpyOperations::tile(*this, queue.location);
        if (!origin || !queue.HasPendingOperations() ||
            queue.queue.front().runtime_id != GameCore::Unit::Operations::SpyCounterspy::GetOperationType(registry)) continue;
        auto& state = units.at(plot->owner).at(id);
        if (Simulation::SpyOperations::distance(*this, where, queue.location) < 2 ||
            (state.IsCounterspyEntireCity() && Simulation::TeleportOperations::GetOwningCity(*origin) ==
                                             Simulation::TeleportOperations::GetOwningCity(*plot))) return &state;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2af2160
Simulation::SpyOperations::Id Instance::GetPromotionGlobalOffenseBonus(Simulation::SpyOperations::Id player) const { return Simulation::SpyOperations::home_bonus(*this, player, true); }

// Linux XP2 RVA 0x2af22d0
Simulation::SpyOperations::Id Instance::GetPromotionGlobalDefenseBonus(Simulation::SpyOperations::Id player) const { return Simulation::SpyOperations::home_bonus(*this, player, false); }

// Linux XP2 RVA 0x2be9530
Simulation::SpyOperations::Id Instance::ComputeNeededDieRoll(Simulation::SpyOperations::Hash operation, const GameCore::Unit::Operations::Manager& actor,
        const GameCore::Unit::Espionage* counter, Simulation::PlotCoord where) const {
    const auto* origin = Simulation::SpyOperations::tile(*this, actor.operations.location);
    const auto* row = types.definitions.Find(operation);
    if (!origin || !row) return 0;
    const auto mission = types.missions.find(operation);
    const auto def = mission != types.missions.end() ? mission->second :
        Simulation::SpyOperations::DistrictMission{-1, row->GetBaseProbability(), row->GetLevelProbChange(),
                        row->GetEnemyProbChange(), row->GetEnemyLevelProbChange()};
    const auto player = actor.context.owner;
    const auto& spy = units.at(player).at(actor.context.unit_id);
    Simulation::SpyOperations::Hash bonus = (Simulation::SpyOperations::Hash(spy.spy.experience.GetLevel()) - 1) * def.level_change;
    bonus += spy.GetEspionageBonus(operation, true);
    const auto* plot = Simulation::SpyOperations::tile(*this, where);
    if (plot && players.at(player).IsCityWithSources({plot->owner, plot->city_id}))
        bonus += source_bonus;
    bonus += players.at(player).GetGlobalOffenseBonus();
    bonus += GetPromotionGlobalOffenseBonus(player);
    if (counter) {
        const auto& xp = counter->spy.experience;
        Simulation::SpyOperations::Hash level = xp.GetLevel();
        const auto boost = counter->GetCounterSpyAdjacentLevelBoost();
        if (boost > 0 && Simulation::SpyOperations::distance(*this, where, xp.unit.operations.location) < 2) level += boost;
        bonus -= def.enemy_change;
        bonus -= counter->GetEspionageBonus(operation, false);
        bonus -= (level - 1) * def.enemy_level_change;
    }
    if (!Simulation::SpyOperations::plots(*this).players.GetValidPlayer(origin->owner)) return 0;
    bonus -= GetPromotionGlobalDefenseBonus(origin->owner);
    if (plot) {
        if (plot->owner != -1) {
            bonus -= players.at(plot->owner).GetGlobalDefenseBonus();
            auto it = districts.find(origin->owner);
            if (it != districts.end()) {
                for (const auto* district : it->second) {
                    const auto amount = district->GetWithinOneHexEspionageDefenseBonus();
                    if (district->state.complete && !district->IsPillaged() && amount > 0 &&
                        Simulation::SpyOperations::distance(*this, where, district->GetLocation(Simulation::SpyOperations::plots(*this).map)) <= 1)
                        bonus -= amount;
                }
            }
        }
        if (const auto* city = Simulation::SpyOperations::owning_city(*this, plot)) bonus -= city->GetEspionageDefenseBonus();
    }
    return Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(def.base_probability) - bonus);
}

// Linux XP2 RVA 0x2be98f0
Simulation::SpyOperations::Id Instance::GetNumRollsForResult(Simulation::SpyOperations::Id low, Simulation::SpyOperations::Id high) {
    static constexpr auto counts = [] {
        std::array<Simulation::SpyOperations::Id, 19> rolls{};
        for (Simulation::SpyOperations::Id a = 1; a <= 6; ++a)
            for (Simulation::SpyOperations::Id b = 1; b <= 6; ++b)
                for (Simulation::SpyOperations::Id c = 1; c <= 6; ++c) ++rolls[a + b + c];
        return rolls;
    }();
    Simulation::SpyOperations::Id count = 0;
    for (Simulation::SpyOperations::Id i = low; i <= high; ++i) count += counts.at(i);
    return count;
}

// Linux XP2 RVA 0x2be6470
std::array<Simulation::SpyOperations::Id, 6> Instance::GetResultsArray(Simulation::SpyOperations::Hash operation, const GameCore::Unit::Operations::Manager& actor,
        const GameCore::Unit::Espionage* counter, Simulation::PlotCoord where) const {
    const Simulation::SpyOperations::Hash roll = ComputeNeededDieRoll(operation, actor, counter, where);
    const Simulation::SpyOperations::Id first[] = {3, std::clamp(Simulation::SpyOperations::Id(roll - 7), 4, 14), std::clamp(Simulation::SpyOperations::Id(roll - 5), 5, 15),
        std::clamp(Simulation::SpyOperations::Id(roll - 3), 6, 16), std::clamp(Simulation::SpyOperations::Id(roll - 2), 7, 17), std::clamp(Simulation::SpyOperations::Id(roll), 8, 18), 19};
    std::array<Simulation::SpyOperations::Id, 6> weights{};
    for (Simulation::SpyOperations::Id i = 5; i >= 0; --i) weights[i] = GetNumRollsForResult(first[i], first[i + 1] - 1);
    return weights;
}

// Linux XP2 RVA 0x2be6620
Simulation::SpyOperations::Id Instance::GetResultProbability(Simulation::SpyOperations::Id result, Simulation::SpyOperations::Hash operation, const GameCore::Unit::Operations::Manager& actor,
        const GameCore::Unit::Espionage* counter, Simulation::PlotCoord where) const {
    const auto hash = registry.GetHandlerHash(Simulation::SpyOperations::Id(operation));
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
        return Simulation::SpyOperations::Id((float(count) / 216.0f) * 256.0f);
    }
    default:
        return 256;
    }
}

// Linux XP2 RVA 0x2be6350
Simulation::SpyOperations::Id Instance::GetEspionageResult(Simulation::SpyOperations::Hash operation, const GameCore::Unit::Operations::Manager& actor, const GameCore::Unit::Espionage* counter) const {
    const auto weights = GetResultsArray(operation, actor, counter, actor.operations.location);
    Simulation::World::EventChoices choices;
    for (Simulation::SpyOperations::Id i = 0; i < 6; ++i) choices.weights.push_back({i, weights[i]});
    return choices.ChooseByWeight(Simulation::SpyOperations::grants(*this).game.gameplay);
}

} // namespace GameCore::Rules::Espionage::Shared

namespace Simulation::SpyOperations {

// Linux XP2 RVA 0x2bea3f0
Id EscapeRules::BaseChance() const { return base_chance; }

// Linux XP2 RVA 0x2bea400
Id EscapeRules::LevelBoost() const { return level_boost; }

// Linux XP2 RVA 0x2bea420
Id EscapeRules::CounterspyLevelModifier() const { return counterspy_modifier; }

// Linux XP2 RVA 0x2bea430
Id EscapeRules::PoliceCorrectModifier() const { return police_modifier; }

} // namespace Simulation::SpyOperations

namespace GameCore::Rules::Espionage::Shared {

// Linux XP2 RVA 0x2be9920
Simulation::SpyOperations::Id Instance::ComputeEscapeNeededDieRoll(const GameCore::Unit::Espionage& spy, const GameCore::Unit::Espionage* counter,
                                     bool police) const {
    Simulation::SpyOperations::Hash bonus = (Simulation::SpyOperations::Hash(spy.spy.experience.GetLevel()) - 1) * escape_rules.LevelBoost();
    bonus += spy.GetEscapeBoost();
    if (counter)
        bonus += (Simulation::SpyOperations::Hash(counter->spy.experience.GetLevel()) - 1) * escape_rules.CounterspyLevelModifier();
    if (police) bonus += escape_rules.PoliceCorrectModifier();
    return Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(escape_rules.BaseChance()) - bonus);
}

// Linux XP2 RVA 0x2be74c0
std::array<Simulation::SpyOperations::Id, 6> Instance::GetEscapeResultsArray(const GameCore::Unit::Espionage& spy,
                                              const GameCore::Unit::Espionage* counter, bool police) const {
    const Simulation::SpyOperations::Hash roll = ComputeEscapeNeededDieRoll(spy, counter, police);
    std::array<Simulation::SpyOperations::Id, 6> weights{};
    weights[2] = GetNumRollsForResult(Simulation::SpyOperations::Id(roll), 18);
    weights[1] = GetNumRollsForResult(Simulation::SpyOperations::Id(roll - 2), Simulation::SpyOperations::Id(roll - 1));
    weights[0] = GetNumRollsForResult(3, Simulation::SpyOperations::Id(roll - 3));
    return weights;
}

// Linux XP2 RVA 0x2be73c0
Simulation::SpyOperations::Id Instance::GetEscapeResult(const GameCore::Unit::Espionage& spy, const GameCore::Unit::Espionage* counter, bool police) const {
    const auto weights = GetEscapeResultsArray(spy, counter, police);
    Simulation::World::EventChoices choices;
    for (Simulation::SpyOperations::Id i = 0; i < 6; ++i) choices.weights.push_back({i, weights[i]});
    return choices.ChooseByWeight(Simulation::SpyOperations::grants(*this).game.gameplay);
}

// Linux XP2 RVA 0x2be8b40
void Instance::LevelUpSpy(GameCore::Unit::Operations::Manager& actor) {
    auto& xp = unit(actor).spy.experience;
    if (xp.GetLevel() < max_level) xp.ChangeExperience(xp.GetExperienceForNextLevel());
}

// Linux XP2 RVA 0x2be8070
void Instance::ResetFailedSpy(Simulation::SpyOperations::Hash /*operation*/, GameCore::Unit::Operations::Manager& actor) {
    if (!Simulation::SpyOperations::tile(*this, actor.operations.location)) return;
    JumpToCityCenter(actor, UINT32_MAX);
    actor.SetActivityType(Simulation::SkipTurn::awake);
    ResetSpyData(actor);
    actor.Send({Simulation::SkipTurn::EventType(0xfa75d2aa)});
    Simulation::SpyOperations::notify(*this, actor, 0xfb7aadb4, false);
}

// Linux XP2 RVA 0x26ae240
void Instance::AwardCounterYield(const GameCore::Unit::Espionage* spy, Simulation::SpyOperations::Id target) const {
    if (!spy || target == -1) return;
    const auto level = spy->spy.experience.GetLevel();
    auto& state = Simulation::SpyOperations::grants(*this);
    const auto& defender = players.at(target);
    for (Simulation::SpyOperations::Id yield = 0; yield < std::ssize(Simulation::SpyOperations::plots(*this).defs.yields); ++yield) {
        const auto amount = state.economic.AdjustForGameSpeed(defender.GetCounterSpyYieldAwardPerLevel(yield));
        if (amount > 0) state.GrantYield(target, yield, Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(amount) * level), Simulation::SpyOperations::plots(*this).defs.types);
    }
}

// Linux XP2 RVA 0x2aaf220
void Instance::AddEspionageIncursion(Simulation::SpyOperations::Id target, Simulation::SpyOperations::Id player, Simulation::SpyOperations::Id turn) {
    if (contacts.relations.IsAtWar(target, player)) return;
    contacts.relations.player(target).AddIncursionData(player, 0xc298a89c, turn);
    if (incursion_signal) incursion_signal(target, player);
}

// Linux XP2 RVA 0x2be7650
void Instance::KillSpy(Simulation::SpyOperations::Hash /*operation*/, GameCore::Unit::Operations::Manager& actor, const GameCore::Unit::Espionage* counter) {
    const auto* plot = Simulation::SpyOperations::tile(*this, actor.operations.location);
    if (!plot) return;
    const auto* city = Simulation::SpyOperations::owning_city(*this, plot);
    const auto owner = actor.context.owner;
    const auto target = city ? city->key.owner : owner;
    actor.Send({Simulation::SkipTurn::EventType(0xc1300ee7)});
    const auto where = actor.operations.location;
    placement.terrain.builder.game.DelayedDestroy(&unit(actor).spy.experience.unit);
    if (casualty_report) casualty_report(0x8282be20, 0x2abc3323, owner,
                                         counter ? counter->spy.experience.unit.owner : -1, -1);
    Simulation::SpyOperations::notify_at(*this, owner, 0x97fde83a, where);
    Simulation::SpyOperations::notify_at(*this, target, 0x303db0e1, where);
    if (city && Simulation::SpyOperations::plots(*this).players.IsValid(city->key.owner))
        AddEspionageIncursion(city->key.owner, owner, actor.context.turn);
}

// Linux XP2 RVA 0x2be82d0
void Instance::CaptureSpy(Simulation::SpyOperations::Hash /*operation*/, GameCore::Unit::Operations::Manager& actor, const GameCore::Unit::Espionage* /*counter*/) {
    const auto* city = Simulation::SpyOperations::current_city(*this, actor);
    if (!city) return;
    const auto where = actor.operations.location;
    const auto owner = actor.context.owner;
    auto& spy = unit(actor).spy;
    auto& player = players.at(owner);
    const auto& state = Simulation::SpyOperations::grants(*this);
    captivity.at(city->key.owner).AddCapturedSpy(spy.experience, state);
    player.MoveSpyOffMap(spy, state.types.at(spy.experience.unit.type).hash, -1, {-9999, -9999});
    if (casualty_report) casualty_report(0x8282be20, 0x71fac12e, owner, city->key.owner,
                                         Simulation::SpyOperations::Id(player.GetNumSpiesOffMap() - 1));
    Simulation::SpyOperations::notify_at(*this, owner, 0xfbfbde2b, where);
    Simulation::SpyOperations::notify_at(*this, city->key.owner, 0xfc87bcf9, where);
    if (capture_signal) capture_signal(owner, city->key, true);
    AddEspionageIncursion(city->key.owner, owner, actor.context.turn);
}

// Linux XP2 RVA 0x2be8800
void Instance::RewardCounterSpy(Simulation::SpyOperations::Hash /*operation*/, Simulation::SpyOperations::Id /*result*/, GameCore::Unit::Operations::Manager& actor) {
    const auto* plot = Simulation::SpyOperations::plots(*this).map.GetPlot(actor.operations.location);
    if (!plot) return;
    const auto* city = Simulation::SpyOperations::current_city(*this, actor);
    if (!city) throw std::invalid_argument("counterspy requires a city");
    JumpToCityCenter(actor, UINT32_MAX);
    LevelUpSpy(actor);
    Simulation::SpyOperations::PopFront(actor.GetQueue());
    ResetSpyData(actor);
    actor.SetActivityType(Simulation::SkipTurn::awake);
    const auto& xp = unit(actor).spy.experience;
    players.at(actor.context.owner).AddSpyMission(types, actor.context.turn, xp.unit.citizen_name,
        GameCore::Unit::Operations::SpyCounterspy::GetOperationType(registry), city->key, plot->index, 5, xp.GetLevel(), -1);
    actor.Send({Simulation::SkipTurn::EventType(0xfa75d2aa)});
    Simulation::SpyOperations::notify(*this, actor, 0xdd8850e6, true);
}

} // namespace GameCore::Rules::Espionage::Shared

namespace Simulation::SpyOperations {

namespace {
const PlotYield::Plot* foreign_city(const GameCore::Rules::Espionage::Shared::Instance& world, const GameCore::Unit::Operations::Manager& actor,
        std::optional<PlotCoord> target, bool xp1) {
    const auto* plot = eligible_plot(world, actor, target);
    const auto owner = actor.context.owner;
    if (!plot || plot->owner == owner || allied(world, plot->owner, owner)) return nullptr;
    if (xp1 && (GetOperation(actor.operations) != -1 ||
                world.contacts.game.config.slots.at(plot->owner).level == Contact::minor)) return nullptr;
    return plot;
}

Id target_type(const GameCore::Unit::Operations::SpyBaseHandler& handler) {
    const auto& types = handler.world.types;
    const auto mission = types.missions.find(handler.GetHash());
    const auto* row = types.definitions.Find(handler.GetHash());
    if (!row) return -1;
    if (mission != types.missions.end()) return mission->second.district;
    const auto* district = row->GetTargetDistrictReference();
    return district ? Id(district->GetCollectionIndex()) : -1;
}

bool list_target(const GameCore::Unit::Operations::SpyBaseHandler& handler, const GameCore::Unit::Operations::Manager& actor,
        const DistrictWork* district, bool check_duplicate) {
    const auto& world = handler.world;
    if (!district) return false;
    if (check_duplicate && world.DoesPlayerHaveMissionUnderwayAt(actor.context.owner,
            world.registry.GetHandlerIDFromHash(handler.GetHash()), district->GetLocation(plots(world).map)))
        return false;
    if (world.target_plots) *world.target_plots = {Hash(district->plot)};
    return true;
}

bool district_target(const GameCore::Unit::Operations::SpyBaseHandler& handler, const GameCore::Unit::Operations::Manager& actor,
        const GameCore::City::Instance* city, bool complete, bool check_duplicate) {
    const auto& world = handler.world;
    const auto type = target_type(handler);
    if (!city || type == -1 || (complete && !has_district(*city, type))) return false;
    const auto* district = district_manager(*city).GetDistrict(type, true);
    if (!district || world.IsRequiredDistrictContaminated(city, type)) return false;
    return list_target(handler, actor, district, check_duplicate);
}

bool tech_target(const GameCore::Unit::Operations::SpyStealTechBoost& handler, const GameCore::Unit::Operations::Manager& actor,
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
    return (xp1 ? GameCore::Unit::Operations::SpyStealTechBoost::FindBestBoostToSteal(world.registry, owner, plot->owner)
                : handler.BestBoostToSteal(owner, plot->owner)) != -1;
}

void begin_district_mission(const GameCore::Unit::Operations::SpyBaseHandler& handler, GameCore::Unit::Operations::Manager& actor, ops::StartData& data) {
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

void deactivate_mission(GameCore::Rules::Espionage::Shared::Instance& world, GameCore::Unit::Operations::Manager& actor) {
    if (world.unit(actor).IsEscapingSpy()) return;
    world.JumpToCityCenter(actor, UINT32_MAX);
    actor.SetActivityType(ops::awake);
    world.ResetSpyData(actor);
}

void escape(GameCore::Rules::Espionage::Shared::Instance& world, GameCore::Unit::Operations::Manager& actor) {
    world.unit(actor).SetIsEscaping(true);
    actor.SetActivityType(ops::sleep);
    world.players.at(actor.context.owner).CheckNotifications();
}

template<class Success>
void resolve(const GameCore::Unit::Operations::SpyBaseHandler& handler, GameCore::Unit::Operations::Manager& actor, Id extra, Success success,
             const std::function<void(const GameCore::City::Instance&)>& before_roll = {}) {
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
    if (result == 1 && (operation == GameCore::Unit::Operations::XP1::SpyFabricateScandal::GetOperationHash() ||
                        operation == Hash(GameCore::Unit::Operations::SpyZombify::GetOperationHash()))) {
        const auto* plot = tile(world, actor.operations.location);
        if (plot && TeleportOperations::IsCity(*plot, plots(world).defs) && world.IsMinor(plot->owner))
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

void return_with_loot(GameCore::Rules::Espionage::Shared::Instance& world, GameCore::Unit::Operations::Manager& actor) {
    world.JumpToCityCenter(actor, UINT32_MAX);
    world.LevelUpSpy(actor);
    actor.SetActivityType(ops::awake);
    world.ResetSpyData(actor);
}

const GameCore::Game::RandomEvents& damage_rules(const GameCore::Rules::Espionage::Shared::Instance& world) {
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

} // namespace Simulation::SpyOperations

namespace GameCore::Rules::Espionage::Shared {

// Linux XP2 RVA 0x2b315d0
bool Instance::IsMinor(Simulation::SpyOperations::Id player) const {
    return contacts.game.config.slots.at(player).level == Simulation::Contact::minor;
}

} // namespace GameCore::Rules::Espionage::Shared

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x20b3d90
Simulation::SpyOperations::Hash SpyFabricateScandal::GetOperationHash() { return 0x96b7df5a; }

// Linux XP2 RVA 0x2dbae70
bool SpyFabricateScandal::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dbaea0
std::unique_ptr<SpyFabricateScandal> SpyFabricateScandal::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpyFabricateScandal>(world);
}

// Linux XP2 RVA 0x2dbaf10
Simulation::SpyOperations::Id SpyFabricateScandal::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbaf40
SpyFabricateScandal::SpyFabricateScandal(GameCore::Rules::Espionage::Shared::Instance& state) : GameCore::Unit::Operations::SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x2dbaf70
bool SpyFabricateScandal::CanStart(const GameCore::Unit::Operations::Manager& actor, const Simulation::SkipTurn::Operation&,
        std::optional<Simulation::PlotCoord> target, bool) const {
    const auto* plot = Simulation::SpyOperations::eligible_plot(world, actor, target);
    if (!plot || Simulation::TeleportOperations::GetOperation(actor.operations) != -1 || plot->owner == actor.context.owner ||
        !world.IsMinor(plot->owner) || !HasEnvoysToRemove(actor, Simulation::SpyOperations::owning_city(world, plot))) return false;
    return !world.DoesPlayerHaveMissionUnderwayAt(actor.context.owner, GetOperationType(world.registry), *target);
}

// Linux XP2 RVA 0x2dbb0e0
void SpyFabricateScandal::Start(GameCore::Unit::Operations::Manager& actor, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData& data) const {
    Simulation::SpyOperations::begin_mission(world, GetHash(), actor, data);
}

// Linux XP2 RVA 0x2dbb1d0
bool SpyFabricateScandal::Update(GameCore::Unit::Operations::Manager& actor, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::ProcessingData& data) const {
    Simulation::SpyOperations::finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2dbb1f0
bool SpyFabricateScandal::CheckComplete(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2dbb200
bool SpyFabricateScandal::TurnStartCheck(GameCore::Unit::Operations::Manager* actor) const {
    if (!actor) return false;
    if (!HasEnvoysToRemove(*actor, Simulation::SpyOperations::current_city(world, *actor))) {
        world.AbortMission(GetHash(), *actor);
        return true;
    }
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2dbb2b0
Simulation::SpyOperations::Id SpyFabricateScandal::GetTimeToComplete(const GameCore::Unit::Operations::Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2dbc800
bool SpyFabricateScandal::Deactivate(GameCore::Unit::Operations::Manager& actor, const GameCore::Unit::Operations::Node& node) const {
    Simulation::SpyOperations::deactivate_mission(world, actor);
    return GameCore::Unit::Operations::BaseHandler::Deactivate(actor, node);
}

// Linux XP2 RVA 0x20b3e30
Simulation::SpyOperations::Hash SpyFomentUnrest::GetOperationHash() { return 0xa5d4e1a9; }

// Linux XP2 RVA 0x2dbcea0
bool SpyFomentUnrest::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dbced0
std::unique_ptr<SpyFomentUnrest> SpyFomentUnrest::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpyFomentUnrest>(world);
}

// Linux XP2 RVA 0x2dbcf40
Simulation::SpyOperations::Id SpyFomentUnrest::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbcf70
SpyFomentUnrest::SpyFomentUnrest(GameCore::Rules::Espionage::Shared::Instance& state) : GameCore::Unit::Operations::SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x2dbcfa0
bool SpyFomentUnrest::CanStart(const GameCore::Unit::Operations::Manager& actor, const Simulation::SkipTurn::Operation&,
        std::optional<Simulation::PlotCoord> target, bool) const {
    if (!Simulation::SpyOperations::foreign_city(world, actor, target, true)) return false;
    return !world.DoesPlayerHaveMissionUnderwayAt(actor.context.owner, GetOperationType(world.registry), *target);
}

// Linux XP2 RVA 0x2dbd0f0
void SpyFomentUnrest::Start(GameCore::Unit::Operations::Manager& actor, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData& data) const {
    Simulation::SpyOperations::begin_mission(world, GetHash(), actor, data);
}

// Linux XP2 RVA 0x2dbd1e0
bool SpyFomentUnrest::Update(GameCore::Unit::Operations::Manager& actor, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::ProcessingData& data) const {
    Simulation::SpyOperations::finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2dbd200
bool SpyFomentUnrest::CheckComplete(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2dbd210
bool SpyFomentUnrest::TurnStartCheck(GameCore::Unit::Operations::Manager* actor) const {
    if (!actor) return false;
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2dbd290
Simulation::SpyOperations::Id SpyFomentUnrest::GetTimeToComplete(const GameCore::Unit::Operations::Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2dbddb0
bool SpyFomentUnrest::Deactivate(GameCore::Unit::Operations::Manager& actor, const GameCore::Unit::Operations::Node& node) const {
    Simulation::SpyOperations::deactivate_mission(world, actor);
    return GameCore::Unit::Operations::BaseHandler::Deactivate(actor, node);
}

// Linux XP2 RVA 0x20b3e90
Simulation::SpyOperations::Hash SpyNeutralizeGovernor::GetOperationHash() { return 0xc08a9ad9; }

// Linux XP2 RVA 0x2dbe8d0
bool SpyNeutralizeGovernor::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dbe900
std::unique_ptr<SpyNeutralizeGovernor> SpyNeutralizeGovernor::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpyNeutralizeGovernor>(world);
}

// Linux XP2 RVA 0x2dbe970
Simulation::SpyOperations::Id SpyNeutralizeGovernor::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbe9a0
SpyNeutralizeGovernor::SpyNeutralizeGovernor(GameCore::Rules::Espionage::Shared::Instance& state) : GameCore::Unit::Operations::SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x2dbe9d0
bool SpyNeutralizeGovernor::CanStart(const GameCore::Unit::Operations::Manager& actor, const Simulation::SkipTurn::Operation&,
        std::optional<Simulation::PlotCoord> target, bool) const {
    const auto* city = Simulation::SpyOperations::owning_city(world, Simulation::SpyOperations::foreign_city(world, actor, target, true));
    if (!GetEnemyGovernor(city) || world.IsCityCenterContaminated(city)) return false;
    return !world.DoesPlayerHaveMissionUnderwayAt(actor.context.owner, GetOperationType(world.registry), *target);
}

// Linux XP2 RVA 0x2dbeb80
void SpyNeutralizeGovernor::Start(GameCore::Unit::Operations::Manager& actor, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData& data) const {
    Simulation::SpyOperations::begin_mission(world, GetHash(), actor, data);
}

// Linux XP2 RVA 0x2dbec70
bool SpyNeutralizeGovernor::Update(GameCore::Unit::Operations::Manager& actor, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::ProcessingData& data) const {
    Simulation::SpyOperations::finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2dbec90
bool SpyNeutralizeGovernor::CheckComplete(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2dbeca0
bool SpyNeutralizeGovernor::TurnStartCheck(GameCore::Unit::Operations::Manager* actor) const {
    if (!actor) return false;
    if (!GetEnemyGovernor(Simulation::SpyOperations::current_city(world, *actor))) {
        world.AbortMission(GetHash(), *actor);
        return true;
    }
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2dbed50
Simulation::SpyOperations::Id SpyNeutralizeGovernor::GetTimeToComplete(const GameCore::Unit::Operations::Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2dbf940
bool SpyNeutralizeGovernor::Deactivate(GameCore::Unit::Operations::Manager& actor, const GameCore::Unit::Operations::Node& node) const {
    Simulation::SpyOperations::deactivate_mission(world, actor);
    return GameCore::Unit::Operations::BaseHandler::Deactivate(actor, node);
}

} // namespace GameCore::Unit::Operations::XP1

namespace Simulation::SpyOperations {

namespace {
Influence::EnvoyOrders& envoy_orders(GameCore::Rules::Espionage::Shared::Instance& world) {
    if (!world.envoys) throw std::invalid_argument("missing envoy orders for Fabricate Scandal");
    return *world.envoys;
}

void signal_success(GameCore::Rules::Espionage::Shared::Instance& world, Hash operation, Id owner, const GameCore::City::Instance& city, bool detected) {
    if (world.eras) world.eras->OnSpySuccessfulMission(owner, &city.city, detected);
    if (auto it = world.mission_success.find(operation); it != world.mission_success.end())
        it->second.Emit(owner, &city, detected);
    if (world.signal) world.signal(operation, owner, city.key, detected);
}

void signal_success(const GameCore::Unit::Operations::SpyBaseHandler& handler, Id owner, const GameCore::City::Instance& city, bool detected) {
    signal_success(handler.world, handler.GetHash(), owner, city, detected);
}

void city_success(const GameCore::Unit::Operations::SpyBaseHandler& handler, GameCore::Unit::Operations::Manager& actor, const GameCore::City::Instance& city,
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

} // namespace Simulation::SpyOperations

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbbe70
bool SpyFabricateScandal::HasEnvoysToRemove(const GameCore::Unit::Operations::Manager& actor,
        const GameCore::City::Instance* city) const {
    return city && Simulation::SpyOperations::envoy_orders(world).GetEnemyNonVirtualTokensReceived(city->key.owner, actor.context.owner) > 0;
}

// Linux XP2 RVA 0x2dbbec0
std::vector<Simulation::SpyOperations::Id> SpyFabricateScandal::RemoveGovernors(const GameCore::Unit::Operations::Manager& actor,
        const GameCore::City::Instance& city) const {
    std::vector<Simulation::SpyOperations::Id> removed;
    for (auto owner : Simulation::SpyOperations::grants(world).game.lists.majors) {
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
std::vector<Simulation::SpyOperations::Id> SpyFabricateScandal::RemoveEnvoys(const GameCore::Unit::Operations::Manager& actor,
        const GameCore::City::Instance& city) const {
    const auto& rules = world.city_rules;
    const auto level = world.unit(actor).spy.experience.GetLevel();
    const Simulation::SpyOperations::Id amount = Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(rules.ScandalBaseEnvoysRemoved()) + Simulation::SpyOperations::Hash(level) * rules.ScandalLevelEnvoysRemoved());
    const auto target = city.key.owner;
    const auto owner = actor.context.owner;
    auto& orders = Simulation::SpyOperations::envoy_orders(world);
    const auto total = orders.GetTotalTokensReceived(target);
    if (Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(total) - orders.GetTokensReceived(target, owner)) > amount)
        return DistributeEnvoyRemoval(target, owner, amount);

    std::vector<Simulation::SpyOperations::Id> removed;
    for (auto player : Simulation::SpyOperations::grants(world).game.lists.majors) {
        if (player == owner) continue;
        const auto count = orders.GetTokensReceived(target, player);
        if (count <= 0) continue;
        orders.ChangeTokensReceived(target, player, -count);
        removed.push_back(player);
    }
    return removed;
}

// Linux XP2 RVA 0x2dbc6f0
Simulation::SpyOperations::Id SpyFabricateScandal::PlayerEnvoyRecord::GetEnvoys() const {
    return Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(received) - removed);
}

// Linux XP2 RVA 0x2dbc1b0
std::vector<Simulation::SpyOperations::Id> SpyFabricateScandal::DistributeEnvoyRemoval(Simulation::SpyOperations::Id target, Simulation::SpyOperations::Id spy_owner, Simulation::SpyOperations::Id amount) const {
    auto& orders = Simulation::SpyOperations::envoy_orders(world);
    auto& game = Simulation::SpyOperations::grants(world).game;
    std::vector<PlayerEnvoyRecord> records;
    for (auto player : game.lists.majors) {
        if (player != spy_owner) records.push_back({orders.GetTokensReceived(target, player), 0, player});
    }

    Simulation::SpyOperations::Id removed = 0;
    while (removed < amount) {
        PlayerEnvoyRecord* leader = nullptr;
        std::vector<PlayerEnvoyRecord*> ties;
        Simulation::SpyOperations::Id highest = 0;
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
            Simulation::SpyOperations::Id second = 0;
            for (const auto& row : records)
                if (row.player != leader->player) second = std::max(second, row.GetEnvoys());
            const auto count = std::min(highest - second, amount);
            leader->removed += count;
            removed += count;
            continue;
        }
        // The first maximum follows all later equal entries in the draw pool.
        ties.push_back(leader);
        const Simulation::SpyOperations::Id remaining = amount - removed;
        if (remaining >= std::ssize(ties)) {
            for (auto* row : ties) ++row->removed;
            removed += Simulation::SpyOperations::Id(ties.size());
        } else {
            for (Simulation::SpyOperations::Id i = 0; i < remaining; ++i) {
                const auto index = game.gameplay.Get(static_cast<std::uint16_t>(ties.size()));
                ++ties[index]->removed;
                ties.erase(ties.begin() + index);
            }
            removed += remaining;
        }
    }

    std::vector<Simulation::SpyOperations::Id> affected;
    for (const auto& row : records) {
        if (row.removed <= 0) continue;
        orders.ChangeTokensReceived(target, row.player, -row.removed);
        affected.push_back(row.player);
    }
    return affected;
}

// Linux XP2 RVA 0x2dbb420
void SpyFabricateScandal::ResolveOperation(GameCore::Unit::Operations::Manager& actor) const {
    Simulation::SpyOperations::resolve(*this, actor, -1, [&](const GameCore::City::Instance& city, bool detected) {
        RemoveGovernors(actor, city);
        const auto affected = RemoveEnvoys(actor, city);
        Simulation::SpyOperations::city_success(*this, actor, city, detected, 0xb8d11e4b, 0x26235ad5, affected);
        return -1;
    });
}

// Linux XP2 RVA 0x2dbdca0
void SpyFomentUnrest::ResolveFomentUnrest(const GameCore::Unit::Operations::Manager& actor, GameCore::City::Instance* city) const {
    if (!city) return;
    const auto* context = world.placement.terrain.builder.game.identities;
    if (!context) throw std::invalid_argument("missing identity context for Foment Unrest");
    const auto& rules = world.city_rules;
    const auto level = Simulation::SpyOperations::Hash(world.unit(actor).spy.experience.GetLevel());
    const auto loyalty = rules.UnrestBaseLoyaltyChange() + level * rules.UnrestLevelLoyaltyChange();
    const auto identity = rules.UnrestBaseIdentityChange() + level * rules.UnrestLevelIdentityChange();
    city->identity.ChangeLoyalty(*context, Simulation::SpyOperations::Id(loyalty << 8));
    city->identity.ChangeAccumulatedIdentity(*context, actor.context.owner, Simulation::SpyOperations::Id(identity << 8));
}

// Linux XP2 RVA 0x2dbd410
void SpyFomentUnrest::ResolveOperation(GameCore::Unit::Operations::Manager& actor) const {
    Simulation::SpyOperations::resolve(*this, actor, -1, [&](const GameCore::City::Instance& city, bool detected) {
        auto& owner = world.placement.terrain.builder.game.players.at(city.key.owner);
        ResolveFomentUnrest(actor, &owner.cities.at(city.key.id));
        Simulation::SpyOperations::city_success(*this, actor, city, detected, 0x898b452a, 0xf93b5168, {&city.key.owner, 1});
        return -1;
    });
}

// Linux XP2 RVA 0x2dbf8c0
const GameCore::Governor::Instance* SpyNeutralizeGovernor::GetEnemyGovernor(const GameCore::City::Instance* city) const {
    if (!city) return nullptr;
    return world.governors.at(city->key.owner).GetAssignedGovernor(city->key);
}

// Linux XP2 RVA 0x2dbf8f0
Simulation::SpyOperations::Id SpyNeutralizeGovernor::GetNeutralizationDuration(const GameCore::Unit::Operations::Manager& actor) const {
    const auto base = world.city_rules.NeutralizeGovernorBaseTurns();
    const auto level = world.unit(actor).spy.experience.GetLevel();
    return Simulation::AdjustWholeForGameSpeed(Simulation::SpyOperations::grants(world).economic, Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(base) + level));
}

// Linux XP2 RVA 0x2dbf830
const GameCore::Governor::Instance* SpyNeutralizeGovernor::NeutralizeGovernor(const GameCore::City::Instance* city,
        const GameCore::Unit::Operations::Manager&, Simulation::SpyOperations::Id turns) const {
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
void SpyNeutralizeGovernor::ResolveOperation(GameCore::Unit::Operations::Manager& actor) const {
    const auto duration = GetNeutralizationDuration(actor);
    Simulation::SpyOperations::resolve(*this, actor, -1, [&](const GameCore::City::Instance& city, bool detected) {
        NeutralizeGovernor(&city, actor, duration);
        Simulation::SpyOperations::city_success(*this, actor, city, detected, 0x7f306589, 0xe143d966, {&city.key.owner, 1});
        return -1;
    });
}

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db25b0
bool SpySabotageProduction::CanStart(const Manager& actor, const Simulation::SkipTurn::Operation&,
        std::optional<Simulation::PlotCoord> target, bool) const {
    const auto* city = Simulation::SpyOperations::owning_city(world, Simulation::SpyOperations::foreign_city(world, actor, target, false));
    return HasBuildingToPillage(city) && Simulation::SpyOperations::district_target(*this, actor, city, false, false);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc09d0
bool SpySabotageProduction::CanStart(const GameCore::Unit::Operations::Manager& actor, const Simulation::SkipTurn::Operation&,
        std::optional<Simulation::PlotCoord> target, bool) const {
    const auto* city = Simulation::SpyOperations::owning_city(world, Simulation::SpyOperations::foreign_city(world, actor, target, true));
    return HasBuildingToPillage(city) && Simulation::SpyOperations::district_target(*this, actor, city, false, true);
}

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db3420
bool SpySabotageProduction::HasBuildingToPillage(const GameCore::City::Instance* city) const {
    if (!city) return false;
    const auto type = Simulation::SpyOperations::target_type(*this);
    if (type == -1 || !Simulation::SpyOperations::has_district(*city, type)) return false;
    const auto* district = Simulation::SpyOperations::district_manager(*city).GetDistrict(type, true);
    return district && Simulation::SpyOperations::damage_rules(world).GetFirstPillagableBuilding(*city, *district) != -1;
}

} // namespace GameCore::Unit::Operations

namespace Simulation::SpyOperations {

namespace {
void pillage_buildings(GameCore::Rules::Espionage::Shared::Instance& world, GameCore::Unit::Operations::Manager& actor) {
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

} // namespace Simulation::SpyOperations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db34b0
void SpySabotageProduction::PillageAllBuildingsInTile(Manager& actor) const {
    Simulation::SpyOperations::pillage_buildings(world, actor);
}

// Linux XP2 RVA 0x2db2990
bool SpySabotageProduction::TurnStartCheck(Manager* actor) const {
    if (!actor) return false;
    const auto* city = Simulation::SpyOperations::current_city(world, *actor);
    if (!city) return false;
    if (Simulation::SpyOperations::allied(world, actor->context.owner, city->key.owner) || !HasBuildingToPillage(city)) {
        world.AbortMission(GetHash(), *actor);
        return true;
    }
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2db2ba0
void SpySabotageProduction::ResolveOperation(Manager& actor) const {
    Simulation::SpyOperations::resolve(*this, actor, -1, [&](const GameCore::City::Instance& city, bool detected) {
        PillageAllBuildingsInTile(actor);
        Simulation::SpyOperations::signal_success(*this, actor.context.owner, city, detected);
        if (!detected) world.JumpToCityCenter(actor, UINT32_MAX);
        world.LevelUpSpy(actor);
        if (!detected) {
            world.ResetSpyData(actor);
            actor.SetActivityType(Simulation::SkipTurn::awake);
        }
        Simulation::SpyOperations::notify(world, actor, 0x85bb9ff0, false);
        Simulation::SpyOperations::notify_at(world, city.key.owner, 0xb59013a5, actor.operations.location);
        if (detected) Simulation::SpyOperations::escape(world, actor);
        return -1;
    });
}

} // namespace GameCore::Unit::Operations

namespace Simulation::SpyOperations {

namespace {
bool rocketry_target(const GameCore::Unit::Operations::SpyDisruptRocketry& handler, const GameCore::Unit::Operations::Manager& actor,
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

void pillage_district(GameCore::Rules::Espionage::Shared::Instance& world, const GameCore::City::Instance& target, Id type, PlotCoord where) {
    auto& game = world.placement.terrain.builder.game;
    auto& city = game.players.at(target.key.owner).cities.at(target.key.id);
    if (district_manager(city).EditDistrictAt(where))
        city.queue.effects.districts->SetPillaged(type, where, true, -1, -1, city.queue);
}
} // namespace

} // namespace Simulation::SpyOperations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dae6e0
bool SpyDisruptRocketry::CanStart(const Manager& actor, const Simulation::SkipTurn::Operation&,
        std::optional<Simulation::PlotCoord> target, bool) const {
    return Simulation::SpyOperations::rocketry_target(*this, actor, target, false);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbab50
bool SpyDisruptRocketry::CanStart(const GameCore::Unit::Operations::Manager& actor, const Simulation::SkipTurn::Operation&,
        std::optional<Simulation::PlotCoord> target, bool) const {
    return Simulation::SpyOperations::rocketry_target(*this, actor, target, true);
}

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2daeab0
bool SpyDisruptRocketry::TurnStartCheck(Manager* actor) const {
    if (!actor) return false;
    const auto* city = Simulation::SpyOperations::current_city(world, *actor);
    const auto type = Simulation::SpyOperations::target_type(*this);
    if (!city || type == -1 || Simulation::SpyOperations::district_manager(*city).AreAllPillaged(type) ||
        Simulation::SpyOperations::allied(world, actor->context.owner, city->key.owner)) {
        world.AbortMission(GetHash(), *actor);
        return true;
    }
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2daecf0
void SpyDisruptRocketry::ResolveOperation(Manager& actor) const {
    Simulation::SpyOperations::resolve(*this, actor, -1, [&](const GameCore::City::Instance& city, bool detected) {
        Simulation::SpyOperations::pillage_district(world, city, Simulation::SpyOperations::target_type(*this), actor.operations.location);
        Simulation::SpyOperations::signal_success(*this, actor.context.owner, city, detected);
        if (!detected) world.JumpToCityCenter(actor, UINT32_MAX);
        world.LevelUpSpy(actor);
        if (!detected) {
            world.ResetSpyData(actor);
            actor.SetActivityType(Simulation::SkipTurn::awake);
        }
        Simulation::SpyOperations::notify(world, actor, 0xf133db78, false);
        Simulation::SpyOperations::notify_at(world, city.key.owner, 0xe61a977f, actor.operations.location);
        if (detected) Simulation::SpyOperations::escape(world, actor);
        return -1;
    });
}

} // namespace GameCore::Unit::Operations

namespace Simulation::SpyOperations {

// Linux XP2 RVA 0x2a5a830
bool HasSlotForGreatWork(const Relics::Player& player, Id work) {
    for (const auto& city : player.cities)
        if (city.CanAddGreatWork(work, player.culture)) return true;
    return false;
}

// Linux XP2 RVA 0x2866a50
Id RemoveGreatWork(Relics::Buildings& city, Id work, const Relics::Culture& game) {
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
Relics::Buildings& great_works(GameCore::Rules::Espionage::Shared::Instance& world, const GameCore::City::Instance& city) {
    for (auto& view : world.culture.at(city.key.owner).cities)
        if (&view.city == &city.identity) return view;
    throw std::invalid_argument("missing spy target Great Work slots");
}
} // namespace

} // namespace Simulation::SpyOperations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db1070
Simulation::SpyOperations::Id SpyGreatWorkHeist::FindBestGreatWorkToSteal(Simulation::SpyOperations::Id owner, const Simulation::DistrictWork* district) const {
    if (!district) return -1;
    const auto& rules = Simulation::SpyOperations::plots(world);
    const auto* plot = rules.map.GetPlot(district->plot);
    if (!plot) return -1;
    const auto* city = Simulation::SpyOperations::owning_city(world, &rules.plots.at(plot->index));
    if (!city || !city->identity.location.IsValid()) return -1;
    const auto& source = Simulation::SpyOperations::great_works(world, *city);
    std::vector<Simulation::SpyOperations::Id> buildings;
    (void)rules.GetBuildingsAtLocation(city->buildings, plot->index, buildings);
    Simulation::SpyOperations::Id first = -1;
    for (Simulation::SpyOperations::Id building : buildings) {
        const auto slots = source.GetNumGreatWorkSlots(building);
        for (Simulation::SpyOperations::Id slot = 0; slot < slots; ++slot) {
            const auto work = source.GetGreatWorkInSlot(building, slot);
            if (work != -1 && Simulation::SpyOperations::HasSlotForGreatWork(world.culture.at(owner), work) && first == -1)
                first = work;
        }
    }
    return first;
}

// Linux XP2 RVA 0x2db1210
Simulation::SpyOperations::Id SpyGreatWorkHeist::HasGreatWorkToSteal(const Manager& actor, const GameCore::City::Instance* city) const {
    const auto type = Simulation::SpyOperations::target_type(*this);
    if (!city || type == -1 || !Simulation::SpyOperations::has_district(*city, type)) return -1;
    return FindBestGreatWorkToSteal(actor.context.owner, Simulation::SpyOperations::district_manager(*city).GetDistrict(type, true));
}

// Linux XP2 RVA 0x2db01c0
bool SpyGreatWorkHeist::CanStart(const Manager& actor, const Simulation::SkipTurn::Operation&,
        std::optional<Simulation::PlotCoord> target, bool visible) const {
    const auto* plot = Simulation::SpyOperations::foreign_city(world, actor, target, false);
    if (!plot || visible) return plot != nullptr;
    const auto* city = Simulation::SpyOperations::owning_city(world, plot);
    return Simulation::SpyOperations::district_target(*this, actor, city, false, false) && HasGreatWorkToSteal(actor, city) != -1;
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbe290
bool SpyGreatWorkHeist::CanStart(const GameCore::Unit::Operations::Manager& actor, const Simulation::SkipTurn::Operation&,
        std::optional<Simulation::PlotCoord> target, bool visible) const {
    const auto* plot = Simulation::SpyOperations::foreign_city(world, actor, target, false);
    if (!plot || Simulation::TeleportOperations::GetOperation(actor.operations) != -1) return false;
    const auto* city = Simulation::SpyOperations::owning_city(world, plot);
    const auto type = Simulation::SpyOperations::target_type(*this);
    if (!city || type == -1) return false;
    const auto* district = Simulation::SpyOperations::district_manager(*city).GetDistrict(type, true);
    if (!district || world.IsRequiredDistrictContaminated(city, type) ||
        world.DoesPlayerHaveMissionUnderwayAt(actor.context.owner, GetOperationType(world.registry),
                                             district->GetLocation(Simulation::SpyOperations::plots(world).map)) ||
        world.contacts.game.config.slots.at(plot->owner).level == Simulation::Contact::minor) return false;
    if (visible) return true;
    if (world.target_plots) *world.target_plots = {Simulation::SpyOperations::Hash(district->plot)};
    return HasGreatWorkToSteal(actor, city) != -1;
}

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db0600
bool SpyGreatWorkHeist::TurnStartCheck(Manager* actor) const {
    if (!actor) return false;
    const auto* city = Simulation::SpyOperations::current_city(world, *actor);
    if (!city) return false;
    if (Simulation::SpyOperations::allied(world, actor->context.owner, city->key.owner) || HasGreatWorkToSteal(*actor, city) == -1) {
        world.AbortMission(GetHash(), *actor);
        return true;
    }
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2db08b0
void SpyGreatWorkHeist::ResolveOperation(Manager& actor) const {
    Simulation::SpyOperations::resolve(*this, actor, -1, [&](const GameCore::City::Instance& city, bool detected) {
        const auto owner = actor.context.owner;
        const auto* district = Simulation::SpyOperations::district_manager(city).EditDistrictAt(actor.operations.location);
        const auto work = FindBestGreatWorkToSteal(owner, district);
        if (detected) {
            if (work != -1) world.unit(actor).SetStolenGreatWork(work);
            Simulation::SpyOperations::escape(world, actor);
            return work;
        }
        if (work != -1) {
            const auto& recipient = world.culture.at(owner);
            Simulation::SpyOperations::RemoveGreatWork(Simulation::SpyOperations::great_works(world, city), work, recipient.culture);
            recipient.AddGreatWork(work);
            Simulation::SpyOperations::signal_success(*this, owner, city, false);
        }
        Simulation::SpyOperations::return_with_loot(world, actor);
        if (work != -1) {
            Simulation::SpyOperations::notify(world, actor, 0x1bbd151d, false);
            Simulation::SpyOperations::notify_at(world, city.key.owner, 0x8d6c281a, actor.operations.location);
        }
        return work;
    });
}

} // namespace GameCore::Unit::Operations

namespace Simulation::SpyOperations {

// Linux XP2 RVA 0x2885a70
bool AreAnyPillaged(const GameCore::City::Instance& city, Id type) {
    const auto& manager = district_manager(city);
    for (const auto* district : manager.districts) {
        if (!district || manager.world.plots.at(district->plot).city_id != city.key.id) continue;
        if (district->GetType() == type && district->IsPillaged()) return true;
    }
    return false;
}

} // namespace Simulation::SpyOperations

namespace GameCore::Rules::Espionage::Shared {

// Linux XP2 RVA 0x2877900
Simulation::SpyOperations::Id Instance::SpawnRebelPartisans(const GameCore::City::Instance& city, Simulation::SpyOperations::Id level, const GameCore::Map::IInstance::Plot* plot) {
    auto& state = Simulation::SpyOperations::grants(*this);
    const auto& barbarians = state.game.lists.barbarians;
    if (barbarians.empty()) return 0;
    const auto center = plot ? plot->location : city.identity.location;
    Simulation::SpyOperations::Hash count = 0;
    for (const auto& row : rebellion_tags) {
        if (row.level != level) continue;
        for (Simulation::SpyOperations::Id i = 0; i < row.num_created; ++i) {
            std::vector<Simulation::SpyOperations::Hash> excluded;
            if (row.forbidden) excluded.push_back(*row.forbidden);
            excluded.push_back(GameCore::Utilities::MakeHash("UNITTYPE_MAJOR_CIV_ONLY"));
            if (!partisan_type) throw std::invalid_argument("missing external partisan unit choice");
            const auto type = partisan_type(city.key.owner, row.tag, excluded);
            if (type == -1) continue;
            auto* unit = state.InitUnit(barbarians.front(), type, center);
            if (!unit) throw std::invalid_argument("invalid partisan unit type");
            Simulation::PlotCoord destination = Simulation::Initialization::invalid;
            if (state.IsValidLocation(*unit, center, 0x20, &destination, 4) == 2) {
                state.Set(*unit, destination, false);
                state.players.at(unit->owner).movement.FinishUnitMoves(unit->id, state.reports);
                if (partisan_created) partisan_created(*unit, false);
                ++count;
            } else {
                Simulation::SpyOperations::damage_rules(*this).lifetime.Kill(unit, false, -1);
            }
        }
    }
    return Simulation::SpyOperations::Id(count);
}

} // namespace GameCore::Rules::Espionage::Shared

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db2370
bool SpyRecruitPartisans::HasDistrictsToRecruit(const GameCore::City::Instance* city) const {
    const auto type = Simulation::SpyOperations::target_type(*this);
    return city && type != -1 && !world.IsRequiredDistrictContaminated(city, type) &&
           !Simulation::SpyOperations::AreAnyPillaged(*city, type) && Simulation::SpyOperations::has_district(*city, type);
}

// Linux XP2 RVA 0x2db1d40
bool SpyRecruitPartisans::CanStart(const Manager& actor, const Simulation::SkipTurn::Operation&,
        std::optional<Simulation::PlotCoord> target, bool) const {
    const auto* city = Simulation::SpyOperations::owning_city(world, Simulation::SpyOperations::foreign_city(world, actor, target, false));
    const auto type = Simulation::SpyOperations::target_type(*this);
    if (type == -1 || !HasDistrictsToRecruit(city)) return false;
    return !world.target_plots ||
           Simulation::SpyOperations::list_target(*this, actor, Simulation::SpyOperations::district_manager(*city).GetDistrict(type, true), false);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbfae0
bool SpyRecruitPartisans::CanStart(const GameCore::Unit::Operations::Manager& actor, const Simulation::SkipTurn::Operation&,
        std::optional<Simulation::PlotCoord> target, bool) const {
    const auto* city = Simulation::SpyOperations::owning_city(world, Simulation::SpyOperations::foreign_city(world, actor, target, true));
    const auto type = Simulation::SpyOperations::target_type(*this);
    if (type == -1 || !HasDistrictsToRecruit(city)) return false;
    return !world.target_plots ||
           Simulation::SpyOperations::list_target(*this, actor, Simulation::SpyOperations::district_manager(*city).GetDistrict(type, true), true);
}

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db20d0
bool SpyRecruitPartisans::TurnStartCheck(Manager* actor) const {
    if (!actor) return false;
    const auto* city = Simulation::SpyOperations::current_city(world, *actor);
    if (!city) return false;
    // Both calls fall through to the deadline check, even after a reset to turn zero.
    if (Simulation::SpyOperations::allied(world, actor->context.owner, city->key.owner)) world.AbortMission(GetHash(), *actor);
    if (!HasDistrictsToRecruit(city)) world.AbortMission(GetHash(), *actor);
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2db22f0
void SpyRecruitPartisans::ResolveOperation(Manager&) const {}

// Linux XP2 RVA 0x2db2300
void SpyRecruitPartisans::PillageAllBuildingsInTile(Manager& actor) const {
    Simulation::SpyOperations::pillage_buildings(world, actor);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc0830
void SpyRecruitPartisans::PillageAllBuildingsInTile(GameCore::Unit::Operations::Manager& actor) const {
    Simulation::SpyOperations::pillage_buildings(world, actor);
}

// Linux XP2 RVA 0x2dbfda0
void SpyRecruitPartisans::ResolveOperation(GameCore::Unit::Operations::Manager& actor) const {
    Simulation::SpyOperations::Id level = 0;
    const auto check_loyalty = [&](const GameCore::City::Instance& city) {
        const auto* identities = world.placement.terrain.builder.game.identities;
        const auto maximum = identities ? identities->rules.maximum : Simulation::Identity::Rules{}.maximum;
        const auto threshold = Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(maximum / 2) * 256);
        level = 2 - (city.key.owner == city.identity.original_owner) + (city.identity.GetLoyalty() < threshold);
    };
    Simulation::SpyOperations::resolve(*this, actor, -1, [&](const GameCore::City::Instance& city, bool detected) {
        world.SpawnRebelPartisans(city, level, Simulation::SpyOperations::plots(world).map.GetPlot(actor.operations.location));
        const auto type = Simulation::SpyOperations::target_type(*this);
        PillageAllBuildingsInTile(actor);
        Simulation::SpyOperations::pillage_district(world, city, type, actor.operations.location);
        Simulation::SpyOperations::signal_success(*this, actor.context.owner, city, detected);
        if (detected) world.LevelUpSpy(actor);
        else Simulation::SpyOperations::return_with_loot(world, actor);
        Simulation::SpyOperations::notify(world, actor, 0xfb13594a, false);
        Simulation::SpyOperations::notify_at(world, city.key.owner, 0x65e11dd4, actor.operations.location);
        if (detected) Simulation::SpyOperations::escape(world, actor);
        return -1;
    }, check_loyalty);
}

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db36c0
bool SpySiphonFunds::CanStart(const Manager& actor, const Simulation::SkipTurn::Operation&,
        std::optional<Simulation::PlotCoord> target, bool) const {
    const auto* city = Simulation::SpyOperations::owning_city(world, Simulation::SpyOperations::foreign_city(world, actor, target, false));
    return Simulation::SpyOperations::district_target(*this, actor, city, true, false);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc0de0
bool SpySiphonFunds::CanStart(const GameCore::Unit::Operations::Manager& actor, const Simulation::SkipTurn::Operation&,
        std::optional<Simulation::PlotCoord> target, bool) const {
    const auto* city = Simulation::SpyOperations::owning_city(world, Simulation::SpyOperations::foreign_city(world, actor, target, true));
    // XP2 places the duplicate check inside the non-null result-map branch.
    return Simulation::SpyOperations::district_target(*this, actor, city, true, world.target_plots != nullptr);
}

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db3a90
bool SpySiphonFunds::TurnStartCheck(Manager* actor) const {
    if (!actor) return false;
    const auto* city = Simulation::SpyOperations::current_city(world, *actor);
    if (!city) return false;
    if (Simulation::SpyOperations::allied(world, actor->context.owner, city->key.owner)) {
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
    const auto total = Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(state.GetSiphonedGold()) + (Simulation::SpyOperations::Hash(yield >> 8) + 1) * GetTimeToComplete(*actor));
    if (total >= 2) state.ChangeSiphonedGold(Simulation::SpyOperations::Id(0u - total));
    return false;
}

// Linux XP2 RVA 0x2db3e20
void SpySiphonFunds::ResolveOperation(Manager& actor) const {
    Simulation::SpyOperations::resolve(*this, actor, 0, [&](const GameCore::City::Instance& city, bool detected) {
        auto& state = world.unit(actor);
        const auto amount = Simulation::SpyOperations::Id(0u - state.GetSiphonedGold());
        if (detected) {
            state.ChangeSiphonedGold(Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(amount) * 2));
            Simulation::SpyOperations::escape(world, actor);
        } else {
            const auto owner = actor.context.owner;
            Simulation::SpyOperations::grants(world).players.at(owner).treasury.ChangeGoldBalance(Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(amount) << 8));
            world.city_gold.at(&city).ChangeSiphonedGold(amount);
            Simulation::SpyOperations::signal_success(*this, owner, city, false);
            Simulation::SpyOperations::return_with_loot(world, actor);
            Simulation::SpyOperations::notify(world, actor, 0x9bb6e2cd, false);
            Simulation::SpyOperations::notify_at(world, city.key.owner, 0x03147265, actor.operations.location);
        }
        return amount;
    });
}

// Linux XP2 RVA 0x2db46b0
bool SpyStealTechBoost::CanStart(const Manager& actor, const Simulation::SkipTurn::Operation&,
        std::optional<Simulation::PlotCoord> target, bool visible) const {
    return Simulation::SpyOperations::tech_target(*this, actor, target, visible, false);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc11f0
bool SpyStealTechBoost::CanStart(const GameCore::Unit::Operations::Manager& actor, const Simulation::SkipTurn::Operation&,
        std::optional<Simulation::PlotCoord> target, bool visible) const {
    return Simulation::SpyOperations::tech_target(*this, actor, target, visible, true);
}

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db52e0
Simulation::SpyOperations::Id SpyStealTechBoost::FindBestBoostToSteal(const Simulation::UnitOperations::Registry& registry, Simulation::SpyOperations::Id owner, Simulation::SpyOperations::Id target) {
    const auto* handler = dynamic_cast<const SpyStealTechBoost*>(registry.GetHandlerFromHash(GetOperationHash()));
    return handler ? handler->BestBoostToSteal(owner, target) : -1;
}

// Linux XP2 RVA 0x2db5340
Simulation::SpyOperations::Id SpyStealTechBoost::BestBoostToSteal(Simulation::SpyOperations::Id owner, Simulation::SpyOperations::Id target) const {
    if (owner == -1 || target == -1) return -1;
    const auto& state = Simulation::SpyOperations::grants(world);
    const auto& game = state.techs;
    const auto& other = state.players.at(target).techs;
    const auto& self = state.players.at(owner).techs;
    Simulation::SpyOperations::Id critical = -1, ordinary = -1;
    for (Simulation::SpyOperations::Id id = 0; id < game.GetNumTechs(); ++id) {
        if (!other.HasTech(game, id) && !other.HasBoostBeenTriggered(game, id)) continue;
        if (self.HasTech(game, id) || self.HasBoostBeenTriggered(game, id) || game.definitions[id].repeatable)
            continue;
        if (world.contacts.relations.critical_techs.contains(id)) critical = id;
        else ordinary = id;
    }
    return critical == -1 ? ordinary : critical;
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc1580
Simulation::SpyOperations::Id SpyStealTechBoost::BestBoostToSteal(Simulation::SpyOperations::Id owner, Simulation::SpyOperations::Id target) const {
    if (owner == -1 || target == -1) return -1;
    return world.contacts.relations.FindBestTechtoStealFromPlayer(owner, target);
}

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db5500
Simulation::SpyOperations::Id SpyStealTechBoost::StealBoosts(Manager& actor) const {
    const auto owner = actor.context.owner;
    const auto* city = Simulation::SpyOperations::current_city(world, actor);
    if (!city) return -1;
    const auto extra = world.players.at(owner).GetExtraStealTechBoosts();
    auto& state = Simulation::SpyOperations::grants(world);
    auto& self = state.players.at(owner);
    Simulation::SpyOperations::Id first = -1;
    for (Simulation::SpyOperations::Id i = -1; i < extra; ++i) {
        const auto tech = FindBestBoostToSteal(world.registry, owner, city->key.owner);
        if (tech == -1) continue;
        if (i == -1) first = tech;
        self.techs.TriggerBoost(state.techs, tech, 4, self.research_effects);
        Simulation::SpyOperations::notify(world, actor, 0x02166460, false);
        Simulation::SpyOperations::notify_at(world, city->key.owner, 0x94c75967, actor.operations.location);
    }
    return first;
}

// Linux XP2 RVA 0x2db4b40
bool SpyStealTechBoost::TurnStartCheck(Manager* actor) const {
    if (!actor) return false;
    const auto* city = Simulation::SpyOperations::current_city(world, *actor);
    if (!city) return false;
    if (Simulation::SpyOperations::allied(world, actor->context.owner, city->key.owner) ||
        BestBoostToSteal(actor->context.owner, Simulation::SpyOperations::plot_owner(world, *actor)) == -1) {
        world.AbortMission(GetHash(), *actor);
        return true;
    }
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2db4ea0
void SpyStealTechBoost::ResolveOperation(Manager& actor) const {
    Simulation::SpyOperations::resolve(*this, actor, -1, [&](const GameCore::City::Instance& city, bool detected) {
        if (detected) {
            const auto tech = BestBoostToSteal(actor.context.owner, city.key.owner);
            world.unit(actor).SetStolenBoost(tech);
            Simulation::SpyOperations::escape(world, actor);
            return tech;
        }
        const auto tech = StealBoosts(actor);
        Simulation::SpyOperations::signal_success(*this, actor.context.owner, city, false);
        Simulation::SpyOperations::return_with_loot(world, actor);
        return tech;
    });
}

// Linux XP2 RVA 0x2db2800
void SpySabotageProduction::Start(Manager& actor, const Node&, Simulation::SkipTurn::StartData& data) const {
    Simulation::SpyOperations::begin_district_mission(*this, actor, data);
}

// Linux XP2 RVA 0x2db2960
bool SpySabotageProduction::Update(Manager& actor, const Node&, Simulation::SkipTurn::ProcessingData& data) const {
    Simulation::SpyOperations::finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2db2980
bool SpySabotageProduction::CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2db2a90
Simulation::SpyOperations::Id SpySabotageProduction::GetTimeToComplete(const Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2db3520
bool SpySabotageProduction::Deactivate(Manager& actor, const Node& node) const {
    Simulation::SpyOperations::deactivate_mission(world, actor);
    return BaseHandler::Deactivate(actor, node);
}

// Linux XP2 RVA 0x2dae930
void SpyDisruptRocketry::Start(Manager& actor, const Node&, Simulation::SkipTurn::StartData& data) const {
    Simulation::SpyOperations::begin_district_mission(*this, actor, data);
}

// Linux XP2 RVA 0x2daea80
bool SpyDisruptRocketry::Update(Manager& actor, const Node&, Simulation::SkipTurn::ProcessingData& data) const {
    Simulation::SpyOperations::finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2daeaa0
bool SpyDisruptRocketry::CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2daebe0
Simulation::SpyOperations::Id SpyDisruptRocketry::GetTimeToComplete(const Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2daf670
bool SpyDisruptRocketry::Deactivate(Manager& actor, const Node& node) const {
    Simulation::SpyOperations::deactivate_mission(world, actor);
    return BaseHandler::Deactivate(actor, node);
}

// Linux XP2 RVA 0x2db0490
void SpyGreatWorkHeist::Start(Manager& actor, const Node&, Simulation::SkipTurn::StartData& data) const {
    Simulation::SpyOperations::begin_district_mission(*this, actor, data);
}

// Linux XP2 RVA 0x2db05d0
bool SpyGreatWorkHeist::Update(Manager& actor, const Node&, Simulation::SkipTurn::ProcessingData& data) const {
    Simulation::SpyOperations::finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2db05f0
bool SpyGreatWorkHeist::CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2db0700
Simulation::SpyOperations::Id SpyGreatWorkHeist::GetTimeToComplete(const Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2db12d0
bool SpyGreatWorkHeist::Deactivate(Manager& actor, const Node& node) const {
    Simulation::SpyOperations::deactivate_mission(world, actor);
    return BaseHandler::Deactivate(actor, node);
}

// Linux XP2 RVA 0x2db1f60
void SpyRecruitPartisans::Start(Manager& actor, const Node&, Simulation::SkipTurn::StartData& data) const {
    Simulation::SpyOperations::begin_district_mission(*this, actor, data);
}

// Linux XP2 RVA 0x2db20a0
bool SpyRecruitPartisans::Update(Manager& actor, const Node&, Simulation::SkipTurn::ProcessingData& data) const {
    Simulation::SpyOperations::finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2db20c0
bool SpyRecruitPartisans::CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2db21e0
Simulation::SpyOperations::Id SpyRecruitPartisans::GetTimeToComplete(const Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2db2410
bool SpyRecruitPartisans::Deactivate(Manager& actor, const Node& node) const {
    Simulation::SpyOperations::deactivate_mission(world, actor);
    return BaseHandler::Deactivate(actor, node);
}

// Linux XP2 RVA 0x2db3900
void SpySiphonFunds::Start(Manager& actor, const Node&, Simulation::SkipTurn::StartData& data) const {
    Simulation::SpyOperations::begin_district_mission(*this, actor, data);
}

// Linux XP2 RVA 0x2db3a60
bool SpySiphonFunds::Update(Manager& actor, const Node&, Simulation::SkipTurn::ProcessingData& data) const {
    Simulation::SpyOperations::finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2db3a80
bool SpySiphonFunds::CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2db3c30
Simulation::SpyOperations::Id SpySiphonFunds::GetTimeToComplete(const Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2db4510
bool SpySiphonFunds::Deactivate(Manager& actor, const Node& node) const {
    Simulation::SpyOperations::deactivate_mission(world, actor);
    return BaseHandler::Deactivate(actor, node);
}

// Linux XP2 RVA 0x2db49b0
void SpyStealTechBoost::Start(Manager& actor, const Node&, Simulation::SkipTurn::StartData& data) const {
    Simulation::SpyOperations::begin_district_mission(*this, actor, data);
}

// Linux XP2 RVA 0x2db4b10
bool SpyStealTechBoost::Update(Manager& actor, const Node&, Simulation::SkipTurn::ProcessingData& data) const {
    Simulation::SpyOperations::finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2db4b30
bool SpyStealTechBoost::CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2db4c50
Simulation::SpyOperations::Id SpyStealTechBoost::GetTimeToComplete(const Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2db5840
bool SpyStealTechBoost::Deactivate(Manager& actor, const Node& node) const {
    Simulation::SpyOperations::deactivate_mission(world, actor);
    return BaseHandler::Deactivate(actor, node);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Rules::Espionage::Shared {

// Linux XP2 RVA 0x2be90e0
bool Instance::ArePoliceInPosition(const GameCore::Unit::Operations::Manager& actor) const {
    const auto* city = Simulation::SpyOperations::current_city(*this, actor);
    if (!city) return false;
    const auto route = units.at(actor.context.owner).at(actor.context.unit_id).GetEscapeRoute();
    const auto& defs = Simulation::SpyOperations::plots(*this).defs;
    Simulation::SpyOperations::Id longest = 0;
    for (Simulation::SpyOperations::Id i = 0; i < std::ssize(defs.districts); ++i)
        longest = std::max(longest, types.GetTravelTime(i));
    if (!longest) return false;
    const auto view = Simulation::SpyOperations::district_view(*city, Simulation::SpyOperations::district_manager(*city));
    Simulation::World::EventChoices choices;
    for (Simulation::SpyOperations::Id i = 0; i < std::ssize(defs.districts); ++i) {
        if (!view.HasDistrict(defs, i, true, true)) continue;
        const auto time = types.GetTravelTime(i);
        if (time > 0) choices.weights.push_back({i, Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(longest) + 1 - time)});
    }
    // The district specialization at 0x2bea460 also draws with an empty list and returns zero.
    return route == choices.ChooseByWeight(Simulation::SpyOperations::grants(*this).game.gameplay);
}

// Linux XP2 RVA 0x2be92d0
void Instance::AwardLoot(GameCore::Unit::Operations::Manager& actor) {
    const auto* city = Simulation::SpyOperations::current_city(*this, actor);
    if (!city) return;
    const auto& spy = unit(actor);
    const auto owner = actor.context.owner;
    auto& roster = Simulation::SpyOperations::grants(*this);
    Simulation::SpyOperations::Hash operation;
    if (spy.GetSiphonedGold() > 0) {
        roster.players.at(owner).treasury.ChangeGoldBalance(Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(spy.GetSiphonedGold()) << 8));
        city_gold.at(city).ChangeSiphonedGold(spy.GetSiphonedGold());
        operation = GameCore::Unit::Operations::SpySiphonFunds::GetOperationHash();
    } else if (spy.GetStolenBoost() != -1) {
        auto& player = roster.players.at(owner);
        player.techs.TriggerBoost(roster.techs, spy.GetStolenBoost(), 4, player.research_effects);
        operation = GameCore::Unit::Operations::SpyStealTechBoost::GetOperationHash();
    } else if (spy.GetStolenGreatWork() != -1) {
        const auto& recipient = culture.at(owner);
        Simulation::SpyOperations::RemoveGreatWork(Simulation::SpyOperations::great_works(*this, *city), spy.GetStolenGreatWork(), recipient.culture);
        recipient.AddGreatWork(spy.GetStolenGreatWork());
        operation = GameCore::Unit::Operations::SpyGreatWorkHeist::GetOperationHash();
    } else return;
    Simulation::SpyOperations::signal_success(*this, operation, owner, *city, true);
    LevelUpSpy(actor);
}

// Linux XP2 RVA 0x2be8ba0
void Instance::ResolveEscape(GameCore::Unit::Operations::Manager& actor) {
    const auto* plot = Simulation::SpyOperations::tile(*this, actor.operations.location);
    if (!plot) return;
    const auto* city = Simulation::SpyOperations::owning_city(*this, plot);
    auto& spy = unit(actor);
    auto& xp = spy.spy.experience;
    const auto owner = actor.context.owner;
    auto& player = players.at(owner);
    spy.SetIsEscaping(false);
    auto result = GetEscapeResult(spy, nullptr, ArePoliceInPosition(actor));
    if (Simulation::TeleportOperations::IsCity(*plot, Simulation::SpyOperations::plots(*this).defs) && IsMinor(plot->owner) && result == 1)
        result = 0;
    if (result == 0 || result == 1) {
        if (!city) throw std::invalid_argument("spy escape requires an owning city");
        AwardCounterYield(&spy, city->key.owner);
        const auto operation = Simulation::TeleportOperations::GetOperation(actor.operations);
        if (result == 0) KillSpy(operation, actor, nullptr);
        else CaptureSpy(operation, actor, nullptr);
    } else if (result == 2) {
        AwardLoot(actor);
        const auto travel = types.GetTravelTime(spy.GetEscapeRoute());
        Simulation::SpyOperations::notify_at(*this, owner, 0x18051474, actor.operations.location);
        if (!city) throw std::invalid_argument("spy escape requires an owning city");
        Simulation::SpyOperations::notify_at(*this, city->key.owner, 0x18051474, city->identity.location);
        const auto turn = actor.context.turn;
        if (auto home = player.capital()) {
            const auto type = Simulation::SpyOperations::grants(*this).types.at(xp.unit.type).hash;
            player.MoveSpyOffMap(spy.spy, type, Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(turn) + travel), *home);
        } else {
            player.destroy(spy.spy, true, -1);
        }
    } else {
        JumpToCityCenter(actor, UINT32_MAX);
    }
    actor.SetActivityType(Simulation::SkipTurn::awake);
    if (city) {
        const auto level = Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(xp.GetLevel()) + xp.can_promote);
        player.UpdateWithEscapeResult(xp.GetVeteranName(), Simulation::TeleportOperations::GetOperation(actor.operations),
                                      city->key, result, level);
    }
    spy.SetOperation(UINT32_MAX);
}

} // namespace GameCore::Rules::Espionage::Shared

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aea60
bool KillEmergencyTargetSpyInCity::Initialize(Simulation::Modifiers::Object source) {
    owner = std::move(source);
    return true;
}

// Linux XP2 RVA 0x23aeac0
bool KillEmergencyTargetSpyInCity::Apply(GameCore::Rules::Espionage::Shared::Instance& world, Simulation::Modifiers::Collections::DiplomaticRoster& groups,
                                         const GameCore::City::Instance& city) const {
    const auto key = groups.EmergencyFor(owner);
    if (!key) return false;
    auto* event = groups.emergencies.EditEmergency(*key);
    if (!event) return true;
    auto& roster = Simulation::SpyOperations::grants(world);
    for (auto entry : roster.occupants.GetUnits(city.identity.location, 2)) {
        if (entry.owner == -1 || entry.id == UINT32_MAX) continue;
        const auto* unit = roster.players.at(entry.owner).FindByID(entry.id);
        if (unit && unit->owner == event->target)
            world.CaptureSpy(Simulation::TeleportOperations::GetOperation(unit->GetEspionage()), world.manager(unit->owner, unit->id), nullptr);
    }
    return true;
}

// Linux XP2 RVA 0x23aec60
bool KillEmergencyTargetSpyInCity::Remove() const { return false; }

// Linux XP2 RVA 0x23aec70
bool KillEmergencyTargetSpyInCity::SupportsRemove() const { return false; }

} // namespace GameEffects::Effects

namespace Simulation::SpyOperations {

// Linux XP2 RVA 0x2704970
Id Types::GetTravelTime(Id district) const { return district_travel.at(district); }

} // namespace Simulation::SpyOperations

namespace GameCore::Unit {

// Linux XP2 RVA 0x24223c0
void Espionage::ChangeEstablishInCityTimeReduction(Simulation::SpyOperations::Id delta) {
    establish_reduction = Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(establish_reduction) + delta);
}

// Linux XP2 RVA 0x2bea440
Simulation::SpyOperations::Id Espionage::GetEstablishInCityTimeReduction() const { return establish_reduction; }

// Linux XP2 RVA 0x242cc80
void Espionage::ChangeCounterSpyAdjacentLevelBoost(Simulation::SpyOperations::Id delta) {
    adjacent_level_boost = Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(adjacent_level_boost) + delta);
}

// Linux XP2 RVA 0x2bea390
Simulation::SpyOperations::Id Espionage::GetCounterSpyAdjacentLevelBoost() const { return adjacent_level_boost; }

// Linux XP2 RVA 0x242cca0
void Espionage::SetCounterSpyEntireCity(bool value) { counterspy_entire_city = value; }

// Linux XP2 RVA 0x2bea160
bool Espionage::IsCounterspyEntireCity() const { return counterspy_entire_city; }

} // namespace GameCore::Unit

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2347b50
bool AdjustCitySpyBonus::Initialize(Simulation::SpyOperations::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2347bd0
bool AdjustCitySpyBonus::Apply(GameCore::City::Instance& city) const {
    city.ChangeEspionageDefenseBonus(amount);
    return true;
}

// Linux XP2 RVA 0x2347bf0
bool AdjustCitySpyBonus::Remove(GameCore::City::Instance& city) const {
    city.ChangeEspionageDefenseBonus(Simulation::SpyOperations::Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x234adf0
bool AdjustDistrictWithinOneHexEspionageDefenseBonus::Initialize(Simulation::SpyOperations::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234ae70
bool AdjustDistrictWithinOneHexEspionageDefenseBonus::Apply(Simulation::DistrictWork& district) const {
    district.ChangeWithinOneHexEspionageDefenseBonus(amount);
    return true;
}

// Linux XP2 RVA 0x234ae90
bool AdjustDistrictWithinOneHexEspionageDefenseBonus::Remove(Simulation::DistrictWork& district) const {
    district.ChangeWithinOneHexEspionageDefenseBonus(Simulation::SpyOperations::Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x236d1b0
bool GrantSpy::Initialize(Simulation::SpyOperations::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236d230
bool GrantSpy::Apply(GameCore::Player::Espionage& player) const {
    if (player.major) player.ChangeSpyCapacity(amount);
    return true;
}

// Linux XP2 RVA 0x236d270
bool GrantSpy::Remove(GameCore::Player::Espionage& player) const {
    player.ChangeSpyCapacity(Simulation::SpyOperations::Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x2350070
bool AdjustPlayerSpyBonus::Initialize(Simulation::SpyOperations::Id amount_q8, bool offensive) {
    amount = amount_q8 >> 8;
    offense = offensive;
    return true;
}

// Linux XP2 RVA 0x2350120
bool AdjustPlayerSpyBonus::Apply(GameCore::Player::Espionage& player) const {
    if (offense) player.ChangeGlobalOffenseBonus(amount);
    else player.ChangeGlobalDefenseBonus(amount);
    return true;
}

// Linux XP2 RVA 0x2350160
bool AdjustPlayerSpyBonus::Remove(GameCore::Player::Espionage& player) const {
    if (offense) player.ChangeGlobalOffenseBonus(Simulation::SpyOperations::Id(0u - amount));
    else player.ChangeGlobalDefenseBonus(Simulation::SpyOperations::Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x23501c0
bool AdjustPlayerStealTechBoosts::Initialize(Simulation::SpyOperations::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2350240
bool AdjustPlayerStealTechBoosts::Apply(GameCore::Player::Espionage& player) const {
    player.ChangeExtraStealTechBoosts(amount);
    return true;
}

// Linux XP2 RVA 0x2350260
bool AdjustPlayerStealTechBoosts::Remove(GameCore::Player::Espionage& player) const {
    player.ChangeExtraStealTechBoosts(Simulation::SpyOperations::Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x234b5e0
bool AdjustEscapeBoost::Initialize(Simulation::SpyOperations::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234b680
bool AdjustEscapeBoost::Apply(GameCore::Unit::Espionage& unit) const {
    unit.ChangeEscapeBoost(amount);
    return true;
}

// Linux XP2 RVA 0x234b6a0
bool AdjustEscapeBoost::Remove(GameCore::Unit::Espionage& unit) const {
    unit.ChangeEscapeBoost(Simulation::SpyOperations::Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x23ce1b0
bool AdjustBoostAllSpies::Initialize(Simulation::SpyOperations::Id amount_q8, bool defensive) {
    amount = amount_q8 >> 8;
    defense = defensive;
    return true;
}

// Linux XP2 RVA 0x23ce270
bool AdjustBoostAllSpies::Apply(GameCore::Unit::Espionage& unit) const {
    if (defense) unit.ChangeNerfAllEnemySpies(amount);
    else unit.ChangeBoostAllSpies(amount);
    return true;
}

// Linux XP2 RVA 0x23ce2b0
bool AdjustBoostAllSpies::Remove(GameCore::Unit::Espionage& unit) const {
    if (defense) unit.ChangeNerfAllEnemySpies(Simulation::SpyOperations::Id(0u - amount));
    else unit.ChangeBoostAllSpies(Simulation::SpyOperations::Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x234e380
bool AdjustPlayerCounterSpyYieldAwardPerLevel::Initialize(Simulation::SpyOperations::Id yield_index, Simulation::SpyOperations::Id amount_q8, Simulation::SpyOperations::Id per_levels_q8) {
    amount = amount_q8 >> 8;
    per_levels = per_levels_q8 >> 8;
    yield = yield_index;
    return true;
}

// Linux XP2 RVA 0x234e480
bool AdjustPlayerCounterSpyYieldAwardPerLevel::Apply(GameCore::Player::Espionage& player) const {
    player.AddCounterSpyYieldAwardPerLevel(yield, amount, per_levels);
    return true;
}

// Linux XP2 RVA 0x234e4b0
bool AdjustPlayerCounterSpyYieldAwardPerLevel::Remove(GameCore::Player::Espionage& player) const {
    player.RemoveCounterSpyYieldAwardPerLevel(yield, amount, per_levels);
    return true;
}

// Linux XP2 RVA 0x23509b0
bool AdjustPlayerTargetCitySpyYieldPercent::Initialize(Simulation::SpyOperations::Id yield_index, Simulation::SpyOperations::Id percent_q8) {
    percent = percent_q8 >> 8;
    yield = yield_index;
    return true;
}

// Linux XP2 RVA 0x2350a70
bool AdjustPlayerTargetCitySpyYieldPercent::Apply(GameCore::Player::Espionage& player) const {
    player.ChangeTargetCitySpyYieldPercent(yield, percent);
    return true;
}

// Linux XP2 RVA 0x2350a90
bool AdjustPlayerTargetCitySpyYieldPercent::Remove(GameCore::Player::Espionage& player) const {
    player.ChangeTargetCitySpyYieldPercent(yield, Simulation::SpyOperations::Id(0u - percent));
    return true;
}

// Linux XP2 RVA 0x2354370
bool AdjustSpyOperationChance::Initialize(Simulation::SpyOperations::Hash type, Simulation::SpyOperations::Id amount_q8, bool offense) {
    operation = type;
    offensive = offense;
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2354460
bool AdjustSpyOperationChance::Apply(GameCore::Unit::Espionage& unit) const {
    unit.AddEspionageBonus(operation, offensive, amount);
    return true;
}

// Linux XP2 RVA 0x2354490
bool AdjustSpyOperationChance::Remove(GameCore::Unit::Espionage& unit) const {
    unit.RemoveEspionageBonus(operation, offensive, amount);
    return true;
}

// Linux XP2 RVA 0x23544e0
bool AdjustSpyOperationTime::Initialize(Simulation::SpyOperations::Hash type, Simulation::SpyOperations::Id reduction_percent_q8) {
    operation = type;
    reduction = reduction_percent_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23545a0
bool AdjustSpyOperationTime::Apply(GameCore::Unit::Espionage& unit) const {
    unit.AddEspionageTimeReduction(operation, reduction);
    return true;
}

// Linux XP2 RVA 0x23545c0
bool AdjustSpyOperationTime::Remove(GameCore::Unit::Espionage& unit) const {
    unit.RemoveEspionageTimeReduction(operation, reduction);
    return true;
}

// Linux XP2 RVA 0x23a8740
bool AdjustSpyOffensiveOperationTime::Initialize(Simulation::SpyOperations::Id reduction_percent_q8) {
    reduction = reduction_percent_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a87c0
bool AdjustSpyOffensiveOperationTime::Apply(GameCore::Unit::Espionage& unit) const {
    const auto& definitions = unit.types.definitions;
    for (Simulation::SpyOperations::Hash i = 0; i < definitions.size(); ++i) {
        const auto& row = *definitions.At(i);
        if (row.IsOffensive()) unit.AddEspionageTimeReduction(row.GetCollectionIndex(), reduction);
    }
    return true;
}

// Linux XP2 RVA 0x23a8850
bool AdjustSpyOffensiveOperationTime::Remove(GameCore::Unit::Espionage& unit) const {
    const auto& definitions = unit.types.definitions;
    for (Simulation::SpyOperations::Hash i = 0; i < definitions.size(); ++i) {
        const auto& row = *definitions.At(i);
        if (row.IsOffensive()) unit.RemoveEspionageTimeReduction(row.GetCollectionIndex(), reduction);
    }
    return true;
}

// Linux XP2 RVA 0x2354270
bool AdjustSpyEstablishTime::Initialize(Simulation::SpyOperations::Id reduction_percent_q8) {
    reduction = reduction_percent_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2354310
bool AdjustSpyEstablishTime::Apply(GameCore::Unit::Espionage& unit) const {
    unit.ChangeEstablishInCityTimeReduction(reduction);
    return true;
}

// Linux XP2 RVA 0x2354330
bool AdjustSpyEstablishTime::Remove(GameCore::Unit::Espionage& unit) const {
    unit.ChangeEstablishInCityTimeReduction(Simulation::SpyOperations::Id(0u - reduction));
    return true;
}

// Linux XP2 RVA 0x23d6c40
bool AdjustSpyCounterspyAdjacentLevelBoost::Initialize(Simulation::SpyOperations::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d6ce0
bool AdjustSpyCounterspyAdjacentLevelBoost::Apply(GameCore::Unit::Espionage& unit) const {
    unit.ChangeCounterSpyAdjacentLevelBoost(amount);
    return true;
}

// Linux XP2 RVA 0x23d6d00
bool AdjustSpyCounterspyAdjacentLevelBoost::Remove(GameCore::Unit::Espionage& unit) const {
    unit.ChangeCounterSpyAdjacentLevelBoost(Simulation::SpyOperations::Id(0u - amount));
    return true;
}

// Linux XP2 RVA 0x23d6d40
bool AdjustSpyCounterspyEntireCity::Initialize(bool entire_city) {
    enabled = entire_city;
    return true;
}

// Linux XP2 RVA 0x23d6dc0
bool AdjustSpyCounterspyEntireCity::Apply(GameCore::Unit::Espionage& unit) const {
    unit.SetCounterSpyEntireCity(enabled);
    return true;
}

// Linux XP2 RVA 0x23d6de0
bool AdjustSpyCounterspyEntireCity::Remove(GameCore::Unit::Espionage& unit) const {
    unit.SetCounterSpyEntireCity(!enabled);
    return true;
}

} // namespace GameEffects::Effects

namespace GameCore::Rules::Espionage::Shared {

// Linux XP2 RVA 0x2be99f0
Simulation::SpyOperations::Id Instance::GetTravelTime(const GameCore::Unit::Operations::Manager*, const GameCore::City::Instance* city) const {
    Simulation::SpyOperations::Id turns = 100;
    if (city) {
        const auto& manager = Simulation::SpyOperations::district_manager(*city);
        const auto view = Simulation::SpyOperations::district_view(*city, manager);
        const auto& defs = manager.world.defs;
        for (Simulation::SpyOperations::Hash i = 0; i < defs.districts.size(); ++i) {
            if (!view.HasDistrict(defs, i, true, true)) continue;
            const auto time = types.GetTravelTime(i);
            if (time >= 0) turns = std::min(turns, time);
        }
    }
    return Simulation::AdjustWholeForGameSpeed(Simulation::SpyOperations::grants(*this).economic, turns);
}

// Linux XP2 RVA 0x2be9ab0
Simulation::SpyOperations::Id Instance::GetEstablishInCityTime(const GameCore::Unit::Operations::Manager* actor, const GameCore::City::Instance* city) const {
    if (!actor || !city || actor->context.owner == city->key.owner) return 0;
    const auto* def = types.definitions.Find(GameCore::Unit::Operations::SpyTravelNewCity::GetOperationHash());
    if (!def) return 0;
    auto turns = types.GetTurns(def->GetCollectionIndex());
    const auto& state = units.at(actor->context.owner).at(actor->context.unit_id);
    const auto reduction = std::min(100, state.GetEstablishInCityTimeReduction());
    if (reduction > 0) turns = Simulation::SpyOperations::Id((100u - reduction) * Simulation::SpyOperations::Hash(turns)) / 100;
    return Simulation::AdjustWholeForGameSpeed(Simulation::SpyOperations::grants(*this).economic, turns);
}

} // namespace GameCore::Rules::Espionage::Shared

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db58f0
bool SpyTravelNewCity::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2db5920
std::unique_ptr<SpyTravelNewCity> SpyTravelNewCity::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpyTravelNewCity>(world);
}

// Linux XP2 RVA 0x2db5990
Simulation::SpyOperations::Id SpyTravelNewCity::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db59c0
SpyTravelNewCity::SpyTravelNewCity(GameCore::Rules::Espionage::Shared::Instance& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x2db6360
Simulation::SpyOperations::Hash SpyTravelNewCity::GetOperationHash() { return 0xb2cca377; }

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc15e0
bool SpyTravelNewCity::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dc1610
std::unique_ptr<SpyTravelNewCity> SpyTravelNewCity::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpyTravelNewCity>(world);
}

// Linux XP2 RVA 0x2dc1680
Simulation::SpyOperations::Id SpyTravelNewCity::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc16b0
SpyTravelNewCity::SpyTravelNewCity(GameCore::Rules::Espionage::Shared::Instance& state) : GameCore::Unit::Operations::SpyTravelNewCity(state) {}

// Linux XP2 RVA 0x2dc1be0
Simulation::SpyOperations::Hash SpyTravelNewCity::GetOperationHash() { return 0xb2cca377; }

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db5ff0
std::shared_ptr<Simulation::SkipTurn::Parameters> SpyTravelNewCity::MakeParameters() const {
    return std::make_shared<GameCore::SharedParameters::SingleLocation>();
}

// Linux XP2 RVA 0x2db6390
GameCore::SharedParameters::SingleLocation* SpyTravelNewCity::EditParameters(Simulation::SkipTurn::Parameters* params) const {
    return dynamic_cast<GameCore::SharedParameters::SingleLocation*>(params);
}

// Linux XP2 RVA 0x2db63a0
const GameCore::SharedParameters::SingleLocation* SpyTravelNewCity::GetParameters(const Simulation::SkipTurn::Parameters* params) const {
    return dynamic_cast<const GameCore::SharedParameters::SingleLocation*>(params);
}

// Linux XP2 RVA 0x2dadb30
bool SpyCounterspy::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dadb60
std::unique_ptr<SpyCounterspy> SpyCounterspy::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpyCounterspy>(world);
}

// Linux XP2 RVA 0x2dadbd0
Simulation::SpyOperations::Id SpyCounterspy::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dadc00
SpyCounterspy::SpyCounterspy(GameCore::Rules::Espionage::Shared::Instance& state) : SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x2dae570
Simulation::SpyOperations::Hash SpyCounterspy::GetOperationHash() { return 0x886ffcd1; }

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dba570
bool SpyCounterspy::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dba5a0
std::unique_ptr<SpyCounterspy> SpyCounterspy::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpyCounterspy>(world);
}

// Linux XP2 RVA 0x2dba610
Simulation::SpyOperations::Id SpyCounterspy::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dba640
SpyCounterspy::SpyCounterspy(GameCore::Rules::Espionage::Shared::Instance& state) : GameCore::Unit::Operations::SpyCounterspy(state) {}

// Linux XP2 RVA 0x2dbaa20
Simulation::SpyOperations::Hash SpyCounterspy::GetOperationHash() { return 0x886ffcd1; }

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dae0e0
std::shared_ptr<Simulation::SkipTurn::Parameters> SpyCounterspy::MakeParameters() const {
    return std::make_shared<GameCore::SharedParameters::SingleLocation>();
}

// Linux XP2 RVA 0x2dae5c0
GameCore::SharedParameters::SingleLocation* SpyCounterspy::EditParameters(Simulation::SkipTurn::Parameters* params) const {
    return dynamic_cast<GameCore::SharedParameters::SingleLocation*>(params);
}

// Linux XP2 RVA 0x2dae5d0
const GameCore::SharedParameters::SingleLocation* SpyCounterspy::GetParameters(const Simulation::SkipTurn::Parameters* params) const {
    return dynamic_cast<const GameCore::SharedParameters::SingleLocation*>(params);
}

} // namespace GameCore::Unit::Operations

namespace Simulation::SpyOperations {

namespace {
bool valid_placement(const GameCore::Rules::Espionage::Shared::Instance& world, const GameCore::Unit::Operations::Manager& actor, PlotCoord target) {
    if (actor.moves && actor.moves->placement_rules)
        return actor.moves->placement_rules->IsValidLocation(actor.unit, target, 1) == 1;
    if (actor.moves && actor.moves->validate)
        return actor.moves->validate(actor.unit, target, 1, nullptr, INT32_MAX, {}) == 1;
    return world.placement.placement(actor).IsValidLocation(actor.unit, target, 1) == 1;
}

bool travel_destination(const GameCore::Unit::Operations::SpyTravelNewCity& handler, const GameCore::Unit::Operations::Manager* actor,
                        PlotCoord target, bool allow_minor) {
    if (!actor || !target.IsValid() || !handler.CanUnitEverTeleport(actor)) return false;
    const auto& world = handler.world;
    const auto* city = world.placement.GetCityAt(target);
    if (!city) return false;
    const auto& slots = world.contacts.game.config.slots;
    const auto& other = slots.at(city->key.owner);
    const bool eligible = other.IsMajor() || (allow_minor && other.level == Contact::minor);
    // These branches return immediately, before comparing locations or validating placement.
    if (city->key.owner == actor->context.owner || other.team == -1) return true;
    const auto team = slots.at(actor->context.owner).team;
    if (team == -1) return true;
    return other.team != team && eligible && city->identity.location != actor->operations.location &&
           valid_placement(world, *actor, target);
}

bool travel_origin(const GameCore::Rules::Espionage::Shared::Instance& world, const GameCore::Unit::Operations::Manager& actor, std::optional<PlotCoord> origin) {
    if (!actor.unit.CanMove() || !origin) return false;
    const auto* plot = tile(world, *origin);
    return plot && TeleportOperations::IsCity(*plot, plots(world).defs);
}

bool counter_origin(const GameCore::Rules::Espionage::Shared::Instance& world, const GameCore::Unit::Operations::Manager& actor,
                    std::optional<PlotCoord> origin, bool expansion) {
    const auto& types = grants(world).types;
    if (Hash(actor.unit.type) < types.size() && !IsSpy(types[actor.unit.type])) return false;
    if (!origin || !origin->IsValid()) return false;
    const auto* plot = tile(world, *origin);
    if (!plot || !TeleportOperations::IsCity(*plot, plots(world).defs) ||
        (expansion && GetOperation(actor.operations) != -1) || plot->owner != actor.context.owner)
        return false;
    const auto* current = tile(world, actor.operations.location);
    return current && TeleportOperations::IsCity(*current, plots(world).defs);
}

bool publish_targets(GameCore::Rules::Espionage::Shared::Instance& world, std::vector<Hash> targets) {
    if (targets.empty()) return false;
    *world.target_plots = std::move(targets);
    return true;
}
} // namespace

} // namespace Simulation::SpyOperations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db62a0
bool SpyTravelNewCity::MakeRequest(const Simulation::UnitOperations::Registry& registry, Simulation::PlotCoord location, Simulation::SkipTurn::Request& out) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return false;
    out.runtime_id = handler->GetType();
    out.parameters = handler->MakeParameters();
    dynamic_cast<GameCore::SharedParameters::SingleLocation&>(*out.parameters).SetAsLocation(location.x, location.y);
    return true;
}

// Linux XP2 RVA 0x2db6080
bool SpyTravelNewCity::CanUnitEverTeleport(const Manager* actor) const {
    const auto& types = Simulation::SpyOperations::grants(world).types;
    return actor && Simulation::SpyOperations::Hash(actor->unit.type) < types.size() && Simulation::TeleportOperations::IsSpy(types[actor->unit.type]);
}

// Linux XP2 RVA 0x2db60d0
bool SpyTravelNewCity::IsValidTeleportDestination(const Manager* actor, Simulation::PlotCoord target) const {
    return Simulation::SpyOperations::travel_destination(*this, actor, target, false);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc1a00
bool SpyTravelNewCity::IsValidTeleportDestination(const GameCore::Unit::Operations::Manager* actor, Simulation::PlotCoord target) const {
    return Simulation::SpyOperations::travel_destination(*this, actor, target, true);
}

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations {

bool SpyTravelNewCity::CheckTargets(const Manager& actor, const Simulation::SkipTurn::Operation& order) const {
    const auto* params = GetParameters(order.parameters.get());
    const auto dest = params ? params->AsLocation() : Simulation::Initialization::invalid;
    if (dest.IsValid()) {
        const auto* plot = Simulation::SpyOperations::tile(world, dest);
        return plot && plot->owner != -1 && !Simulation::SpyOperations::allied(world, plot->owner, actor.context.owner) &&
               IsValidTeleportDestination(&actor, dest);
    }
    if (!world.target_plots) return false;
    const auto& game = Simulation::SpyOperations::grants(world).game;
    std::vector<Simulation::SpyOperations::Hash> targets;
    for (const auto owner : game.lists.alive) {
        for (const auto id : game.players.at(owner).city_order) {
            const auto* city = world.placement.GetCity(owner, id);
            if (!city) continue;
            const auto* plot = Simulation::SpyOperations::plots(world).map.GetPlot(city->identity.location);
            if (plot && IsValidTeleportDestination(&actor, plot->location)) targets.push_back(plot->index);
        }
    }
    return Simulation::SpyOperations::publish_targets(world, std::move(targets));
}

// Linux XP2 RVA 0x2db59f0
bool SpyTravelNewCity::CanStart(const Manager& actor, const Simulation::SkipTurn::Operation& order,
        std::optional<Simulation::PlotCoord> origin, bool visible_only) const {
    if (!actor.operations.location.IsValid() || !CanUnitEverTeleport(&actor)) return false;
    return visible_only || (Simulation::SpyOperations::travel_origin(world, actor, origin) && CheckTargets(actor, order));
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc16e0
bool SpyTravelNewCity::CanStart(const GameCore::Unit::Operations::Manager& actor, const Simulation::SkipTurn::Operation& order,
        std::optional<Simulation::PlotCoord> origin, bool visible_only) const {
    if (!actor.operations.location.IsValid() || !CanUnitEverTeleport(&actor)) return false;
    return visible_only || (Simulation::SpyOperations::travel_origin(world, actor, origin) && Simulation::TeleportOperations::GetOperation(actor.operations) == -1 &&
                            CheckTargets(actor, order));
}

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db5d00
void SpyTravelNewCity::Start(Manager& actor, const Node& node, Simulation::SkipTurn::StartData&) const {
    const auto* params = GetParameters(node.parameters.get());
    if (!params) return;
    const auto dest = params->AsLocation();
    if (!dest.IsValid()) return;
    const auto* city = world.placement.GetCityAt(dest);
    if (!city) return;
    const auto previous = Simulation::SpyOperations::plot_owner(world, actor);
    const auto travel = world.GetTravelTime(&actor, city);
    const auto establish = world.GetEstablishInCityTime(&actor, city);
    auto& spy = world.unit(actor).spy;
    const auto type = Simulation::SpyOperations::grants(world).types.at(spy.experience.unit.type).hash;
    const auto arrival = Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(actor.context.turn) + travel + establish);
    world.players.at(actor.context.owner).MoveSpyOffMap(spy, type, arrival, dest);
    Simulation::SpyOperations::visibility(world, actor, previous);
    actor.Send({Simulation::SkipTurn::EventType::started, GetHash()});
}

// Linux XP2 RVA 0x2db5e50
bool SpyTravelNewCity::TurnStartCheck(Manager* actor) const {
    if (!actor) return false;
    const auto* city = Simulation::SpyOperations::current_city(world, *actor);
    if (!city) return false;
    if (Simulation::SpyOperations::allied(world, actor->context.owner, city->key.owner)) {
        world.AbortMission(GetHash(), *actor);
        return true;
    }
    auto& state = world.unit(*actor);
    if (state.GetOperationEndTurn() > actor->context.turn) return false;
    world.placement.SetUnit(*actor, state.GetOperationEndDestination(), 0, 0);
    Simulation::SpyOperations::end_mission(state);
    state.SetOperationEndDestination(Simulation::Initialization::invalid);
    Simulation::SpyOperations::finish_moves(*actor);
    return true;
}

// Linux XP2 RVA 0x2db5fc0
Simulation::SpyOperations::Id SpyTravelNewCity::GetTimeToComplete(const Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2dae3f0
bool SpyCounterspy::IsValidTeleportDestination(const Manager* actor, Simulation::PlotCoord target) const {
    if (!actor || !target.IsValid()) return false;
    const auto& districts = world.placement.districts;
    const auto* location = districts.map.GetPlot(target);
    if (!location || Simulation::SpyOperations::Hash(location->index) >= districts.plots.size()) return false;
    const auto* district = districts.GetDistrictAt(target);
    if (!district) return false;
    const auto* origin = Simulation::SpyOperations::tile(world, actor->operations.location);
    const auto& rules = Simulation::SpyOperations::plots(world);
    const auto& site = rules.plots.at(district->plot);
    // The district's owning city ID is mirrored by its plot in the placement view.
    if (!origin || site.city_id != Simulation::TeleportOperations::GetOwningCity(*origin).id ||
        site.wonder != -1 || !site.district || rules.defs.districts.at(site.GetDistrictType()).internal_only)
        return false;
    return Simulation::SpyOperations::valid_placement(world, *actor, target);
}

bool SpyCounterspy::CheckTargets(const Manager& actor, const Simulation::SkipTurn::Operation& order,
                                 Simulation::PlotCoord origin, bool expansion) const {
    const auto* params = GetParameters(order.parameters.get());
    const auto dest = params ? params->AsLocation() : Simulation::Initialization::invalid;
    if (dest.IsValid()) return IsValidTeleportDestination(&actor, dest);
    if (!world.target_plots) return false;
    const auto* city = world.placement.GetCityAt(origin);
    if (!city) return false;
    const auto& manager = Simulation::SpyOperations::district_manager(*city);
    const auto& rules = manager.world;
    std::vector<Simulation::SpyOperations::Hash> targets;
    for (const auto* district : manager.districts) {
        if (!district || rules.plots.at(district->plot).wonder != -1 || !district->state.complete ||
            manager.IsContaminated(district->GetType())) continue;
        if (expansion && world.DoesPlayerHaveMissionUnderwayAt(actor.context.owner,
                GameCore::Unit::Operations::XP1::SpyCounterspy::GetOperationType(world.registry), district->GetLocation(rules.map)))
            continue;
        if (!rules.defs.districts.at(district->GetType()).internal_only) targets.push_back(district->plot);
    }
    return Simulation::SpyOperations::publish_targets(world, std::move(targets));
}

// Linux XP2 RVA 0x2dadc30
bool SpyCounterspy::CanStart(const Manager& actor, const Simulation::SkipTurn::Operation& order,
        std::optional<Simulation::PlotCoord> origin, bool visible_only) const {
    if (!Simulation::SpyOperations::counter_origin(world, actor, origin, false)) return false;
    return visible_only || CheckTargets(actor, order, *origin, false);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dba670
bool SpyCounterspy::CanStart(const GameCore::Unit::Operations::Manager& actor, const Simulation::SkipTurn::Operation& order,
        std::optional<Simulation::PlotCoord> origin, bool visible_only) const {
    if (!Simulation::SpyOperations::counter_origin(world, actor, origin, true) ||
        world.contacts.game.config.slots.at(actor.context.owner).level == Simulation::Contact::minor) return false;
    return visible_only || CheckTargets(actor, order, *origin, true);
}

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dadf30
void SpyCounterspy::Start(Manager& actor, const Node& node, Simulation::SkipTurn::StartData& data) const {
    const auto* params = GetParameters(node.parameters.get());
    if (!params) return;
    const auto dest = params->AsLocation();
    if (!dest.IsValid()) return;
    actor.Send({Simulation::SkipTurn::EventType::started, GetHash()});
    world.placement.SetUnit(actor, dest, 0, 0);
    Simulation::SpyOperations::finish_moves(actor);
    const auto* def = world.types.definitions.Find(GetHash());
    if (!def) {
        data.remove = true;
        return;
    }
    const auto turns = Simulation::AdjustWholeForGameSpeed(Simulation::SpyOperations::grants(world).economic,
                                                world.types.GetTurns(def->GetCollectionIndex()));
    auto& state = world.unit(actor);
    state.SetOperation(GetHash());
    state.SetOperationEndTurn(Simulation::SpyOperations::Id(Simulation::SpyOperations::Hash(actor.context.turn) + turns));
    Simulation::SpyOperations::visibility(world, actor, Simulation::SpyOperations::plot_owner(world, actor));
    data.action = true;
    actor.Send({Simulation::SkipTurn::EventType::started, GetHash()});
}

// Linux XP2 RVA 0x2dae170
bool SpyCounterspy::Update(Manager& actor, const Node&, Simulation::SkipTurn::ProcessingData& data) const {
    Simulation::SpyOperations::finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2dae190
bool SpyCounterspy::CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2dae1a0
void SpyCounterspy::ResolveOperation(Manager* actor) const {
    if (!actor) return;
    const auto* plot = Simulation::SpyOperations::plots(world).map.GetPlot(actor->operations.location);
    if (!plot) return;
    const auto* city = Simulation::SpyOperations::current_city(world, *actor);
    if (city) world.JumpToCityCenter(*actor, UINT32_MAX);
    actor->SetActivityType(Simulation::SkipTurn::awake);
    if (city) world.ResetSpyData(*actor);
    auto& state = world.unit(*actor);
    Simulation::SpyOperations::end_mission(state);
    if (city) {
        const auto& xp = state.spy.experience;
        world.players.at(actor->context.owner).AddSpyMission(world.types, actor->context.turn,
            xp.unit.citizen_name, GetHash(), city->key, plot->index, 5, xp.GetLevel(), -1);
    }
}

// Linux XP2 RVA 0x2dae370
bool SpyCounterspy::TurnStartCheck(Manager* actor) const {
    if (!actor || world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(actor);
    return true;
}

// Linux XP2 RVA 0x2dae3c0
Simulation::SpyOperations::Id SpyCounterspy::GetTimeToComplete(const Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2dae510
bool SpyCounterspy::Deactivate(Manager& actor, const Node& node) const {
    world.JumpToCityCenter(actor, UINT32_MAX);
    actor.SetActivityType(Simulation::SkipTurn::awake);
    world.ResetSpyData(actor);
    return BaseHandler::Deactivate(actor, node);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc9ee0
Simulation::SpyOperations::Hash SpyBreachDam::GetOperationHash() { return 0xf4921fdc; }

// Linux XP2 RVA 0x2dc8dc0
SpyBreachDam::SpyBreachDam(GameCore::Rules::Espionage::Shared::Instance& state) : GameCore::Unit::Operations::SpyBaseHandler(state, GetOperationHash()) {}

// Linux XP2 RVA 0x2dc8d20
std::unique_ptr<SpyBreachDam> SpyBreachDam::Create(GameCore::Rules::Espionage::Shared::Instance& world) {
    return std::make_unique<SpyBreachDam>(world);
}

// Linux XP2 RVA 0x2dc8cf0
bool SpyBreachDam::Register(Simulation::UnitOperations::Registry& registry, GameCore::Rules::Espionage::Shared::Instance& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dc8d90
Simulation::SpyOperations::Id SpyBreachDam::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc9dc0
bool SpyBreachDam::HasDamToBreach(const GameCore::Unit::Operations::Manager&, const GameCore::City::Instance* city) const {
    const auto type = Simulation::SpyOperations::target_type(*this);
    if (!city || type == -1) return false;
    const auto& districts = Simulation::SpyOperations::district_manager(*city);
    const auto* district = districts.GetDistrict(type, true);
    if (!district || world.IsRequiredDistrictContaminated(city, type)) return false;
    const auto location = district->GetLocation(districts.world.map);
    return !districts.IsPillaged(type, location) && districts.IsComplete(type, location);
}

// Linux XP2 RVA 0x2dc8df0
bool SpyBreachDam::CanStart(const GameCore::Unit::Operations::Manager& actor, const Simulation::SkipTurn::Operation&,
        std::optional<Simulation::PlotCoord> target, bool) const {
    const auto* city = Simulation::SpyOperations::owning_city(world, Simulation::SpyOperations::foreign_city(world, actor, target, false));
    const auto type = Simulation::SpyOperations::target_type(*this);
    if (!city || type == -1) return false;
    const auto* district = Simulation::SpyOperations::district_manager(*city).GetDistrict(type, true);
    return district && HasDamToBreach(actor, city) && Simulation::SpyOperations::list_target(*this, actor, district, false);
}

// Linux XP2 RVA 0x2dc9020
void SpyBreachDam::Start(GameCore::Unit::Operations::Manager& actor, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData& data) const {
    Simulation::SpyOperations::begin_district_mission(*this, actor, data);
}

// Linux XP2 RVA 0x2dc9180
bool SpyBreachDam::Update(GameCore::Unit::Operations::Manager& actor, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::ProcessingData& data) const {
    Simulation::SpyOperations::finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2dc91a0
bool SpyBreachDam::CheckComplete(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2dc91b0
bool SpyBreachDam::TurnStartCheck(GameCore::Unit::Operations::Manager* actor) const {
    if (!actor) return false;
    if (!HasDamToBreach(*actor, Simulation::SpyOperations::current_city(world, *actor))) {
        world.AbortMission(GetHash(), *actor);
        return true;
    }
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2dc9260
Simulation::SpyOperations::Id SpyBreachDam::GetTimeToComplete(const GameCore::Unit::Operations::Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2dc9370
void SpyBreachDam::ResolveOperation(GameCore::Unit::Operations::Manager& actor) const {
    Simulation::SpyOperations::resolve(*this, actor, -1, [&](const GameCore::City::Instance& city, bool detected) {
        ResolveBreachDam(actor, &city);
        const Simulation::SpyOperations::Id recipient = city.key.owner;
        Simulation::SpyOperations::city_success(*this, actor, city, detected, 0x4d5dfada, 0x5def5a4f, {&recipient, 1});
        return -1;
    });
}

// Linux XP2 RVA 0x2dc9c00
void SpyBreachDam::ResolveBreachDam(GameCore::Unit::Operations::Manager& actor, const GameCore::City::Instance* city) const {
    if (!city) return;
    if (!world.damage || !world.damage->events.rivers)
        throw std::invalid_argument("missing Breach Dam river damage services");
    Simulation::SpyOperations::pillage_district(world, *city, Simulation::SpyOperations::target_type(*this), actor.operations.location);
    const auto plot = Simulation::SpyOperations::plots(world).map.GetPlotIndex(actor.operations.location);
    const auto& rivers = *world.damage->events.rivers;
    for (const auto type : rivers.GetRiverTypes(plot))
        rivers.DamageAllStructures(type, *world.damage);
}

// Linux XP2 RVA 0x2dc9d40
bool SpyBreachDam::Deactivate(GameCore::Unit::Operations::Manager& actor, const GameCore::Unit::Operations::Node& node) const {
    Simulation::SpyOperations::deactivate_mission(world, actor);
    return GameCore::Unit::Operations::BaseHandler::Deactivate(actor, node);
}

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Rules::Espionage::Shared {

// XP2 pending 0x26ae230
void Instance::Construct() {
    /* XP2 assembly
    0x26ae230: ret
    */
    ::xp2::unimplemented(0x26ae230);
}

} // namespace GameCore::Rules::Espionage::Shared

namespace GameCore::Unit {

// XP2 pending 0x2c15fe0
void Espionage::Destruct() {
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
    ::xp2::unimplemented(0x2c15fe0);
}

// XP2 pending 0x2c16490
Localization::String Espionage::GetLootName() const {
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
    ::xp2::unimplemented(0x2c16490);
}

// XP2 pending 0x2c16600
Localization::String Espionage::GetPursuingSpyName() const {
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
    ::xp2::unimplemented(0x2c16600);
}

// XP2 pending 0x2c16680
AutoVariableString Espionage::toString() const {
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
    ::xp2::unimplemented(0x2c16680);
}

// XP2 pending 0x2c2d440
GameCore::Unit::Espionage & Espionage::Assign(const GameCore::Unit::Espionage &) {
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
    ::xp2::unimplemented(0x2c2d440);
}

} // namespace GameCore::Unit

namespace GameCore::Unit::Operations {

// XP2 pending 0x2dadb20
void SpyBaseHandler::Destruct() {
    /* XP2 assembly
    0x2dadb20: ud2
    */
    ::xp2::unimplemented(0x2dadb20);
}

// Linux XP2 RVA 0x2dae5a0
SpyCounterspy::~SpyCounterspy() = default;

// XP2 pending 0x2daec10
Localization::String SpyDisruptRocketry::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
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
    ::xp2::unimplemented(0x2daec10);
}

// XP2 pending 0x2daecd0
Localization::String SpyDisruptRocketry::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2daecd0: push   rbx
    0x2daecd1: mov    rbx,rdi
    0x2daecd4: lea    rsi,[rip+0x4e077]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2daecdb: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2daece0: mov    rax,rbx
    0x2daece3: pop    rbx
    0x2daece4: ret
    */
    ::xp2::unimplemented(0x2daecd0);
}

// Linux XP2 RVA 0x2daf6f0
SpyDisruptRocketry::~SpyDisruptRocketry() = default;

// XP2 pending 0x2dafb90
Localization::String SpyGainSources::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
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
    ::xp2::unimplemented(0x2dafb90);
}

// XP2 pending 0x2dafc50
Localization::String SpyGainSources::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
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
    ::xp2::unimplemented(0x2dafc50);
}

// Linux XP2 RVA 0x2db00a0
SpyGainSources::~SpyGainSources() = default;

// XP2 pending 0x2db0730
Localization::String SpyGreatWorkHeist::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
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
    ::xp2::unimplemented(0x2db0730);
}

// XP2 pending 0x2db07f0
Localization::String SpyGreatWorkHeist::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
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
    ::xp2::unimplemented(0x2db07f0);
}

// Linux XP2 RVA 0x2db1360
SpyGreatWorkHeist::~SpyGreatWorkHeist() = default;

// XP2 pending 0x2db1a90
Localization::String SpyListeningPost::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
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
    ::xp2::unimplemented(0x2db1a90);
}

// XP2 pending 0x2db1af0
Localization::String SpyListeningPost::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2db1af0: push   rbx
    0x2db1af1: mov    rbx,rdi
    0x2db1af4: lea    rsi,[rip+0x4b257]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2db1afb: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2db1b00: mov    rax,rbx
    0x2db1b03: pop    rbx
    0x2db1b04: ret
    */
    ::xp2::unimplemented(0x2db1af0);
}

// Linux XP2 RVA 0x2db1c20
SpyListeningPost::~SpyListeningPost() = default;

// XP2 pending 0x2db2210
Localization::String SpyRecruitPartisans::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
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
    ::xp2::unimplemented(0x2db2210);
}

// XP2 pending 0x2db22d0
Localization::String SpyRecruitPartisans::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2db22d0: push   rbx
    0x2db22d1: mov    rbx,rdi
    0x2db22d4: lea    rsi,[rip+0x4aa77]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2db22db: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2db22e0: mov    rax,rbx
    0x2db22e3: pop    rbx
    0x2db22e4: ret
    */
    ::xp2::unimplemented(0x2db22d0);
}

// Linux XP2 RVA 0x2db2490
SpyRecruitPartisans::~SpyRecruitPartisans() = default;

// XP2 pending 0x2db2ac0
Localization::String SpySabotageProduction::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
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
    ::xp2::unimplemented(0x2db2ac0);
}

// XP2 pending 0x2db2b80
Localization::String SpySabotageProduction::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2db2b80: push   rbx
    0x2db2b81: mov    rbx,rdi
    0x2db2b84: lea    rsi,[rip+0x4a1c7]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2db2b8b: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2db2b90: mov    rax,rbx
    0x2db2b93: pop    rbx
    0x2db2b94: ret
    */
    ::xp2::unimplemented(0x2db2b80);
}

// Linux XP2 RVA 0x2db35a0
SpySabotageProduction::~SpySabotageProduction() = default;

// XP2 pending 0x2db3c60
Localization::String SpySiphonFunds::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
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
    ::xp2::unimplemented(0x2db3c60);
}

// XP2 pending 0x2db3d40
Localization::String SpySiphonFunds::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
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
    ::xp2::unimplemented(0x2db3d40);
}

// Linux XP2 RVA 0x2db4590
SpySiphonFunds::~SpySiphonFunds() = default;

// XP2 pending 0x2db4c80
Localization::String SpyStealTechBoost::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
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
    ::xp2::unimplemented(0x2db4c80);
}

// XP2 pending 0x2db4d40
Localization::String SpyStealTechBoost::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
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
    ::xp2::unimplemented(0x2db4d40);
}

// Linux XP2 RVA 0x2db58d0
SpyStealTechBoost::~SpyStealTechBoost() = default;

// Linux XP2 RVA 0x2db6370
SpyTravelNewCity::~SpyTravelNewCity() = default;

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbaa30
SpyCounterspy::~SpyCounterspy() = default;

// Linux XP2 RVA 0x2dbae50
SpyDisruptRocketry::~SpyDisruptRocketry() = default;

// XP2 pending 0x2dbb2e0
Localization::String SpyFabricateScandal::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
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
    ::xp2::unimplemented(0x2dbb2e0);
}

// XP2 pending 0x2dbb3a0
Localization::String SpyFabricateScandal::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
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
    ::xp2::unimplemented(0x2dbb3a0);
}

// Linux XP2 RVA 0x2dbce40
SpyFabricateScandal::~SpyFabricateScandal() = default;

// XP2 pending 0x2dbd2c0
Localization::String SpyFomentUnrest::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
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
    ::xp2::unimplemented(0x2dbd2c0);
}

// XP2 pending 0x2dbd380
Localization::String SpyFomentUnrest::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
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
    ::xp2::unimplemented(0x2dbd380);
}

// Linux XP2 RVA 0x2dbde70
SpyFomentUnrest::~SpyFomentUnrest() = default;

// Linux XP2 RVA 0x2dbe170
SpyGainSources::~SpyGainSources() = default;

// Linux XP2 RVA 0x2dbe5e0
SpyGreatWorkHeist::~SpyGreatWorkHeist() = default;

// Linux XP2 RVA 0x2dbe8b0
SpyListeningPost::~SpyListeningPost() = default;

// XP2 pending 0x2dbed80
Localization::String SpyNeutralizeGovernor::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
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
    ::xp2::unimplemented(0x2dbed80);
}

// XP2 pending 0x2dbee40
Localization::String SpyNeutralizeGovernor::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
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
    ::xp2::unimplemented(0x2dbee40);
}

// Linux XP2 RVA 0x2dbf9c0
SpyNeutralizeGovernor::~SpyNeutralizeGovernor() = default;

// Linux XP2 RVA 0x2dc08b0
SpyRecruitPartisans::~SpyRecruitPartisans() = default;

// Linux XP2 RVA 0x2dc0cc0
SpySabotageProduction::~SpySabotageProduction() = default;

// Linux XP2 RVA 0x2dc10d0
SpySiphonFunds::~SpySiphonFunds() = default;

// Linux XP2 RVA 0x2dc15c0
SpyStealTechBoost::~SpyStealTechBoost() = default;

// Linux XP2 RVA 0x2dc1bf0
SpyTravelNewCity::~SpyTravelNewCity() = default;

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations::XP2 {

// XP2 pending 0x2dc9290
Localization::String SpyBreachDam::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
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
    ::xp2::unimplemented(0x2dc9290);
}

// XP2 pending 0x2dc9350
Localization::String SpyBreachDam::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2dc9350: push   rbx
    0x2dc9351: mov    rbx,rdi
    0x2dc9354: lea    rsi,[rip+0x339f7]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2dc935b: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2dc9360: mov    rax,rbx
    0x2dc9363: pop    rbx
    0x2dc9364: ret
    */
    ::xp2::unimplemented(0x2dc9350);
}

// Linux XP2 RVA 0x2dc9ef0
SpyBreachDam::~SpyBreachDam() = default;

} // namespace GameCore::Unit::Operations::XP2

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ce190
const char* AdjustBoostAllSpies::GetTypeName() { return "EFFECT_ADJUST_UNIT_BOOST_ALL_SPIES"; }

// Linux XP2 RVA 0x23ce1a0
void AdjustBoostAllSpies::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e79e0
void AdjustBoostAllSpies::Construct() {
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
    ::xp2::unimplemented(0x25e79e0);
}

// Linux XP2 RVA 0x2347b30
const char* AdjustCitySpyBonus::GetTypeName() { return "EFFECT_ADJUST_CITY_SPY_BONUS"; }

// Linux XP2 RVA 0x2347b40
void AdjustCitySpyBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24789f0
void AdjustCitySpyBonus::Construct() {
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
    ::xp2::unimplemented(0x24789f0);
}

// Linux XP2 RVA 0x234add0
const char* AdjustDistrictWithinOneHexEspionageDefenseBonus::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_WITHIN_ONE_HEX_ESPIONAGE_DEFENSE_BONUS"; }

// Linux XP2 RVA 0x234ade0
void AdjustDistrictWithinOneHexEspionageDefenseBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2484ed0
void AdjustDistrictWithinOneHexEspionageDefenseBonus::Construct() {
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
    ::xp2::unimplemented(0x2484ed0);
}

// Linux XP2 RVA 0x234b5c0
const char* AdjustEscapeBoost::GetTypeName() { return "EFFECT_ADJUST_UNIT_ESCAPE_BOOST"; }

// Linux XP2 RVA 0x234b5d0
void AdjustEscapeBoost::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24879d0
void AdjustEscapeBoost::Construct() {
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
    ::xp2::unimplemented(0x24879d0);
}

// Linux XP2 RVA 0x234e360
const char* AdjustPlayerCounterSpyYieldAwardPerLevel::GetTypeName() { return "EFFECT_ADJUST_PLAYER_COUNTER_SPY_YIELD_AWARD_PER_LEVEL"; }

// Linux XP2 RVA 0x234e370
void AdjustPlayerCounterSpyYieldAwardPerLevel::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2493c20
void AdjustPlayerCounterSpyYieldAwardPerLevel::Construct() {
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
    ::xp2::unimplemented(0x2493c20);
}

// Linux XP2 RVA 0x2350050
const char* AdjustPlayerSpyBonus::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SPY_BONUS"; }

// Linux XP2 RVA 0x2350060
void AdjustPlayerSpyBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x249c4d0
void AdjustPlayerSpyBonus::Construct() {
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
    ::xp2::unimplemented(0x249c4d0);
}

// Linux XP2 RVA 0x23501a0
const char* AdjustPlayerStealTechBoosts::GetTypeName() { return "EFFECT_ADJUST_PLAYER_STEAL_TECH_BOOSTS"; }

// Linux XP2 RVA 0x23501b0
void AdjustPlayerStealTechBoosts::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x249ca30
void AdjustPlayerStealTechBoosts::Construct() {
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
    ::xp2::unimplemented(0x249ca30);
}

// Linux XP2 RVA 0x2350990
const char* AdjustPlayerTargetCitySpyYieldPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TARGET_CITY_SPY_YIELD_PERCENT"; }

// Linux XP2 RVA 0x23509a0
void AdjustPlayerTargetCitySpyYieldPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x249d560
void AdjustPlayerTargetCitySpyYieldPercent::Construct() {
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
    ::xp2::unimplemented(0x249d560);
}

// Linux XP2 RVA 0x23d6c20
const char* AdjustSpyCounterspyAdjacentLevelBoost::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_COUNTERSPY_ADJACENT_LEVEL_BOOST"; }

// Linux XP2 RVA 0x23d6c30
void AdjustSpyCounterspyAdjacentLevelBoost::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x260cd20
void AdjustSpyCounterspyAdjacentLevelBoost::Construct() {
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
    ::xp2::unimplemented(0x260cd20);
}

// Linux XP2 RVA 0x23d6d20
const char* AdjustSpyCounterspyEntireCity::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_COUNTERSPY_ENTIRE_CITY"; }

// Linux XP2 RVA 0x23d6d30
void AdjustSpyCounterspyEntireCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x260d280
void AdjustSpyCounterspyEntireCity::Construct() {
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
    ::xp2::unimplemented(0x260d280);
}

// Linux XP2 RVA 0x2354250
const char* AdjustSpyEstablishTime::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_ESTABLISH_TIME"; }

// Linux XP2 RVA 0x2354260
void AdjustSpyEstablishTime::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24abf40
void AdjustSpyEstablishTime::Construct() {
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
    ::xp2::unimplemented(0x24abf40);
}

// Linux XP2 RVA 0x23a8720
const char* AdjustSpyOffensiveOperationTime::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_OFFENSIVE_OPERATION_TIME"; }

// Linux XP2 RVA 0x23a8730
void AdjustSpyOffensiveOperationTime::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2592210
void AdjustSpyOffensiveOperationTime::Construct() {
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
    ::xp2::unimplemented(0x2592210);
}

// Linux XP2 RVA 0x2354350
const char* AdjustSpyOperationChance::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_OPERATION_CHANCE"; }

// Linux XP2 RVA 0x2354360
void AdjustSpyOperationChance::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24ac4a0
void AdjustSpyOperationChance::Construct() {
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
    ::xp2::unimplemented(0x24ac4a0);
}

// Linux XP2 RVA 0x23544c0
const char* AdjustSpyOperationTime::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_OPERATION_TIME"; }

// Linux XP2 RVA 0x23544d0
void AdjustSpyOperationTime::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24aca00
void AdjustSpyOperationTime::Construct() {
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
    ::xp2::unimplemented(0x24aca00);
}

// Linux XP2 RVA 0x236d170
const char* GrantSpy::GetTypeName() { return "EFFECT_GRANT_SPY"; }

// Linux XP2 RVA 0x236d180
void GrantSpy::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// XP2 pending 0x24eef40
void GrantSpy::Construct() {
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
    ::xp2::unimplemented(0x24eef40);
}

// Linux XP2 RVA 0x23aea40
const char* KillEmergencyTargetSpyInCity::GetTypeName() { return "EFFECT_KILL_EMERGENCY_TARGET_SPIES_IN_CITY"; }

// Linux XP2 RVA 0x23aea50
void KillEmergencyTargetSpyInCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25a1f70
void KillEmergencyTargetSpyInCity::Construct() {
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
    ::xp2::unimplemented(0x25a1f70);
}

} // namespace GameEffects::Effects

namespace GameCore::Unit::Operations {
using namespace Simulation::SpyOperations;

// Linux XP2 RVA 0x2db64b0
bool SpyZombify::CanStart(const GameCore::Unit::Operations::Manager& actor, const ops::Operation&,
                          std::optional<Simulation::PlotCoord> target, bool) const {
    const auto* plot = foreign_city(world, actor, target, false);
    if (!plot) return false;
    const auto* city = owning_city(world, plot);
    const auto type = target_type(*this);
    if (type == -1) return false;
    if (!world.target_plots) return true;
    return city && list_target(*this, actor, district_manager(*city).GetDistrict(type, true), false);
}

// Linux XP2 RVA 0x2db66c0
void SpyZombify::Start(GameCore::Unit::Operations::Manager& actor, const GameCore::Unit::Operations::Node&, ops::StartData& data) const {
    begin_district_mission(*this, actor, data);
}

// Linux XP2 RVA 0x2db6800
bool SpyZombify::Update(GameCore::Unit::Operations::Manager& actor, const GameCore::Unit::Operations::Node&, ops::ProcessingData& data) const {
    finish_moves(actor);
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2db6820
bool SpyZombify::CheckComplete(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, ops::ProcessingData& data) const {
    data.done = false;
    return true;
}

// Linux XP2 RVA 0x2db6830
bool SpyZombify::TurnStartCheck(GameCore::Unit::Operations::Manager* actor) const {
    if (!actor) return false;
    const auto* city = current_city(world, *actor);
    if (!city) return false;
    // XP2 falls through and checks the deadline after AbortMission resets it.
    if (allied(world, actor->context.owner, city->key.owner)) world.AbortMission(GetHash(), *actor);
    if (world.unit(*actor).GetOperationEndTurn() > actor->context.turn) return false;
    ResolveOperation(*actor);
    return true;
}

// Linux XP2 RVA 0x2db6910
int SpyZombify::GetTimeToComplete(const GameCore::Unit::Operations::Manager& actor) const {
    return world.GetTimeToComplete(GetHash(), actor);
}

// Linux XP2 RVA 0x2db6aa0
void SpyZombify::ResolveOperation(GameCore::Unit::Operations::Manager& actor) const {
    resolve(*this, actor, -1, [&](const GameCore::City::Instance& city, bool detected) {
        SpawnSomeZombies(&actor);
        if (detected) world.LevelUpSpy(actor);
        else return_with_loot(world, actor);
        notify(world, actor, 0xeeb7c6d5, false);
        notify_at(world, city.key.owner, 0xff110dd1, actor.operations.location);
        if (detected) escape(world, actor);
        return -1;
    });
}

// Linux XP2 RVA 0x2db7340
void SpyZombify::SpawnSomeZombies(GameCore::Unit::Operations::Manager* actor) const {
    if (!actor) return;
    const auto* city = current_city(world, *actor);
    if (!city) return;
    const auto* row = world.types.definitions.Find(GetHash());
    if (!row || !row->definition_properties) return;
    const auto chance = row->definition_properties->GetProperty(0x1e75d8ad).AsInt();
    if (chance <= 0) return;
    auto& state = grants(world);
    const auto type = state.FindIndex("UNIT_MODE_ZOMBIE");
    if (type == -1) return;
    const auto& barbarians = state.game.GetAliveBarbarians();
    if (barbarians.empty()) return;
    const auto owner = barbarians.front();
    using Simulation::FoundCity::CityHexspace;
    const auto& map = plots(world).map;
    std::vector<Simulation::PlotCoord> worked;
    const auto count = CityHexspace::GetNumPlots();
    for (Hash i = 0; i < count; ++i) {
        const auto* plot = CityHexspace::GetPlotFromCityIndex(map, *city, i);
        if (plot && city->citizens.IsPlotWorked(map, plot)) worked.push_back(plot->location);
    }
    for (const auto location : worked) {
        if (state.game.GetRandNum(100) >= chance) continue;
        auto* unit = state.InitUnit(owner, type, location);
        if (!unit) continue;
        auto destination = Simulation::PlotCoord::Default();
        if (state.IsValidLocation(*unit, location, 0x10, &destination, INT32_MAX) == 2)
            state.Set(*unit, destination, 1, 0);
    }
}

// Linux XP2 RVA 0x2db7620
bool SpyZombify::Deactivate(GameCore::Unit::Operations::Manager& actor, const GameCore::Unit::Operations::Node& node) const {
    deactivate_mission(world, actor);
    return GameCore::Unit::Operations::BaseHandler::Deactivate(actor, node);
}

} // namespace GameCore::Unit::Operations
