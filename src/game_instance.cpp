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
    throw "TODO: reconstruct 0x268eb20";
}
// XP2 pending 0x268ed70
GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::~SignalLink() {
    throw "TODO: reconstruct 0x268ed70";
}
// XP2 pending 0x268eb40
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Inc_Ref() {
    throw "TODO: reconstruct 0x268eb40";
}
// XP2 pending 0x268ed00
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Dec_Ref() {
    throw "TODO: reconstruct 0x268ed00";
}
// XP2 pending 0x268ed30
void GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::Unlink() {
    throw "TODO: reconstruct 0x268ed30";
}
// XP2 pending 0x2695e80
size_t GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::SignalLink::AddBefore(const GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >::CallbackFunction & callback) {
    throw "TODO: reconstruct 0x2695e80";
}
#endif // XP2 scaffold
