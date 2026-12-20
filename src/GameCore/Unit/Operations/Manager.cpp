#include "GameCore/Unit/Operations/WMDStrike.hpp"
#include "GameCore/Unit/Operations/XP2/Pillage.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Unit/Operations/XP2/Repair.hpp"
#include "GameCore/Unit/Operations/SpyZombify.hpp"
#include "GameCore/Unit/Operations/XP3/CauseDisaster.hpp"
#include "GameCore/Unit/Operations/XP3/SacrificeUnit.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

#include "GameCore/Unit/Operations/Apostle.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/CleanupOrders.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Operations/Deploy.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Movement.hpp"
#include "GameCore/District/Pillage.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Unit/Operations/ReligiousActions.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"

#include <algorithm>
#include <numeric>
#include <stdexcept>

namespace Simulation::UnitOperations {

// Linux XP2 RVA 0x2da12a0
void Registry::RegisterComponent(Components::Game& game, const char* name, GameCore::Game::CreateComponentFunc create) {
    game.unit_operations_index = game.RegisterComponent(name, std::move(create));
    game.unit_operations_hash = GameCore::Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x2da1320
std::unique_ptr<Registry> Registry::CreateComponent(const Definitions& rows) {
    return std::make_unique<Registry>(rows);
}

// Linux XP2 RVA 0x2da3230
// Linux XP2 RVA 0x2da3260
Registry::~Registry() = default;

// Linux XP2 RVA 0x2da2e10
Registry::Registry(const Definitions& rows) : definitions(rows) {}

// Linux XP2 RVA 0x2da1260
const Registry* Registry::Get(const Components::Game& game) {
    return dynamic_cast<const Registry*>(game.GetComponentByIndex(game.unit_operations_index));
}

// Linux XP2 RVA 0x2da1280
Registry* Registry::Edit(Components::Game& game) {
    return dynamic_cast<Registry*>(game.EditComponentByIndex(game.unit_operations_index));
}

// Linux XP2 RVA 0x270bbb0
bool IsIndex(Hash value) {
    return value < 0x800;
}

}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2428e90
bool UnitOperation::IsOffensive() const {
    return offensive;
}

// Linux XP2 RVA 0x20b42c0
Simulation::UnitOperations::Hash UnitOperation::GetCollectionIndex() const {
    return index;
}

// Linux XP2 RVA 0x20b4900
Simulation::UnitOperations::Hash UnitOperation::GetTypeHash() const {
    return hash;
}

// Linux XP2 RVA 0x2da3220
bool UnitOperation::IsHoldCycling() const {
    return hold_cycling;
}

} // namespace GameCore::Definition

