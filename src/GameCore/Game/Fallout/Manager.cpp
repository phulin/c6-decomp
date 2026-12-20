#include "Simulation/GameplayNotifications.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "Simulation/Religion/City.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Simulation/Components/Game.hpp"

#include "GameCore/Map/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/RandomEvents.hpp"

#include <algorithm>
#include <iterator>

namespace GameCore::Game::Fallout {

// Linux XP2 RVA 0x2752880
Instance::Instance() : turns(0), prevents_work(true) {}

// Linux XP2 RVA 0x29aaae0
NuclearReactors::NuclearReactors() : plot(-1), owner(GameCore::PlayerTypes{-1}), age(0), last_accident(-1) {}

// Linux XP2 RVA 0x29a8210
const Manager* Manager::Get(const Simulation::Components::Game& game) {
    return dynamic_cast<const Manager*>(game.GetComponentByIndex(game.fallout_index));
}

// Linux XP2 RVA 0x29a8230
Manager* Manager::Edit(Simulation::Components::Game& game) {
    return dynamic_cast<Manager*>(game.EditComponentByIndex(game.fallout_index));
}

// Linux XP2 RVA 0x29a8660
Manager* Manager::GetInstance(Simulation::Components::Game& game) {
    return Edit(game);
}

// Linux XP2 RVA 0x29a8250
void Manager::RegisterComponent(Simulation::Components::Game& game, const char* name, GameCore::Game::CreateComponentFunc factory) {
    game.fallout_index = game.RegisterComponent(name, std::move(factory));
    game.fallout_hash = GameCore::Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x29a82d0
std::unique_ptr<Manager> Manager::CreateComponent(const GameCore::Map::IInstance& grid, Simulation::Initialization::Initializer& game) {
    auto manager = std::make_unique<Manager>(grid);
    manager->game = &game;
    return manager;
}

// Linux XP2 RVA 0x29a8340
Manager::Manager(const GameCore::Map::IInstance& grid) : map(grid) {}

// Linux XP2 RVA 0x29a84b0
Manager::~Manager() = default;

// Linux XP2 RVA 0x29a8510
void Manager::operator delete(Manager* manager, std::destroying_delete_t) noexcept {
    std::destroy_at(manager);
    ::operator delete(manager);
}

// Linux XP2 RVA 0x29a8530
void Manager::Initialize(GameCore::Game::IInstance* owner) {
    parent = owner;
    signals = game->signals;
    map_initialized = game->GetSignals().map_initialized.Subscribe(
        [this](GameCore::Map::Instance* initialized) { OnMapInitialized(initialized); });
}

// Linux XP2 RVA 0x29a85d0
void Manager::OnMapInitialized(const GameCore::Map::Instance* initialized) {
    plots.clear();
    plots.resize((initialized ? initialized->grid : map).GetPlotCount());
}

// Linux XP2 RVA 0x29a8620
void Manager::Uninitialize() {
    plots.clear();
    map_initialized.Unsubscribe();
    signals.reset();
}

// Linux XP2 RVA 0x29a8650
void Manager::Reset() {
    reactors.clear();
}

void Manager::changed(Simulation::PlotCoord location, Instance value) const {
    if (signals) signals->fallout_changed.Emit(location, value.turns, value.prevents_work);
    if (signal) signal(location, value.turns, value.prevents_work);
    if (report_change) report_change(location, value.turns, value.prevents_work);
}

// Linux XP2 RVA 0x29a8670
void Manager::DoTurn() {
    UpdateFallout();
    UpdateNuclearReactorStatus();
}

// Linux XP2 RVA 0x29a8690
void Manager::UpdateFallout() {
    const auto count = std::ssize(plots);
    for (Int i = 0; i < count; ++i) {
        if (plots.at(i).turns <= 0) continue;
        --plots[i].turns;
        const auto location = map.GetPlotXY(i);
        changed(location, plots[i]);
        const bool visible = revealed_state && revealed_state(i) == 2;
        if (report_visibility) report_visibility(location, visible ? 2 : 0);
    }
}

// Linux XP2 RVA 0x29a8830
void Manager::UpdateNuclearReactorStatus() {
    for (auto& reactor : reactors) reactor.age = static_cast<Int>(reactor.age + 1u);
}

// Linux XP2 RVA 0x29a8870
bool Manager::AddFallout(Int plot, Int turns) {
    if (plot < 0 || plot >= std::ssize(plots)) return false;
    const auto* tile = map.GetPlot(plot);
    if (!tile) return false;
    plots[plot].turns = std::max(plots[plot].turns, turns);
    changed(tile->location, plots[plot]);
    if (revealed_state && revealed_state(plot) == 2 && report_visibility)
        report_visibility(tile->location, 2);
    return true;
}

// Linux XP2 RVA 0x29a89f0
void Manager::RemoveFallout(Int plot) {
    if (plot < 0 || plot >= std::ssize(plots)) return;
    plots[plot].turns = 0;
    changed(map.GetPlotXY(plot), plots[plot]);
}

// Linux XP2 RVA 0x29a8ac0
Manager::Int Manager::GetFalloutTurnsRemaining(Int plot) const {
    return plot >= 0 && plot < std::ssize(plots) ? plots[plot].turns : -1;
}

// Linux XP2 RVA 0x29a8b00
void Manager::SetFalloutTurnsRemaining(Int plot, Int turns) {
    if (plot < 0 || plot >= std::ssize(plots)) return;
    if (turns <= 0) return RemoveFallout(plot);
    plots[plot].turns = turns;
    changed(map.GetPlotXY(plot), plots[plot]);
}

// Linux XP2 RVA 0x29a8c00
bool Manager::GetFalloutPreventsWork(Int plot) const {
    return plot >= 0 && plot < std::ssize(plots) && plots[plot].turns > 0 && plots[plot].prevents_work;
}

// Linux XP2 RVA 0x29a8c40
void Manager::SetFalloutPreventsWork(Int plot, bool value) {
    if (plot < 0 || plot >= std::ssize(plots) || plots[plot].prevents_work == value) return;
    plots[plot].prevents_work = value;
    changed(map.GetPlotXY(plot), plots[plot]);
}

// Linux XP2 RVA 0x29a8d40
bool Manager::HasFallout(Int plot) const {
    return plot >= 0 && plot < std::ssize(plots) && plots[plot].turns > 0;
}

// Linux XP2 RVA 0x29a8d80
bool Manager::HasFallout(Simulation::PlotCoord location) const {
    const auto* plot = map.GetPlot(location);
    return plot && HasFallout(plot->index);
}

// Linux XP2 RVA 0x29a8dd0
Manager::Int Manager::GetFalloutDamage() const {
    const auto damage = GetFalloutDamageOverride();
    return damage == -1 ? base_damage : damage;
}

// Linux XP2 RVA 0x27526c0
Manager::Int Manager::GetFalloutDamageOverride() const {
    return damage_override;
}

// Linux XP2 RVA 0x2cb1c30
void Manager::SetFalloutDamageOverride(Int value) {
    damage_override = value;
}

// Linux XP2 RVA 0x29a8e10
void Manager::AddNuclearReactor(Int plot, Int owner) {
    if (plot < 0 || owner == -1) return;
    auto& entry = reactors.emplace_back();
    entry.plot = plot;
    entry.owner = GameCore::PlayerTypes{owner};
}

// Linux XP2 RVA 0x29a8e70
void Manager::RemoveNuclearReactor(Int plot) {
    if (plot < 0) return;
    const auto entry = std::ranges::find(reactors, plot, &Simulation::World::Reactor::plot);
    if (entry != reactors.end()) reactors.erase(entry);
}

// Linux XP2 RVA 0x29a8ed0
bool Manager::HasNuclearReactor(Int plot) const {
    return plot >= 0 && std::ranges::find(reactors, plot, &Simulation::World::Reactor::plot) != reactors.end();
}

Manager::Int Manager::reactor_building() const {
    for (const auto& building : buildings) {
        if (building.reactor && building.index) return *building.index;
    }
    return -1;
}

// Linux XP2 RVA 0x29a8f30
void Manager::ResetReactorAge(Int plot) {
    if (plot < 0) return;
    const auto entry = std::ranges::find(reactors, plot, &Simulation::World::Reactor::plot);
    if (entry == reactors.end()) return;
    entry->age = 0;
    if (map.GetPlot(plot)) {
        const auto building = reactor_building();
        if (building != -1 && district_type && district_type(plot) != -1 &&
            is_city && !is_city(plot) && repair) repair(plot, building);
    }
    if (report_reset) report_reset(plot);
}

// Linux XP2 RVA 0x29a90b0
Manager::Int Manager::GetReactorAge(Int plot) const {
    if (plot < 0) return 0;
    const auto entry = std::ranges::find(reactors, plot, &Simulation::World::Reactor::plot);
    return entry == reactors.end() ? 0 : entry->age;
}

// Linux XP2 RVA 0x29a9110
Manager::Int Manager::GetReactorAge(const GameCore::City::Instance* city) const {
    if (!city) return 0;
    for (Int i = 0; i < std::ssize(city->buildings.entries); ++i) {
        const auto row = std::ranges::find(buildings, i, &Building::index);
        if (row == buildings.end() || !row->reactor) continue;
        const auto plot = city->buildings.GetBuildingLocation(i);
        if (plot >= 0) return GetReactorAge(plot);
    }
    return 0;
}

// Linux XP2 RVA 0x29a94b0
Manager::Int Manager::GetChanceOfNuclearAccident(const GameCore::City::Instance* city, Int minimum_severity,
    std::span<const Simulation::RandomEvents::Definition> events, Int setting, const Simulation::Religion::Rules& speed) const {
    const auto age = GetReactorAge(city);
    if (age <= 0) return 0;
    Int chance = 0;
    for (const auto& event : events) {
        if (event.effect_operator != Simulation::RandomEvents::nuclear_accident ||
            event.severity < minimum_severity || age <= event.min_turn_at_risk) continue;
        for (const auto& row : event.frequencies) {
            if (row.setting != setting) continue;
            const auto scale = speed.AdjustForGameSpeedInverted(256);
            const Int turns = Int((std::uint32_t(age) - event.min_turn_at_risk) << 8);
            const Int adjusted = Int((std::int64_t(scale) * turns) >> 8);
            const auto frequency = Simulation::Modifiers::LexicalConversion::ToQ8(row.occurrences);
            chance = std::max(chance, Int((std::int64_t(adjusted) * frequency) >> 8));
            break;
        }
    }
    return chance;
}

// Linux XP2 RVA 0x29a9c20
void Manager::SetReactorAccidentTurn(Int plot, Int turn) {
    if (plot < 0) return;
    const auto entry = std::ranges::find(reactors, plot, &Simulation::World::Reactor::plot);
    if (entry != reactors.end()) entry->last_accident = turn;
}

// Linux XP2 RVA 0x2ceb110
Manager::Int Manager::GetReactorCount() const {
    return static_cast<Int>(reactors.size());
}

// Linux XP2 RVA 0x29aa4e0
const Simulation::World::Reactor* Manager::GetReactorByIndex(Int index) const {
    return index >= 0 && index < std::ssize(reactors) ? &reactors[index] : nullptr;
}

// Linux XP2 RVA 0x29aa450
void Manager::GetFalloutData(Instance* buffer, std::uint32_t size) const {
    if (!buffer) return;
    const auto count = std::min(size, static_cast<std::uint32_t>(plots.size()));
    for (std::uint32_t i = 0; i < count; ++i) buffer[i] = plots[i];
}

// Linux XP2 RVA 0x29aa4c0
void Manager::GetReactorData(std::vector<Simulation::World::Reactor>& data) const {
    data = reactors;
}

// XP2 pending 0x29aacc0
AutoVariableString Instance::toString() const {
    /* XP2 assembly
    0x29aacc0: push   r14
    0x29aacc2: push   rbx
    0x29aacc3: push   rax
    0x29aacc4: mov    r14,rsi
    0x29aacc7: mov    rbx,rdi
    0x29aacca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x29aaccf: mov    esi,0x20
    0x29aacd4: mov    rdi,rbx
    0x29aacd7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x29aacdc: mov    edx,DWORD PTR [r14]
    0x29aacdf: movzx  ecx,BYTE PTR [r14+0x4]
    0x29aace4: lea    rsi,[rip+0x5901b7]        # 2f3aea2 <typeinfo name for GameCore::Game::Fallout::Manager::TriggerNuclearAccident(GameCore::Game::PossibleEvent&, GameCore::Game::HistoricalEvent&)::$_0+0x272>
    0x29aaceb: xor    eax,eax
    0x29aaced: mov    rdi,rbx
    0x29aacf0: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x29aacf5: mov    rax,rbx
    0x29aacf8: add    rsp,0x8
    0x29aacfc: pop    rbx
    0x29aacfd: pop    r14
    0x29aacff: ret
    0x29aad00: mov    r14,rax
    0x29aad03: mov    rdi,rbx
    0x29aad06: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29aad0b: mov    rdi,r14
    0x29aad0e: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x29aacc0);
}

// Linux XP2 RVA 0x29a9cc0
void Manager::SendNotification(const GameCore::City::Instance * pkCity, const GameCore::PlotCoord & kLocation, GameCore::RandomEventTypes eEvent, int iTilesDamaged, int iPopLost, int iUnitsLost) {
    auto* game = Reporting::Notification::ActiveGame();
    if (!game || !game->visibility || !Context::Globals::GetDefinitions()) return;
    const auto* event = Definitions::GetRandomEventDefinitions().Find(unsigned(eEvent));
    if (!pkCity || !event) return;
    const int severity = event->GetSeverity();
    constexpr unsigned types[]{0x68aaa411, 0x1fad9487, 0x86a4c53d};
    if (unsigned(severity) >= std::size(types)) return;
    const auto key = "LOC_NOTIFICATION_NUCLEAR_ACCIDENT_SEV" + std::to_string(severity);
    const Simulation::SavedText message{key + "_MESSAGE", {}};
    const Simulation::SavedText summary{key + "_SUMMARY",
        {{Simulation::SavedText{pkCity->GetName(), {}}}, {iTilesDamaged}, {iPopLost}, {iUnitsLost}}};
    for (int player : game->GetAliveMajors()) {
        if (game->visibility->GetVisibility(player).IsRevealed(kLocation))
            Reporting::Notification::Send(PlayerTypes(player), {types[severity]}, kLocation, message, summary);
    }
}

// XP2 pending 0x29aa2c0
bool Manager::RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence) {
    /* XP2 assembly
    0x29aa2c0: push   rbp
    0x29aa2c1: push   r15
    0x29aa2c3: push   r14
    0x29aa2c5: push   r13
    0x29aa2c7: push   r12
    0x29aa2c9: push   rbx
    0x29aa2ca: sub    rsp,0x48
    0x29aa2ce: mov    rbx,rdi
    0x29aa2d1: test   esi,esi
    0x29aa2d3: jne    29aa42c
    0x29aa2d9: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x29aa2de: mov    QWORD PTR [rsp+0x8],rax
    0x29aa2e3: add    rbx,0xc0
    0x29aa2ea: mov    rdi,rbx
    0x29aa2ed: call   1ec8840 <eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator>::size() const@plt>
    0x29aa2f2: mov    DWORD PTR [rsp+0x14],eax
    0x29aa2f6: test   eax,eax
    0x29aa2f8: jle    29aa42c
    0x29aa2fe: xor    ebp,ebp
    0x29aa300: mov    QWORD PTR [rsp+0x18],rbx
    0x29aa305: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x29aa310: mov    rdi,rbx
    0x29aa313: mov    esi,ebp
    0x29aa315: call   1f18e80 <eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator>::operator[](unsigned int) const@plt>
    0x29aa31a: mov    r12d,DWORD PTR [rax]
    0x29aa31d: test   r12d,r12d
    0x29aa320: jle    29aa41f
    0x29aa326: mov    rdi,rbx
    0x29aa329: mov    esi,ebp
    0x29aa32b: call   1f18e80 <eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator>::operator[](unsigned int) const@plt>
    0x29aa330: movzx  r13d,BYTE PTR [rax+0x4]
    0x29aa335: lea    r15,[rsp+0x40]
    0x29aa33a: mov    rdi,r15
    0x29aa33d: mov    rsi,QWORD PTR [rsp+0x8]
    0x29aa342: mov    edx,ebp
    0x29aa344: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x29aa349: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x29aa34e: mov    rdi,rax
    0x29aa351: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x29aa356: lea    rbx,[rax+0x1158]
    0x29aa35d: lea    r14,[rsp+0x38]
    0x29aa362: mov    rdi,r14
    0x29aa365: mov    rsi,r15
    0x29aa368: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x29aa36d: mov    rdi,rbx
    0x29aa370: mov    rsi,r14
    0x29aa373: mov    edx,r12d
    0x29aa376: mov    ecx,r13d
    0x29aa379: call   1f60770 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::PlotCoord, int, int)@plt>
    0x29aa37e: mov    esi,0x8e5e1e95
    0x29aa383: lea    rdi,[rsp+0x30]
    0x29aa388: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x29aa38d: mov    rdi,QWORD PTR [rsp+0x30]
    0x29aa392: mov    rsi,r15
    0x29aa395: mov    edx,r12d
    0x29aa398: mov    ecx,r13d
    0x29aa39b: call   1fa9170 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&, int, int)@plt>
    0x29aa3a0: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x29aa3a5: mov    rdi,rax
    0x29aa3a8: call   1f4b3b0 <GameCore::Map::Instance::GetPlayerVisibility() const@plt>
    0x29aa3ad: mov    rbx,rax
    0x29aa3b0: call   1f6be70 <GameCore::Context::Globals::GetLocalObserver()@plt>
    0x29aa3b5: mov    rdi,rbx
    0x29aa3b8: mov    esi,eax
    0x29aa3ba: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x29aa3bf: mov    rbx,rax
    0x29aa3c2: lea    r14,[rsp+0x28]
    0x29aa3c7: mov    rdi,r14
    0x29aa3ca: mov    rsi,QWORD PTR [rsp+0x8]
    0x29aa3cf: mov    edx,ebp
    0x29aa3d1: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x29aa3d6: mov    rdi,rbx
    0x29aa3d9: mov    rsi,r14
    0x29aa3dc: call   1e1bc70 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(GameCore::PlotCoord const&) const@plt>
    0x29aa3e1: mov    ebx,eax
    0x29aa3e3: cmp    ebx,0x2
    0x29aa3e6: jne    29aa41a
    0x29aa3e8: mov    esi,0x8cbda9f3
    0x29aa3ed: lea    rdi,[rsp+0x20]
    0x29aa3f2: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x29aa3f7: lea    r14,[rsp+0x28]
    0x29aa3fc: mov    rdi,r14
    0x29aa3ff: mov    rsi,QWORD PTR [rsp+0x8]
    0x29aa404: mov    edx,ebp
    0x29aa406: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x29aa40b: mov    rdi,QWORD PTR [rsp+0x20]
    0x29aa410: mov    rsi,r14
    0x29aa413: mov    edx,ebx
    0x29aa415: call   1e09b60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&, int)@plt>
    0x29aa41a: mov    rbx,QWORD PTR [rsp+0x18]
    0x29aa41f: add    ebp,0x1
    0x29aa422: cmp    DWORD PTR [rsp+0x14],ebp
    0x29aa426: jne    29aa310
    0x29aa42c: mov    al,0x1
    0x29aa42e: add    rsp,0x48
    0x29aa432: pop    rbx
    0x29aa433: pop    r12
    0x29aa435: pop    r13
    0x29aa437: pop    r14
    0x29aa439: pop    r15
    0x29aa43b: pop    rbp
    0x29aa43c: ret
    */
    ::xp2::unimplemented(0x29aa2c0);
}

// XP2 pending 0x29aa440
bool Manager::InitializeVisualState(GameCore::Game::Component::VisualStateSequence eSequence) {
    /* XP2 assembly
    0x29aa440: mov    rax,QWORD PTR [rdi]
    0x29aa443: mov    rax,QWORD PTR [rax+0x38]
    0x29aa447: jmp    rax
    */
    ::xp2::unimplemented(0x29aa440);
}

// XP2 pending 0x29aa510
AutoVariableString Manager::toString() const {
    /* XP2 assembly
    0x29aa510: push   rbx
    0x29aa511: mov    rbx,rdi
    0x29aa514: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x29aa519: mov    rax,rbx
    0x29aa51c: pop    rbx
    0x29aa51d: ret
    */
    ::xp2::unimplemented(0x29aa510);
}

} // namespace GameCore::Game::Fallout
