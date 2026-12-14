#include "c6/unit_operations.hpp"

#include "c6/apostle_operations.hpp"
#include "c6/archaeology.hpp"
#include "c6/builder.hpp"
#include "c6/builder_operations.hpp"
#include "c6/cleanup_orders.hpp"
#include "c6/coastal_raid.hpp"
#include "c6/culture_components.hpp"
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

// Linux XP2 RVA 0x2da2e10
Registry::Registry(const Definitions& rows) : definitions(rows) {}

// Linux XP2 RVA 0x2da1260
const Registry* Registry::Get(const components::Game& game) {
    return dynamic_cast<const Registry*>(game.GetComponentByIndex(game.unit_operations_index));
}

// Linux XP2 RVA 0x2da1280
Registry* Registry::Edit(components::Game& game) {
    return dynamic_cast<Registry*>(game.EditComponentByIndex(game.unit_operations_index));
}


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
    auto* sites = worlds.archaeology;
    if (worlds.harvest) {
        if (auto* game = worlds.harvest->build.game.grants.game.components)
            sites = components::GameArchaeologyComponent::Edit(*game);
    }
    if (sites) archaeology::Register(registry, *sites);
    else external(archaeology::ExtractArtifact::GetOperationHash());
    bind<movement_operations::WaitFor>(worlds.movement);
    bind<builder::BuildImprovement>(worlds.build);
    bind<builder::BuildImprovementAdjacent>(worlds.build, worlds.routes);
    bind<builder::BuildRoute>(worlds.routes);
    bind<harvest::HarvestResource>(worlds.harvest);
    bind<builder::PlantForest>(worlds.planting);
    external(harvest::BaseRemoveFeature::GetOperationHash());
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
    /* XP2 assembly
    0x2247720: xorps  xmm0,xmm0
    0x2247723: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247727: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224772b: movups XMMWORD PTR [rdi],xmm0
    0x224772e: ret
    */
    throw "TODO: reconstruct 0x2247720";
}
// XP2 pending 0x22479d0
c6::unit_operations::Definitions::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22479d0: push   rbx
    0x22479d1: mov    rbx,rdi
    0x22479d4: call   1e74ad0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::clear()@plt>
    0x22479d9: lea    rdi,[rbx+0x18]
    0x22479dd: call   1e1e350 <std::__1::__vector_base<GameCore::Definition::UnitOperation*, std::__1::allocator<GameCore::Definition::UnitOperation*> >::~__vector_base()@plt>
    0x22479e2: mov    rdi,rbx
    0x22479e5: pop    rbx
    0x22479e6: jmp    1e1e350 <std::__1::__vector_base<GameCore::Definition::UnitOperation*, std::__1::allocator<GameCore::Definition::UnitOperation*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22479d0";
}
// XP2 pending 0x22a6170
void c6::unit_operations::Definitions::clear() {
    /* XP2 assembly
    0x22a6170: push   r15
    0x22a6172: push   r14
    0x22a6174: push   rbx
    0x22a6175: mov    r14,rdi
    0x22a6178: mov    rbx,QWORD PTR [r14]
    0x22a617b: mov    r15,QWORD PTR [r14+0x8]
    0x22a617f: cmp    rbx,r15
    0x22a6182: je     22a61a7
    0x22a6184: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a6190: mov    rdi,QWORD PTR [rbx]
    0x22a6193: test   rdi,rdi
    0x22a6196: je     22a619e
    0x22a6198: mov    rax,QWORD PTR [rdi]
    0x22a619b: call   QWORD PTR [rax+0x8]
    0x22a619e: add    rbx,0x8
    0x22a61a2: cmp    r15,rbx
    0x22a61a5: jne    22a6190
    0x22a61a7: mov    rax,QWORD PTR [r14]
    0x22a61aa: mov    rcx,QWORD PTR [r14+0x18]
    0x22a61ae: mov    QWORD PTR [r14+0x8],rax
    0x22a61b2: mov    QWORD PTR [r14+0x20],rcx
    0x22a61b6: pop    rbx
    0x22a61b7: pop    r14
    0x22a61b9: pop    r15
    0x22a61bb: ret
    */
    throw "TODO: reconstruct 0x22a6170";
}
// XP2 pending 0x2313ea0
void c6::unit_operations::Definitions::reserve(uint32_t count) {
    /* XP2 assembly
    0x2313ea0: push   r14
    0x2313ea2: push   rbx
    0x2313ea3: push   rax
    0x2313ea4: mov    rbx,rdi
    0x2313ea7: mov    r14d,esi
    0x2313eaa: mov    rsi,r14
    0x2313ead: call   1e0ba90 <std::__1::vector<GameCore::Definition::UnitOperation*, std::__1::allocator<GameCore::Definition::UnitOperation*> >::reserve(unsigned long)@plt>
    0x2313eb2: add    rbx,0x18
    0x2313eb6: mov    rdi,rbx
    0x2313eb9: mov    rsi,r14
    0x2313ebc: add    rsp,0x8
    0x2313ec0: pop    rbx
    0x2313ec1: pop    r14
    0x2313ec3: jmp    1e0ba90 <std::__1::vector<GameCore::Definition::UnitOperation*, std::__1::allocator<GameCore::Definition::UnitOperation*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2313ea0";
}
// XP2 pending 0x2313ee0
void c6::unit_operations::Definitions::push_back(GameCore::Definition::UnitOperation * value) {
    /* XP2 assembly
    0x2313ee0: push   r14
    0x2313ee2: push   rbx
    0x2313ee3: push   rax
    0x2313ee4: mov    rbx,rdi
    0x2313ee7: mov    QWORD PTR [rsp],rsi
    0x2313eeb: test   rsi,rsi
    0x2313eee: je     2313f38
    0x2313ef0: mov    rax,QWORD PTR [rbx+0x8]
    0x2313ef4: cmp    rax,QWORD PTR [rbx+0x10]
    0x2313ef8: jae    2313f08
    0x2313efa: mov    rcx,QWORD PTR [rsp]
    0x2313efe: mov    QWORD PTR [rax],rcx
    0x2313f01: add    QWORD PTR [rbx+0x8],0x8
    0x2313f06: jmp    2313f13
    0x2313f08: mov    rsi,rsp
    0x2313f0b: mov    rdi,rbx
    0x2313f0e: call   1e021e0 <void std::__1::vector<GameCore::Definition::UnitOperation*, std::__1::allocator<GameCore::Definition::UnitOperation*> >::__emplace_back_slow_path<GameCore::Definition::UnitOperation*&>(GameCore::Definition::UnitOperation*&)@plt>
    0x2313f13: mov    rdi,QWORD PTR [rbx+0x18]
    0x2313f17: mov    rsi,QWORD PTR [rbx+0x20]
    0x2313f1b: lea    rbx,[rbx+0x18]
    0x2313f1f: mov    r14,rsp
    0x2313f22: mov    rdx,r14
    0x2313f25: call   1f796f0 <std::__1::__wrap_iter<GameCore::Definition::UnitOperation**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::UnitOperation**>, GameCore::Definition::UnitOperation*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::push_back(GameCore::Definition::UnitOperation*)::{lambda(GameCore::Definition::UnitOperation const*, GameCore::Definition::UnitOperation const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::UnitOperation**>, std::__1::__wrap_iter<GameCore::Definition::UnitOperation**>, GameCore::Definition::UnitOperation* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::push_back(GameCore::Definition::UnitOperation*)::{lambda(GameCore::Definition::UnitOperation const*, GameCore::Definition::UnitOperation const*)#1})@plt>
    0x2313f2a: mov    rdi,rbx
    0x2313f2d: mov    rsi,rax
    0x2313f30: mov    rdx,r14
    0x2313f33: call   1ed7d90 <std::__1::__wrap_iter<GameCore::Definition::UnitOperation**> std::__1::vector<GameCore::Definition::UnitOperation*, std::__1::allocator<GameCore::Definition::UnitOperation*> >::emplace<GameCore::Definition::UnitOperation*&>(std::__1::__wrap_iter<GameCore::Definition::UnitOperation* const*>, GameCore::Definition::UnitOperation*&)@plt>
    0x2313f38: add    rsp,0x8
    0x2313f3c: pop    rbx
    0x2313f3d: pop    r14
    0x2313f3f: ret
    */
    throw "TODO: reconstruct 0x2313ee0";
}
// XP2 pending 0x231eff0
c6::unit_operations::Definitions::iterator c6::unit_operations::Definitions::begin() {
    /* XP2 assembly
    0x231eff0: mov    rax,QWORD PTR [rdi]
    0x231eff3: ret
    */
    throw "TODO: reconstruct 0x231eff0";
}
// XP2 pending 0x20e3640
c6::unit_operations::Definitions::const_iterator c6::unit_operations::Definitions::begin() const {
    /* XP2 assembly
    0x20e3640: mov    rax,QWORD PTR [rdi]
    0x20e3643: ret
    */
    throw "TODO: reconstruct 0x20e3640";
}
// XP2 pending 0x231f000
c6::unit_operations::Definitions::iterator c6::unit_operations::Definitions::end() {
    /* XP2 assembly
    0x231f000: mov    rax,QWORD PTR [rdi+0x8]
    0x231f004: ret
    */
    throw "TODO: reconstruct 0x231f000";
}
// XP2 pending 0x20e3650
c6::unit_operations::Definitions::const_iterator c6::unit_operations::Definitions::end() const {
    /* XP2 assembly
    0x20e3650: mov    rax,QWORD PTR [rdi+0x8]
    0x20e3654: ret
    */
    throw "TODO: reconstruct 0x20e3650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitOperation
// XP2 pending 0x2275be0
c6::unit_operations::Definition::Definition() {
    /* XP2 assembly
    0x2275be0: push   rbp
    0x2275be1: push   r15
    0x2275be3: push   r14
    0x2275be5: push   r13
    0x2275be7: push   r12
    0x2275be9: push   rbx
    0x2275bea: sub    rsp,0x38
    0x2275bee: mov    r12,rdi
    0x2275bf1: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2275bf6: mov    rax,QWORD PTR [rip+0x18a7e43]        # 3b1da40 <vtable for GameCore::Definition::UnitOperation+0xf5a98>
    0x2275bfd: add    rax,0x10
    0x2275c01: mov    QWORD PTR [r12],rax
    0x2275c05: lea    rbp,[r12+0x30]
    0x2275c0a: mov    rdi,rbp
    0x2275c0d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2275c12: lea    r15,[r12+0x38]
    0x2275c17: mov    rdi,r15
    0x2275c1a: mov    QWORD PTR [rsp+0x30],rbp
    0x2275c1f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2275c24: lea    r13,[r12+0x40]
    0x2275c29: mov    rdi,r13
    0x2275c2c: mov    QWORD PTR [rsp+0x28],r15
    0x2275c31: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2275c36: lea    rbx,[r12+0x48]
    0x2275c3b: mov    rdi,rbx
    0x2275c3e: mov    QWORD PTR [rsp+0x20],r13
    0x2275c43: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275c48: lea    r14,[r12+0x58]
    0x2275c4d: mov    rdi,r14
    0x2275c50: mov    QWORD PTR [rsp+0x18],rbx
    0x2275c55: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275c5a: lea    rbp,[r12+0x68]
    0x2275c5f: mov    rdi,rbp
    0x2275c62: mov    QWORD PTR [rsp+0x10],r14
    0x2275c67: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275c6c: lea    rbx,[r12+0x78]
    0x2275c71: mov    rdi,rbx
    0x2275c74: mov    QWORD PTR [rsp+0x8],rbp
    0x2275c79: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275c7e: mov    QWORD PTR [rsp],rbx
    0x2275c82: lea    rbx,[r12+0x88]
    0x2275c8a: mov    rdi,rbx
    0x2275c8d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275c92: lea    r13,[r12+0x98]
    0x2275c9a: mov    rdi,r13
    0x2275c9d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275ca2: lea    rbp,[r12+0xa8]
    0x2275caa: mov    rdi,rbp
    0x2275cad: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275cb2: lea    r14,[r12+0xb8]
    0x2275cba: mov    rdi,r14
    0x2275cbd: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275cc2: lea    rdi,[r12+0xc8]
    0x2275cca: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275ccf: add    rsp,0x38
    0x2275cd3: pop    rbx
    0x2275cd4: pop    r12
    0x2275cd6: pop    r13
    0x2275cd8: pop    r14
    0x2275cda: pop    r15
    0x2275cdc: pop    rbp
    0x2275cdd: ret
    0x2275cde: mov    r15,rax
    0x2275ce1: mov    rdi,r14
    0x2275ce4: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275ce9: jmp    2275cee
    0x2275ceb: mov    r15,rax
    0x2275cee: mov    rdi,rbp
    0x2275cf1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275cf6: jmp    2275cfb
    0x2275cf8: mov    r15,rax
    0x2275cfb: mov    rdi,r13
    0x2275cfe: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275d03: jmp    2275d08
    0x2275d05: mov    r15,rax
    0x2275d08: mov    rdi,rbx
    0x2275d0b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275d10: jmp    2275d15
    0x2275d12: mov    r15,rax
    0x2275d15: mov    rdi,QWORD PTR [rsp]
    0x2275d19: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275d1e: mov    rdi,QWORD PTR [rsp+0x8]
    0x2275d23: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275d28: mov    rdi,QWORD PTR [rsp+0x10]
    0x2275d2d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275d32: mov    rdi,QWORD PTR [rsp+0x18]
    0x2275d37: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275d3c: mov    rdi,QWORD PTR [rsp+0x20]
    0x2275d41: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2275d46: mov    rdi,QWORD PTR [rsp+0x28]
    0x2275d4b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2275d50: mov    rdi,QWORD PTR [rsp+0x30]
    0x2275d55: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2275d5a: mov    rdi,r12
    0x2275d5d: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2275d62: mov    rdi,r15
    0x2275d65: call   1f76d40 <_Unwind_Resume@plt>
    0x2275d6a: mov    r15,rax
    0x2275d6d: jmp    2275d1e
    0x2275d6f: mov    r15,rax
    0x2275d72: jmp    2275d28
    0x2275d74: mov    r15,rax
    0x2275d77: jmp    2275d32
    0x2275d79: mov    r15,rax
    0x2275d7c: jmp    2275d3c
    0x2275d7e: mov    r15,rax
    0x2275d81: jmp    2275d46
    0x2275d83: mov    r15,rax
    0x2275d86: jmp    2275d50
    0x2275d88: mov    r15,rax
    0x2275d8b: jmp    2275d5a
    */
    throw "TODO: reconstruct 0x2275be0";
}
// XP2 pending 0x22816d0
c6::unit_operations::Definition::~Definition() {
    /* XP2 assembly
    0x22816d0: push   rbx
    0x22816d1: mov    rbx,rdi
    0x22816d4: mov    rax,QWORD PTR [rip+0x189c365]        # 3b1da40 <vtable for GameCore::Definition::UnitOperation+0xf5a98>
    0x22816db: add    rax,0x10
    0x22816df: mov    QWORD PTR [rbx],rax
    0x22816e2: lea    rdi,[rbx+0xc8]
    0x22816e9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22816ee: lea    rdi,[rbx+0xb8]
    0x22816f5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22816fa: lea    rdi,[rbx+0xa8]
    0x2281701: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281706: lea    rdi,[rbx+0x98]
    0x228170d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281712: lea    rdi,[rbx+0x88]
    0x2281719: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228171e: lea    rdi,[rbx+0x78]
    0x2281722: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281727: lea    rdi,[rbx+0x68]
    0x228172b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281730: lea    rdi,[rbx+0x58]
    0x2281734: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281739: lea    rdi,[rbx+0x48]
    0x228173d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281742: lea    rdi,[rbx+0x40]
    0x2281746: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228174b: lea    rdi,[rbx+0x38]
    0x228174f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281754: lea    rdi,[rbx+0x30]
    0x2281758: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228175d: mov    rdi,rbx
    0x2281760: pop    rbx
    0x2281761: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x22816d0";
}
// XP2 pending 0x2281770
c6::unit_operations::Definition::~Definition() {
    /* XP2 assembly
    0x2281770: push   rbx
    0x2281771: mov    rbx,rdi
    0x2281774: call   1f23340 <GameCore::Definition::UnitOperation::~UnitOperation()@plt>
    0x2281779: mov    rdi,rbx
    0x228177c: pop    rbx
    0x228177d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281770";
}
// XP2 pending 0x2324e50
int32 c6::unit_operations::Definition::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2324e50: mov    eax,DWORD PTR [rdi+0x10]
    0x2324e53: ret
    */
    throw "TODO: reconstruct 0x2324e50";
}
// XP2 pending 0x2275d90
void c6::unit_operations::Definition::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2275d90: mov    DWORD PTR [rdi+0x10],esi
    0x2275d93: ret
    */
    throw "TODO: reconstruct 0x2275d90";
}
// XP2 pending 0x2313ed0
void c6::unit_operations::Definition::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2313ed0: mov    DWORD PTR [rdi+0x14],esi
    0x2313ed3: ret
    */
    throw "TODO: reconstruct 0x2313ed0";
}
// XP2 pending 0x2275da0
void c6::unit_operations::Definition::SetBaseProbability(int32 baseProbability) {
    /* XP2 assembly
    0x2275da0: mov    DWORD PTR [rdi+0x1c],esi
    0x2275da3: ret
    */
    throw "TODO: reconstruct 0x2275da0";
}
// XP2 pending 0x221cfe0
void c6::unit_operations::Definition::SetCategoryInUI(const char * categoryInUI) {
    /* XP2 assembly
    0x221cfe0: push   r14
    0x221cfe2: push   rbx
    0x221cfe3: push   rax
    0x221cfe4: mov    rbx,rdi
    0x221cfe7: test   rsi,rsi
    0x221cfea: je     221d016
    0x221cfec: mov    r14,rsp
    0x221cfef: mov    rdi,r14
    0x221cff2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221cff7: add    rbx,0x48
    0x221cffb: mov    rdi,rbx
    0x221cffe: mov    rsi,r14
    0x221d001: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221d006: mov    rdi,rsp
    0x221d009: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d00e: add    rsp,0x8
    0x221d012: pop    rbx
    0x221d013: pop    r14
    0x221d015: ret
    0x221d016: add    rbx,0x48
    0x221d01a: mov    rdi,rbx
    0x221d01d: add    rsp,0x8
    0x221d021: pop    rbx
    0x221d022: pop    r14
    0x221d024: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221d029: mov    rbx,rax
    0x221d02c: mov    rdi,rsp
    0x221d02f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d034: mov    rdi,rbx
    0x221d037: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221cfe0";
}
// XP2 pending 0x295c910
const char * c6::unit_operations::Definition::GetDescription() const {
    /* XP2 assembly
    0x295c910: add    rdi,0x30
    0x295c914: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x295c910";
}
// XP2 pending 0x221d040
void c6::unit_operations::Definition::SetDescription(const char * description) {
    /* XP2 assembly
    0x221d040: add    rdi,0x30
    0x221d044: test   rsi,rsi
    0x221d047: je     221d04e
    0x221d049: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221d04e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221d040";
}
// XP2 pending 0x221d060
void c6::unit_operations::Definition::SetDisabledHelp(const char * disabledHelp) {
    /* XP2 assembly
    0x221d060: push   r14
    0x221d062: push   rbx
    0x221d063: push   rax
    0x221d064: mov    rbx,rdi
    0x221d067: test   rsi,rsi
    0x221d06a: je     221d096
    0x221d06c: mov    r14,rsp
    0x221d06f: mov    rdi,r14
    0x221d072: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221d077: add    rbx,0x58
    0x221d07b: mov    rdi,rbx
    0x221d07e: mov    rsi,r14
    0x221d081: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221d086: mov    rdi,rsp
    0x221d089: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d08e: add    rsp,0x8
    0x221d092: pop    rbx
    0x221d093: pop    r14
    0x221d095: ret
    0x221d096: add    rbx,0x58
    0x221d09a: mov    rdi,rbx
    0x221d09d: add    rsp,0x8
    0x221d0a1: pop    rbx
    0x221d0a2: pop    r14
    0x221d0a4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221d0a9: mov    rbx,rax
    0x221d0ac: mov    rdi,rsp
    0x221d0af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d0b4: mov    rdi,rbx
    0x221d0b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221d060";
}
// XP2 pending 0x2275db0
void c6::unit_operations::Definition::SetEnemyLevelProbChange(int32 enemyLevelProbChange) {
    /* XP2 assembly
    0x2275db0: mov    DWORD PTR [rdi+0x20],esi
    0x2275db3: ret
    */
    throw "TODO: reconstruct 0x2275db0";
}
// XP2 pending 0x2275dc0
void c6::unit_operations::Definition::SetEnemyProbChange(int32 enemyProbChange) {
    /* XP2 assembly
    0x2275dc0: mov    DWORD PTR [rdi+0x24],esi
    0x2275dc3: ret
    */
    throw "TODO: reconstruct 0x2275dc0";
}
// XP2 pending 0x221d0c0
void c6::unit_operations::Definition::SetHelp(const char * help) {
    /* XP2 assembly
    0x221d0c0: push   r14
    0x221d0c2: push   rbx
    0x221d0c3: push   rax
    0x221d0c4: mov    rbx,rdi
    0x221d0c7: test   rsi,rsi
    0x221d0ca: je     221d0f6
    0x221d0cc: mov    r14,rsp
    0x221d0cf: mov    rdi,r14
    0x221d0d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221d0d7: add    rbx,0x68
    0x221d0db: mov    rdi,rbx
    0x221d0de: mov    rsi,r14
    0x221d0e1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221d0e6: mov    rdi,rsp
    0x221d0e9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d0ee: add    rsp,0x8
    0x221d0f2: pop    rbx
    0x221d0f3: pop    r14
    0x221d0f5: ret
    0x221d0f6: add    rbx,0x68
    0x221d0fa: mov    rdi,rbx
    0x221d0fd: add    rsp,0x8
    0x221d101: pop    rbx
    0x221d102: pop    r14
    0x221d104: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221d109: mov    rbx,rax
    0x221d10c: mov    rdi,rsp
    0x221d10f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d114: mov    rdi,rbx
    0x221d117: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221d0c0";
}
// XP2 pending 0x2275dd0
void c6::unit_operations::Definition::SetIsHoldCycling(bool holdCycling) {
    /* XP2 assembly
    0x2275dd0: mov    al,BYTE PTR [rdi+0xd8]
    0x2275dd6: and    al,0xfe
    0x2275dd8: or     al,sil
    0x2275ddb: mov    BYTE PTR [rdi+0xd8],al
    0x2275de1: ret
    */
    throw "TODO: reconstruct 0x2275dd0";
}
// XP2 pending 0x221d120
void c6::unit_operations::Definition::SetHotkeyId(const char * hotkeyId) {
    /* XP2 assembly
    0x221d120: push   r14
    0x221d122: push   rbx
    0x221d123: push   rax
    0x221d124: mov    rbx,rdi
    0x221d127: test   rsi,rsi
    0x221d12a: je     221d156
    0x221d12c: mov    r14,rsp
    0x221d12f: mov    rdi,r14
    0x221d132: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221d137: add    rbx,0x78
    0x221d13b: mov    rdi,rbx
    0x221d13e: mov    rsi,r14
    0x221d141: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221d146: mov    rdi,rsp
    0x221d149: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d14e: add    rsp,0x8
    0x221d152: pop    rbx
    0x221d153: pop    r14
    0x221d155: ret
    0x221d156: add    rbx,0x78
    0x221d15a: mov    rdi,rbx
    0x221d15d: add    rsp,0x8
    0x221d161: pop    rbx
    0x221d162: pop    r14
    0x221d164: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221d169: mov    rbx,rax
    0x221d16c: mov    rdi,rsp
    0x221d16f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d174: mov    rdi,rbx
    0x221d177: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221d120";
}
// XP2 pending 0x221d180
void c6::unit_operations::Definition::SetIcon(const char * icon) {
    /* XP2 assembly
    0x221d180: add    rdi,0x38
    0x221d184: test   rsi,rsi
    0x221d187: je     221d18e
    0x221d189: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221d18e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221d180";
}
// XP2 pending 0x221d1a0
void c6::unit_operations::Definition::SetInterfaceMode(const char * interfaceMode) {
    /* XP2 assembly
    0x221d1a0: push   r14
    0x221d1a2: push   rbx
    0x221d1a3: push   rax
    0x221d1a4: mov    rbx,rdi
    0x221d1a7: test   rsi,rsi
    0x221d1aa: je     221d1d9
    0x221d1ac: mov    r14,rsp
    0x221d1af: mov    rdi,r14
    0x221d1b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221d1b7: add    rbx,0x88
    0x221d1be: mov    rdi,rbx
    0x221d1c1: mov    rsi,r14
    0x221d1c4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221d1c9: mov    rdi,rsp
    0x221d1cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d1d1: add    rsp,0x8
    0x221d1d5: pop    rbx
    0x221d1d6: pop    r14
    0x221d1d8: ret
    0x221d1d9: add    rbx,0x88
    0x221d1e0: mov    rdi,rbx
    0x221d1e3: add    rsp,0x8
    0x221d1e7: pop    rbx
    0x221d1e8: pop    r14
    0x221d1ea: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221d1ef: mov    rbx,rax
    0x221d1f2: mov    rdi,rsp
    0x221d1f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d1fa: mov    rdi,rbx
    0x221d1fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221d1a0";
}
// XP2 pending 0x2275df0
void c6::unit_operations::Definition::SetLevelProbChange(int32 levelProbChange) {
    /* XP2 assembly
    0x2275df0: mov    DWORD PTR [rdi+0x28],esi
    0x2275df3: ret
    */
    throw "TODO: reconstruct 0x2275df0";
}
// XP2 pending 0x2275e00
void c6::unit_operations::Definition::SetIsOffensive(bool offensive) {
    /* XP2 assembly
    0x2275e00: mov    al,BYTE PTR [rdi+0xd8]
    0x2275e06: add    sil,sil
    0x2275e09: and    al,0xfd
    0x2275e0b: or     al,sil
    0x2275e0e: mov    BYTE PTR [rdi+0xd8],al
    0x2275e14: ret
    */
    throw "TODO: reconstruct 0x2275e00";
}
// XP2 pending 0x221d210
void c6::unit_operations::Definition::SetOperationType(const char * operationType) {
    /* XP2 assembly
    0x221d210: push   r14
    0x221d212: push   rbx
    0x221d213: push   rax
    0x221d214: mov    rbx,rsi
    0x221d217: mov    r14,rdi
    0x221d21a: lea    rdi,[r14+0x40]
    0x221d21e: test   rbx,rbx
    0x221d221: je     221d235
    0x221d223: mov    rsi,rbx
    0x221d226: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221d22b: mov    rdi,rbx
    0x221d22e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221d233: jmp    221d23c
    0x221d235: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221d23a: xor    eax,eax
    0x221d23c: mov    DWORD PTR [r14+0x18],eax
    0x221d240: add    rsp,0x8
    0x221d244: pop    rbx
    0x221d245: pop    r14
    0x221d247: ret
    */
    throw "TODO: reconstruct 0x221d210";
}
// XP2 pending 0x221d250
void c6::unit_operations::Definition::SetPrereqCivic(const char * prereqCivic) {
    /* XP2 assembly
    0x221d250: push   r14
    0x221d252: push   rbx
    0x221d253: push   rax
    0x221d254: mov    rbx,rdi
    0x221d257: test   rsi,rsi
    0x221d25a: je     221d289
    0x221d25c: mov    r14,rsp
    0x221d25f: mov    rdi,r14
    0x221d262: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221d267: add    rbx,0x98
    0x221d26e: mov    rdi,rbx
    0x221d271: mov    rsi,r14
    0x221d274: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221d279: mov    rdi,rsp
    0x221d27c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d281: add    rsp,0x8
    0x221d285: pop    rbx
    0x221d286: pop    r14
    0x221d288: ret
    0x221d289: add    rbx,0x98
    0x221d290: mov    rdi,rbx
    0x221d293: add    rsp,0x8
    0x221d297: pop    rbx
    0x221d298: pop    r14
    0x221d29a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221d29f: mov    rbx,rax
    0x221d2a2: mov    rdi,rsp
    0x221d2a5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d2aa: mov    rdi,rbx
    0x221d2ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221d250";
}
// XP2 pending 0x221d2c0
void c6::unit_operations::Definition::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x221d2c0: push   r14
    0x221d2c2: push   rbx
    0x221d2c3: push   rax
    0x221d2c4: mov    rbx,rdi
    0x221d2c7: test   rsi,rsi
    0x221d2ca: je     221d2f9
    0x221d2cc: mov    r14,rsp
    0x221d2cf: mov    rdi,r14
    0x221d2d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221d2d7: add    rbx,0xa8
    0x221d2de: mov    rdi,rbx
    0x221d2e1: mov    rsi,r14
    0x221d2e4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221d2e9: mov    rdi,rsp
    0x221d2ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d2f1: add    rsp,0x8
    0x221d2f5: pop    rbx
    0x221d2f6: pop    r14
    0x221d2f8: ret
    0x221d2f9: add    rbx,0xa8
    0x221d300: mov    rdi,rbx
    0x221d303: add    rsp,0x8
    0x221d307: pop    rbx
    0x221d308: pop    r14
    0x221d30a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221d30f: mov    rbx,rax
    0x221d312: mov    rdi,rsp
    0x221d315: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d31a: mov    rdi,rbx
    0x221d31d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221d2c0";
}
// XP2 pending 0x221d330
void c6::unit_operations::Definition::SetSound(const char * sound) {
    /* XP2 assembly
    0x221d330: push   r14
    0x221d332: push   rbx
    0x221d333: push   rax
    0x221d334: mov    rbx,rdi
    0x221d337: test   rsi,rsi
    0x221d33a: je     221d369
    0x221d33c: mov    r14,rsp
    0x221d33f: mov    rdi,r14
    0x221d342: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221d347: add    rbx,0xb8
    0x221d34e: mov    rdi,rbx
    0x221d351: mov    rsi,r14
    0x221d354: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221d359: mov    rdi,rsp
    0x221d35c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d361: add    rsp,0x8
    0x221d365: pop    rbx
    0x221d366: pop    r14
    0x221d368: ret
    0x221d369: add    rbx,0xb8
    0x221d370: mov    rdi,rbx
    0x221d373: add    rsp,0x8
    0x221d377: pop    rbx
    0x221d378: pop    r14
    0x221d37a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221d37f: mov    rbx,rax
    0x221d382: mov    rdi,rsp
    0x221d385: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d38a: mov    rdi,rbx
    0x221d38d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221d330";
}
// XP2 pending 0x221d3a0
void c6::unit_operations::Definition::SetTargetDistrict(const char * targetDistrict) {
    /* XP2 assembly
    0x221d3a0: push   r14
    0x221d3a2: push   rbx
    0x221d3a3: push   rax
    0x221d3a4: mov    rbx,rdi
    0x221d3a7: test   rsi,rsi
    0x221d3aa: je     221d3d9
    0x221d3ac: mov    r14,rsp
    0x221d3af: mov    rdi,r14
    0x221d3b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221d3b7: add    rbx,0xc8
    0x221d3be: mov    rdi,rbx
    0x221d3c1: mov    rsi,r14
    0x221d3c4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221d3c9: mov    rdi,rsp
    0x221d3cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d3d1: add    rsp,0x8
    0x221d3d5: pop    rbx
    0x221d3d6: pop    r14
    0x221d3d8: ret
    0x221d3d9: add    rbx,0xc8
    0x221d3e0: mov    rdi,rbx
    0x221d3e3: add    rsp,0x8
    0x221d3e7: pop    rbx
    0x221d3e8: pop    r14
    0x221d3ea: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221d3ef: mov    rbx,rax
    0x221d3f2: mov    rdi,rsp
    0x221d3f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221d3fa: mov    rdi,rbx
    0x221d3fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221d3a0";
}
// XP2 pending 0x2275e20
void c6::unit_operations::Definition::SetTurns(int32 turns) {
    /* XP2 assembly
    0x2275e20: mov    DWORD PTR [rdi+0x2c],esi
    0x2275e23: ret
    */
    throw "TODO: reconstruct 0x2275e20";
}
// XP2 pending 0x2275e30
void c6::unit_operations::Definition::SetIsVisibleInUI(bool visibleInUI) {
    /* XP2 assembly
    0x2275e30: mov    al,BYTE PTR [rdi+0xd8]
    0x2275e36: shl    sil,0x2
    0x2275e3a: and    al,0xfb
    0x2275e3c: or     al,sil
    0x2275e3f: mov    BYTE PTR [rdi+0xd8],al
    0x2275e45: ret
    */
    throw "TODO: reconstruct 0x2275e30";
}
// XP2 pending 0x2324e70
void c6::unit_operations::Definition::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2324e70: mov    QWORD PTR [rdi+0xe0],rsi
    0x2324e77: ret
    */
    throw "TODO: reconstruct 0x2324e70";
}
// XP2 pending 0x2324ea0
void c6::unit_operations::Definition::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2324ea0: mov    QWORD PTR [rdi+0xe8],rsi
    0x2324ea7: ret
    */
    throw "TODO: reconstruct 0x2324ea0";
}
// XP2 pending 0x2324ed0
void c6::unit_operations::Definition::SetTargetDistrictReference(const GameCore::Definition::District * targetDistrictReference) {
    /* XP2 assembly
    0x2324ed0: mov    QWORD PTR [rdi+0xf0],rsi
    0x2324ed7: ret
    */
    throw "TODO: reconstruct 0x2324ed0";
}
// XP2 pending 0x231f010
void c6::unit_operations::Definition::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f010: push   r14
    0x231f012: push   rbx
    0x231f013: push   rax
    0x231f014: mov    r14,rsi
    0x231f017: mov    rbx,rdi
    0x231f01a: call   1ef7370 <GameCore::Definition::UnitOperation::GetTypeName() const@plt>
    0x231f01f: mov    rdi,rbx
    0x231f022: mov    rsi,r14
    0x231f025: mov    rdx,rax
    0x231f028: add    rsp,0x8
    0x231f02c: pop    rbx
    0x231f02d: pop    r14
    0x231f02f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231f010";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Exports::UnitOperations
