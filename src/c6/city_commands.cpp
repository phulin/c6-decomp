#include "c6/city_commands.hpp"
#include "c6/initialization/starting_grants.hpp"

#include "c6/builder/builder.hpp"
#include "c6/city_transfer/city_transfer.hpp"
#include "c6/city_combat/city_range_attack.hpp"
#include "c6/city_command_requests/city_command_requests.hpp"
#include "c6/monopolies/monopolies.hpp"
#include "c6/purchase.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6 {
namespace {
using Int = std::int32_t;
using Hash = std::uint32_t;
using found_city::CityHexspace;
using city_transfer::Destroy;

WorkerYield& YieldAt(const CityCommandContext& context, Int yield) {
    auto focus = context.focus.empty() ? std::span{context.city.citizens.focus} : context.focus;
    if (static_cast<Hash>(yield) >= focus.size()) throw std::out_of_range("missing citizen focus");
    return focus[yield];
}

Destroy::Request Decision(const CityCommand& command) {
    const auto* directive = std::get_if<Int>(&command.parameters);
    return {command.type, directive ? std::optional<Int>(*directive) : std::nullopt};
}

} // namespace

// Linux XP2 RVA 0x2819290
void CityCommandRegistry::Handler::Register(Id id) {
    type = id;
}

// Linux XP2 RVA 0x2819460
Int CityCommandRegistry::Handler::GetType() const {
    return type;
}

// Linux XP2 RVA 0x2705d30
Hash CityCommandRegistry::Handler::GetHash() const {
    return hash;
}

// Linux XP2 RVA 0x281b3e0
void CityCommandRegistry::Register(Handler handler) {
    const auto found = std::ranges::find(handlers, handler.GetHash(), &Handler::GetHash);
    handler.Register(static_cast<Id>(found - handlers.begin()));
    if (found != handlers.end()) {
        *found = std::move(handler);
        return;
    }
    handlers.push_back(std::move(handler));
    ids[handlers.back().GetHash()] = handlers.back().GetType();
}

// Linux XP2 RVA 0x281b4d0
CityCommandRegistry::CityCommandRegistry() = default;

// Linux XP2 RVA 0x281ada0
const CityCommandRegistry* CityCommandRegistry::Get(const components::Game& game) {
    return dynamic_cast<const CityCommandRegistry*>(game.GetComponentByIndex(game.city_commands_index));
}

// Linux XP2 RVA 0x281adc0
CityCommandRegistry* CityCommandRegistry::Edit(components::Game& game) {
    return dynamic_cast<CityCommandRegistry*>(game.EditComponentByIndex(game.city_commands_index));
}

// Linux XP2 RVA 0x281ade0
void CityCommandRegistry::RegisterComponent(components::Game& game, const char* name, components::Factory create) {
    game.city_commands_index = game.RegisterComponent(name, std::move(create));
    game.city_commands_hash = initialization::MakeHash(name);
}

// Linux XP2 RVA 0x281ae60
std::unique_ptr<CityCommandRegistry> CityCommandRegistry::CreateComponent() {
    return std::make_unique<CityCommandRegistry>();
}

// Linux XP2 RVA 0x281af70
void CityCommandRegistry::Initialize() {
    Uninitialize();
    handlers.reserve(8);
    RegisterCommands();
}

// Linux XP2 RVA 0x281afa0
void CityCommandRegistry::Uninitialize() { UnregisterCommands(); }

// Linux XP2 RVA 0x281afb0
void CityCommandRegistry::Reset() {}

// Linux XP2 RVA 0x281afc0
void CityCommandRegistry::RegisterCommands() {}

// Linux XP2 RVA 0x281b030
CityCommandRegistry::Handler* CityCommandRegistry::GetHandler(Id type) {
    return static_cast<Hash>(type) < handlers.size() ? &handlers[type] : nullptr;
}

// Linux XP2 RVA 0x281b070
CityCommandRegistry::Handler* CityCommandRegistry::GetHandlerFromHash(Hash hash) {
    const auto id = GetHandlerIDFromHash(hash);
    return id == -1 ? nullptr : GetHandler(id);
}

