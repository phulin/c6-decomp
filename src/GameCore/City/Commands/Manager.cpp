#include "GameCore/City/Commands/WMDStrike.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/City/Commands/XP2/Purchase.hpp"
#include "GameCore/City/Commands/Destroy.hpp"
#include "GameCore/City/Commands/NameCity.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/City/Gold.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation {
namespace {
using Int = std::int32_t;
using Hash = std::uint32_t;
using FoundCity::CityHexspace;

WorkerYield& YieldAt(const CityCommandContext& context, Int yield) {
    auto focus = context.focus.empty() ? std::span{context.city.citizens.focus} : context.focus;
    if (static_cast<Hash>(yield) >= focus.size()) throw std::out_of_range("missing citizen focus");
    return focus[yield];
}

} // namespace

}

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x281b3e0
void Manager::Register(std::unique_ptr<Base> handler) {
    for (auto& current : handlers) {
        if (current->GetHash() != handler->GetHash()) continue;
        const auto id = static_cast<Id>(&current - handlers.data());
        current.reset();
        current = std::move(handler);
        current->Register(id);
        return;
    }
    const auto id = static_cast<Id>(handlers.size());
    handler->Register(id);
    handlers.push_back(std::move(handler));
    ids[handlers.back()->GetHash()] = id;
}

// Linux XP2 RVA 0x281aef0
// Linux XP2 RVA 0x281af50
Manager::~Manager() {
    Uninitialize();
}

// Linux XP2 RVA 0x281b4d0
Manager::Manager() = default;

// Linux XP2 RVA 0x281ada0
const Manager* Manager::Get(const Simulation::Components::Game& game) {
    return dynamic_cast<const Manager*>(game.GetComponentByIndex(game.city_commands_index));
}

// Linux XP2 RVA 0x281adc0
Manager* Manager::Edit(Simulation::Components::Game& game) {
    return dynamic_cast<Manager*>(game.EditComponentByIndex(game.city_commands_index));
}

