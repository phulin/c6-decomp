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

// XP2 pending 0x29a9cc0
void Manager::SendNotification(const GameCore::City::Instance * pkCity, const GameCore::PlotCoord & kLocation, GameCore::RandomEventTypes eEvent, int iTilesDamaged, int iPopLost, int iUnitsLost) {
    /* XP2 assembly
    0x29a9cc0: push   rbp
    0x29a9cc1: push   r15
    0x29a9cc3: push   r14
    0x29a9cc5: push   r13
    0x29a9cc7: push   r12
    0x29a9cc9: push   rbx
    0x29a9cca: sub    rsp,0x1b8
    0x29a9cd1: mov    r12d,r9d
    0x29a9cd4: mov    ebp,r8d
    0x29a9cd7: mov    ebx,ecx
    0x29a9cd9: mov    r15,rdx
    0x29a9cdc: mov    r14,rsi
    0x29a9cdf: call   1ea8500 <GameCore::Game::RandomEvents::Get()@plt>
    0x29a9ce4: call   1f9baa0 <GameCore::Definitions::GetRandomEventDefinitions()@plt>
    0x29a9ce9: mov    rdi,rax
    0x29a9cec: mov    esi,ebx
    0x29a9cee: call   1e46530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::Find(unsigned int) const@plt>
    0x29a9cf3: mov    r13,rax
    0x29a9cf6: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29a9cfb: mov    rdi,rax
    0x29a9cfe: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x29a9d03: mov    ebx,eax
    0x29a9d05: test   r14,r14
    0x29a9d08: je     29aa223
    0x29a9d0e: test   r13,r13
    0x29a9d11: je     29aa223
    0x29a9d17: lea    rdi,[rsp+0x138]
    0x29a9d1f: call   1eeb740 <Localization::String::String()@plt>
    0x29a9d24: lea    rdi,[rsp+0xb8]
    0x29a9d2c: call   1eeb740 <Localization::String::String()@plt>
    0x29a9d31: mov    rdi,r13
    0x29a9d34: call   1e98870 <GameCore::Definition::RandomEvent::GetSeverity() const@plt>
    0x29a9d39: test   eax,eax
    0x29a9d3b: mov    QWORD PTR [rsp+0x18],rbp
    0x29a9d40: mov    QWORD PTR [rsp+0x10],r12
    0x29a9d45: mov    DWORD PTR [rsp+0xc],ebx
    0x29a9d49: je     29a9eac
    0x29a9d4f: mov    rdi,r13
    0x29a9d52: call   1e98870 <GameCore::Definition::RandomEvent::GetSeverity() const@plt>
    0x29a9d57: cmp    eax,0x1
    0x29a9d5a: jne    29a9ffc
    0x29a9d60: lea    rsi,[rip+0x59100e]        # 2f3ad75 <typeinfo name for GameCore::Game::Fallout::Manager::TriggerNuclearAccident(GameCore::Game::PossibleEvent&, GameCore::Game::HistoricalEvent&)::$_0+0x145>
    0x29a9d67: lea    rdi,[rsp+0x20]
    0x29a9d6c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29a9d71: lea    rdi,[rsp+0x138]
    0x29a9d79: lea    rsi,[rsp+0x20]
    0x29a9d7e: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29a9d83: lea    rdi,[rsp+0x20]
    0x29a9d88: call   1e2f960 <Localization::String::~String()@plt>
    0x29a9d8d: lea    rsi,[rip+0x591010]        # 2f3ada4 <typeinfo name for GameCore::Game::Fallout::Manager::TriggerNuclearAccident(GameCore::Game::PossibleEvent&, GameCore::Game::HistoricalEvent&)::$_0+0x174>
    0x29a9d94: lea    rdi,[rsp+0x20]
    0x29a9d99: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29a9d9e: lea    rdi,[rsp+0xb8]
    0x29a9da6: lea    rsi,[rsp+0x20]
    0x29a9dab: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29a9db0: lea    rdi,[rsp+0x20]
    0x29a9db5: call   1e2f960 <Localization::String::~String()@plt>
    0x29a9dba: mov    rax,QWORD PTR [r14]
    0x29a9dbd: mov    rdi,r14
    0x29a9dc0: call   QWORD PTR [rax+0x30]
    0x29a9dc3: lea    rdi,[rsp+0xb8]
    0x29a9dcb: mov    rsi,rax
    0x29a9dce: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29a9dd3: lea    rdi,[rsp+0xb8]
    0x29a9ddb: mov    esi,ebp
    0x29a9ddd: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x29a9de2: lea    rdi,[rsp+0xb8]
    0x29a9dea: mov    esi,r12d
    0x29a9ded: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x29a9df2: lea    rdi,[rsp+0xb8]
    0x29a9dfa: mov    esi,DWORD PTR [rsp+0x1f0]
    0x29a9e01: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x29a9e06: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x29a9e0b: mov    rdi,rax
    0x29a9e0e: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x29a9e13: mov    rbx,rax
    0x29a9e16: mov    rdi,rbx
    0x29a9e19: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x29a9e1e: mov    rbp,rax
    0x29a9e21: mov    rdi,rbx
    0x29a9e24: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x29a9e29: mov    rbx,rax
    0x29a9e2c: cmp    rbp,rbx
    0x29a9e2f: je     29aa155
    0x29a9e35: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x29a9e40: mov    rdi,QWORD PTR [rbp+0x0]
    0x29a9e44: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x29a9e49: mov    rdi,rax
    0x29a9e4c: mov    rsi,r15
    0x29a9e4f: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x29a9e54: test   al,al
    0x29a9e56: je     29a9e9e
    0x29a9e58: mov    rdi,QWORD PTR [rbp+0x0]
    0x29a9e5c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29a9e61: mov    r12d,eax
    0x29a9e64: mov    esi,0x1fad9487
    0x29a9e69: lea    rdi,[rsp+0xa8]
    0x29a9e71: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x29a9e76: mov    rdx,QWORD PTR [rsp+0xa8]
    0x29a9e7e: lea    rdi,[rsp+0x20]
    0x29a9e83: mov    esi,r12d
    0x29a9e86: mov    rcx,r15
    0x29a9e89: lea    r8,[rsp+0x138]
    0x29a9e91: lea    r9,[rsp+0xb8]
    0x29a9e99: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x29a9e9e: add    rbp,0x8
    0x29a9ea2: cmp    rbx,rbp
    0x29a9ea5: jne    29a9e40
    0x29a9ea7: jmp    29aa155
    0x29a9eac: lea    rsi,[rip+0x590e64]        # 2f3ad17 <typeinfo name for GameCore::Game::Fallout::Manager::TriggerNuclearAccident(GameCore::Game::PossibleEvent&, GameCore::Game::HistoricalEvent&)::$_0+0xe7>
    0x29a9eb3: lea    rdi,[rsp+0x20]
    0x29a9eb8: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29a9ebd: lea    rdi,[rsp+0x138]
    0x29a9ec5: lea    rsi,[rsp+0x20]
    0x29a9eca: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29a9ecf: lea    rdi,[rsp+0x20]
    0x29a9ed4: call   1e2f960 <Localization::String::~String()@plt>
    0x29a9ed9: lea    rsi,[rip+0x590e66]        # 2f3ad46 <typeinfo name for GameCore::Game::Fallout::Manager::TriggerNuclearAccident(GameCore::Game::PossibleEvent&, GameCore::Game::HistoricalEvent&)::$_0+0x116>
    0x29a9ee0: lea    rdi,[rsp+0x20]
    0x29a9ee5: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29a9eea: lea    rdi,[rsp+0xb8]
    0x29a9ef2: lea    rsi,[rsp+0x20]
    0x29a9ef7: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29a9efc: lea    rdi,[rsp+0x20]
    0x29a9f01: call   1e2f960 <Localization::String::~String()@plt>
    0x29a9f06: mov    rax,QWORD PTR [r14]
    0x29a9f09: mov    rdi,r14
    0x29a9f0c: call   QWORD PTR [rax+0x30]
    0x29a9f0f: lea    rdi,[rsp+0xb8]
    0x29a9f17: mov    rsi,rax
    0x29a9f1a: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29a9f1f: lea    rdi,[rsp+0xb8]
    0x29a9f27: mov    esi,ebp
    0x29a9f29: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x29a9f2e: lea    rdi,[rsp+0xb8]
    0x29a9f36: mov    esi,r12d
    0x29a9f39: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x29a9f3e: lea    rdi,[rsp+0xb8]
    0x29a9f46: mov    esi,DWORD PTR [rsp+0x1f0]
    0x29a9f4d: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x29a9f52: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x29a9f57: mov    rdi,rax
    0x29a9f5a: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x29a9f5f: mov    rbx,rax
    0x29a9f62: mov    rdi,rbx
    0x29a9f65: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x29a9f6a: mov    rbp,rax
    0x29a9f6d: mov    rdi,rbx
    0x29a9f70: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x29a9f75: mov    rbx,rax
    0x29a9f78: cmp    rbp,rbx
    0x29a9f7b: je     29aa155
    0x29a9f81: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x29a9f90: mov    rdi,QWORD PTR [rbp+0x0]
    0x29a9f94: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x29a9f99: mov    rdi,rax
    0x29a9f9c: mov    rsi,r15
    0x29a9f9f: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x29a9fa4: test   al,al
    0x29a9fa6: je     29a9fee
    0x29a9fa8: mov    rdi,QWORD PTR [rbp+0x0]
    0x29a9fac: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29a9fb1: mov    r12d,eax
    0x29a9fb4: mov    esi,0x68aaa411
    0x29a9fb9: lea    rdi,[rsp+0xb0]
    0x29a9fc1: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x29a9fc6: mov    rdx,QWORD PTR [rsp+0xb0]
    0x29a9fce: lea    rdi,[rsp+0x20]
    0x29a9fd3: mov    esi,r12d
    0x29a9fd6: mov    rcx,r15
    0x29a9fd9: lea    r8,[rsp+0x138]
    0x29a9fe1: lea    r9,[rsp+0xb8]
    0x29a9fe9: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x29a9fee: add    rbp,0x8
    0x29a9ff2: cmp    rbx,rbp
    0x29a9ff5: jne    29a9f90
    0x29a9ff7: jmp    29aa155
    0x29a9ffc: mov    rdi,r13
    0x29a9fff: call   1e98870 <GameCore::Definition::RandomEvent::GetSeverity() const@plt>
    0x29aa004: cmp    eax,0x2
    0x29aa007: jne    29aa155
    0x29aa00d: lea    rsi,[rip+0x590dbf]        # 2f3add3 <typeinfo name for GameCore::Game::Fallout::Manager::TriggerNuclearAccident(GameCore::Game::PossibleEvent&, GameCore::Game::HistoricalEvent&)::$_0+0x1a3>
    0x29aa014: lea    rdi,[rsp+0x20]
    0x29aa019: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29aa01e: lea    rdi,[rsp+0x138]
    0x29aa026: lea    rsi,[rsp+0x20]
    0x29aa02b: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29aa030: mov    rbx,QWORD PTR [rsp+0x18]
    0x29aa035: mov    rbp,QWORD PTR [rsp+0x10]
    0x29aa03a: lea    rdi,[rsp+0x20]
    0x29aa03f: call   1e2f960 <Localization::String::~String()@plt>
    0x29aa044: lea    rsi,[rip+0x590db7]        # 2f3ae02 <typeinfo name for GameCore::Game::Fallout::Manager::TriggerNuclearAccident(GameCore::Game::PossibleEvent&, GameCore::Game::HistoricalEvent&)::$_0+0x1d2>
    0x29aa04b: lea    rdi,[rsp+0x20]
    0x29aa050: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29aa055: lea    rdi,[rsp+0xb8]
    0x29aa05d: lea    rsi,[rsp+0x20]
    0x29aa062: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29aa067: lea    rdi,[rsp+0x20]
    0x29aa06c: call   1e2f960 <Localization::String::~String()@plt>
    0x29aa071: mov    rax,QWORD PTR [r14]
    0x29aa074: mov    rdi,r14
    0x29aa077: call   QWORD PTR [rax+0x30]
    0x29aa07a: lea    rdi,[rsp+0xb8]
    0x29aa082: mov    rsi,rax
    0x29aa085: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29aa08a: lea    rdi,[rsp+0xb8]
    0x29aa092: mov    esi,ebx
    0x29aa094: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x29aa099: lea    rdi,[rsp+0xb8]
    0x29aa0a1: mov    esi,ebp
    0x29aa0a3: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x29aa0a8: lea    rdi,[rsp+0xb8]
    0x29aa0b0: mov    esi,DWORD PTR [rsp+0x1f0]
    0x29aa0b7: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x29aa0bc: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x29aa0c1: mov    rdi,rax
    0x29aa0c4: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x29aa0c9: mov    rbx,rax
    0x29aa0cc: mov    rdi,rbx
    0x29aa0cf: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x29aa0d4: mov    rbp,rax
    0x29aa0d7: mov    rdi,rbx
    0x29aa0da: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x29aa0df: mov    r12,rax
    0x29aa0e2: cmp    rbp,r12
    0x29aa0e5: je     29aa155
    0x29aa0e7: nop    WORD PTR [rax+rax*1+0x0]
    0x29aa0f0: mov    rdi,QWORD PTR [rbp+0x0]
    0x29aa0f4: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x29aa0f9: mov    rdi,rax
    0x29aa0fc: mov    rsi,r15
    0x29aa0ff: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x29aa104: test   al,al
    0x29aa106: je     29aa14c
    0x29aa108: mov    rdi,QWORD PTR [rbp+0x0]
    0x29aa10c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29aa111: mov    ebx,eax
    0x29aa113: mov    esi,0x86a4c53d
    0x29aa118: lea    rdi,[rsp+0xa0]
    0x29aa120: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x29aa125: mov    rdx,QWORD PTR [rsp+0xa0]
    0x29aa12d: lea    rdi,[rsp+0x20]
    0x29aa132: mov    esi,ebx
    0x29aa134: mov    rcx,r15
    0x29aa137: lea    r8,[rsp+0x138]
    0x29aa13f: lea    r9,[rsp+0xb8]
    0x29aa147: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x29aa14c: add    rbp,0x8
    0x29aa150: cmp    r12,rbp
    0x29aa153: jne    29aa0f0
    0x29aa155: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x29aa15a: mov    rcx,QWORD PTR [rax]
    0x29aa15d: mov    esi,0x139cb572
    0x29aa162: mov    rdi,rax
    0x29aa165: call   QWORD PTR [rcx+0x48]
    0x29aa168: mov    r12,rax
    0x29aa16b: test   r12,r12
    0x29aa16e: je     29aa209
    0x29aa174: lea    rdi,[rsp+0x20]
    0x29aa179: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x29aa17e: lea    rdi,[rsp+0x20]
    0x29aa183: mov    esi,0x80
    0x29aa188: call   1f07db0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Reserve(unsigned long)@plt>
    0x29aa18d: mov    rdi,r13
    0x29aa190: call   1e98870 <GameCore::Definition::RandomEvent::GetSeverity() const@plt>
    0x29aa195: mov    r13d,eax
    0x29aa198: mov    rax,QWORD PTR [r14]
    0x29aa19b: mov    rdi,r14
    0x29aa19e: call   QWORD PTR [rax+0x30]
    0x29aa1a1: mov    rbp,rax
    0x29aa1a4: mov    r9d,DWORD PTR [r15]
    0x29aa1a7: mov    ebx,DWORD PTR [r15+0x4]
    0x29aa1ab: lea    rsi,[rip+0x590c7f]        # 2f3ae31 <typeinfo name for GameCore::Game::Fallout::Manager::TriggerNuclearAccident(GameCore::Game::PossibleEvent&, GameCore::Game::HistoricalEvent&)::$_0+0x201>
    0x29aa1b2: lea    rdi,[rsp+0x20]
    0x29aa1b7: mov    eax,0x0
    0x29aa1bc: mov    edx,DWORD PTR [rsp+0xc]
    0x29aa1c0: mov    ecx,r13d
    0x29aa1c3: mov    r8,rbp
    0x29aa1c6: mov    ebp,DWORD PTR [rsp+0x1f0]
    0x29aa1cd: push   rbp
    0x29aa1ce: push   QWORD PTR [rsp+0x18]
    0x29aa1d2: push   QWORD PTR [rsp+0x28]
    0x29aa1d6: push   rbx
    0x29aa1d7: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x29aa1dc: add    rsp,0x20
    0x29aa1e0: mov    rax,QWORD PTR [r12]
    0x29aa1e4: mov    rbx,QWORD PTR [rax+0x10]
    0x29aa1e8: lea    rdi,[rsp+0x20]
    0x29aa1ed: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29aa1f2: mov    rcx,rax
    0x29aa1f5: xor    eax,eax
    0x29aa1f7: mov    rdi,r12
    0x29aa1fa: mov    rsi,rcx
    0x29aa1fd: call   rbx
    0x29aa1ff: lea    rdi,[rsp+0x20]
    0x29aa204: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29aa209: lea    rdi,[rsp+0xb8]
    0x29aa211: call   1e2f960 <Localization::String::~String()@plt>
    0x29aa216: lea    rdi,[rsp+0x138]
    0x29aa21e: call   1e2f960 <Localization::String::~String()@plt>
    0x29aa223: add    rsp,0x1b8
    0x29aa22a: pop    rbx
    0x29aa22b: pop    r12
    0x29aa22d: pop    r13
    0x29aa22f: pop    r14
    0x29aa231: pop    r15
    0x29aa233: pop    rbp
    0x29aa234: ret
    0x29aa235: jmp    29aa28d
    0x29aa237: mov    rbx,rax
    0x29aa23a: jmp    29aa263
    0x29aa23c: jmp    29aa28d
    0x29aa23e: mov    rbx,rax
    0x29aa241: jmp    29aa263
    0x29aa243: jmp    29aa28d
    0x29aa245: jmp    29aa28d
    0x29aa247: mov    rbx,rax
    0x29aa24a: jmp    29aa263
    0x29aa24c: jmp    29aa28d
    0x29aa24e: mov    rbx,rax
    0x29aa251: jmp    29aa263
    0x29aa253: jmp    29aa28d
    0x29aa255: jmp    29aa28d
    0x29aa257: jmp    29aa28d
    0x29aa259: mov    rbx,rax
    0x29aa25c: jmp    29aa263
    0x29aa25e: jmp    29aa28d
    0x29aa260: mov    rbx,rax
    0x29aa263: lea    rdi,[rsp+0x20]
    0x29aa268: call   1e2f960 <Localization::String::~String()@plt>
    0x29aa26d: jmp    29aa290
    0x29aa26f: jmp    29aa28d
    0x29aa271: jmp    29aa28d
    0x29aa273: mov    rbx,rax
    0x29aa276: jmp    29aa29d
    0x29aa278: mov    rbx,rax
    0x29aa27b: lea    rdi,[rsp+0x20]
    0x29aa280: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29aa285: jmp    29aa290
    0x29aa287: jmp    29aa28d
    0x29aa289: jmp    29aa28d
    0x29aa28b: jmp    29aa28d
    0x29aa28d: mov    rbx,rax
    0x29aa290: lea    rdi,[rsp+0xb8]
    0x29aa298: call   1e2f960 <Localization::String::~String()@plt>
    0x29aa29d: lea    rdi,[rsp+0x138]
    0x29aa2a5: call   1e2f960 <Localization::String::~String()@plt>
    0x29aa2aa: mov    rdi,rbx
    0x29aa2ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x29a9cc0);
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