// XP2 pending 0x2c942a0
c6::unit_operations::UnitOperations::UnitOperations() {
    /* XP2 assembly
    0x2c942a0: push   rbx
    0x2c942a1: mov    rbx,rdi
    0x2c942a4: call   1eba2a0 <GameCore::Interfaces::IUnitOperations1::IUnitOperations1()@plt>
    0x2c942a9: mov    rax,QWORD PTR [rip+0xe7c8f0]        # 3b10ba0 <vtable for GameCore::Exports::UnitOperations+0x1ff30>
    0x2c942b0: add    rax,0x10
    0x2c942b4: mov    QWORD PTR [rbx],rax
    0x2c942b7: mov    DWORD PTR [rbx+0x8],0x1
    0x2c942be: pop    rbx
    0x2c942bf: ret
    */
    throw "TODO: reconstruct 0x2c942a0";
}
// XP2 pending 0x2c942c0
c6::unit_operations::UnitOperations::~UnitOperations() {
    /* XP2 assembly
    0x2c942c0: ret
    */
    throw "TODO: reconstruct 0x2c942c0";
}
// XP2 pending 0x2c942d0
void * c6::unit_operations::UnitOperations::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c942d0: push   r15
    0x2c942d2: push   r14
    0x2c942d4: push   rbx
    0x2c942d5: mov    r15,rdx
    0x2c942d8: mov    rbx,rsi
    0x2c942db: mov    r14,rdi
    0x2c942de: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c942e3: mov    rcx,rdx
    0x2c942e6: mov    rdi,rbx
    0x2c942e9: mov    rsi,r15
    0x2c942ec: mov    rdx,rax
    0x2c942ef: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c942f4: test   al,al
    0x2c942f6: jne    2c94312
    0x2c942f8: call   1f825b0 <GameCore::Interfaces::IUnitOperations1::GetInterfaceId()@plt>
    0x2c942fd: mov    rcx,rdx
    0x2c94300: mov    rdi,rbx
    0x2c94303: mov    rsi,r15
    0x2c94306: mov    rdx,rax
    0x2c94309: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c9430e: test   al,al
    0x2c94310: je     2c9431c
    0x2c94312: mov    rdi,r14
    0x2c94315: call   1f91a70 <GameCore::Exports::UnitOperations::IncrementReference()@plt>
    0x2c9431a: jmp    2c9431f
    0x2c9431c: xor    r14d,r14d
    0x2c9431f: mov    rax,r14
    0x2c94322: pop    rbx
    0x2c94323: pop    r14
    0x2c94325: pop    r15
    0x2c94327: ret
    */
    throw "TODO: reconstruct 0x2c942d0";
}
// XP2 pending 0x2c94330
void c6::unit_operations::UnitOperations::Destroy() {
    /* XP2 assembly
    0x2c94330: jmp    1e2b750 <GameCore::Exports::UnitOperations::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c94330";
}
// XP2 pending 0x2c943a0
unsigned int c6::unit_operations::UnitOperations::IncrementReference() {
    /* XP2 assembly
    0x2c943a0: mov    eax,DWORD PTR [rdi+0x8]
    0x2c943a3: add    eax,0x1
    0x2c943a6: mov    DWORD PTR [rdi+0x8],eax
    0x2c943a9: ret
    */
    throw "TODO: reconstruct 0x2c943a0";
}
// XP2 pending 0x2c943b0
unsigned int c6::unit_operations::UnitOperations::DecrementReference() {
    /* XP2 assembly
    0x2c943b0: mov    eax,DWORD PTR [rdi+0x8]
    0x2c943b3: cmp    eax,0x1
    0x2c943b6: jne    2c943c5
    0x2c943b8: push   rax
    0x2c943b9: call   1e79120 <GameCore::Exports::UnitOperations::operator delete(void*)@plt>
    0x2c943be: xor    eax,eax
    0x2c943c0: add    rsp,0x8
    0x2c943c4: ret
    0x2c943c5: add    eax,0xffffffff
    0x2c943c8: mov    DWORD PTR [rdi+0x8],eax
    0x2c943cb: ret
    */
    throw "TODO: reconstruct 0x2c943b0";
}
// XP2 pending 0x2c94280
void c6::unit_operations::UnitOperations::operator delete(void * p) {
    /* XP2 assembly
    0x2c94280: push   rax
    0x2c94281: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c94286: pop    rax
    0x2c94287: ret
    0x2c94288: mov    rdi,rax
    0x2c9428b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c94280";
}
// XP2 pending 0x2c94290
void * c6::unit_operations::UnitOperations::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c94290: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c94290";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void>
// XP2 pending 0x2c2d520
GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void> & c6::unit_operations::Disabled::operator=(const GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void> &) {
    /* XP2 assembly
    0x2c2d520: push   r14
    0x2c2d522: push   rbx
    0x2c2d523: push   rax
    0x2c2d524: mov    r14,rsi
    0x2c2d527: mov    rbx,rdi
    0x2c2d52a: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2c2d52f: mov    al,BYTE PTR [r14+0x18]
    0x2c2d533: mov    BYTE PTR [rbx+0x18],al
    0x2c2d536: mov    rax,rbx
    0x2c2d539: add    rsp,0x8
    0x2c2d53d: pop    rbx
    0x2c2d53e: pop    r14
    0x2c2d540: ret
    */
    throw "TODO: reconstruct 0x2c2d520";
}
// XP2 pending 0x2c3fc10
c6::unit_operations::Disabled::~IndexList() {
    /* XP2 assembly
    0x2c3fc10: jmp    1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2c3fc10";
}
// XP2 pending 0x2c3fd30
GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void> & c6::unit_operations::Disabled::operator=(GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void> &&) {
    /* XP2 assembly
    0x2c3fd30: push   r14
    0x2c3fd32: push   rbx
    0x2c3fd33: push   rax
    0x2c3fd34: mov    r14,rsi
    0x2c3fd37: mov    rbx,rdi
    0x2c3fd3a: call   1e14480 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2c3fd3f: mov    al,BYTE PTR [r14+0x18]
    0x2c3fd43: mov    BYTE PTR [rbx+0x18],al
    0x2c3fd46: mov    rax,rbx
    0x2c3fd49: add    rsp,0x8
    0x2c3fd4d: pop    rbx
    0x2c3fd4e: pop    r14
    0x2c3fd50: ret
    */
    throw "TODO: reconstruct 0x2c3fd30";
}
// XP2 pending 0x2c3f020
c6::unit_operations::Disabled::IndexList() {
    /* XP2 assembly
    0x2c3f020: jmp    1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    throw "TODO: reconstruct 0x2c3f020";
}
// XP2 pending 0x2c3fb10
void c6::unit_operations::Disabled::Reset() {
    /* XP2 assembly
    0x2c3fb10: jmp    1f64a40 <std::__1::enable_if<std::is_arithmetic<bool>::value||std::is_same<bool, FixedPointT<8u> >::value, void>::type GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void>::DoReset<bool>()@plt>
    */
    throw "TODO: reconstruct 0x2c3fb10";
}
// XP2 pending 0x2c2c1c0
void c6::unit_operations::Disabled::Reset(const bool & value) {
    /* XP2 assembly
    0x2c2c1c0: push   r14
    0x2c2c1c2: push   rbx
    0x2c2c1c3: push   rax
    0x2c2c1c4: mov    r14,rsi
    0x2c2c1c7: mov    rbx,rdi
    0x2c2c1ca: mov    al,BYTE PTR [r14]
    0x2c2c1cd: mov    BYTE PTR [rbx+0x18],al
    0x2c2c1d0: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2c2c1d5: mov    rdi,rax
    0x2c2c1d8: call   1e7fe40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::GetCount() const@plt>
    0x2c2c1dd: mov    rdi,rbx
    0x2c2c1e0: mov    esi,eax
    0x2c2c1e2: mov    rdx,r14
    0x2c2c1e5: add    rsp,0x8
    0x2c2c1e9: pop    rbx
    0x2c2c1ea: pop    r14
    0x2c2c1ec: jmp    1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    */
    throw "TODO: reconstruct 0x2c2c1c0";
}
// XP2 pending 0x2c3fcf0
const Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & c6::unit_operations::Disabled::get() const {
    /* XP2 assembly
    0x2c3fcf0: mov    rax,rdi
    0x2c3fcf3: ret
    */
    throw "TODO: reconstruct 0x2c3fcf0";
}
// XP2 pending 0x2c3fbc0
Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & c6::unit_operations::Disabled::edit() {
    /* XP2 assembly
    0x2c3fbc0: mov    rax,rdi
    0x2c3fbc3: ret
    */
    throw "TODO: reconstruct 0x2c3fbc0";
}
// XP2 pending 0x2c2c740
const bool & c6::unit_operations::Disabled::operator[](int i) const {
    /* XP2 assembly
    0x2c2c740: push   rbp
    0x2c2c741: push   rbx
    0x2c2c742: push   rax
    0x2c2c743: mov    ebp,esi
    0x2c2c745: mov    rbx,rdi
    0x2c2c748: test   ebp,ebp
    0x2c2c74a: js     2c2c769
    0x2c2c74c: mov    rdi,rbx
    0x2c2c74f: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c2c754: cmp    eax,ebp
    0x2c2c756: jle    2c2c769
    0x2c2c758: movsxd rsi,ebp
    0x2c2c75b: mov    rdi,rbx
    0x2c2c75e: add    rsp,0x8
    0x2c2c762: pop    rbx
    0x2c2c763: pop    rbp
    0x2c2c764: jmp    1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2c2c769: add    rbx,0x18
    0x2c2c76d: mov    rax,rbx
    0x2c2c770: add    rsp,0x8
    0x2c2c774: pop    rbx
    0x2c2c775: pop    rbp
    0x2c2c776: ret
    */
    throw "TODO: reconstruct 0x2c2c740";
}
// XP2 pending 0x2c2c280
bool & c6::unit_operations::Disabled::operator[](int i) {
    /* XP2 assembly
    0x2c2c280: push   rbp
    0x2c2c281: push   rbx
    0x2c2c282: push   rax
    0x2c2c283: mov    ebp,esi
    0x2c2c285: mov    rbx,rdi
    0x2c2c288: test   ebp,ebp
    0x2c2c28a: js     2c2c2a9
    0x2c2c28c: mov    rdi,rbx
    0x2c2c28f: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c2c294: cmp    eax,ebp
    0x2c2c296: jle    2c2c2a9
    0x2c2c298: movsxd rsi,ebp
    0x2c2c29b: mov    rdi,rbx
    0x2c2c29e: add    rsp,0x8
    0x2c2c2a2: pop    rbx
    0x2c2c2a3: pop    rbp
    0x2c2c2a4: jmp    1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2c2c2a9: add    rbx,0x18
    0x2c2c2ad: mov    rax,rbx
    0x2c2c2b0: add    rsp,0x8
    0x2c2c2b4: pop    rbx
    0x2c2c2b5: pop    rbp
    0x2c2c2b6: ret
    */
    throw "TODO: reconstruct 0x2c2c280";
}
// XP2 pending 0x2c3fbd0
std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void> c6::unit_operations::Disabled::DoReset<bool>() {
    /* XP2 assembly
    0x2c3fbd0: push   rbx
    0x2c3fbd1: sub    rsp,0x10
    0x2c3fbd5: mov    rbx,rdi
    0x2c3fbd8: mov    BYTE PTR [rbx+0x18],0x0
    0x2c3fbdc: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2c3fbe1: mov    rdi,rax
    0x2c3fbe4: call   1e7fe40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::GetCount() const@plt>
    0x2c3fbe9: mov    BYTE PTR [rsp+0xf],0x0
    0x2c3fbee: lea    rdx,[rsp+0xf]
    0x2c3fbf3: mov    rdi,rbx
    0x2c3fbf6: mov    esi,eax
    0x2c3fbf8: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x2c3fbfd: add    rsp,0x10
    0x2c3fc01: pop    rbx
    0x2c3fc02: ret
    */
    throw "TODO: reconstruct 0x2c3fbd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Pillage::ClassParameters
// XP2 pending 0x2da5ce0
c6::unit_operations::PillageParameters::PillageParameters() {
    /* XP2 assembly
    0x2da5ce0: push   rbx
    0x2da5ce1: mov    rbx,rdi
    0x2da5ce4: call   1f55ab0 <GameCore::SharedParameters::Instance::Instance()@plt>
    0x2da5ce9: mov    rax,QWORD PTR [rip+0xd65410]        # 3b0b100 <vtable for GameCore::Unit::Operations::Pillage::ClassParameters+0xb3f8>
    0x2da5cf0: add    rax,0x10
    0x2da5cf4: mov    QWORD PTR [rbx],rax
    0x2da5cf7: pop    rbx
    0x2da5cf8: ret
    */
    throw "TODO: reconstruct 0x2da5ce0";
}
// XP2 pending 0x2da5d70
c6::unit_operations::PillageParameters::~PillageParameters() {
    /* XP2 assembly
    0x2da5d70: push   rbx
    0x2da5d71: mov    rbx,rdi
    0x2da5d74: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2da5d79: mov    rdi,rbx
    0x2da5d7c: pop    rbx
    0x2da5d7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2da5d70";
}
// XP2 pending 0x2da5360
AutoVariableString c6::unit_operations::PillageParameters::toString() const {
    /* XP2 assembly
    0x2da5360: push   rbp
    0x2da5361: push   r14
    0x2da5363: push   rbx
    0x2da5364: mov    r14,rsi
    0x2da5367: mov    rbx,rdi
    0x2da536a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2da536f: mov    esi,0x80
    0x2da5374: mov    rdi,rbx
    0x2da5377: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2da537c: mov    ebp,DWORD PTR [r14+0xc]
    0x2da5380: mov    edi,ebp
    0x2da5382: call   1e90ac0 <GameCore::Types::GetName(GameCore::ImprovementTypes)@plt>
    0x2da5387: mov    rcx,rax
    0x2da538a: mov    r8d,DWORD PTR [r14+0x8]
    0x2da538e: lea    rsi,[rip+0x1efbce]        # 2f94f63 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0xc3>
    0x2da5395: xor    eax,eax
    0x2da5397: mov    rdi,rbx
    0x2da539a: mov    edx,ebp
    0x2da539c: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2da53a1: mov    rax,rbx
    0x2da53a4: pop    rbx
    0x2da53a5: pop    r14
    0x2da53a7: pop    rbp
    0x2da53a8: ret
    0x2da53a9: mov    rbp,rax
    0x2da53ac: mov    rdi,rbx
    0x2da53af: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2da53b4: mov    rdi,rbp
    0x2da53b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2da5360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Repair::ClassParameters
// XP2 pending 0x2daa7a0
c6::unit_operations::RepairParameters::~RepairParameters() {
    /* XP2 assembly
    0x2daa7a0: push   rbx
    0x2daa7a1: mov    rbx,rdi
    0x2daa7a4: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2daa7a9: mov    rdi,rbx
    0x2daa7ac: pop    rbx
    0x2daa7ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2daa7a0";
}
// XP2 pending 0x2daa710
c6::unit_operations::RepairParameters::RepairParameters() {
    /* XP2 assembly
    0x2daa710: push   rbx
    0x2daa711: mov    rbx,rdi
    0x2daa714: call   1f55ab0 <GameCore::SharedParameters::Instance::Instance()@plt>
    0x2daa719: mov    rax,QWORD PTR [rip+0xd675c8]        # 3b11ce8 <vtable for GameCore::Unit::Operations::Repair::ClassParameters+0x115a0>
    0x2daa720: add    rax,0x10
    0x2daa724: mov    QWORD PTR [rbx],rax
    0x2daa727: mov    DWORD PTR [rbx+0xc],0xffffffff
    0x2daa72e: pop    rbx
    0x2daa72f: ret
    */
    throw "TODO: reconstruct 0x2daa710";
}
// XP2 pending 0x2daa220
AutoVariableString c6::unit_operations::RepairParameters::toString() const {
    /* XP2 assembly
    0x2daa220: push   rbp
    0x2daa221: push   r14
    0x2daa223: push   rbx
    0x2daa224: mov    r14,rsi
    0x2daa227: mov    rbx,rdi
    0x2daa22a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2daa22f: mov    esi,0x80
    0x2daa234: mov    rdi,rbx
    0x2daa237: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2daa23c: mov    ebp,DWORD PTR [r14+0xc]
    0x2daa240: mov    edi,ebp
    0x2daa242: call   1e90ac0 <GameCore::Types::GetName(GameCore::ImprovementTypes)@plt>
    0x2daa247: mov    rcx,rax
    0x2daa24a: mov    r8d,DWORD PTR [r14+0x8]
    0x2daa24e: lea    rsi,[rip+0x1ead0e]        # 2f94f63 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0xc3>
    0x2daa255: xor    eax,eax
    0x2daa257: mov    rdi,rbx
    0x2daa25a: mov    edx,ebp
    0x2daa25c: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2daa261: mov    rax,rbx
    0x2daa264: pop    rbx
    0x2daa265: pop    r14
    0x2daa267: pop    rbp
    0x2daa268: ret
    0x2daa269: mov    rbp,rax
    0x2daa26c: mov    rdi,rbx
    0x2daa26f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2daa274: mov    rdi,rbp
    0x2daa277: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2daa220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::BuildImprovement::ClassParameters
// XP2 pending 0x2dc3960
c6::unit_operations::BuildParameters::BuildParameters() {
    /* XP2 assembly
    0x2dc3960: push   rbx
    0x2dc3961: mov    rbx,rdi
    0x2dc3964: call   1f55ab0 <GameCore::SharedParameters::Instance::Instance()@plt>
    0x2dc3969: mov    rax,QWORD PTR [rip+0xd5afe8]        # 3b1e958 <vtable for GameCore::Unit::Operations::XP2::BuildImprovement::ClassParameters+0x1b548>
    0x2dc3970: add    rax,0x10
    0x2dc3974: mov    QWORD PTR [rbx],rax
    0x2dc3977: pop    rbx
    0x2dc3978: ret
    */
    throw "TODO: reconstruct 0x2dc3960";
}
// XP2 pending 0x2dc39f0
c6::unit_operations::BuildParameters::~BuildParameters() {
    /* XP2 assembly
    0x2dc39f0: push   rbx
    0x2dc39f1: mov    rbx,rdi
    0x2dc39f4: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2dc39f9: mov    rdi,rbx
    0x2dc39fc: pop    rbx
    0x2dc39fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dc39f0";
}
// XP2 pending 0x2dc2180
bool c6::unit_operations::BuildParameters::Write(Data::TypedVariantMap & kParameters) const {
    /* XP2 assembly
    0x2dc2180: push   rax
    0x2dc2181: mov    rax,rsi
    0x2dc2184: mov    rcx,QWORD PTR [rax]
    0x2dc2187: mov    edx,DWORD PTR [rdi+0xc]
    0x2dc218a: mov    esi,0xcbcb6fb5
    0x2dc218f: mov    rdi,rax
    0x2dc2192: call   QWORD PTR [rcx+0x98]
    0x2dc2198: mov    al,0x1
    0x2dc219a: pop    rcx
    0x2dc219b: ret
    */
    throw "TODO: reconstruct 0x2dc2180";
}
// XP2 pending 0x2dc21a0
AutoVariableString c6::unit_operations::BuildParameters::toString() const {
    /* XP2 assembly
    0x2dc21a0: push   rbp
    0x2dc21a1: push   r14
    0x2dc21a3: push   rbx
    0x2dc21a4: mov    r14,rsi
    0x2dc21a7: mov    rbx,rdi
    0x2dc21aa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2dc21af: mov    esi,0x80
    0x2dc21b4: mov    rdi,rbx
    0x2dc21b7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2dc21bc: mov    ebp,DWORD PTR [r14+0xc]
    0x2dc21c0: mov    edi,ebp
    0x2dc21c2: call   1e90ac0 <GameCore::Types::GetName(GameCore::ImprovementTypes)@plt>
    0x2dc21c7: mov    rcx,rax
    0x2dc21ca: mov    r8d,DWORD PTR [r14+0x8]
    0x2dc21ce: lea    rsi,[rip+0x1d2d8e]        # 2f94f63 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildDistrict::ClassParameters>+0xc3>
    0x2dc21d5: xor    eax,eax
    0x2dc21d7: mov    rdi,rbx
    0x2dc21da: mov    edx,ebp
    0x2dc21dc: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2dc21e1: mov    rax,rbx
    0x2dc21e4: pop    rbx
    0x2dc21e5: pop    r14
    0x2dc21e7: pop    rbp
    0x2dc21e8: ret
    0x2dc21e9: mov    rbp,rax
    0x2dc21ec: mov    rdi,rbx
    0x2dc21ef: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2dc21f4: mov    rdi,rbp
    0x2dc21f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2dc21a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::SharedParameters::SingleLocation
// XP2 pending 0x2d52030
c6::unit_operations::SingleLocation::~SingleLocation() {
    /* XP2 assembly
    0x2d52030: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d52030";
}
// XP2 pending 0x2d7e580
c6::unit_operations::SingleLocation::SingleLocation() {
    /* XP2 assembly
    0x2d7e580: push   rbx
    0x2d7e581: mov    rbx,rdi
    0x2d7e584: lea    rdi,[rbx+0xc]
    0x2d7e588: call   1faf990 <GameCore::SharedParameters::Location0::Location0()@plt>
    0x2d7e58d: mov    rdi,rbx
    0x2d7e590: call   1f55ab0 <GameCore::SharedParameters::Instance::Instance()@plt>
    0x2d7e595: mov    rax,QWORD PTR [rip+0xd8d2f4]        # 3b0b890 <vtable for GameCore::SharedParameters::SingleLocation+0x14688>
    0x2d7e59c: add    rax,0x10
    0x2d7e5a0: mov    QWORD PTR [rbx],rax
    0x2d7e5a3: pop    rbx
    0x2d7e5a4: ret
    */
    throw "TODO: reconstruct 0x2d7e580";
}
// XP2 pending 0x2d51df0
AutoVariableString c6::unit_operations::SingleLocation::toString() const {
    /* XP2 assembly
    0x2d51df0: push   r14
    0x2d51df2: push   rbx
    0x2d51df3: push   rax
    0x2d51df4: mov    rbx,rsi
    0x2d51df7: mov    r14,rdi
    0x2d51dfa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2d51dff: mov    esi,0x80
    0x2d51e04: mov    rdi,r14
    0x2d51e07: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2d51e0c: mov    r8d,DWORD PTR [rbx+0x8]
    0x2d51e10: mov    edx,DWORD PTR [rbx+0xc]
    0x2d51e13: mov    ecx,DWORD PTR [rbx+0x10]
    0x2d51e16: lea    rsi,[rip+0x23711d]        # 2f88f3a <typeinfo name for GameCore::SharedParameters::SingleUnit+0x2a>
    0x2d51e1d: xor    eax,eax
    0x2d51e1f: mov    rdi,r14
    0x2d51e22: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2d51e27: mov    rax,r14
    0x2d51e2a: add    rsp,0x8
    0x2d51e2e: pop    rbx
    0x2d51e2f: pop    r14
    0x2d51e31: ret
    0x2d51e32: mov    rbx,rax
    0x2d51e35: mov    rdi,r14
    0x2d51e38: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d51e3d: mov    rdi,rbx
    0x2d51e40: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d51df0";
}
#endif // XP2 scaffold