// Linux XP2 RVA 0x281ade0
void Manager::RegisterComponent(Simulation::Components::Game& game, const char* name, GameCore::Game::CreateComponentFunc create) {
    game.city_commands_index = game.RegisterComponent(name, std::move(create));
    game.city_commands_hash = GameCore::Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x281ae60
std::unique_ptr<Manager> Manager::CreateComponent() {
    return std::make_unique<Manager>();
}

// Linux XP2 RVA 0x281af70
void Manager::Initialize(GameCore::Game::IInstance*) {
    Uninitialize();
    handlers.reserve(8);
    RegisterCommands();
}

// Linux XP2 RVA 0x281afa0
void Manager::Uninitialize() { UnregisterCommands(); }

// Linux XP2 RVA 0x281afb0
void Manager::Reset() {}

// Linux XP2 RVA 0x281afc0
void Manager::RegisterCommands() {}

// Linux XP2 RVA 0x281b030
Manager::Base* Manager::GetHandler(Id type) {
    return static_cast<Hash>(type) < handlers.size() ? handlers[type].get() : nullptr;
}

// Linux XP2 RVA 0x281b070
Manager::Base* Manager::GetHandlerFromHash(Hash hash) {
    const auto id = GetHandlerIDFromHash(hash);
    return id == -1 ? nullptr : GetHandler(id);
}

// Linux XP2 RVA 0x2819a20
Simulation::CityCommandRequests::SetFocus* SetFocus::EditParameters(Simulation::CityCommandRequests::Parameters* parameters) {
    return static_cast<Simulation::CityCommandRequests::SetFocus*>(parameters);
}

// Linux XP2 RVA 0x2819a30
const Simulation::CityCommandRequests::SetFocus* SetFocus::GetParameters(const Simulation::CityCommandRequests::Parameters* parameters) {
    return static_cast<const Simulation::CityCommandRequests::SetFocus*>(parameters);
}

// Linux XP2 RVA 0x281ad10
Simulation::CityCommandRequests::ManageCitizen* ManageCitizen::EditParameters(Simulation::CityCommandRequests::Parameters* parameters) {
    return static_cast<Simulation::CityCommandRequests::ManageCitizen*>(parameters);
}

// Linux XP2 RVA 0x281ad20
const Simulation::CityCommandRequests::ManageCitizen* ManageCitizen::GetParameters(const Simulation::CityCommandRequests::Parameters* parameters) {
    return static_cast<const Simulation::CityCommandRequests::ManageCitizen*>(parameters);
}

// Linux XP2 RVA 0x281f100
Simulation::CityCommandRequests::SwapTileOwner* SwapTileOwner::EditParameters(Simulation::CityCommandRequests::Parameters* parameters) {
    return static_cast<Simulation::CityCommandRequests::SwapTileOwner*>(parameters);
}

// Linux XP2 RVA 0x281f110
const Simulation::CityCommandRequests::SwapTileOwner* SwapTileOwner::GetParameters(const Simulation::CityCommandRequests::Parameters* parameters) {
    return static_cast<const Simulation::CityCommandRequests::SwapTileOwner*>(parameters);
}

// Linux XP2 RVA 0x281afd0
void Manager::UnregisterCommands() {
    handlers.clear();
    ids.clear();
}

// Linux XP2 RVA 0x281b0d0
Simulation::Int Manager::GetHandlerIDFromHash(Hash hash) const {
    const auto it = ids.find(hash);
    return it == ids.end() ? -1 : it->second;
}

// Linux XP2 RVA 0x281b130
Simulation::Hash Manager::GetHash(Id type) const {
    const auto key = static_cast<Hash>(type);
    if (key < handlers.size()) return handlers[key]->GetHash();
    return ids.contains(key) ? key : 0xffffffffu;
}

// Guard malformed indices in addition to the native -1 sentinel.
// Linux XP2 RVA 0x281b050
const Manager::Base* Manager::GetHandler(Id type) const {
    return static_cast<Hash>(type) < handlers.size() ? handlers[type].get() : nullptr;
}

// Linux XP2 RVA 0x281b0a0
const Manager::Base* Manager::GetHandlerFromHash(Hash hash) const {
    const auto id = GetHandlerIDFromHash(hash);
    return id == -1 ? nullptr : GetHandler(id);
}

// Linux XP2 RVA 0x281dda0
void Manager::RegisterRangeAttack() {
    Register(RangeAttack::Create());
}

// Linux XP2 RVA 0x2819480
void Manager::RegisterSetFocus() {
    Register(SetFocus::Create());
}

// Linux XP2 RVA 0x281a790
void Manager::RegisterManageCitizen() {
    Register(ManageCitizen::Create());
}

// Linux XP2 RVA 0x281eaa0
void Manager::RegisterSwapTileOwner() {
    Register(SwapTileOwner::Create());
}

// Linux XP2 RVA 0x2704f30
void Manager::RegisterPurchase() {
    Register(GameCore::City::Commands::XP2::Purchase::Create());
}

// Linux XP2 RVA 0x281ff00
void Manager::RegisterDestroy() {
    Register(GameCore::City::Commands::XP1::Destroy::Create());
}

// City command registration order from XP2 InitializeComponents (0x2d77d86).
// Preserve the indices of unsupported handlers without accepting those commands.
void Manager::RegisterXP2() {
    RegisterPurchase();
    RegisterRangeAttack();
    RegisterSetFocus();
    RegisterManageCitizen();
    RegisterDestroy();
    WMDStrike::Register(*this);
    RegisterSwapTileOwner();
    NameCity::Register(*this);
}

const Manager& Manager::XP2() {
    static const Manager stock = [] {
        Manager registry;
        registry.Initialize(nullptr);
        registry.RegisterXP2();
        return registry;
    }();
    return stock;
}

} // namespace GameCore::City::Commands