// Linux XP2 RVA 0x2819a20
city_command_requests::SetFocus* SetFocus::EditParameters(city_command_requests::Parameters* parameters) {
    return static_cast<city_command_requests::SetFocus*>(parameters);
}

// Linux XP2 RVA 0x2819a30
const city_command_requests::SetFocus* SetFocus::GetParameters(const city_command_requests::Parameters* parameters) {
    return static_cast<const city_command_requests::SetFocus*>(parameters);
}

// Linux XP2 RVA 0x281ad10
city_command_requests::ManageCitizen* ManageCitizen::EditParameters(city_command_requests::Parameters* parameters) {
    return static_cast<city_command_requests::ManageCitizen*>(parameters);
}

// Linux XP2 RVA 0x281ad20
const city_command_requests::ManageCitizen* ManageCitizen::GetParameters(const city_command_requests::Parameters* parameters) {
    return static_cast<const city_command_requests::ManageCitizen*>(parameters);
}

// Linux XP2 RVA 0x281f100
city_command_requests::SwapTileOwner* SwapTileOwner::EditParameters(city_command_requests::Parameters* parameters) {
    return static_cast<city_command_requests::SwapTileOwner*>(parameters);
}

// Linux XP2 RVA 0x281f110
const city_command_requests::SwapTileOwner* SwapTileOwner::GetParameters(const city_command_requests::Parameters* parameters) {
    return static_cast<const city_command_requests::SwapTileOwner*>(parameters);
}

// Linux XP2 RVA 0x281afd0
void CityCommandRegistry::UnregisterCommands() {
    handlers.clear();
    ids.clear();
}

// Linux XP2 RVA 0x281b0d0
Int CityCommandRegistry::GetHandlerIDFromHash(Hash hash) const {
    const auto it = ids.find(hash);
    return it == ids.end() ? -1 : it->second;
}

// Linux XP2 RVA 0x281b130
Hash CityCommandRegistry::GetHash(Id type) const {
    const auto key = static_cast<Hash>(type);
    if (key < handlers.size()) return handlers[key].GetHash();
    return ids.contains(key) ? key : 0xffffffffu;
}

// Guard malformed indices in addition to the native -1 sentinel.
// Linux XP2 RVA 0x281b050
const CityCommandRegistry::Handler* CityCommandRegistry::GetHandler(Id type) const {
    return static_cast<Hash>(type) < handlers.size() ? &handlers[type] : nullptr;
}

// Linux XP2 RVA 0x281b0a0
const CityCommandRegistry::Handler* CityCommandRegistry::GetHandlerFromHash(Hash hash) const {
    const auto id = GetHandlerIDFromHash(hash);
    return id == -1 ? nullptr : GetHandler(id);
}

// Linux XP2 RVA 0x281dda0
void CityCommandRegistry::RegisterRangeAttack() {
    Register({CityCommand::range_attack, RangeAttack::CanStart, RangeAttack::Start,
        [](const auto&) { return RangeAttack::UpdatesEndTurnBlockingState(); },
        city_command_requests::RangeAttack::MakeParameters});
}

// Linux XP2 RVA 0x2819480
void CityCommandRegistry::RegisterSetFocus() {
    Register({CityCommand::set_focus, SetFocus::CanStart, SetFocus::Start,
        [](const auto&) { return SetFocus::UpdatesEndTurnBlockingState(); },
        city_command_requests::SetFocus::MakeParameters});
}

// Linux XP2 RVA 0x281a790
void CityCommandRegistry::RegisterManageCitizen() {
    Register({CityCommand::manage_citizen, ManageCitizen::CanStart, ManageCitizen::Start,
        [](const auto&) { return ManageCitizen::UpdatesEndTurnBlockingState(); },
        city_command_requests::ManageCitizen::MakeParameters});
}

// Linux XP2 RVA 0x281eaa0
void CityCommandRegistry::RegisterSwapTileOwner() {
    Register({CityCommand::swap_tile_owner, SwapTileOwner::CanStart, SwapTileOwner::Start,
        [](const auto&) { return SwapTileOwner::UpdatesEndTurnBlockingState(); },
        city_command_requests::SwapTileOwner::MakeParameters});
}