namespace Simulation::UnitOperations {

Definitions::Definitions(std::vector<GameCore::Definition::UnitOperation> input)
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
const GameCore::Definition::UnitOperation* Definitions::At(Hash index) const {
    return index < rows.size() ? &rows[index] : nullptr;
}

// Linux XP2 RVA 0x20b3d20
const GameCore::Definition::UnitOperation* Definitions::Find(Hash value) const {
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
    return GameCore::IndexList<decltype(values)::value_type>::IsValidIndex(values, index);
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
void Registry::Initialize(GameCore::Game::IInstance*) {
    Uninitialize();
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
bool Registry::Register(std::unique_ptr<GameCore::Unit::Operations::BaseHandler> handler) {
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
GameCore::Unit::Operations::BaseHandler* Registry::GetHandler(Id value) {
    if (!IsIndex(value)) return GetHandlerFromHash(value);
    return Hash(value) < handlers.size() ? handlers[value].get() : nullptr;
}

// Linux XP2 RVA 0x2da1650
const GameCore::Unit::Operations::BaseHandler* Registry::GetHandler(Id value) const {
    if (!IsIndex(value)) return GetHandlerFromHash(value);
    return Hash(value) < handlers.size() ? handlers[value].get() : nullptr;
}

// Linux XP2 RVA 0x2da16c0
GameCore::Unit::Operations::BaseHandler* Registry::GetHandlerFromHash(Hash hash) {
    const auto id = GetHandlerIDFromHash(hash);
    return id == -1 ? nullptr : GetHandler(id);
}

// Linux XP2 RVA 0x2da16f0
const GameCore::Unit::Operations::BaseHandler* Registry::GetHandlerFromHash(Hash hash) const {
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
bool Registry::HoldCycling(const GameCore::Unit::Operations::Manager& actor) const {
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
Id Registry::GetTimeToComplete(Id index, const GameCore::Unit::Operations::Manager& actor) const {
    const auto* row = definitions.At(index);
    const auto* handler = row ? GetHandlerFromHash(row->GetTypeHash()) : nullptr;
    if (!handler) throw std::invalid_argument("expected a registered operation index");
    return handler->GetTimeToComplete(actor);
}

namespace {

// Preserve the slot and replacement lifetime without accepting a request
// whose gameplay handler or parameter reader is missing.
struct UnboundOperation final : GameCore::Unit::Operations::BaseHandler {
    using GameCore::Unit::Operations::BaseHandler::BaseHandler;
    bool MakeRequestFromArguments(const Arguments&, ops::Request&) const override { return false; }
    std::shared_ptr<ops::Parameters> MakeParameters() const override {
        throw std::logic_error("missing unit operation parameter factory");
    }
};

struct RegistrationPass {
    Registry& registry;
    const Worlds& worlds;
    bool retain_unbound;
    GameCore::Unit::Upgrade::Manager* upgrades = nullptr;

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
        else external(Hash(Handler::GetOperationHash()));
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
    using namespace ReligiousUnits;
    GameCore::Unit::Operations::MoveTo::Register(registry);
    bind<GameCore::Unit::Operations::MoveToUnit>(worlds.movement);
    GameCore::Unit::Operations::RouteTo::Register(registry);
    bind<GameCore::Unit::Operations::SwapUnits>(worlds.movement);
    GameCore::Unit::Operations::Embark::Register(registry);
    GameCore::Unit::Operations::Disembark::Register(registry);
    if (worlds.ranged && worlds.pillage) worlds.ranged->air_pillage = worlds.pillage;
    bind<GameCore::Unit::Operations::RangeAttack>(worlds.ranged);
    bind<GameCore::Unit::Operations::AirAttack>(worlds.ranged);
    bind<GameCore::Unit::Operations::AutomateExplore>(worlds.exploration);
    bind<GameCore::Unit::Operations::WMDStrike>(worlds.ranged);
    bind<GameCore::Unit::Operations::CoastalRaid>(worlds.coastal_raid);
    bind<GameCore::Unit::Operations::Deploy>(worlds.deploy);
    bind<GameCore::Unit::Operations::ReBase>(worlds.teleport);
    bind<GameCore::Unit::Operations::FoundCity>(worlds.cities);
    bind<GameCore::Unit::Operations::FoundReligion>(worlds.founding);
    bind<GameCore::Unit::Operations::RemoveHeresy>(worlds.spread);
    bind<GameCore::Unit::Operations::SpreadReligion>(worlds.spread);
    bind<GameCore::Unit::Operations::EvangelizeBelief>(worlds.apostles);
    bind<GameCore::Unit::Operations::LaunchInquisition>(worlds.apostles);
    bind<GameCore::Unit::Operations::ConvertBarbarians>(worlds.apostles);
    auto* sites = worlds.archaeology;
    if (worlds.harvest) {
        if (auto* game = worlds.harvest->build.game.grants.game.components)
            sites = GameCore::Game::Archaeology::Edit(*game);
    }
    if (sites) Archaeology::Register(registry, *sites);
    else external(GameCore::Unit::Operations::ExtractArtifact::GetOperationHash());
    bind<GameCore::Unit::Operations::WaitFor>(worlds.movement);
    bind<GameCore::Unit::Operations::XP2::BuildImprovement>(worlds.build);
    bind<GameCore::Unit::Operations::XP2::BuildImprovementAdjacent>(worlds.build, worlds.routes);
    bind<GameCore::Unit::Operations::XP2::BuildRoute>(worlds.routes);
    bind<GameCore::Unit::Operations::HarvestResource>(worlds.harvest);
    bind<GameCore::Unit::Operations::PlantForest>(worlds.planting);
    bind<Harvest::BaseRemoveFeature>(worlds.harvest);
    bind<GameCore::Unit::Operations::XP2::RemoveImprovement>(worlds.build);
    GameCore::Unit::Operations::Retrain::Register(registry);
    GameCore::Unit::Operations::SkipTurn::Register(registry);
    GameCore::Unit::Operations::Sleep::Register(registry);
    if (worlds.upgrades) GameCore::Unit::Operations::Upgrade::Register(registry, worlds.upgrades);
    else if (upgrades)
        GameCore::Unit::Operations::Upgrade::Register(registry, [manager = upgrades](Id) -> auto& { return *manager; });
    else external(GameCore::Unit::Operations::Upgrade::GetOperationHash());
    bind<GameCore::Unit::Operations::Fortify>(worlds.rest);
    bind<GameCore::Unit::Operations::RestRepair>(worlds.rest);
    bind<GameCore::Unit::Operations::Heal>(worlds.rest);
    bind<GameCore::Unit::Operations::Pillage>(worlds.pillage);
    bind<GameCore::Unit::Operations::PillageRoute>(worlds.pillage);
    replace<GameCore::Unit::Operations::XP2::RemoveFeature>(worlds.harvest);
    bind<GameCore::Unit::Operations::XP2::Repair>(worlds.pillage);
    bind<GameCore::Unit::Operations::RepairRoute>(worlds.pillage);
    bind<GameCore::Unit::Operations::XP2::MakeTradeRoute>(worlds.trade);
    bind<GameCore::Unit::Operations::TeleportTo>(worlds.teleport);
    bind<GameCore::Unit::Operations::TeleportToCity>(worlds.teleport);
    bind<GameCore::Unit::Operations::DesignatePark>(worlds.culture ? &worlds.culture->SharedParks() : nullptr);
    bind<GameCore::Unit::Operations::XP1::SpyCounterspy>(worlds.spies);
    bind<GameCore::Unit::Operations::XP1::SpyDisruptRocketry>(worlds.spies);
    bind<GameCore::Unit::Operations::XP1::SpyGainSources>(worlds.spies);
    bind<GameCore::Unit::Operations::XP1::SpyGreatWorkHeist>(worlds.spies);
    bind<GameCore::Unit::Operations::XP1::SpyListeningPost>(worlds.spies);
    bind<GameCore::Unit::Operations::XP1::SpyRecruitPartisans>(worlds.spies);
    bind<GameCore::Unit::Operations::XP1::SpySabotageProduction>(worlds.spies);
    bind<GameCore::Unit::Operations::XP1::SpySiphonFunds>(worlds.spies);
    bind<GameCore::Unit::Operations::XP1::SpyStealTechBoost>(worlds.spies);
    bind<GameCore::Unit::Operations::XP1::SpyTravelNewCity>(worlds.spies);
    bind<GameCore::Unit::Operations::ClearContamination>(worlds.cleanup);
    bind<GameCore::Unit::Operations::Alert>(worlds.rest);
    bind<GameCore::Unit::Operations::ReligiousHeal>(worlds.religious);
    external(0xa590ba46); // ExecuteScript
    bind<GameCore::Unit::Operations::XP1::SpyFabricateScandal>(worlds.spies);
    bind<GameCore::Unit::Operations::XP1::SpyFomentUnrest>(worlds.spies);
    bind<GameCore::Unit::Operations::XP1::SpyNeutralizeGovernor>(worlds.spies);
    replace<GameCore::Unit::Operations::XP2::CoastalRaid>(worlds.coastal_raid);
    replace<GameCore::Unit::Operations::XP2::Pillage>(worlds.pillage);
    replace<GameCore::Unit::Operations::XP2::SpreadReligion>(worlds.spread);
    bind<GameCore::Unit::Operations::XP2::TourismBomb>(worlds.culture);
    bind<GameCore::Unit::Operations::XP2::SpyBreachDam>(worlds.spies);
    bind<GameCore::Unit::Operations::XP3::CauseDisaster>(worlds.disasters);
    bind<GameCore::Unit::Operations::XP3::SacrificeUnit>(worlds.disasters);
    bind<GameCore::Unit::Operations::SpyZombify>(worlds.spies);
}

} // namespace

void Registry::RegisterXP2(const Worlds& worlds, GameCore::Unit::Upgrade::Manager* upgrades) {
    RegistrationPass{*this, worlds, true, upgrades}.run();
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

}

namespace GameCore::SharedParameters {

// Linux XP2 RVA 0x2d51d60
bool SingleLocation::Read(const Simulation::UnitOperations::Arguments& args) {
    Read(args, Simulation::UnitOperations::Key::x, Simulation::UnitOperations::Key::y, target);
    return true;
}

// Linux XP2 RVA 0x2d51d80
bool SingleLocation::Read(const Simulation::UnitOperations::Arguments& args, Simulation::UnitOperations::Hash key_x, Simulation::UnitOperations::Hash key_y, Simulation::PlotCoord& out) {
    const auto x = args.find(key_x);
    const auto y = args.find(key_y);
    out = x != args.end() && y != args.end()
        ? Simulation::PlotCoord{Simulation::UnitOperations::Id(x->second), Simulation::UnitOperations::Id(y->second)} : Simulation::PlotCoord{-9999, -9999};
    return true;
}

} // namespace GameCore::SharedParameters

namespace Simulation::UnitOperations {

// Linux XP2 RVA 0x2954570
Id Improvements::GetTypeIndex(Hash value) const {
    return Lookup(world.yields.defs, value);
}

Id Improvements::Lookup(const GameCore::AI::ValueManager& definitions, Hash value) {
    const auto& rows = definitions.improvements;
    if (value < rows.size()) return Id(value);
    if (!IsHash(value)) return -1;
    const auto it = std::ranges::find(rows, value, &PlotYield::Improvement::hash);
    return it == rows.end() ? -1 : Id(it - rows.begin());
}

Id Improvements::GetIndex(Hash value) const {
    return GetTypeIndex(value);
}

// Linux XP2 RVA 0x2dc2140
bool BuildParameters::Read(const Arguments& args) {
    const auto it = args.find(Key::improvement);
    improvement = it == args.end() ? -1 : definitions.GetIndex(it->second);
    return true;
}

// Linux XP2 RVA 0x2dc2180
bool BuildParameters::Write(::Data::TypedVariantMap& values) const {
    values.SetVariant(Key::improvement, Hash(improvement));
    return true;
}

// Linux XP2 RVA 0x2da5320
bool PillageParameters::Read(const Arguments& args) {
    const auto it = args.find(Key::improvement);
    improvement = it == args.end() ? -1 : definitions.GetIndex(it->second);
    return true;
}

// Linux XP2 RVA 0x2daa1e0
bool RepairParameters::Read(const Arguments& args) {
    const auto it = args.find(Key::improvement);
    improvement = it == args.end() ? -1 : definitions.GetIndex(it->second);
    return true;
}

// Linux XP2 RVA 0x2806020
bool Cache::CanStartOperation(Id owner, Simulation::Movement::Id unit, Hash hash, std::optional<PlotCoord> plot,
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
void Cache::RequestOperation(Id owner, Simulation::Movement::Id unit, Hash hash, const Arguments& args) const {
    if (Hash(owner) > 63 || !turn_active(owner)) return;
    ops::Request request;
    if (!registry.MakeRequest(hash, args, request)) return;
    GameCore::Messages::UnitOperation message{};
    message.Init(owner, unit, request, ops::InsertMode::use_request);
    broadcast(message);
}

}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c94340
bool UnitOperations::CanStart(Simulation::UnitOperations::Id owner, Simulation::Movement::Id unit, Simulation::UnitOperations::Hash hash, const Simulation::UnitOperations::Arguments& args,
                              bool visible_only, Simulation::UnitOperations::Results* results) const {
    return cache.CanStartOperation(owner, unit, hash, {}, args, visible_only, results);
}

// Linux XP2 RVA 0x2c94350
void UnitOperations::Request(Simulation::UnitOperations::Id owner, Simulation::Movement::Id unit, Simulation::UnitOperations::Hash hash, const Simulation::UnitOperations::Arguments& args) const {
    cache.RequestOperation(owner, unit, hash, args);
}

} // namespace GameCore::Exports

namespace Simulation::UnitOperations {

// Linux XP2 RVA 0x2c7e2c0
void RequestUnitOperation(const Cache& cache, Id owner, Simulation::Movement::Id unit, Hash hash,
                          const Arguments& args) {
    cache.RequestOperation(owner, unit, hash, args);
}

} // namespace Simulation::UnitOperations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d95610
std::int32_t BaseHandler::GetType() const {
    return runtime_id;
}

// Linux XP2 RVA 0x2d96490
void BaseHandler::Register(std::int32_t id) {
    runtime_id = id;
}

// Linux XP2 RVA 0x2d964a0
bool BaseHandler::CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const {
    return false;
}

// Linux XP2 RVA 0x2d96720
bool BaseHandler::MakeRequestFromArguments(const Simulation::UnitOperations::Arguments& args, Simulation::SkipTurn::Request& out) const {
    using namespace Simulation::UnitOperations;
    out.parameters = MakeParameters();
    if (const auto it = args.find(Simulation::UnitOperations::Key::flags); it != args.end()) out.flags = Simulation::UnitOperations::Id(it->second);
    if (const auto it = args.find(Simulation::UnitOperations::Key::directive); it != args.end()) out.directive = Simulation::UnitOperations::Id(it->second);
    if (out.parameters) {
        if (const auto it = args.find(Simulation::UnitOperations::Key::modifiers); it != args.end())
            out.parameters->modifiers = Simulation::UnitOperations::Id(it->second);
        out.parameters->Read(args);
    }
    return true;
}

// Linux XP2 RVA 0x2d96820
std::shared_ptr<Simulation::SkipTurn::Parameters> BaseHandler::MakeParameters() const {
    return {};
}

// Linux XP2 RVA 0x2d956d0
const GameCore::Map::IInstance::Plot* BaseHandler::GetTargetPlot(const Manager&, const Node&) const {
    return nullptr;
}

// Linux XP2 RVA 0x2d96830
std::int32_t BaseHandler::GetTimeToComplete(const Manager&) const {
    return 0;
}

// Linux XP2 RVA 0x2dac810
bool SkipTurn::Register(Simulation::UnitOperations::Registry& registry) {
    return registry.Register(Create());
}

// Linux XP2 RVA 0x2dac840
std::unique_ptr<SkipTurn> SkipTurn::Create() {
    return std::make_unique<SkipTurn>();
}

// Linux XP2 RVA 0x2dac880
std::int32_t SkipTurn::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2daca30
Simulation::SkipTurn::Request SkipTurn::MakeRequest(const Simulation::SkipTurn::Context& context) {
    return {{GetOperationType(context)}};
}

// Linux XP2 RVA 0x2da4240
bool MoveTo::Register(Simulation::UnitOperations::Registry& registry) {
    return registry.Register(Create());
}

// Linux XP2 RVA 0x2da4270
std::unique_ptr<MoveTo> MoveTo::Create() {
    return std::make_unique<MoveTo>();
}

// Linux XP2 RVA 0x2da42b0
std::int32_t MoveTo::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da4c70
bool MoveTo::MakeRequest(const Simulation::UnitOperations::Registry& registry, Simulation::PlotCoord target, Simulation::SkipTurn::Request& out) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return false;
    out.runtime_id = registry.GetHandlerIDFromHash(GetOperationHash());
    out.parameters = handler->MakeParameters();
    out.parameters->target = target;
    return true;
}

// Linux XP2 RVA 0x2da4d30
std::shared_ptr<Simulation::SkipTurn::Parameters> MoveTo::MakeParameters() const {
    return std::make_shared<GameCore::SharedParameters::SingleLocation>();
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d289d0
void UnitOperation::Init(std::int32_t player, Simulation::Movement::Id id, const Simulation::SkipTurn::Request& order, Simulation::SkipTurn::InsertMode insert) {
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

} // namespace GameCore::Messages

namespace Simulation::SkipTurn {

// Linux XP2 RVA 0x2da1050
const GameCore::Unit::Operations::Node* Operations::GetAt(std::uint32_t index) const {
    return GameCore::Utilities::Queue<GameCore::Unit::Operations::Node>::GetAt(queue, index);
}

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da2440
const GameCore::Map::IInstance::Plot* Manager::GetTargetPlot() const {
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

// Linux XP2 RVA 0x2d9e100
std::unique_ptr<FoundCity> FoundCity::Create(GameCore::City::Placement& world) {
    return std::make_unique<FoundCity>(world);
}

// Linux XP2 RVA 0x2d9e0d0
bool FoundCity::Register(Simulation::UnitOperations::Registry& registry, GameCore::City::Placement& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2d9e810
std::unique_ptr<FoundReligion> FoundReligion::Create(Simulation::ReligiousUnits::FoundingRules& rules) {
    return std::make_unique<FoundReligion>(rules);
}

// Linux XP2 RVA 0x2d9e7e0
bool FoundReligion::Register(Simulation::UnitOperations::Registry& registry, Simulation::ReligiousUnits::FoundingRules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2da9780
std::unique_ptr<RemoveHeresy> RemoveHeresy::Create(Simulation::ReligiousUnits::SpreadRules& rules) {
    return std::make_unique<RemoveHeresy>(rules);
}

// Linux XP2 RVA 0x2da9750
bool RemoveHeresy::Register(Simulation::UnitOperations::Registry& registry, Simulation::ReligiousUnits::SpreadRules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2dacd20
std::unique_ptr<SpreadReligion> SpreadReligion::Create(Simulation::ReligiousUnits::SpreadRules& rules) {
    return std::make_unique<SpreadReligion>(rules);
}

// Linux XP2 RVA 0x2daccf0
bool SpreadReligion::Register(Simulation::UnitOperations::Registry& registry, Simulation::ReligiousUnits::SpreadRules& rules) {
    return registry.Register(Create(rules));
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc2050
std::unique_ptr<BuildImprovement> BuildImprovement::Create(GameCore::Map::Improvement::Builder& world) {
    return std::make_unique<BuildImprovement>(world);
}

// Linux XP2 RVA 0x2dc2020
bool BuildImprovement::Register(Simulation::UnitOperations::Registry& registry, GameCore::Map::Improvement::Builder& world) {
    return registry.Register(Create(world));
}

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9f060
std::unique_ptr<HarvestResource> HarvestResource::Create(Simulation::Harvest::World& world) {
    return std::make_unique<HarvestResource>(world);
}

// Linux XP2 RVA 0x2d9f030
bool HarvestResource::Register(Simulation::UnitOperations::Registry& registry, Simulation::Harvest::World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2dacab0
std::unique_ptr<Sleep> Sleep::Create() {
    return std::make_unique<Sleep>();
}

// Linux XP2 RVA 0x2daca80
bool Sleep::Register(Simulation::UnitOperations::Registry& registry) {
    return registry.Register(Create());
}

// Linux XP2 RVA 0x2db8de0
std::unique_ptr<Upgrade> Upgrade::Create(Resolver manager) {
    return std::make_unique<Upgrade>(std::move(manager));
}

// Linux XP2 RVA 0x2db8db0
bool Upgrade::Register(Simulation::UnitOperations::Registry& registry, Resolver manager) {
    return registry.Register(Create(std::move(manager)));
}

// Linux XP2 RVA 0x2d9de20
std::unique_ptr<Fortify> Fortify::Create(const Simulation::RestRepair::Rules& rules) {
    return std::make_unique<Fortify>(rules);
}

// Linux XP2 RVA 0x2d9ddf0
bool Fortify::Register(Simulation::UnitOperations::Registry& registry, const Simulation::RestRepair::Rules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2daaab0
std::unique_ptr<RestRepair> RestRepair::Create(const Simulation::RestRepair::Rules& rules) {
    return std::make_unique<RestRepair>(rules);
}

// Linux XP2 RVA 0x2daaa80
bool RestRepair::Register(Simulation::UnitOperations::Registry& registry, const Simulation::RestRepair::Rules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2d9fbd0
std::unique_ptr<Heal> Heal::Create(const Simulation::RestRepair::Rules& rules) {
    return std::make_unique<Heal>(rules);
}

// Linux XP2 RVA 0x2d9fba0
bool Heal::Register(Simulation::UnitOperations::Registry& registry, const Simulation::RestRepair::Rules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2da5e60
std::unique_ptr<PillageRoute> PillageRoute::Create(Simulation::UnitPillage::World& world) {
    return std::make_unique<PillageRoute>(world);
}

// Linux XP2 RVA 0x2da5e30
bool PillageRoute::Register(Simulation::UnitOperations::Registry& registry, Simulation::UnitPillage::World& world) {
    return registry.Register(Create(world));
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc72e0
std::unique_ptr<RemoveFeature> RemoveFeature::Create(World& world) {
    return std::make_unique<RemoveFeature>(world);
}

// Linux XP2 RVA 0x2dc72b0
bool RemoveFeature::Register(Simulation::UnitOperations::Registry& registry, World& world) {
    return registry.Register(Create(world));
}

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2daa890
std::unique_ptr<RepairRoute> RepairRoute::Create(Simulation::UnitPillage::World& world) {
    return std::make_unique<RepairRoute>(world);
}

// Linux XP2 RVA 0x2daa860
bool RepairRoute::Register(Simulation::UnitOperations::Registry& registry, Simulation::UnitPillage::World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2d95730
std::unique_ptr<Alert> Alert::Create(const Simulation::RestRepair::Rules& rules) {
    return std::make_unique<Alert>(rules);
}

// Linux XP2 RVA 0x2d95700
bool Alert::Register(Simulation::UnitOperations::Registry& registry, const Simulation::RestRepair::Rules& rules) {
    return registry.Register(Create(rules));
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc8580
std::unique_ptr<SpreadReligion> SpreadReligion::Create(Simulation::ReligiousUnits::SpreadRules& rules) {
    return std::make_unique<SpreadReligion>(rules);
}

// Linux XP2 RVA 0x2dc8550
bool SpreadReligion::Register(Simulation::UnitOperations::Registry& registry, Simulation::ReligiousUnits::SpreadRules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2dc38b0
std::shared_ptr<Simulation::SkipTurn::Parameters> BuildImprovement::MakeParameters() const {
    auto result = std::make_shared<Simulation::UnitOperations::BuildParameters>(world);
    result->improvement = 0;
    return result;
}

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da5be0
std::shared_ptr<Simulation::SkipTurn::Parameters> Pillage::MakeParameters() const {
    auto result = std::make_shared<Simulation::UnitOperations::PillageParameters>(world.build);
    result->improvement = 0;
    return result;
}

// Linux XP2 RVA 0x2daa660
std::shared_ptr<Simulation::SkipTurn::Parameters> Repair::MakeParameters() const {
    return std::make_shared<Simulation::UnitOperations::RepairParameters>(world.build);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Definition {

// Linux XP2 RVA 0x221cfe0
void UnitOperation::SetCategoryInUI(const char* value) {
    if (value) category_in_ui = value;
    else category_in_ui.reset();
}

// Linux XP2 RVA 0x221d040
void UnitOperation::SetDescription(const char* value) {
    description = value ? value : "";
}

// Linux XP2 RVA 0x221d060
void UnitOperation::SetDisabledHelp(const char* value) {
    if (value) disabled_help = value;
    else disabled_help.reset();
}

// Linux XP2 RVA 0x221d0c0
void UnitOperation::SetHelp(const char* value) {
    if (value) help = value;
    else help.reset();
}

// Linux XP2 RVA 0x221d120
void UnitOperation::SetHotkeyId(const char* value) {
    if (value) hotkey_id = value;
    else hotkey_id.reset();
}

// Linux XP2 RVA 0x221d180
void UnitOperation::SetIcon(const char* value) {
    icon = value ? value : "";
}

// Linux XP2 RVA 0x221d1a0
void UnitOperation::SetInterfaceMode(const char* value) {
    if (value) interface_mode = value;
    else interface_mode.reset();
}

// Linux XP2 RVA 0x221d210
void UnitOperation::SetOperationType(const char* value) {
    operation_type = value ? value : "";
    hash = value ? GameCore::Utilities::MakeHash(operation_type.c_str()) : 0;
}

// Linux XP2 RVA 0x221d250
void UnitOperation::SetPrereqCivic(const char* value) {
    if (value) prereq_civic = value;
    else prereq_civic.reset();
}

// Linux XP2 RVA 0x221d2c0
void UnitOperation::SetPrereqTech(const char* value) {
    if (value) prereq_tech = value;
    else prereq_tech.reset();
}

// Linux XP2 RVA 0x221d330
void UnitOperation::SetSound(const char* value) {
    if (value) sound = value;
    else sound.reset();
}

// Linux XP2 RVA 0x221d3a0
void UnitOperation::SetTargetDistrict(const char* value) {
    if (value) target_district_name = value;
    else target_district_name.reset();
}

// XP2 pending 0x2275be0
void UnitOperation::Construct() {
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
    ::xp2::unimplemented(0x2275be0);
}

// Linux XP2 RVA 0x2275d90
void UnitOperation::SetDatabaseRowId(std::int32_t value) {
    database_row_id = value;
}

// Linux XP2 RVA 0x2275da0
void UnitOperation::SetBaseProbability(std::int32_t value) {
    base_probability = value;
}

// Linux XP2 RVA 0x2275db0
void UnitOperation::SetEnemyLevelProbChange(std::int32_t value) {
    enemy_level_change = value;
}

// Linux XP2 RVA 0x2275dc0
void UnitOperation::SetEnemyProbChange(std::int32_t value) {
    enemy_change = value;
}

// Linux XP2 RVA 0x2275dd0
void UnitOperation::SetIsHoldCycling(bool value) {
    hold_cycling = value;
}

// Linux XP2 RVA 0x2275df0
void UnitOperation::SetLevelProbChange(std::int32_t value) {
    level_change = value;
}

// Linux XP2 RVA 0x2275e00
void UnitOperation::SetIsOffensive(bool value) {
    offensive = value;
}

// Linux XP2 RVA 0x2275e20
void UnitOperation::SetTurns(std::int32_t value) {
    turns = value;
}

// Linux XP2 RVA 0x2275e30
void UnitOperation::SetIsVisibleInUI(bool value) {
    visible_in_ui = value;
}

// XP2 pending 0x22816d0
// XP2 pending 0x2281770
void UnitOperation::Destruct() {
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
    /* XP2 assembly
    0x2281770: push   rbx
    0x2281771: mov    rbx,rdi
    0x2281774: call   1f23340 <GameCore::Definition::UnitOperation::~UnitOperation()@plt>
    0x2281779: mov    rdi,rbx
    0x228177c: pop    rbx
    0x228177d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x22816d0);
}

// Linux XP2 RVA 0x2313ed0
void UnitOperation::SetCollectionIndex(std::uint32_t value) {
    index = value;
}

// Linux XP2 RVA 0x231f010
void UnitOperation::ResolveProperties(Database::IDatabaseQuery1* query) {
    GameCore::Definition::ResolveViewProperties(definition_properties, query, GetTypeName());
}

// Linux XP2 RVA 0x2324e50
std::int32_t UnitOperation::GetDatabaseRowId() const {
    return database_row_id;
}

// Linux XP2 RVA 0x2324e70
void UnitOperation::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    prereq_civic_reference = prereqCivicReference;
}

// Linux XP2 RVA 0x2324ea0
void UnitOperation::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    prereq_tech_reference = prereqTechReference;
}

// Linux XP2 RVA 0x2324ed0
void UnitOperation::SetTargetDistrictReference(const GameCore::Definition::District * targetDistrictReference) {
    target_district = targetDistrictReference;
}

// Linux XP2 RVA 0x295c910
const char* UnitOperation::GetDescription() const {
    return description.c_str();
}

} // namespace GameCore::Definition

namespace GameCore::Exports {

// XP2 pending 0x2c94280
void UnitOperations::Deallocate(void * p) {
    /* XP2 assembly
    0x2c94280: push   rax
    0x2c94281: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c94286: pop    rax
    0x2c94287: ret
    0x2c94288: mov    rdi,rax
    0x2c9428b: call   1fcd1f0 <__clang_call_terminate>
    */
    ::xp2::unimplemented(0x2c94280);
}

// XP2 pending 0x2c94290
void* UnitOperations::Allocate(size_t bytes) {
    /* XP2 assembly
    0x2c94290: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    ::xp2::unimplemented(0x2c94290);
}

// XP2 pending 0x2c942a0
void UnitOperations::Construct() {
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
    ::xp2::unimplemented(0x2c942a0);
}

// XP2 pending 0x2c942c0
void UnitOperations::Destruct() {
    /* XP2 assembly
    0x2c942c0: ret
    */
    ::xp2::unimplemented(0x2c942c0);
}

// XP2 pending 0x2c942d0
void * UnitOperations::QueryInterface(::Types::GUID guidInterface) {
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
    ::xp2::unimplemented(0x2c942d0);
}

// XP2 pending 0x2c94330
void UnitOperations::Destroy() {
    /* XP2 assembly
    0x2c94330: jmp    1e2b750 <GameCore::Exports::UnitOperations::DecrementReference()@plt>
    */
    ::xp2::unimplemented(0x2c94330);
}

// XP2 pending 0x2c943a0
unsigned int UnitOperations::IncrementReference() {
    /* XP2 assembly
    0x2c943a0: mov    eax,DWORD PTR [rdi+0x8]
    0x2c943a3: add    eax,0x1
    0x2c943a6: mov    DWORD PTR [rdi+0x8],eax
    0x2c943a9: ret
    */
    ::xp2::unimplemented(0x2c943a0);
}

// XP2 pending 0x2c943b0
unsigned int UnitOperations::DecrementReference() {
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
    ::xp2::unimplemented(0x2c943b0);
}

} // namespace GameCore::Exports

namespace GameCore::SharedParameters {

// XP2 pending 0x2d51df0
AutoVariableString SingleLocation::toString() const {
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
    ::xp2::unimplemented(0x2d51df0);
}

// XP2 pending 0x2d52030
void SingleLocation::Destruct() {
    /* XP2 assembly
    0x2d52030: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d52030);
}

// XP2 pending 0x2d7e580
void SingleLocation::Construct() {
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
    ::xp2::unimplemented(0x2d7e580);
}

} // namespace GameCore::SharedParameters

namespace GameCore::Definition {

// Linux XP2 RVA 0x20b3dd0
const GameCore::Definition::District* UnitOperation::GetTargetDistrictReference() const { return target_district; }

// Linux XP2 RVA 0x20b4050
const char* UnitOperation::GetTypeName() const { return operation_type.c_str(); }

// Linux XP2 RVA 0x2704a30
const char* UnitOperation::GetOperationType() const { return operation_type.c_str(); }

// Linux XP2 RVA 0x2bea350
Simulation::UnitOperations::Id UnitOperation::GetBaseProbability() const { return base_probability; }

// Linux XP2 RVA 0x2bea360
Simulation::UnitOperations::Id UnitOperation::GetLevelProbChange() const { return level_change; }

// Linux XP2 RVA 0x2bea3a0
Simulation::UnitOperations::Id UnitOperation::GetEnemyProbChange() const { return enemy_change; }

// Linux XP2 RVA 0x2bea3b0
Simulation::UnitOperations::Id UnitOperation::GetEnemyLevelProbChange() const { return enemy_level_change; }

// Linux XP2 RVA 0x2c60f70
Simulation::UnitOperations::Hash UnitOperation::GetOperationTypeHash() const { return hash; }

} // namespace GameCore::Definition

namespace Simulation::UnitOperations {

// Linux XP2 RVA 0x20e9bc0
Hash Definitions::GetCount() const { return size(); }

std::size_t Registry::SlotCount() const { return handlers.size(); }

bool PreviewHandler::CanStart(const GameCore::Unit::Operations::Manager& actor, const ops::Operation& order,
              std::optional<PlotCoord> plot, bool visible_only) const {
    return CanStart(actor, order, plot, visible_only, nullptr);
}

} // namespace Simulation::UnitOperations