namespace Simulation {

// Linux XP2 RVA 0x281b230
bool CityCommandManager::CanStart(const CityCommand& request, bool preview, CityCommandResults* results) const {
    if (!context && !purchase) return false;
    const auto owner = context ? context->city.key.owner : purchase->owner.id;
    const auto& player = turns.players.at(owner);
    if (!preview && (!player.IsTurnActive() || !turns.IsAllowStrategicCommands(owner) ||
        (player.human && paused))) return false;
    const auto* handler = handlers.GetHandler(request.type);
    return handler && handler->CanStart(*this, request, preview, results);
}

// Linux XP2 RVA 0x281b1b0
bool CityCommandManager::Start(const CityCommand& request) const {
    const auto* handler = handlers.GetHandler(request.type);
    if (!handler || !handler->Supported()) return false;
    // Rejecting a rebel city may retire the record before the blocker call.
    const auto key = context ? context->city.key : WorkerCityID{-1, 0};
    const bool result = handler->Start(*this, request);
    if (handler->UpdatesBlocking(*this) && context) {
        const auto& update = context->world.effects.update_blocking;
        if (update) {
            const auto* live = context->world.Find(key);
            update(live ? live->key.owner : key.owner);
        }
    }
    return result;
}

WorkerInputs CityCommandContext::Workers() const {
    auto inputs = world.cities.workers(city);
    inputs.city = city.key;
    if (!focus.empty()) inputs.yields = focus;
    else if (!city.citizens.focus.empty()) inputs.yields = city.citizens.focus;
    return inputs;
}

// Linux XP2 RVA 0x28192a0
void CityCommandContext::BaseStart(Hash hash) const {
    if (city.key.owner == world.cities.grants.game.processor.local_player && report_command)
        report_command(city.key, district.value_or(center_district), hash, 0);
}

// Linux XP2 RVA 0x286faf0
bool CityCommandContext::IsYieldFavored(Int index) const {
    return YieldAt(*this, index).favored;
}

// Linux XP2 RVA 0x286fb10
bool CityCommandContext::IsYieldDisfavored(Int index) const {
    return YieldAt(*this, index).disfavored;
}

// Linux XP2 RVA 0x286fa30
void CityCommandContext::SetFavoredYield(Int index, bool enabled) const {
    YieldAt(*this, index).favored = enabled;
    city.citizens.ReallocateCitizens(city.city, Workers());
    if (report_focus) report_focus(0xe808a01e, city.key);
}

// Linux XP2 RVA 0x286fa90
void CityCommandContext::SetDisfavoredYield(Int index, bool enabled) const {
    YieldAt(*this, index).disfavored = enabled;
    city.citizens.ReallocateCitizens(city.city, Workers());
    if (report_focus) report_focus(0xe808a01e, city.key);
}

}

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x28194b0
std::unique_ptr<SetFocus> SetFocus::Create() {
    return std::make_unique<SetFocus>();
}

// Linux XP2 RVA 0x28194f0
SetFocus::SetFocus() { hash = Simulation::CityCommand::set_focus; }

// Linux XP2 RVA 0x28199f0
SetFocus::~SetFocus() = default;

std::shared_ptr<SetFocus::Payload> SetFocus::NewParameters() const {
    return ClassParameters::MakeParameters();
}

// Linux XP2 RVA 0x2819760
void SetFocus::SetParameters(Simulation::CityCommand& request, Simulation::Int yield, bool enabled) {
    request.parameters = Simulation::CityCommand::Focus{0, yield, enabled};
}

// Linux XP2 RVA 0x2819790
bool SetFocus::MakeRequest(const Manager& registry, Simulation::Int yield, bool enabled, Simulation::CityCommand& request) {
    const auto* handler = registry.GetHandlerFromHash(Simulation::CityCommand::set_focus);
    if (!handler) return false;
    request.type = handler->GetType();
    SetParameters(request, yield, enabled);
    return true;
}

// Linux XP2 RVA 0x28196c0
bool SetFocus::CanStart(const Simulation::CityCommandManager&, const Simulation::CityCommand&, bool, Simulation::CityCommandResults*) const {
    return true;
}

// Linux XP2 RVA 0x28196d0
bool SetFocus::Start(const Simulation::CityCommandManager& manager, const Simulation::CityCommand& request) const {
    const auto* focus = std::get_if<Simulation::CityCommand::Focus>(&request.parameters);
    const auto* ctx = manager.context;
    if (!focus || !ctx) return false;
    if (focus->mode == 0) ctx->SetFavoredYield(focus->yield, focus->enabled);
    else ctx->SetDisfavoredYield(focus->yield, focus->enabled);
    ctx->BaseStart(Simulation::CityCommand::set_focus);
    return true;
}