// Linux XP2 RVA 0x2704f30
void CityCommandRegistry::RegisterPurchase() {
    Register({CityCommand::purchase,
        [](const auto& manager, const auto& request, bool preview, CityCommandResults* results) {
            const auto* item = std::get_if<PurchaseRequest>(&request.parameters);
            return manager.purchase && item && manager.purchase->CanStart(*item, preview,
                results ? &results->plots : nullptr, results ? &results->production : nullptr);
        },
        [](const auto& manager, const auto& request) {
            const auto* item = std::get_if<PurchaseRequest>(&request.parameters);
            return manager.purchase && item && manager.purchase->Start(*item, manager.context);
        },
        [](const auto& manager) {
            return manager.purchase && manager.purchase->UpdatesEndTurnBlockingState();
        }, city_command_requests::Purchase::MakeParameters});
}

// Linux XP2 RVA 0x281ff00
void CityCommandRegistry::RegisterDestroy() {
    Register({CityCommand::destroy,
        [](const auto& manager, const auto& request, bool, CityCommandResults*) {
            if (!manager.context) return false;
            auto& ctx = *manager.context;
            return Destroy{ctx.world, request.type}.CanStart(&ctx.world.state(ctx.city).activation,
                Decision(request));
        },
        [](const auto& manager, const auto& request) {
            if (!manager.context) return false;
            auto& ctx = *manager.context;
            Destroy{ctx.world, request.type}.Start(ctx.city, Decision(request), &ctx);
            return true;
        },
        [](const auto&) { return Destroy::UpdatesEndTurnBlockingState(); },
        city_command_requests::Destroy::MakeParameters});
}

// City command registration order from XP2 InitializeComponents (0x2d77d86).
// Preserve the indices of unsupported handlers without accepting those commands.
void CityCommandRegistry::RegisterXP2() {
    RegisterPurchase();
    RegisterRangeAttack();
    RegisterSetFocus();
    RegisterManageCitizen();
    RegisterDestroy();
    Register({0x28a1a8d9}); // WMDStrike
    RegisterSwapTileOwner();
    Register({0xd79111d4}); // NameCity
}

const CityCommandRegistry& CityCommandRegistry::XP2() {
    static const CityCommandRegistry stock = [] {
        CityCommandRegistry registry;
        registry.Initialize();
        registry.RegisterXP2();
        return registry;
    }();
    return stock;
}

// Linux XP2 RVA 0x281b230
bool CityCommandManager::CanStart(const CityCommand& request, bool preview, CityCommandResults* results) const {
    if (!context && !purchase) return false;
    const auto owner = context ? context->city.key.owner : purchase->owner.id;
    const auto& player = turns.players.at(owner);
    if (!preview && (!player.IsTurnActive() || !turns.IsAllowStrategicCommands(owner) ||
        (player.human && paused))) return false;
    const auto* handler = handlers.GetHandler(request.type);
    return handler && handler->can_start && handler->can_start(*this, request, preview, results);
}

