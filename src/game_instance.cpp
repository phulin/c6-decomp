#include "c6/game_instance.hpp"

#include "c6/blocking.hpp"
#include "c6/game.hpp"
#include "c6/player_events.hpp"

#include <algorithm>
#include <utility>

namespace c6::initialization {

// Linux XP2 RVA 0x2d52050
MessageHandle::MessageHandle() : id(0), signal(nullptr) {}

// Linux XP2 RVA 0x2d52060
MessageHandle::MessageHandle(std::uint64_t key, SignalReceiver* receiver) : id(key), signal(receiver) {}

// Linux XP2 RVA 0x2d52070
MessageHandle::~MessageHandle() { Unsubscribe(); }

// Linux XP2 RVA 0x2d52080
bool MessageHandle::Unsubscribe() {
    return signal && signal->Unsubscribe(*this);
}

// Linux XP2 RVA 0x2d520a0
MessageHandle::MessageHandle(MessageHandle&& other) noexcept
    : id(std::exchange(other.id, 0)), signal(std::exchange(other.signal, nullptr)) {}

// Linux XP2 RVA 0x2d520c0
MessageHandle& MessageHandle::operator=(MessageHandle&& other) noexcept {
    // XP2 overwrites the previous pair without unsubscribing it.
    id = other.id;
    signal = other.signal;
    other.id = 0;
    other.signal = nullptr;
    return *this;
}

// Linux XP2 RVA 0x2d520e0
std::uint64_t MessageHandle::clear() {
    signal = nullptr;
    return std::exchange(id, 0);
}

// Linux XP2 RVA 0x2667740
MessageHandle MapInitializedSignal::Subscribe(Callback callback) {
    ++count;
    auto& link = links.emplace_back(std::make_shared<Callback>(std::move(callback)));
    return {reinterpret_cast<std::uintptr_t>(&link), this};
}

// Linux XP2 RVA 0x268e9d0
bool MapInitializedSignal::Unsubscribe(MessageHandle& handle) {
    const auto id = handle.clear();
    if (!id) return false;
    auto it = std::ranges::find_if(links, [id](const auto& link) {
        return reinterpret_cast<std::uintptr_t>(&link) == id;
    });
    if (it == links.end() || !it->callback) return false;
    --count;
    it->callback.reset();
    if (!dispatches) links.erase(it);
    return true;
}

// Linux XP2 RVA 0x2a492b0
void MapInitializedSignal::Dispatch(map::Instance* map) {
    // Read the next link after each call. A subscription appended during a
    // callback can still receive this dispatch. Removed callbacks stay skipped.
    ++dispatches;
    struct DispatchScope {
        MapInitializedSignal& owner;
        ~DispatchScope() {
            if (!--owner.dispatches)
                owner.links.remove_if([](const auto& link) { return !link.callback; });
        }
    } scope{*this};
    for (const auto& link : links)
        if (auto invoke = link.callback; invoke && *invoke) (*invoke)(map);
}

// Linux XP2 RVA 0x26614d0
void GameState::OnMapInitialized(map::Instance*) {}

namespace {
bool& RegisterGameFields(GameState& state) {
    auto& archive = state.archive;
    archive.variables.reserve(6);
    archive.Register("m_iCurrentTurn", &state.processor.turn);
    archive.Register("m_iMaxTurns", &state.game.max_turns);
    archive.Register("m_kSyncRandom", &state.gameplay);
    archive.Register("m_kKeyedParameters", &state.keyed_parameters);
    archive.Register("m_kProperties", &state.game.properties);
    archive.Register("m_gamePaused", &state.pause.paused);
    // This is the complete registration set for the lifetime of the game.
    return archive.variables[2].dirty;
}
} // namespace

GameState::GameState(components::Game& owner, Configuration& config, Random& map_random, Effects& host)
    : game{.config = config, .processor = processor, .gameplay = gameplay, .map_random = map_random,
           .effects = host, .capability_manager = &capabilities::Manager::Edit(&owner.EditParent()),
           .components = &owner, .signals = {}},
      archive(&owner, "Game::Instance", owner.EditParent().sync),
      gameplay_changed(RegisterGameFields(*this)) {}

GameState* OwnedState(Initializer& game) {
    auto* state = components::Game::IsInstanced(game) ? components::Game::Edit(game).state.get() : nullptr;
    return state && &state->game == &game ? state : nullptr;
}

Random& EditGameplay(Initializer& game) noexcept {
    auto* state = OwnedState(game);
    return SyncRandomVariable{game.gameplay, state ? &state->gameplay_changed : nullptr}.edit();
}

} // namespace c6::initialization