// Linux XP2 RVA 0x2819a10
bool SetFocus::UpdatesEndTurnBlockingState() {
    return false;
}

} // namespace GameCore::City::Commands

namespace Simulation {

// Linux XP2 RVA 0x2899050
bool CityCommandContext::GetManagedPlots(CityCommandResults* results) const {
    const auto* map = world.cities.grants.game.map;
    if (!map) return false;
    const auto inputs = Workers();
    CityCommandResults values;
    const auto& citizens = city.citizens;
    for (Int i = 0; i < static_cast<Int>(CityHexspace::GetNumPlots()); ++i) {
        const auto* plot = CityHexspace::GetPlotFromCityIndex(*map, city, i);
        if (!plot || (!citizens.CanWork(i, inputs) && plot->location != city.identity.location)) continue;
        values.plots.push_back(plot->index);
        values.workers.push_back(citizens.GetPlotWorkers(*map, plot));
        values.capacities.push_back(citizens.GetPlotWorkerCapacity(i, inputs));
        values.forced.push_back(citizens.GetPlotForcedWorkers(*map, plot));
    }
    if (values.plots.empty()) return false;
    if (results) *results = std::move(values);
    return true;
}

}

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x281a7c0
std::unique_ptr<ManageCitizen> ManageCitizen::Create() {
    return std::make_unique<ManageCitizen>();
}

// Linux XP2 RVA 0x281a800
ManageCitizen::ManageCitizen() { hash = Simulation::CityCommand::manage_citizen; }

// Linux XP2 RVA 0x281ace0
ManageCitizen::~ManageCitizen() = default;

std::shared_ptr<ManageCitizen::Payload> ManageCitizen::NewParameters() const {
    return ClassParameters::MakeParameters();
}

// Linux XP2 RVA 0x281ab30
void ManageCitizen::SetParameters(Simulation::CityCommand& request, Simulation::PlotCoord location) {
    request.parameters = Simulation::CityCommand::Location{location, 5};
}

// Linux XP2 RVA 0x281ab60
bool ManageCitizen::MakeRequest(const Manager& registry, Simulation::PlotCoord location, Simulation::CityCommand& request) {
    const auto* handler = registry.GetHandlerFromHash(Simulation::CityCommand::manage_citizen);
    if (!handler) return false;
    request.type = handler->GetType();
    SetParameters(request, location);
    return true;
}

// Linux XP2 RVA 0x281a990
bool ManageCitizen::CanStart(const Simulation::CityCommandManager& manager, const Simulation::CityCommand& request,
    bool, Simulation::CityCommandResults* results) const {
    const auto* params = std::get_if<Simulation::CityCommand::Location>(&request.parameters);
    return params && params->kind == 5 && manager.context && manager.context->GetManagedPlots(results);
}

// Linux XP2 RVA 0x281a9d0
bool ManageCitizen::Start(const Simulation::CityCommandManager& manager, const Simulation::CityCommand& request) const {
    const auto* params = std::get_if<Simulation::CityCommand::Location>(&request.parameters);
    const auto* ctx = manager.context;
    if (!params || params->kind != 5 || !ctx) return false;
    const auto* map = ctx->world.cities.grants.game.map;
    const auto* plot = map ? map->GetPlot(params->plot) : nullptr;
    if (!plot) return false; // Native GetCityIndexFromPlot assumes a resolved plot.
    auto& city = ctx->city;
    const auto index = Simulation::FoundCity::CityHexspace::GetCityIndexFromPlot(*map, city, *plot);
    city.citizens.ForceWorkerToPlot(index, city.city, ctx->Workers());
    if (ctx->report_managed) ctx->report_managed(city.key, city.identity.location);
    ctx->BaseStart(Simulation::CityCommand::manage_citizen);
    return true;
}

// Linux XP2 RVA 0x281ad00
bool ManageCitizen::UpdatesEndTurnBlockingState() {
    return false;
}

} // namespace GameCore::City::Commands