// Linux XP2 RVA 0x281b1b0
bool CityCommandManager::Start(const CityCommand& request) const {
    const auto* handler = handlers.GetHandler(request.type);
    if (!handler || !handler->start) return false;
    // Rejecting a rebel city may retire the record before the blocker call.
    const auto key = context ? context->city.key : WorkerCityID{-1, 0};
    const bool result = handler->start(*this, request);
    if (handler->updates_blocking && handler->updates_blocking(*this) && context) {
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

// Linux XP2 RVA 0x2819760
void SetFocus::SetParameters(CityCommand& request, Int yield, bool enabled) {
    request.parameters = CityCommand::Focus{0, yield, enabled};
}

// Linux XP2 RVA 0x2819790
bool SetFocus::MakeRequest(const CityCommandRegistry& registry, Int yield, bool enabled, CityCommand& request) {
    const auto* handler = registry.GetHandlerFromHash(CityCommand::set_focus);
    if (!handler) return false;
    request.type = handler->GetType();
    SetParameters(request, yield, enabled);
    return true;
}

// Linux XP2 RVA 0x28196c0
bool SetFocus::CanStart(const CityCommandManager&, const CityCommand&, bool, CityCommandResults*) {
    return true;
}

// Linux XP2 RVA 0x28196d0
bool SetFocus::Start(const CityCommandManager& manager, const CityCommand& request) {
    const auto* focus = std::get_if<CityCommand::Focus>(&request.parameters);
    const auto* ctx = manager.context;
    if (!focus || !ctx) return false;
    if (focus->mode == 0) ctx->SetFavoredYield(focus->yield, focus->enabled);
    else ctx->SetDisfavoredYield(focus->yield, focus->enabled);
    ctx->BaseStart(CityCommand::set_focus);
    return true;
}

// Linux XP2 RVA 0x2819a10
bool SetFocus::UpdatesEndTurnBlockingState() {
    return false;
}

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

// Linux XP2 RVA 0x281ab30
void ManageCitizen::SetParameters(CityCommand& request, PlotCoord location) {
    request.parameters = CityCommand::Location{location, 5};
}

// Linux XP2 RVA 0x281ab60
bool ManageCitizen::MakeRequest(const CityCommandRegistry& registry, PlotCoord location, CityCommand& request) {
    const auto* handler = registry.GetHandlerFromHash(CityCommand::manage_citizen);
    if (!handler) return false;
    request.type = handler->GetType();
    SetParameters(request, location);
    return true;
}

// Linux XP2 RVA 0x281a990
bool ManageCitizen::CanStart(const CityCommandManager& manager, const CityCommand& request,
    bool, CityCommandResults* results) {
    const auto* params = std::get_if<CityCommand::Location>(&request.parameters);
    return params && params->kind == 5 && manager.context && manager.context->GetManagedPlots(results);
}

// Linux XP2 RVA 0x281a9d0
bool ManageCitizen::Start(const CityCommandManager& manager, const CityCommand& request) {
    const auto* params = std::get_if<CityCommand::Location>(&request.parameters);
    const auto* ctx = manager.context;
    if (!params || params->kind != 5 || !ctx) return false;
    const auto* map = ctx->world.cities.grants.game.map;
    const auto* plot = map ? map->GetPlot(params->plot) : nullptr;
    if (!plot) return false; // Native GetCityIndexFromPlot assumes a resolved plot.
    auto& city = ctx->city;
    const auto index = CityHexspace::GetCityIndexFromPlot(*map, city, *plot);
    city.citizens.ForceWorkerToPlot(index, city.city, ctx->Workers());
    if (ctx->report_managed) ctx->report_managed(city.key, city.identity.location);
    ctx->BaseStart(CityCommand::manage_citizen);
    return true;
}

// Linux XP2 RVA 0x281ad00
bool ManageCitizen::UpdatesEndTurnBlockingState() {
    return false;
}

// Linux XP2 RVA 0x2882890
void CityCommandContext::CheckSwapNeighbor(const Map::Plot* neighbor, bool& adjacent, bool& other_center) const {
    if (!neighbor) return;
    const auto& tile = world.cities.plots.at(neighbor->index);
    if (tile.purchased == city.key) adjacent = true;
    else if (tile.city) other_center = true;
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
    const builder::Improvement* improvement = nullptr;
    if (tile.improvement != -1) {
        if (static_cast<Hash>(tile.improvement) >= improvements.size())
            throw std::out_of_range("missing swap improvement");
        improvement = &improvements[tile.improvement];
        if (improvement->one_per_city) return false;
    }
    if (map->GetPlotDistance(plot->index, map->GetPlotIndex(city.identity.location)) > 3) return false;
    bool adjacent = false, other_center = false;
    map->IterateRing(location.x, location.y, 1, [&](const auto* neighbor) {
        CheckSwapNeighbor(neighbor, adjacent, other_center);
    });
    if (!adjacent || other_center) return false;
    if (economic && economic->IsAllowedToUse(city.key.owner) && improvement &&
        (improvement->mode == builder::Mode::industry || improvement->mode == builder::Mode::corporation))
        return false;
    return true;
}

// Linux XP2 RVA 0x2881d60
void CityCommandContext::SwapPlotFromCity(PlotCoord location) const {
    if (CanSwapPlotFromCity(location)) world.cities.AnnexPlot(city, location);
}

// Linux XP2 RVA 0x281eeb0
void SwapTileOwner::SetParameters(CityCommand& request, PlotCoord location) {
    request.parameters = CityCommand::Location{location, 6};
}

// Linux XP2 RVA 0x281ef60
bool SwapTileOwner::MakeRequest(const CityCommandRegistry& registry, PlotCoord location, CityCommand& request) {
    const auto* handler = registry.GetHandlerFromHash(CityCommand::swap_tile_owner);
    if (!handler) return false;
    request.type = handler->GetType();
    SetParameters(request, location);
    return true;
}

// Linux XP2 RVA 0x281ec80
bool SwapTileOwner::CanStart(const CityCommandManager& manager, const CityCommand& request,
    bool preview, CityCommandResults* results) {
    const auto* params = std::get_if<CityCommand::Location>(&request.parameters);
    const auto* ctx = manager.context;
    if (!params || params->kind != 6 || !ctx) return false;
    const auto* map = ctx->world.cities.grants.game.map;
    if (!map) return false;
    std::vector<Hash> plots;
    for (Int i = 0; i < static_cast<Int>(CityHexspace::GetNumPlots()); ++i) {
        const auto* plot = CityHexspace::GetPlotFromCityIndex(*map, ctx->city, i);
        if (!plot || !ctx->CanSwapPlotFromCity(plot->location)) continue;
        if (preview) return true;
        plots.push_back(plot->index);
    }
    if (plots.empty()) return false;
    if (results) results->plots = std::move(plots);
    return true;
}

// Linux XP2 RVA 0x281edf0
bool SwapTileOwner::Start(const CityCommandManager& manager, const CityCommand& request) {
    const auto* params = std::get_if<CityCommand::Location>(&request.parameters);
    const auto* ctx = manager.context;
    if (!params || !ctx || !ctx->CanSwapPlotFromCity(params->plot)) return false;
    ctx->SwapPlotFromCity(params->plot);
    ctx->BaseStart(CityCommand::swap_tile_owner);
    return true;
}

// Linux XP2 RVA 0x281f0f0
bool SwapTileOwner::UpdatesEndTurnBlockingState() {
    return false;
}

} // namespace c6

namespace c6 {

// XP2 pending 0x281a7c0
GameCore::City::Commands::ManageCitizen * ManageCitizen::Create() {
    /* XP2 assembly
    0x281a7c0: push   rbx
    0x281a7c1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x281a7c6: lea    rdx,[rip+0x6fd350]        # 2f17b1d <typeinfo name for std::__1::default_delete<GameCore::City::Commands::Destroy::ClassParameters>+0x4d>
    0x281a7cd: mov    edi,0x10
    0x281a7d2: mov    ecx,0x19
    0x281a7d7: mov    r8d,0x33
    0x281a7dd: xor    r9d,r9d
    0x281a7e0: mov    esi,eax
    0x281a7e2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x281a7e7: mov    rbx,rax
    0x281a7ea: mov    rdi,rbx
    0x281a7ed: call   1ea9390 <GameCore::City::Commands::ManageCitizen::ManageCitizen()@plt>
    0x281a7f2: mov    rax,rbx
    0x281a7f5: pop    rbx
    0x281a7f6: ret
    */
    ::xp2::unimplemented(0x281a7c0);
}

// XP2 pending 0x281a800
void ManageCitizen::Construct() {
    /* XP2 assembly
    0x281a800: push   rbx
    0x281a801: mov    rbx,rdi
    0x281a804: call   1e4d7a0 <GameCore::City::Commands::BaseHandler::BaseHandler()@plt>
    0x281a809: mov    rax,QWORD PTR [rip+0x12f3960]        # 3b0e170 <vtable for GameCore::City::Commands::ManageCitizen+0x54830>
    0x281a810: add    rax,0x10
    0x281a814: mov    QWORD PTR [rbx],rax
    0x281a817: mov    DWORD PTR [rbx+0xc],0x2b759233
    0x281a81e: pop    rbx
    0x281a81f: ret
    */
    ::xp2::unimplemented(0x281a800);
}

// XP2 pending 0x281ace0
void ManageCitizen::Destruct() {
    /* XP2 assembly
    0x281ace0: push   rbx
    0x281ace1: mov    rbx,rdi
    0x281ace4: call   1f764e0 <GameCore::City::Commands::BaseHandler::~BaseHandler()@plt>
    0x281ace9: mov    rdi,rbx
    0x281acec: pop    rbx
    0x281aced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x281ace0);
}

// XP2 pending 0x281a930
std::string ManageCitizen::ClassParameters::toString() const {
    /* XP2 assembly
    0x281a930: push   r14
    0x281a932: push   rbx
    0x281a933: push   rax
    0x281a934: mov    rbx,rsi
    0x281a937: mov    r14,rdi
    0x281a93a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x281a93f: mov    esi,0x80
    0x281a944: mov    rdi,r14
    0x281a947: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x281a94c: mov    ecx,DWORD PTR [rbx+0x14]
    0x281a94f: mov    edx,DWORD PTR [rbx+0x8]
    0x281a952: mov    r8d,DWORD PTR [rbx+0xc]
    0x281a956: mov    r9d,DWORD PTR [rbx+0x10]
    0x281a95a: lea    rsi,[rip+0x6fd221]        # 2f17b82 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::Destroy::ClassParameters>+0xb2>
    0x281a961: xor    eax,eax
    0x281a963: mov    rdi,r14
    0x281a966: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281a96b: mov    rax,r14
    0x281a96e: add    rsp,0x8
    0x281a972: pop    rbx
    0x281a973: pop    r14
    0x281a975: ret
    0x281a976: mov    rbx,rax
    0x281a979: mov    rdi,r14
    0x281a97c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x281a981: mov    rdi,rbx
    0x281a984: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x281a930);
}

// XP2 pending 0x281acc0
ManageCitizen::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x281acc0: push   rbx
    0x281acc1: mov    rbx,rdi
    0x281acc4: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x281acc9: mov    rdi,rbx
    0x281accc: pop    rbx
    0x281accd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x281acc0);
}

} // namespace c6

namespace c6 {

// XP2 pending 0x281aef0
// XP2 pending 0x281af50
void CityCommandRegistry::Destruct() {
    /* XP2 assembly
    0x281aef0: push   r14
    0x281aef2: push   rbx
    0x281aef3: push   rax
    0x281aef4: mov    rbx,rdi
    0x281aef7: mov    rax,QWORD PTR [rip+0x12f92f2]        # 3b141f0 <vtable for GameCore::City::Commands::Manager+0x5a730>
    0x281aefe: add    rax,0x10
    0x281af02: mov    QWORD PTR [rbx],rax
    0x281af05: call   1ea7700 <GameCore::City::Commands::Manager::Uninitialize()@plt>
    0x281af0a: lea    rdi,[rbx+0x38]
    0x281af0e: call   1f7e4f0 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::CityCommandTypes>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::CityCommandTypes> >, true, true>::~rbtree()@plt>
    0x281af13: lea    rdi,[rbx+0x18]
    0x281af17: call   1f09ee0 <eastl::vector<GameCore::City::Commands::BaseHandler*, eastl::allocator>::~vector()@plt>
    0x281af1c: mov    rdi,rbx
    0x281af1f: add    rsp,0x8
    0x281af23: pop    rbx
    0x281af24: pop    r14
    0x281af26: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    0x281af2b: mov    r14,rax
    0x281af2e: lea    rdi,[rbx+0x38]
    0x281af32: call   1f7e4f0 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::CityCommandTypes>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::CityCommandTypes> >, true, true>::~rbtree()@plt>
    0x281af37: lea    rdi,[rbx+0x18]
    0x281af3b: call   1f09ee0 <eastl::vector<GameCore::City::Commands::BaseHandler*, eastl::allocator>::~vector()@plt>
    0x281af40: mov    rdi,rbx
    0x281af43: call   1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    0x281af48: mov    rdi,r14
    0x281af4b: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x281af50: push   rbx
    0x281af51: mov    rbx,rdi
    0x281af54: call   1f2e250 <GameCore::City::Commands::Manager::~Manager()@plt>
    0x281af59: mov    rdi,rbx
    0x281af5c: pop    rbx
    0x281af5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x281aef0);
}

} // namespace c6

namespace c6 {

// XP2 pending 0x28194b0
GameCore::City::Commands::SetFocus * SetFocus::Create() {
    /* XP2 assembly
    0x28194b0: push   rbx
    0x28194b1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x28194b6: lea    rdx,[rip+0x6fe27a]        # 2f17737 <typeinfo name for GameCore::City::Commands::BaseHandler+0x27>
    0x28194bd: mov    edi,0x10
    0x28194c2: mov    ecx,0x11
    0x28194c7: mov    r8d,0x33
    0x28194cd: xor    r9d,r9d
    0x28194d0: mov    esi,eax
    0x28194d2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x28194d7: mov    rbx,rax
    0x28194da: mov    rdi,rbx
    0x28194dd: call   1fb85a0 <GameCore::City::Commands::SetFocus::SetFocus()@plt>
    0x28194e2: mov    rax,rbx
    0x28194e5: pop    rbx
    0x28194e6: ret
    */
    ::xp2::unimplemented(0x28194b0);
}

// XP2 pending 0x28194f0
void SetFocus::Construct() {
    /* XP2 assembly
    0x28194f0: push   rbx
    0x28194f1: mov    rbx,rdi
    0x28194f4: call   1e4d7a0 <GameCore::City::Commands::BaseHandler::BaseHandler()@plt>
    0x28194f9: mov    rax,QWORD PTR [rip+0x12fdd60]        # 3b17260 <vtable for GameCore::City::Commands::SetFocus+0x5dbc0>
    0x2819500: add    rax,0x10
    0x2819504: mov    QWORD PTR [rbx],rax
    0x2819507: mov    DWORD PTR [rbx+0xc],0x8d20552a
    0x281950e: pop    rbx
    0x281950f: ret
    */
    ::xp2::unimplemented(0x28194f0);
}

// XP2 pending 0x28199f0
void SetFocus::Destruct() {
    /* XP2 assembly
    0x28199f0: push   rbx
    0x28199f1: mov    rbx,rdi
    0x28199f4: call   1f764e0 <GameCore::City::Commands::BaseHandler::~BaseHandler()@plt>
    0x28199f9: mov    rdi,rbx
    0x28199fc: pop    rbx
    0x28199fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x28199f0);
}

// XP2 pending 0x2819660
std::string SetFocus::ClassParameters::toString() const {
    /* XP2 assembly
    0x2819660: push   r14
    0x2819662: push   rbx
    0x2819663: push   rax
    0x2819664: mov    rbx,rsi
    0x2819667: mov    r14,rdi
    0x281966a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x281966f: mov    esi,0x80
    0x2819674: mov    rdi,r14
    0x2819677: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x281967c: mov    edx,DWORD PTR [rbx+0x8]
    0x281967f: mov    ecx,DWORD PTR [rbx+0xc]
    0x2819682: mov    r8d,DWORD PTR [rbx+0x10]
    0x2819686: movzx  r9d,BYTE PTR [rbx+0x14]
    0x281968b: lea    rsi,[rip+0x6fe106]        # 2f17798 <typeinfo name for GameCore::City::Commands::BaseHandler+0x88>
    0x2819692: xor    eax,eax
    0x2819694: mov    rdi,r14
    0x2819697: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281969c: mov    rax,r14
    0x281969f: add    rsp,0x8
    0x28196a3: pop    rbx
    0x28196a4: pop    r14
    0x28196a6: ret
    0x28196a7: mov    rbx,rax
    0x28196aa: mov    rdi,r14
    0x28196ad: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28196b2: mov    rdi,rbx
    0x28196b5: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2819660);
}

// XP2 pending 0x28199c0
SetFocus::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x28199c0: push   rbx
    0x28199c1: mov    rbx,rdi
    0x28199c4: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x28199c9: mov    rdi,rbx
    0x28199cc: pop    rbx
    0x28199cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x28199c0);
}

} // namespace c6

namespace c6 {

// XP2 pending 0x281ead0
GameCore::City::Commands::SwapTileOwner * SwapTileOwner::Create() {
    /* XP2 assembly
    0x281ead0: push   rbx
    0x281ead1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x281ead6: lea    rdx,[rip+0x6f9a15]        # 2f184f2 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::RangeAttack::ClassParameters>+0x52>
    0x281eadd: mov    edi,0x10
    0x281eae2: mov    ecx,0x15
    0x281eae7: mov    r8d,0x33
    0x281eaed: xor    r9d,r9d
    0x281eaf0: mov    esi,eax
    0x281eaf2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x281eaf7: mov    rbx,rax
    0x281eafa: mov    rdi,rbx
    0x281eafd: call   1ee4040 <GameCore::City::Commands::SwapTileOwner::SwapTileOwner()@plt>
    0x281eb02: mov    rax,rbx
    0x281eb05: pop    rbx
    0x281eb06: ret
    */
    ::xp2::unimplemented(0x281ead0);
}

// XP2 pending 0x281eb10
void SwapTileOwner::Construct() {
    /* XP2 assembly
    0x281eb10: push   rbx
    0x281eb11: mov    rbx,rdi
    0x281eb14: call   1e4d7a0 <GameCore::City::Commands::BaseHandler::BaseHandler()@plt>
    0x281eb19: mov    rax,QWORD PTR [rip+0x12feab0]        # 3b1d5d0 <vtable for GameCore::City::Commands::SwapTileOwner+0x635e0>
    0x281eb20: add    rax,0x10
    0x281eb24: mov    QWORD PTR [rbx],rax
    0x281eb27: mov    DWORD PTR [rbx+0xc],0xb894d3b7
    0x281eb2e: pop    rbx
    0x281eb2f: ret
    */
    ::xp2::unimplemented(0x281eb10);
}

// XP2 pending 0x281f0d0
void SwapTileOwner::Destruct() {
    /* XP2 assembly
    0x281f0d0: push   rbx
    0x281f0d1: mov    rbx,rdi
    0x281f0d4: call   1f764e0 <GameCore::City::Commands::BaseHandler::~BaseHandler()@plt>
    0x281f0d9: mov    rdi,rbx
    0x281f0dc: pop    rbx
    0x281f0dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x281f0d0);
}

// XP2 pending 0x281ec20
std::string SwapTileOwner::ClassParameters::toString() const {
    /* XP2 assembly
    0x281ec20: push   r14
    0x281ec22: push   rbx
    0x281ec23: push   rax
    0x281ec24: mov    rbx,rsi
    0x281ec27: mov    r14,rdi
    0x281ec2a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x281ec2f: mov    esi,0x80
    0x281ec34: mov    rdi,r14
    0x281ec37: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x281ec3c: mov    ecx,DWORD PTR [rbx+0x14]
    0x281ec3f: mov    edx,DWORD PTR [rbx+0x8]
    0x281ec42: mov    r8d,DWORD PTR [rbx+0xc]
    0x281ec46: mov    r9d,DWORD PTR [rbx+0x10]
    0x281ec4a: lea    rsi,[rip+0x6f8f31]        # 2f17b82 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::Destroy::ClassParameters>+0xb2>
    0x281ec51: xor    eax,eax
    0x281ec53: mov    rdi,r14
    0x281ec56: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281ec5b: mov    rax,r14
    0x281ec5e: add    rsp,0x8
    0x281ec62: pop    rbx
    0x281ec63: pop    r14
    0x281ec65: ret
    0x281ec66: mov    rbx,rax
    0x281ec69: mov    rdi,r14
    0x281ec6c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x281ec71: mov    rdi,rbx
    0x281ec74: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x281ec20);
}

// XP2 pending 0x281f0b0
SwapTileOwner::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x281f0b0: push   rbx
    0x281f0b1: mov    rbx,rdi
    0x281f0b4: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x281f0b9: mov    rdi,rbx
    0x281f0bc: pop    rbx
    0x281f0bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x281f0b0);
}

} // namespace c6
