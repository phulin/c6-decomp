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

// Linux XP2 RVA 0x2428e90
bool Definition::IsOffensive() const {
    return offensive;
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
    const auto index = definitions.get().FindIndex(value);
    return IsValidIndex(index) && values[index];
}

// Linux XP2 RVA 0x2c29830
void Disabled::SetOperationDisabled(Id value, bool disabled) {
    const auto index = definitions.get().FindIndex(value);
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

namespace {

// Preserve the slot and replacement lifetime without accepting a request
// whose gameplay handler or parameter reader is missing.
struct UnboundOperation final : ops::BaseHandler {
    using BaseHandler::BaseHandler;
    bool MakeRequestFromArguments(const Arguments&, ops::Request&) const override { return false; }
    std::shared_ptr<ops::Parameters> MakeParameters() const override {
        throw std::logic_error("missing unit operation parameter factory");
    }
};

struct RegistrationPass {
    Registry& registry;
    const Worlds& worlds;
    bool retain_unbound;

    void external(Hash hash, bool replacement = false) const {
        auto handler = worlds.factory ? worlds.factory(hash, replacement) : nullptr;
        if (handler && handler->GetHash() != hash)
            throw std::invalid_argument("unit operation factory hash mismatch");
        if (!handler && retain_unbound) handler = std::make_unique<UnboundOperation>(hash);
        if (handler) registry.Register(std::move(handler));
    }

    template<class Handler, class World, class... Args>
    void bind(World* world, Args... args) const {
        if (world) Handler::Register(registry, *world, args...);
        else external(Handler::GetOperationHash());
    }

    template<class Handler, class World>
    void replace(World* world) const {
        if (world) Handler::Register(registry, *world);
        else external(Handler::GetOperationHash(), true);
    }

    // Unit operation portion of InitializeComponents. Registration failure
    // for one definition does not prevent later calls.
    void run() const;
};

// Linux XP2 RVA 0x2d77d80
void RegistrationPass::run() const {
    using namespace religious_units;
    ops::MoveTo::Register(registry);
    bind<movement_operations::MoveToUnit>(worlds.movement);
    movement_operations::RouteTo::Register(registry);
    bind<movement_operations::SwapUnits>(worlds.movement);
    movement_operations::Embark::Register(registry);
    movement_operations::Disembark::Register(registry);
    if (worlds.ranged && worlds.pillage) worlds.ranged->air_pillage = worlds.pillage;
    bind<ranged_operations::RangeAttack>(worlds.ranged);
    bind<ranged_operations::AirAttack>(worlds.ranged);
    bind<movement_operations::AutomateExplore>(worlds.exploration);
    external(0x98eca9ea); // WMDStrike
    bind<coastal_raid::CoastalRaid>(worlds.coastal_raid);
    bind<deploy_operations::Deploy>(worlds.deploy);
    bind<teleport_operations::ReBase>(worlds.teleport);
    bind<found_city::FoundCity>(worlds.cities);
    bind<FoundReligion>(worlds.founding);
    bind<RemoveHeresy>(worlds.spread);
    bind<SpreadReligion>(worlds.spread);
    bind<apostle_operations::EvangelizeBelief>(worlds.apostles);
    bind<apostle_operations::LaunchInquisition>(worlds.apostles);
    bind<apostle_operations::ConvertBarbarians>(worlds.apostles);
    if (worlds.archaeology) archaeology::Register(registry, *worlds.archaeology);
    else external(archaeology::ExtractArtifact::GetOperationHash());
    bind<movement_operations::WaitFor>(worlds.movement);
    bind<builder::BuildImprovement>(worlds.build);
    bind<builder::BuildImprovementAdjacent>(worlds.build, worlds.routes);
    bind<builder::BuildRoute>(worlds.routes);
    bind<harvest::HarvestResource>(worlds.harvest);
    bind<builder::PlantForest>(worlds.planting);
    external(0xd1fde2e6); // Base RemoveFeature
    bind<builder::RemoveImprovement>(worlds.build);
    cleanup_orders::Retrain::Register(registry);
    ops::SkipTurn::Register(registry);
    rest_repair::Sleep::Register(registry);
    if (worlds.upgrades) unit_upgrade::Operation::Register(registry, worlds.upgrades);
    else external(unit_upgrade::Operation::GetOperationHash());
    bind<rest_repair::Fortify>(worlds.rest);
    bind<rest_repair::RestRepair>(worlds.rest);
    bind<rest_repair::Heal>(worlds.rest);
    external(0x4885d724); // Base Pillage
    bind<unit_pillage::PillageRoute>(worlds.pillage);
    replace<harvest::RemoveFeature>(worlds.harvest);
    bind<unit_pillage::Repair>(worlds.pillage);
    bind<unit_pillage::RepairRoute>(worlds.pillage);
    bind<trade_operations::XP2MakeTradeRoute>(worlds.trade);
    bind<teleport_operations::TeleportTo>(worlds.teleport);
    bind<teleport_operations::TeleportToCity>(worlds.teleport);
    bind<culture_operations::DesignatePark>(worlds.culture ? &worlds.culture->SharedParks() : nullptr);
    bind<spy_operations::xp1::SpyCounterspy>(worlds.spies);
    bind<spy_operations::xp1::SpyDisruptRocketry>(worlds.spies);
    bind<spy_operations::xp1::SpyGainSources>(worlds.spies);
    bind<spy_operations::xp1::SpyGreatWorkHeist>(worlds.spies);
    bind<spy_operations::xp1::SpyListeningPost>(worlds.spies);
    bind<spy_operations::xp1::SpyRecruitPartisans>(worlds.spies);
    bind<spy_operations::xp1::SpySabotageProduction>(worlds.spies);
    bind<spy_operations::xp1::SpySiphonFunds>(worlds.spies);
    bind<spy_operations::xp1::SpyStealTechBoost>(worlds.spies);
    bind<spy_operations::xp1::SpyTravelNewCity>(worlds.spies);
    bind<cleanup_orders::ClearContamination>(worlds.cleanup);
    bind<rest_repair::Alert>(worlds.rest);
    bind<religious_actions::ReligiousHeal>(worlds.religious);
    external(0xa590ba46); // ExecuteScript
    bind<spy_operations::xp1::SpyFabricateScandal>(worlds.spies);
    bind<spy_operations::xp1::SpyFomentUnrest>(worlds.spies);
    bind<spy_operations::xp1::SpyNeutralizeGovernor>(worlds.spies);
    replace<coastal_raid::xp2::CoastalRaid>(worlds.coastal_raid);
    replace<unit_pillage::Pillage>(worlds.pillage);
    replace<xp2::SpreadReligion>(worlds.spread);
    bind<culture_operations::TourismBomb>(worlds.culture);
    bind<spy_operations::xp2::SpyBreachDam>(worlds.spies);
    external(0xa92585ad); // XP3 CauseDisaster
    external(0x6e290af6); // XP3 SacrificeUnit
    external(0x8c676517); // SpyZombify
}

} // namespace

void Registry::RegisterXP2(const Worlds& worlds) {
    RegistrationPass{*this, worlds, true}.run();
}

void Registry::RegisterAvailable(const Worlds& worlds) {
    RegistrationPass{*this, worlds, false}.run();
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

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>
// XP2 pending 0x2247720
c6::unit_operations::Definitions::DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x2247720";
}
// XP2 pending 0x22479d0
c6::unit_operations::Definitions::~DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x22479d0";
}
// XP2 pending 0x22a6170
void c6::unit_operations::Definitions::clear() {
    throw "TODO: reconstruct 0x22a6170";
}
// XP2 pending 0x2313ea0
void c6::unit_operations::Definitions::reserve(uint32_t count) {
    throw "TODO: reconstruct 0x2313ea0";
}
// XP2 pending 0x2313ee0
void c6::unit_operations::Definitions::push_back(GameCore::Definition::UnitOperation * value) {
    throw "TODO: reconstruct 0x2313ee0";
}
// XP2 pending 0x231eff0
c6::unit_operations::Definitions::iterator c6::unit_operations::Definitions::begin() {
    throw "TODO: reconstruct 0x231eff0";
}
// XP2 pending 0x20e3640
c6::unit_operations::Definitions::const_iterator c6::unit_operations::Definitions::begin() const {
    throw "TODO: reconstruct 0x20e3640";
}
// XP2 pending 0x231f000
c6::unit_operations::Definitions::iterator c6::unit_operations::Definitions::end() {
    throw "TODO: reconstruct 0x231f000";
}
// XP2 pending 0x20e3650
c6::unit_operations::Definitions::const_iterator c6::unit_operations::Definitions::end() const {
    throw "TODO: reconstruct 0x20e3650";
}
// XP2 pending 0x20e9bc0
uint32_t c6::unit_operations::Definitions::GetCount() const {
    throw "TODO: reconstruct 0x20e9bc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitOperation
// XP2 pending 0x2275be0
c6::unit_operations::Definition::Definition() {
    throw "TODO: reconstruct 0x2275be0";
}
// XP2 pending 0x22816d0
c6::unit_operations::Definition::~Definition() {
    throw "TODO: reconstruct 0x22816d0";
}
// XP2 pending 0x2281770
c6::unit_operations::Definition::~Definition() {
    throw "TODO: reconstruct 0x2281770";
}
// XP2 pending 0x2324e50
int32 c6::unit_operations::Definition::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x2324e50";
}
// XP2 pending 0x2275d90
void c6::unit_operations::Definition::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x2275d90";
}
// XP2 pending 0x2313ed0
void c6::unit_operations::Definition::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x2313ed0";
}
// XP2 pending 0x20b4050
const char * c6::unit_operations::Definition::GetTypeName() const {
    throw "TODO: reconstruct 0x20b4050";
}
// XP2 pending 0x2bea350
int32 c6::unit_operations::Definition::GetBaseProbability() const {
    throw "TODO: reconstruct 0x2bea350";
}
// XP2 pending 0x2275da0
void c6::unit_operations::Definition::SetBaseProbability(int32 baseProbability) {
    throw "TODO: reconstruct 0x2275da0";
}
// XP2 pending 0x221cfe0
void c6::unit_operations::Definition::SetCategoryInUI(const char * categoryInUI) {
    throw "TODO: reconstruct 0x221cfe0";
}
// XP2 pending 0x295c910
const char * c6::unit_operations::Definition::GetDescription() const {
    throw "TODO: reconstruct 0x295c910";
}
// XP2 pending 0x221d040
void c6::unit_operations::Definition::SetDescription(const char * description) {
    throw "TODO: reconstruct 0x221d040";
}
// XP2 pending 0x221d060
void c6::unit_operations::Definition::SetDisabledHelp(const char * disabledHelp) {
    throw "TODO: reconstruct 0x221d060";
}
// XP2 pending 0x2bea3b0
int32 c6::unit_operations::Definition::GetEnemyLevelProbChange() const {
    throw "TODO: reconstruct 0x2bea3b0";
}
// XP2 pending 0x2275db0
void c6::unit_operations::Definition::SetEnemyLevelProbChange(int32 enemyLevelProbChange) {
    throw "TODO: reconstruct 0x2275db0";
}
// XP2 pending 0x2bea3a0
int32 c6::unit_operations::Definition::GetEnemyProbChange() const {
    throw "TODO: reconstruct 0x2bea3a0";
}
// XP2 pending 0x2275dc0
void c6::unit_operations::Definition::SetEnemyProbChange(int32 enemyProbChange) {
    throw "TODO: reconstruct 0x2275dc0";
}
// XP2 pending 0x221d0c0
void c6::unit_operations::Definition::SetHelp(const char * help) {
    throw "TODO: reconstruct 0x221d0c0";
}
// XP2 pending 0x2275dd0
void c6::unit_operations::Definition::SetIsHoldCycling(bool holdCycling) {
    throw "TODO: reconstruct 0x2275dd0";
}
// XP2 pending 0x221d120
void c6::unit_operations::Definition::SetHotkeyId(const char * hotkeyId) {
    throw "TODO: reconstruct 0x221d120";
}
// XP2 pending 0x221d180
void c6::unit_operations::Definition::SetIcon(const char * icon) {
    throw "TODO: reconstruct 0x221d180";
}
// XP2 pending 0x221d1a0
void c6::unit_operations::Definition::SetInterfaceMode(const char * interfaceMode) {
    throw "TODO: reconstruct 0x221d1a0";
}
// XP2 pending 0x2bea360
int32 c6::unit_operations::Definition::GetLevelProbChange() const {
    throw "TODO: reconstruct 0x2bea360";
}
// XP2 pending 0x2275df0
void c6::unit_operations::Definition::SetLevelProbChange(int32 levelProbChange) {
    throw "TODO: reconstruct 0x2275df0";
}
// XP2 pending 0x2275e00
void c6::unit_operations::Definition::SetIsOffensive(bool offensive) {
    throw "TODO: reconstruct 0x2275e00";
}
// XP2 pending 0x2704a30
const char * c6::unit_operations::Definition::GetOperationType() const {
    throw "TODO: reconstruct 0x2704a30";
}
// XP2 pending 0x2c60f70
uint32 c6::unit_operations::Definition::GetOperationTypeHash() const {
    throw "TODO: reconstruct 0x2c60f70";
}
// XP2 pending 0x221d210
void c6::unit_operations::Definition::SetOperationType(const char * operationType) {
    throw "TODO: reconstruct 0x221d210";
}
// XP2 pending 0x221d250
void c6::unit_operations::Definition::SetPrereqCivic(const char * prereqCivic) {
    throw "TODO: reconstruct 0x221d250";
}
// XP2 pending 0x221d2c0
void c6::unit_operations::Definition::SetPrereqTech(const char * prereqTech) {
    throw "TODO: reconstruct 0x221d2c0";
}
// XP2 pending 0x221d330
void c6::unit_operations::Definition::SetSound(const char * sound) {
    throw "TODO: reconstruct 0x221d330";
}
// XP2 pending 0x221d3a0
void c6::unit_operations::Definition::SetTargetDistrict(const char * targetDistrict) {
    throw "TODO: reconstruct 0x221d3a0";
}
// XP2 pending 0x2275e20
void c6::unit_operations::Definition::SetTurns(int32 turns) {
    throw "TODO: reconstruct 0x2275e20";
}
// XP2 pending 0x2275e30
void c6::unit_operations::Definition::SetIsVisibleInUI(bool visibleInUI) {
    throw "TODO: reconstruct 0x2275e30";
}
// XP2 pending 0x2324e70
void c6::unit_operations::Definition::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    throw "TODO: reconstruct 0x2324e70";
}
// XP2 pending 0x2324ea0
void c6::unit_operations::Definition::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    throw "TODO: reconstruct 0x2324ea0";
}
// XP2 pending 0x20b3dd0
const GameCore::Definition::District * c6::unit_operations::Definition::GetTargetDistrictReference() const {
    throw "TODO: reconstruct 0x20b3dd0";
}
// XP2 pending 0x2324ed0
void c6::unit_operations::Definition::SetTargetDistrictReference(const GameCore::Definition::District * targetDistrictReference) {
    throw "TODO: reconstruct 0x2324ed0";
}
// XP2 pending 0x231f010
void c6::unit_operations::Definition::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231f010";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Exports::UnitOperations
// XP2 pending 0x2c942a0
c6::unit_operations::UnitOperations::UnitOperations() {
    throw "TODO: reconstruct 0x2c942a0";
}
// XP2 pending 0x2c942c0
c6::unit_operations::UnitOperations::~UnitOperations() {
    throw "TODO: reconstruct 0x2c942c0";
}
// XP2 pending 0x2c942d0
void * c6::unit_operations::UnitOperations::QueryInterface(Types::GUID guidInterface) {
    throw "TODO: reconstruct 0x2c942d0";
}
// XP2 pending 0x2c94330
void c6::unit_operations::UnitOperations::Destroy() {
    throw "TODO: reconstruct 0x2c94330";
}
// XP2 pending 0x2c943a0
unsigned int c6::unit_operations::UnitOperations::IncrementReference() {
    throw "TODO: reconstruct 0x2c943a0";
}
// XP2 pending 0x2c943b0
unsigned int c6::unit_operations::UnitOperations::DecrementReference() {
    throw "TODO: reconstruct 0x2c943b0";
}
// XP2 pending 0x2c94280
void c6::unit_operations::UnitOperations::operator delete(void * p) {
    throw "TODO: reconstruct 0x2c94280";
}
// XP2 pending 0x2c94290
void * c6::unit_operations::UnitOperations::operator new(size_t bytes) {
    throw "TODO: reconstruct 0x2c94290";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void>
// XP2 pending 0x2c2d520
GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void> & c6::unit_operations::Disabled::operator=(const GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void> &) {
    throw "TODO: reconstruct 0x2c2d520";
}
// XP2 pending 0x2c3fc10
c6::unit_operations::Disabled::~IndexList() {
    throw "TODO: reconstruct 0x2c3fc10";
}
// XP2 pending 0x2c3fd30
GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void> & c6::unit_operations::Disabled::operator=(GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void> &&) {
    throw "TODO: reconstruct 0x2c3fd30";
}
// XP2 pending 0x2c3f020
c6::unit_operations::Disabled::IndexList() {
    throw "TODO: reconstruct 0x2c3f020";
}
// XP2 pending 0x2c3fb10
void c6::unit_operations::Disabled::Reset() {
    throw "TODO: reconstruct 0x2c3fb10";
}
// XP2 pending 0x2c2c1c0
void c6::unit_operations::Disabled::Reset(const bool & value) {
    throw "TODO: reconstruct 0x2c2c1c0";
}
// XP2 pending 0x2c3fcf0
const Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & c6::unit_operations::Disabled::get() const {
    throw "TODO: reconstruct 0x2c3fcf0";
}
// XP2 pending 0x2c3fbc0
Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & c6::unit_operations::Disabled::edit() {
    throw "TODO: reconstruct 0x2c3fbc0";
}
// XP2 pending 0x2c2c740
const bool & c6::unit_operations::Disabled::operator[](int i) const {
    throw "TODO: reconstruct 0x2c2c740";
}
// XP2 pending 0x2c2c280
bool & c6::unit_operations::Disabled::operator[](int i) {
    throw "TODO: reconstruct 0x2c2c280";
}
// XP2 pending 0x2c3fbd0
std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void> c6::unit_operations::Disabled::DoReset<bool>() {
    throw "TODO: reconstruct 0x2c3fbd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Pillage::ClassParameters
// XP2 pending 0x2da5ce0
c6::unit_operations::PillageParameters::PillageParameters() {
    throw "TODO: reconstruct 0x2da5ce0";
}
// XP2 pending 0x2da5d70
c6::unit_operations::PillageParameters::~PillageParameters() {
    throw "TODO: reconstruct 0x2da5d70";
}
// XP2 pending 0x2da5360
AutoVariableString c6::unit_operations::PillageParameters::toString() const {
    throw "TODO: reconstruct 0x2da5360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Repair::ClassParameters
// XP2 pending 0x2daa7a0
c6::unit_operations::RepairParameters::~RepairParameters() {
    throw "TODO: reconstruct 0x2daa7a0";
}
// XP2 pending 0x2daa710
c6::unit_operations::RepairParameters::RepairParameters() {
    throw "TODO: reconstruct 0x2daa710";
}
// XP2 pending 0x2daa220
AutoVariableString c6::unit_operations::RepairParameters::toString() const {
    throw "TODO: reconstruct 0x2daa220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::BuildImprovement::ClassParameters
// XP2 pending 0x2dc3960
c6::unit_operations::BuildParameters::BuildParameters() {
    throw "TODO: reconstruct 0x2dc3960";
}
// XP2 pending 0x2dc39f0
c6::unit_operations::BuildParameters::~BuildParameters() {
    throw "TODO: reconstruct 0x2dc39f0";
}
// XP2 pending 0x2dc2180
bool c6::unit_operations::BuildParameters::Write(Data::TypedVariantMap & kParameters) const {
    throw "TODO: reconstruct 0x2dc2180";
}
// XP2 pending 0x2dc21a0
AutoVariableString c6::unit_operations::BuildParameters::toString() const {
    throw "TODO: reconstruct 0x2dc21a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::SharedParameters::SingleLocation
// XP2 pending 0x2d52030
c6::unit_operations::SingleLocation::~SingleLocation() {
    throw "TODO: reconstruct 0x2d52030";
}
// XP2 pending 0x2d7e580
c6::unit_operations::SingleLocation::SingleLocation() {
    throw "TODO: reconstruct 0x2d7e580";
}
// XP2 pending 0x2d51df0
AutoVariableString c6::unit_operations::SingleLocation::toString() const {
    throw "TODO: reconstruct 0x2d51df0";
}
#endif // XP2 scaffold