namespace Simulation {

namespace {

struct SwapNeighbor {
    const GameCore::Player::CityID city;
    bool& adjacent;
    bool& other_center;

    SwapNeighbor(WorkerCityID id, bool& owned, bool& other)
        : city(GameCore::PlayerTypes(id.owner), id.id), adjacent(owned), other_center(other) {}

    // Linux XP2 RVA 0x2882840
    SwapNeighbor(SwapNeighbor&&) = default;
    // Linux XP2 RVA 0x2882860
    SwapNeighbor(const SwapNeighbor&) = default;

    // Linux XP2 RVA 0x2882890
    void operator()(const GameCore::Map::IInstance::Plot* neighbor, const GameCore::City::Placement& cities) const {
        if (!neighbor) return;
        const auto& tile = cities.plots.at(neighbor->index);
        if (tile.purchased == WorkerCityID{int(city.GetOwner()), city.GetID()}) adjacent = true;
        else if (tile.city) other_center = true;
    }
};

} // namespace

void CityCommandContext::CheckSwapNeighbor(const GameCore::Map::IInstance::Plot* neighbor, bool& adjacent, bool& other_center) const {
    SwapNeighbor(city.key, adjacent, other_center)(neighbor, world.cities);
}

// Linux XP2 RVA 0x2881a50
bool CityCommandContext::CanSwapPlotFromCity(PlotCoord location) const {
    const auto* map = world.cities.grants.game.map;
    const auto* plot = map ? map->GetPlot(location) : nullptr;
    if (!plot) return false;
    const auto& tile = world.cities.plots.at(plot->index);
    const auto* owner = tile.purchased ? world.Find(*tile.purchased) : nullptr;
    if (!owner || owner->key == city.key || owner->key.owner != city.key.owner) return false;
    const auto& states = world.states.at(owner->key.owner);
    const auto state = states.find(owner->key.id);
    if (state != states.end() && state->second.activation.GetJustConqueredFrom() != -1) return false;
    if (world.IsOccupied(*owner, true) || tile.district != -1) return false;
    const GameCore::Definition::Improvement_XP2* improvement = nullptr;
    if (tile.improvement != -1) {
        if (static_cast<Hash>(tile.improvement) >= improvements.size())
            throw std::out_of_range("missing swap improvement");
        improvement = &improvements[tile.improvement];
        if (improvement->one_per_city) return false;
    }
    if (map->GetPlotDistance(plot->index, map->GetPlotIndex(city.identity.location)) > 3) return false;
    bool adjacent = false, other_center = false;
    const GameCore::Map::IInstance::Visitor visit =
        [check = SwapNeighbor(city.key, adjacent, other_center), &cities = world.cities](const auto* neighbor) {
            check(neighbor, cities);
        };
    map->IterateRing(plot, 1, visit);
    if (!adjacent || other_center) return false;
    if (economic && economic->IsAllowedToUse(city.key.owner) && improvement &&
        (improvement->mode == Builder::Mode::industry || improvement->mode == Builder::Mode::corporation))
        return false;
    return true;
}

// Linux XP2 RVA 0x2881d60
void CityCommandContext::SwapPlotFromCity(PlotCoord location) const {
    if (CanSwapPlotFromCity(location)) world.cities.AnnexPlot(city, location);
}

}

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x281ead0
std::unique_ptr<SwapTileOwner> SwapTileOwner::Create() {
    return std::make_unique<SwapTileOwner>();
}

// Linux XP2 RVA 0x281eb10
SwapTileOwner::SwapTileOwner() { hash = Simulation::CityCommand::swap_tile_owner; }

// Linux XP2 RVA 0x281f0d0
SwapTileOwner::~SwapTileOwner() = default;

std::shared_ptr<SwapTileOwner::Payload> SwapTileOwner::NewParameters() const {
    return ClassParameters::MakeParameters();
}

// Linux XP2 RVA 0x281eeb0
void SwapTileOwner::SetParameters(Simulation::CityCommand& request, Simulation::PlotCoord location) {
    request.parameters = Simulation::CityCommand::Location{location, 6};
}

