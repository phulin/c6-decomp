#include "c6/unit_operations.hpp"

#include "c6/apostle_operations.hpp"
#include "c6/archaeology.hpp"
#include "c6/builder.hpp"
#include "c6/builder_operations.hpp"
#include "c6/cleanup_orders.hpp"
#include "c6/coastal_raid.hpp"
#include "c6/culture_operations.hpp"
#include "c6/deploy_operations.hpp"
#include "c6/found_religion.hpp"
#include "c6/harvest.hpp"
#include "c6/movement_operations.hpp"
#include "c6/pillage.hpp"
#include "c6/ranged_operations.hpp"
#include "c6/religious_actions.hpp"
#include "c6/rest_repair.hpp"
#include "c6/spy_operations.hpp"
#include "c6/teleport_operations.hpp"
#include "c6/trade_operations.hpp"
#include "c6/unit_pillage.hpp"
#include "c6/unit_upgrade.hpp"

#include <algorithm>
#include <numeric>
#include <stdexcept>

namespace c6::unit_operations {

// Linux XP2 RVA 0x270bbb0
bool IsIndex(Hash value) {
    return value < 0x800;
}

// Linux XP2 RVA 0x20b42c0
Hash Definition::GetCollectionIndex() const {
    return index;
}

// Linux XP2 RVA 0x20b4900
Hash Definition::GetTypeHash() const {
    return hash;
}

// Linux XP2 RVA 0x2da3220
bool Definition::IsHoldCycling() const {
    return hold_cycling;
}

Definitions::Definitions(std::vector<Definition> input)
    : rows(std::move(input)), by_hash(rows.size()) {
    if (rows.size() > 0x800) throw std::invalid_argument("operation IDs must fit HashID indices");
    for (Hash i = 0; i < rows.size(); ++i) rows[i].index = i;
    std::iota(by_hash.begin(), by_hash.end(), 0u);
    std::ranges::stable_sort(by_hash, {}, [&](Hash index) { return rows[index].hash; });
}

// Linux XP2 RVA 0x20e9bd0
Hash Definitions::size() const {
    return static_cast<Hash>(rows.size());
}

// Linux XP2 RVA 0x20b4030
const Definition* Definitions::At(Hash index) const {
    return index < rows.size() ? &rows[index] : nullptr;
}

// Linux XP2 RVA 0x20b3d20
const Definition* Definitions::Find(Hash value) const {
    if (value < rows.size()) return &rows[value];
    const auto matches = std::ranges::equal_range(by_hash, value, {},
        [&](Hash index) { return rows[index].GetTypeHash(); });
    return matches.empty() ? nullptr : &rows[matches.front()];
}

// Linux XP2 RVA 0x2c2c220
Hash Definitions::FindIndex(Hash value) const {
    const auto* row = Find(value);
    return row ? row->GetCollectionIndex() : UINT32_MAX;
}

// Linux XP2 RVA 0x2c2c250
bool Disabled::IsValidIndex(Hash index) const {
    return index < values.size();
}

// Linux XP2 RVA 0x2c297e0
bool Disabled::IsOperationDisabled(Id value) const {
    const auto index = definitions.FindIndex(value);
    return IsValidIndex(index) && values[index];
}

// Linux XP2 RVA 0x2c29830
void Disabled::SetOperationDisabled(Id value, bool disabled) {
    const auto index = definitions.FindIndex(value);
    if (IsValidIndex(index)) values[index] = disabled;
}

// Linux XP2 RVA 0x2da13b0
void Registry::Initialize() {
    Reset();
    handlers.resize(definitions.size());
}

// Linux XP2 RVA 0x2da1450
void Registry::Uninitialize() {
    for (auto& handler : handlers) handler.reset();
    handlers.clear();
    ids.clear();
}

// Linux XP2 RVA 0x2da14b0
void Registry::Reset() {}

// Linux XP2 RVA 0x2da14c0
bool Registry::Register(std::unique_ptr<ops::BaseHandler> handler) {
    if (!handler) return false;
    const auto* definition = definitions.Find(handler->GetHash());
    if (!definition) {
        handler.reset();
        return false;
    }
    const auto index = definition->GetCollectionIndex();
    if (index >= handlers.size()) handlers.resize(index + 1);
    auto& slot = handlers[index];
    slot.reset();
    slot = std::move(handler);
    ids[slot->GetHash()] = index;
    slot->Register(index);
    return true;
}

// Linux XP2 RVA 0x2da15f0
ops::BaseHandler* Registry::GetHandler(Id value) {
    if (!IsIndex(value)) return GetHandlerFromHash(value);
    return Hash(value) < handlers.size() ? handlers[value].get() : nullptr;
}

// Linux XP2 RVA 0x2da1650
const ops::BaseHandler* Registry::GetHandler(Id value) const {
    if (!IsIndex(value)) return GetHandlerFromHash(value);
    return Hash(value) < handlers.size() ? handlers[value].get() : nullptr;
}

// Linux XP2 RVA 0x2da16c0
ops::BaseHandler* Registry::GetHandlerFromHash(Hash hash) {
    const auto id = GetHandlerIDFromHash(hash);
    return id == -1 ? nullptr : GetHandler(id);
}

// Linux XP2 RVA 0x2da16f0
const ops::BaseHandler* Registry::GetHandlerFromHash(Hash hash) const {
    const auto id = GetHandlerIDFromHash(hash);
    return id == -1 ? nullptr : GetHandler(id);
}

// Linux XP2 RVA 0x2da1720
Id Registry::GetHandlerIDFromHash(Hash hash) const {
    const auto it = ids.find(hash);
    return it == ids.end() ? -1 : it->second;
}

// Linux XP2 RVA 0x2da1780
Hash Registry::GetHandlerHash(Id value) const {
    if (!IsIndex(value)) return value;
    if (Hash(value) >= handlers.size()) return 0;
    if (!handlers[value]) throw std::invalid_argument("unregistered operation index");
    return handlers[value]->GetHash();
}

// Linux XP2 RVA 0x2da2af0
bool Registry::MakeRequest(Hash hash, const Arguments& args, ops::Request& out) const {
    out.runtime_id = GetHandlerIDFromHash(hash);
    if (out.runtime_id == -1) return false;
    const auto* handler = GetHandler(out.runtime_id);
    return handler && handler->MakeRequestFromArguments(args, out);
}

// Linux XP2 RVA 0x2da2b50
std::shared_ptr<ops::Parameters> Registry::MakeParameters(Id value) const {
    const auto* handler = GetHandler(value);
    return handler ? handler->MakeParameters() : nullptr;
}

// Linux XP2 RVA 0x2da2b90
bool Registry::HoldCycling(const ops::Manager& actor) const {
    for (const auto& handler : handlers) {
        if (!handler) continue;
        const auto* row = definitions.Find(handler->GetHash());
        if (!row || !row->IsHoldCycling()) continue;
        ops::Operation operation;
        Results results;
        operation.runtime_id = GetHandlerIDFromHash(handler->GetHash());
        if (actor.CanStart(operation, {}, false, &results)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2da2ce0
Id Registry::GetTimeToComplete(Id index, const ops::Manager& actor) const {
    const auto* row = definitions.At(index);
    const auto* handler = row ? GetHandlerFromHash(row->GetTypeHash()) : nullptr;
    if (!handler) throw std::invalid_argument("expected a registered operation index");
    return handler->GetTimeToComplete(actor);
}

// Local subset of the operation registrations in game initialization.
void Registry::RegisterAvailable(const Worlds& worlds) {
    using namespace religious_units;
    ops::MoveTo::Register(*this);
    if (worlds.movement) movement_operations::MoveToUnit::Register(*this, *worlds.movement);
    movement_operations::RouteTo::Register(*this);
    if (worlds.movement) movement_operations::SwapUnits::Register(*this, *worlds.movement);
    movement_operations::Embark::Register(*this);
    movement_operations::Disembark::Register(*this);
    if (worlds.ranged) {
        if (worlds.pillage) worlds.ranged->air_pillage = worlds.pillage;
        ranged_operations::RangeAttack::Register(*this, *worlds.ranged);
        ranged_operations::AirAttack::Register(*this, *worlds.ranged);
    }
    if (worlds.exploration) movement_operations::AutomateExplore::Register(*this, *worlds.exploration);
    if (worlds.coastal_raid) coastal_raid::CoastalRaid::Register(*this, *worlds.coastal_raid);
    if (worlds.deploy) deploy_operations::Deploy::Register(*this, *worlds.deploy);
    if (worlds.teleport) teleport_operations::ReBase::Register(*this, *worlds.teleport);
    if (worlds.cities) found_city::FoundCity::Register(*this, *worlds.cities);
    if (worlds.founding) FoundReligion::Register(*this, *worlds.founding);
    if (worlds.spread) {
        RemoveHeresy::Register(*this, *worlds.spread);
        SpreadReligion::Register(*this, *worlds.spread);
    }
    if (worlds.apostles) {
        apostle_operations::EvangelizeBelief::Register(*this, *worlds.apostles);
        apostle_operations::LaunchInquisition::Register(*this, *worlds.apostles);
        apostle_operations::ConvertBarbarians::Register(*this, *worlds.apostles);
    }
    if (worlds.archaeology) archaeology::Register(*this, *worlds.archaeology);
    if (worlds.movement) movement_operations::WaitFor::Register(*this, *worlds.movement);
    if (worlds.build) {
        builder::BuildImprovement::Register(*this, *worlds.build);
        builder::BuildImprovementAdjacent::Register(*this, *worlds.build, worlds.routes);
    }
    if (worlds.routes) builder::BuildRoute::Register(*this, *worlds.routes);
    if (worlds.harvest) harvest::HarvestResource::Register(*this, *worlds.harvest);
    if (worlds.planting) builder::PlantForest::Register(*this, *worlds.planting);
    if (worlds.build) builder::RemoveImprovement::Register(*this, *worlds.build);
    cleanup_orders::Retrain::Register(*this);
    ops::SkipTurn::Register(*this);
    rest_repair::Sleep::Register(*this);
    if (worlds.upgrades) unit_upgrade::Operation::Register(*this, worlds.upgrades);
    if (worlds.rest) {
        rest_repair::Fortify::Register(*this, *worlds.rest);
        rest_repair::RestRepair::Register(*this, *worlds.rest);
        rest_repair::Heal::Register(*this, *worlds.rest);
    }
    if (worlds.pillage) unit_pillage::PillageRoute::Register(*this, *worlds.pillage);
    if (worlds.harvest) harvest::RemoveFeature::Register(*this, *worlds.harvest);
    if (worlds.pillage) {
        unit_pillage::Repair::Register(*this, *worlds.pillage);
        unit_pillage::RepairRoute::Register(*this, *worlds.pillage);
    }
    if (worlds.trade) trade_operations::XP2MakeTradeRoute::Register(*this, *worlds.trade);
    if (worlds.teleport) {
        teleport_operations::TeleportTo::Register(*this, *worlds.teleport);
        teleport_operations::TeleportToCity::Register(*this, *worlds.teleport);
    }
    if (worlds.culture) {
        culture_operations::DesignatePark::Register(*this, worlds.culture->SharedParks());
    }
    if (worlds.spies) {
        spy_operations::xp1::SpyCounterspy::Register(*this, *worlds.spies);
        spy_operations::xp1::SpyDisruptRocketry::Register(*this, *worlds.spies);
        spy_operations::xp1::SpyGainSources::Register(*this, *worlds.spies);
        spy_operations::xp1::SpyGreatWorkHeist::Register(*this, *worlds.spies);
        spy_operations::xp1::SpyListeningPost::Register(*this, *worlds.spies);
        spy_operations::xp1::SpyRecruitPartisans::Register(*this, *worlds.spies);
        spy_operations::xp1::SpySabotageProduction::Register(*this, *worlds.spies);
        spy_operations::xp1::SpySiphonFunds::Register(*this, *worlds.spies);
        spy_operations::xp1::SpyStealTechBoost::Register(*this, *worlds.spies);
        spy_operations::xp1::SpyTravelNewCity::Register(*this, *worlds.spies);
    }
    if (worlds.cleanup) cleanup_orders::ClearContamination::Register(*this, *worlds.cleanup);
    if (worlds.rest) rest_repair::Alert::Register(*this, *worlds.rest);
    if (worlds.religious) religious_actions::ReligiousHeal::Register(*this, *worlds.religious);
    if (worlds.spies) {
        spy_operations::xp1::SpyFabricateScandal::Register(*this, *worlds.spies);
        spy_operations::xp1::SpyFomentUnrest::Register(*this, *worlds.spies);
        spy_operations::xp1::SpyNeutralizeGovernor::Register(*this, *worlds.spies);
    }
    if (worlds.coastal_raid) coastal_raid::xp2::CoastalRaid::Register(*this, *worlds.coastal_raid);
    if (worlds.pillage) unit_pillage::Pillage::Register(*this, *worlds.pillage);
    if (worlds.spread) xp2::SpreadReligion::Register(*this, *worlds.spread);
    if (worlds.culture) culture_operations::TourismBomb::Register(*this, *worlds.culture);
    if (worlds.spies) spy_operations::xp2::SpyBreachDam::Register(*this, *worlds.spies);
}

void Registry::Bind(ops::Context& context) const {
    context.registry = this;
    context.skip_id = GetHandlerIDFromHash(ops::skip_hash);
    context.move_to_id = GetHandlerIDFromHash(ops::move_to_hash);
    context.handlers.clear();
    for (const auto& handler : handlers) {
        if (handler) context.handlers.emplace(handler->GetType(), handler.get());
    }
}

// Linux XP2 RVA 0x2d51d60
bool SingleLocation::Read(const Arguments& args) {
    Read(args, key::x, key::y, target);
    return true;
}

// Linux XP2 RVA 0x2d51d80
bool SingleLocation::Read(const Arguments& args, Hash key_x, Hash key_y, PlotCoord& out) {
    const auto x = args.find(key_x);
    const auto y = args.find(key_y);
    out = x != args.end() && y != args.end()
        ? PlotCoord{Id(x->second), Id(y->second)} : PlotCoord{-9999, -9999};
    return true;
}

// Linux XP2 RVA 0x2954570
Id Improvements::GetTypeIndex(Hash value) const {
    const auto& rows = world.yields.defs.improvements;
    if (value < rows.size()) return Id(value);
    if (!IsHash(value)) return -1;
    const auto it = std::ranges::find(rows, value, &plot_yield::Improvement::hash);
    return it == rows.end() ? -1 : Id(it - rows.begin());
}

// Linux XP2 RVA 0x29517b0
Id Improvements::GetIndex(Hash value) const {
    return GetTypeIndex(value);
}

// Linux XP2 RVA 0x2dc2140
bool BuildParameters::Read(const Arguments& args) {
    const auto it = args.find(key::improvement);
    improvement = it == args.end() ? -1 : definitions.GetIndex(it->second);
    return true;
}

// Linux XP2 RVA 0x2da5320
bool PillageParameters::Read(const Arguments& args) {
    const auto it = args.find(key::improvement);
    improvement = it == args.end() ? -1 : definitions.GetIndex(it->second);
    return true;
}

// Linux XP2 RVA 0x2daa1e0
bool RepairParameters::Read(const Arguments& args) {
    const auto it = args.find(key::improvement);
    improvement = it == args.end() ? -1 : definitions.GetIndex(it->second);
    return true;
}

// Linux XP2 RVA 0x2806020
bool Cache::CanStartOperation(Id owner, movement::Id unit, Hash hash, std::optional<PlotCoord> plot,
                              const Arguments& args, bool visible_only, Results* results) const {
    if (Hash(owner) > 63) return false;
    if (game_core_lock) game_core_lock(true);
    bool allowed = false;
    if (const auto* actor = find(owner, unit)) {
        ops::Request request;
        if (registry.MakeRequest(hash, args, request)) {
            if (plot) {
                if (!actor->context.map) throw std::invalid_argument("cached plot requires the live map");
                const auto* resolved = actor->context.map->GetPlot(*plot);
                if (resolved) plot = resolved->location;
                else plot.reset();
            }
            allowed = actor->CanStart(request, plot, visible_only, results);
        }
    }
    // XP2 releases after request destruction on normal exits only.
    if (game_core_lock) game_core_lock(false);
    return allowed;
}

// Linux XP2 RVA 0x28061a0
void Cache::RequestOperation(Id owner, movement::Id unit, Hash hash, const Arguments& args) const {
    if (Hash(owner) > 63 || !turn_active(owner)) return;
    ops::Request request;
    if (!registry.MakeRequest(hash, args, request)) return;
    ops::UnitOperation message{};
    message.Init(owner, unit, request, ops::InsertMode::use_request);
    broadcast(message);
}

// Linux XP2 RVA 0x2c94340
bool UnitOperations::CanStart(Id owner, movement::Id unit, Hash hash, const Arguments& args,
                              bool visible_only, Results* results) const {
    return cache.CanStartOperation(owner, unit, hash, {}, args, visible_only, results);
}

// Linux XP2 RVA 0x2c94350
void UnitOperations::Request(Id owner, movement::Id unit, Hash hash, const Arguments& args) const {
    cache.RequestOperation(owner, unit, hash, args);
}

// Linux XP2 RVA 0x2c7e2c0
void RequestUnitOperation(const Cache& cache, Id owner, movement::Id unit, Hash hash,
                          const Arguments& args) {
    cache.RequestOperation(owner, unit, hash, args);
}

} // namespace c6::unit_operations

namespace c6::skip_turn {

// Linux XP2 RVA 0x2d95610
std::int32_t BaseHandler::GetType() const {
    return runtime_id;
}

// Linux XP2 RVA 0x2d96490
void BaseHandler::Register(std::int32_t id) {
    runtime_id = id;
}

// Linux XP2 RVA 0x2d964a0
bool BaseHandler::CanStart(const Manager&, const Operation&, std::optional<PlotCoord>, bool) const {
    return false;
}

// Linux XP2 RVA 0x2d96720
bool BaseHandler::MakeRequestFromArguments(const unit_operations::Arguments& args, Request& out) const {
    using namespace unit_operations;
    out.parameters = MakeParameters();
    if (const auto it = args.find(key::flags); it != args.end()) out.flags = Id(it->second);
    if (const auto it = args.find(key::directive); it != args.end()) out.directive = Id(it->second);
    if (out.parameters) {
        if (const auto it = args.find(key::modifiers); it != args.end())
            out.parameters->modifiers = Id(it->second);
        out.parameters->Read(args);
    }
    return true;
}

// Linux XP2 RVA 0x2d96820
std::shared_ptr<Parameters> BaseHandler::MakeParameters() const {
    return {};
}

// Linux XP2 RVA 0x2d956d0
const Map::Plot* BaseHandler::GetTargetPlot(const Manager&, const Node&) const {
    return nullptr;
}

// Linux XP2 RVA 0x2d96830
std::int32_t BaseHandler::GetTimeToComplete(const Manager&) const {
    return 0;
}

// Linux XP2 RVA 0x2dac810
bool SkipTurn::Register(unit_operations::Registry& registry) {
    return registry.Register(Create());
}

// Linux XP2 RVA 0x2dac840
std::unique_ptr<SkipTurn> SkipTurn::Create() {
    return std::make_unique<SkipTurn>();
}

// Linux XP2 RVA 0x2dac880
std::int32_t SkipTurn::GetOperationType(const Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2daca30
Request SkipTurn::MakeRequest(const Context& context) {
    return {{GetOperationType(context)}};
}

// Linux XP2 RVA 0x2da4240
bool MoveTo::Register(unit_operations::Registry& registry) {
    return registry.Register(Create());
}

// Linux XP2 RVA 0x2da4270
std::unique_ptr<MoveTo> MoveTo::Create() {
    return std::make_unique<MoveTo>();
}

// Linux XP2 RVA 0x2da42b0
std::int32_t MoveTo::GetOperationType(const Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da4c70
bool MoveTo::MakeRequest(const unit_operations::Registry& registry, PlotCoord target, Request& out) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return false;
    out.runtime_id = registry.GetHandlerIDFromHash(GetOperationHash());
    out.parameters = handler->MakeParameters();
    out.parameters->target = target;
    return true;
}

// Linux XP2 RVA 0x2da4d30
std::shared_ptr<Parameters> MoveTo::MakeParameters() const {
    return std::make_shared<unit_operations::SingleLocation>();
}

// Linux XP2 RVA 0x2d289d0
void UnitOperation::Init(std::int32_t player, movement::Id id, const Request& order, InsertMode insert) {
    owner = player;
    component_type = 1;
    unit = id;
    request = order;
    mode = insert;
}

// Linux XP2 RVA 0x2d28e00
bool UnitOperation::GetUnreadiesTurn() const {
    return true;
}

// Linux XP2 RVA 0x2da1050
const Node* Operations::GetAt(std::uint32_t index) const {
    return index < queue.size() ? &queue[index] : nullptr;
}

// Linux XP2 RVA 0x2da2440
const Map::Plot* Manager::GetTargetPlot() const {
    for (auto i = operations.queue.size(); i; --i) {
        const auto& node = *operations.GetAt(i - 1);
        const auto* handler = FindHandler(node.runtime_id);
        if (!handler) throw std::invalid_argument("unregistered operation in queue");
        if (const auto* plot = handler->GetTargetPlot(*this, node)) return plot;
    }
    if (!context.map) throw std::invalid_argument("current plot requires the live map");
    return context.map->GetPlot(operations.location);
}

// Linux XP2 RVA 0x2da25d0
const Node* Manager::GetNodeData(std::int32_t index) const {
    return operations.GetAt(index);
}

// Linux XP2 RVA 0x2da2a40
std::vector<Node>& Manager::GetQueue() {
    return operations.queue;
}

// Linux XP2 RVA 0x2da2a50
const std::vector<Node>& Manager::GetQueue() const {
    return operations.queue;
}

} // namespace c6::skip_turn

namespace c6 {

// Linux XP2 RVA 0x2d9e100
std::unique_ptr<found_city::FoundCity> found_city::FoundCity::Create(World& world) {
    return std::make_unique<FoundCity>(world);
}

// Linux XP2 RVA 0x2d9e0d0
bool found_city::FoundCity::Register(unit_operations::Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2d9e810
std::unique_ptr<religious_units::FoundReligion> religious_units::FoundReligion::Create(FoundingRules& rules) {
    return std::make_unique<FoundReligion>(rules);
}

// Linux XP2 RVA 0x2d9e7e0
bool religious_units::FoundReligion::Register(unit_operations::Registry& registry, FoundingRules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2da9780
std::unique_ptr<religious_units::RemoveHeresy> religious_units::RemoveHeresy::Create(SpreadRules& rules) {
    return std::make_unique<RemoveHeresy>(rules);
}

// Linux XP2 RVA 0x2da9750
bool religious_units::RemoveHeresy::Register(unit_operations::Registry& registry, SpreadRules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2dacd20
std::unique_ptr<religious_units::SpreadReligion> religious_units::SpreadReligion::Create(SpreadRules& rules) {
    return std::make_unique<SpreadReligion>(rules);
}

// Linux XP2 RVA 0x2daccf0
bool religious_units::SpreadReligion::Register(unit_operations::Registry& registry, SpreadRules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2dc2050
std::unique_ptr<builder::BuildImprovement> builder::BuildImprovement::Create(World& world) {
    return std::make_unique<BuildImprovement>(world);
}

// Linux XP2 RVA 0x2dc2020
bool builder::BuildImprovement::Register(unit_operations::Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2d9f060
std::unique_ptr<harvest::HarvestResource> harvest::HarvestResource::Create(World& world) {
    return std::make_unique<HarvestResource>(world);
}

// Linux XP2 RVA 0x2d9f030
bool harvest::HarvestResource::Register(unit_operations::Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dacab0
std::unique_ptr<rest_repair::Sleep> rest_repair::Sleep::Create() {
    return std::make_unique<Sleep>();
}

// Linux XP2 RVA 0x2daca80
bool rest_repair::Sleep::Register(unit_operations::Registry& registry) {
    return registry.Register(Create());
}

// Linux XP2 RVA 0x2db8de0
std::unique_ptr<unit_upgrade::Operation> unit_upgrade::Operation::Create(Resolver manager) {
    return std::make_unique<Operation>(std::move(manager));
}

// Linux XP2 RVA 0x2db8db0
bool unit_upgrade::Operation::Register(unit_operations::Registry& registry, Resolver manager) {
    return registry.Register(Create(std::move(manager)));
}

// Linux XP2 RVA 0x2d9de20
std::unique_ptr<rest_repair::Fortify> rest_repair::Fortify::Create(const Rules& rules) {
    return std::make_unique<Fortify>(rules);
}

// Linux XP2 RVA 0x2d9ddf0
bool rest_repair::Fortify::Register(unit_operations::Registry& registry, const Rules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2daaab0
std::unique_ptr<rest_repair::RestRepair> rest_repair::RestRepair::Create(const Rules& rules) {
    return std::make_unique<RestRepair>(rules);
}

// Linux XP2 RVA 0x2daaa80
bool rest_repair::RestRepair::Register(unit_operations::Registry& registry, const Rules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2d9fbd0
std::unique_ptr<rest_repair::Heal> rest_repair::Heal::Create(const Rules& rules) {
    return std::make_unique<Heal>(rules);
}

// Linux XP2 RVA 0x2d9fba0
bool rest_repair::Heal::Register(unit_operations::Registry& registry, const Rules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2da5e60
std::unique_ptr<unit_pillage::PillageRoute> unit_pillage::PillageRoute::Create(World& world) {
    return std::make_unique<PillageRoute>(world);
}

// Linux XP2 RVA 0x2da5e30
bool unit_pillage::PillageRoute::Register(unit_operations::Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dc72e0
std::unique_ptr<harvest::RemoveFeature> harvest::RemoveFeature::Create(World& world) {
    return std::make_unique<RemoveFeature>(world);
}

// Linux XP2 RVA 0x2dc72b0
bool harvest::RemoveFeature::Register(unit_operations::Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dc7b90
std::unique_ptr<unit_pillage::Repair> unit_pillage::Repair::Create(World& world) {
    return std::make_unique<Repair>(world);
}

// Linux XP2 RVA 0x2dc7b60
bool unit_pillage::Repair::Register(unit_operations::Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2daa890
std::unique_ptr<unit_pillage::RepairRoute> unit_pillage::RepairRoute::Create(World& world) {
    return std::make_unique<RepairRoute>(world);
}

// Linux XP2 RVA 0x2daa860
bool unit_pillage::RepairRoute::Register(unit_operations::Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2d95730
std::unique_ptr<rest_repair::Alert> rest_repair::Alert::Create(const Rules& rules) {
    return std::make_unique<Alert>(rules);
}

// Linux XP2 RVA 0x2d95700
bool rest_repair::Alert::Register(unit_operations::Registry& registry, const Rules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2dc6d00
std::unique_ptr<unit_pillage::Pillage> unit_pillage::Pillage::Create(World& world) {
    return std::make_unique<Pillage>(world);
}

// Linux XP2 RVA 0x2dc6cd0
bool unit_pillage::Pillage::Register(unit_operations::Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dc8580
std::unique_ptr<religious_units::xp2::SpreadReligion> religious_units::xp2::SpreadReligion::Create(SpreadRules& rules) {
    return std::make_unique<SpreadReligion>(rules);
}

// Linux XP2 RVA 0x2dc8550
bool religious_units::xp2::SpreadReligion::Register(unit_operations::Registry& registry, SpreadRules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2dc38b0
std::shared_ptr<skip_turn::Parameters> builder::BuildImprovement::MakeParameters() const {
    auto result = std::make_shared<unit_operations::BuildParameters>(world);
    result->improvement = 0;
    return result;
}

// Linux XP2 RVA 0x2da5be0
std::shared_ptr<skip_turn::Parameters> unit_pillage::Pillage::MakeParameters() const {
    auto result = std::make_shared<unit_operations::PillageParameters>(world.build);
    result->improvement = 0;
    return result;
}

// Linux XP2 RVA 0x2daa660
std::shared_ptr<skip_turn::Parameters> unit_pillage::Repair::MakeParameters() const {
    return std::make_shared<unit_operations::RepairParameters>(world.build);
}

} // namespace c6