namespace c6::components {

Game::Game(Context& context, Resolve resolver) : parent(context), resolve(std::move(resolver)) {}

// Linux XP2 RVA 0x2660670
Game::Game(Context& context, Resolve resolver, initialization::Configuration& config,
           Random& map_random, initialization::Effects& host)
    : parent(context), resolve(std::move(resolver)),
      state(std::make_unique<initialization::GameState>(*this, config, map_random, host)) {
    state->processor.auto_player_game = true;
    initialization::EditGameplay(state->game).SetSynchronous(true);
    state->archive.SetID(NotificationTarget{-1, 4, 0}.GetBits());
}

// Linux XP2 RVA 0x2d76b70
XP2Game::XP2Game(Context& context, Resolve resolver, initialization::Configuration& config,
                 Random& map_random, initialization::Effects& host)
    : Game(context, std::move(resolver), config, map_random, host) {}

// Linux XP2 RVA 0x2660a70
Game::~Game() {
    analysis.reset();
    players.SetInstance(nullptr);
    base_player_manager.reset();
    map.reset();
    global_ai.reset();
    victory.reset();
    parameters.reset();
    summary.reset();
    if (state) {
        state->map_initialized.Unsubscribe();
        state->game.signals.reset();
        state->game.game_effects = nullptr;
        state->effects.reset();
    }
    while (!factories.empty()) factories.pop_back();
    if (state) {
        auto& archive = state->archive;
        archive.ReleaseLast(); // pause
        archive.ReleaseLast(); // properties
        state->game.properties.clear();
        archive.ReleaseLast(); // keyed parameters
        state->keyed_parameters.clear();
        archive.Close();
    }
}

} // namespace c6::components

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink
// XP2 pending 0x268eb20
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & cbf) {
    /* XP2 assembly
    0x268eb20: push   rbx
    0x268eb21: mov    rbx,rdi
    0x268eb24: lea    rdi,[rbx+0x10]
    0x268eb28: xorps  xmm0,xmm0
    0x268eb2b: movaps XMMWORD PTR [rbx],xmm0
    0x268eb2e: call   1e22b70 <std::__1::function<void (GameCore::Map::Instance*)>::function(std::__1::function<void (GameCore::Map::Instance*)> const&)@plt>
    0x268eb33: mov    DWORD PTR [rbx+0x40],0x1
    0x268eb3a: pop    rbx
    0x268eb3b: ret
    */
    throw "TODO: reconstruct 0x268eb20";
}
// XP2 pending 0x268ed70
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink() {
    /* XP2 assembly
    0x268ed70: add    rdi,0x10
    0x268ed74: jmp    1ea5240 <std::__1::function<void (GameCore::Map::Instance*)>::~function()@plt>
    */
    throw "TODO: reconstruct 0x268ed70";
}
// XP2 pending 0x268eb40
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref() {
    /* XP2 assembly
    0x268eb40: add    DWORD PTR [rdi+0x40],0x1
    0x268eb44: ret
    */
    throw "TODO: reconstruct 0x268eb40";
}
// XP2 pending 0x268ed00
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref() {
    /* XP2 assembly
    0x268ed00: push   rbx
    0x268ed01: mov    rbx,rdi
    0x268ed04: add    DWORD PTR [rbx+0x40],0xffffffff
    0x268ed08: je     268ed0c
    0x268ed0a: pop    rbx
    0x268ed0b: ret
    0x268ed0c: mov    rdi,rbx
    0x268ed0f: call   1f14c40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink()@plt>
    0x268ed14: mov    rdi,rbx
    0x268ed17: call   1e92010 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink()@plt>
    0x268ed1c: mov    rdi,rbx
    0x268ed1f: pop    rbx
    0x268ed20: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x268ed00";
}
// XP2 pending 0x268ed30
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink() {
    /* XP2 assembly
    0x268ed30: push   rbx
    0x268ed31: mov    rbx,rdi
    0x268ed34: lea    rdi,[rbx+0x10]
    0x268ed38: xor    esi,esi
    0x268ed3a: call   1e400b0 <std::__1::function<void (GameCore::Map::Instance*)>::operator=(decltype(nullptr))@plt>
    0x268ed3f: mov    rax,QWORD PTR [rbx]
    0x268ed42: test   rax,rax
    0x268ed45: je     268ed4f
    0x268ed47: mov    rcx,QWORD PTR [rbx+0x8]
    0x268ed4b: mov    QWORD PTR [rax+0x8],rcx
    0x268ed4f: mov    rax,QWORD PTR [rbx+0x8]
    0x268ed53: test   rax,rax
    0x268ed56: je     268ed5e
    0x268ed58: mov    rcx,QWORD PTR [rbx]
    0x268ed5b: mov    QWORD PTR [rax],rcx
    0x268ed5e: xorps  xmm0,xmm0
    0x268ed61: movaps XMMWORD PTR [rbx],xmm0
    0x268ed64: pop    rbx
    0x268ed65: ret
    */
    throw "TODO: reconstruct 0x268ed30";
}
// XP2 pending 0x2695e80
size_t GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback) {
    /* XP2 assembly
    0x2695e80: push   rbp
    0x2695e81: push   r15
    0x2695e83: push   r14
    0x2695e85: push   rbx
    0x2695e86: push   rax
    0x2695e87: mov    r15,rsi
    0x2695e8a: mov    rbx,rdi
    0x2695e8d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2695e92: mov    r14d,eax
    0x2695e95: lea    rdx,[rip+0x765d99]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2695e9c: mov    edi,0x50
    0x2695ea1: mov    ecx,0x75
    0x2695ea6: mov    r8d,0x33
    0x2695eac: xor    r9d,r9d
    0x2695eaf: mov    esi,r14d
    0x2695eb2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2695eb7: mov    rbp,rax
    0x2695eba: mov    rdi,rbp
    0x2695ebd: mov    rsi,r15
    0x2695ec0: call   1fa3290 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::SignalLink(std::__1::function<void (GameCore::Map::Instance*)> const&)@plt>
    0x2695ec5: mov    rax,QWORD PTR [rbx+0x8]
    0x2695ec9: mov    QWORD PTR [rbp+0x8],rax
    0x2695ecd: mov    QWORD PTR [rbp+0x0],rbx
    0x2695ed1: mov    rax,QWORD PTR [rbx+0x8]
    0x2695ed5: mov    QWORD PTR [rax],rbp
    0x2695ed8: mov    QWORD PTR [rbx+0x8],rbp
    0x2695edc: mov    rax,rbp
    0x2695edf: add    rsp,0x8
    0x2695ee3: pop    rbx
    0x2695ee4: pop    r14
    0x2695ee6: pop    r15
    0x2695ee8: pop    rbp
    0x2695ee9: ret
    0x2695eea: mov    rbx,rax
    0x2695eed: lea    rdx,[rip+0x765d41]        # 2dfbc35 <RecycledIDContainerVersion_Current+0x11>
    0x2695ef4: mov    ecx,0x75
    0x2695ef9: mov    r8d,0x33
    0x2695eff: xor    r9d,r9d
    0x2695f02: mov    rdi,rbp
    0x2695f05: mov    esi,r14d
    0x2695f08: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2695f0d: mov    rdi,rbx
    0x2695f10: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2695e80";
}
#endif // XP2 scaffold