// Linux XP2 RVA 0x281ef60
bool SwapTileOwner::MakeRequest(const Manager& registry, Simulation::PlotCoord location, Simulation::CityCommand& request) {
    const auto* handler = registry.GetHandlerFromHash(Simulation::CityCommand::swap_tile_owner);
    if (!handler) return false;
    request.type = handler->GetType();
    SetParameters(request, location);
    return true;
}

// Linux XP2 RVA 0x281ec80
bool SwapTileOwner::CanStart(const Simulation::CityCommandManager& manager, const Simulation::CityCommand& request,
    bool preview, Simulation::CityCommandResults* results) const {
    const auto* params = std::get_if<Simulation::CityCommand::Location>(&request.parameters);
    const auto* ctx = manager.context;
    if (!params || params->kind != 6 || !ctx) return false;
    const auto* map = ctx->world.cities.grants.game.map;
    if (!map) return false;
    std::vector<Hash> plots;
    for (Simulation::Int i = 0; i < static_cast<Simulation::Int>(Simulation::FoundCity::CityHexspace::GetNumPlots()); ++i) {
        const auto* plot = Simulation::FoundCity::CityHexspace::GetPlotFromCityIndex(*map, ctx->city, i);
        if (!plot || !ctx->CanSwapPlotFromCity(plot->location)) continue;
        if (preview) return true;
        plots.push_back(plot->index);
    }
    if (plots.empty()) return false;
    if (results) results->plots = std::move(plots);
    return true;
}

// Linux XP2 RVA 0x281edf0
bool SwapTileOwner::Start(const Simulation::CityCommandManager& manager, const Simulation::CityCommand& request) const {
    const auto* params = std::get_if<Simulation::CityCommand::Location>(&request.parameters);
    const auto* ctx = manager.context;
    if (!params || !ctx || !ctx->CanSwapPlotFromCity(params->plot)) return false;
    ctx->SwapPlotFromCity(params->plot);
    ctx->BaseStart(Simulation::CityCommand::swap_tile_owner);
    return true;
}

// Linux XP2 RVA 0x281f0f0
bool SwapTileOwner::UpdatesEndTurnBlockingState() {
    return false;
}

Manager::Handler::Handler(Hash key, decltype(can_start) check, decltype(start) run,
        decltype(updates_blocking) update, decltype(make_parameters) factory)
    : can_start(std::move(check)), start(std::move(run)), updates_blocking(std::move(update)),
      make_parameters(factory) { hash = key; }

bool Manager::Handler::Supported() const { return can_start || start; }

std::shared_ptr<Manager::Handler::Payload> Manager::Handler::NewParameters() const { return make_parameters(); }

bool Manager::Handler::CanStart(const Simulation::CityCommandManager& city, const Simulation::CityCommand& request, bool preview,
              Simulation::CityCommandResults* results) const {
    return can_start && can_start(city, request, preview, results);
}

bool Manager::Handler::Start(const Simulation::CityCommandManager& city, const Simulation::CityCommand& request) const {
    return start && start(city, request);
}

bool Manager::Handler::UpdatesBlocking(const Simulation::CityCommandManager& city) const {
    return updates_blocking && updates_blocking(city);
}

void Manager::Register(Handler handler) { Register(std::make_unique<Handler>(std::move(handler))); }

bool SetFocus::Supported() const { return true; }

bool SetFocus::UpdatesBlocking(const Simulation::CityCommandManager&) const { return UpdatesEndTurnBlockingState(); }

bool ManageCitizen::Supported() const { return true; }

bool ManageCitizen::UpdatesBlocking(const Simulation::CityCommandManager&) const { return UpdatesEndTurnBlockingState(); }

bool SwapTileOwner::Supported() const { return true; }

bool SwapTileOwner::UpdatesBlocking(const Simulation::CityCommandManager&) const { return UpdatesEndTurnBlockingState(); }

} // namespace GameCore::City::Commands

namespace Simulation {

bool CityCommandManager::Execute(const PurchaseRequest& request) const {
    return CanStart(request) && Start(request);
}

} // namespace Simulation
