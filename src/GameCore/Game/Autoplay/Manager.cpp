#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"

#include <iterator>

namespace Simulation {
using Id = std::int32_t;

}

namespace GameCore::Configuration::Player {

// Linux XP2 RVA 0x28ebd80
void Instance::SetAsHuman() noexcept {
    status = 3;
}

// Linux XP2 RVA 0x28ebd90
void Instance::SetAsAI() noexcept {
    status = 1;
}

} // namespace GameCore::Configuration::Player

namespace Simulation {

namespace Initialization {

// Linux XP2 RVA 0x2c7d0c0
void Initializer::PostInitialize(bool loaded, const AutoplayEffects& hooks) {
    ContextPostInitialize(loaded, hooks);
}

// Linux XP2 RVA 0x290cd80
void Initializer::ContextPostInitialize(bool loaded, const AutoplayEffects& hooks) {
    if (game_attached) GamePostInitialize(loaded, hooks);
}

// Linux XP2 RVA 0x2661e30
void Initializer::GamePostInitialize(bool loaded, AutoplayEffects hooks) {
    hooks.config = &config;
    processor.PostInitialize(loaded, hooks);
}

} // namespace Initialization

}

namespace GameCore::Phase {

// Linux XP2 RVA 0x2a0d490
void Processor::PostInitialize(bool loaded, const Simulation::AutoplayEffects& hooks) {
    autoplay.OnPostGameInitialize(loaded, *this, hooks);
}

} // namespace GameCore::Phase

namespace GameCore::Game::Autoplay {

// Linux XP2 RVA 0x2824c20
void Manager::OnPostGameInitialize(bool, GameCore::Phase::Processor& game, const Simulation::AutoplayEffects& hooks) {
    CheckStateChange(game, hooks);
}

// Linux XP2 RVA 0x2824820
void Manager::SetTurns(Simulation::Id value) noexcept {
    turns = value;
}

// Linux XP2 RVA 0x2824860
void Manager::SetReturnAsPlayer(Simulation::Id id) noexcept {
    resume_as = id;
}

// Linux XP2 RVA 0x2824870
void Manager::SetObserveAsPlayer(Simulation::Id id) noexcept {
    observe_as = id;
}

} // namespace GameCore::Game::Autoplay

namespace Simulation {

static bool valid(const GameCore::Phase::Processor& game, Id id) {
    return id >= 0 && id < std::ssize(game.players) && game.players[id].valid;
}

static bool living(const GameCore::Phase::Processor& game, Id id) {
    return valid(game, id) && game.players[id].alive;
}

}

namespace GameCore::Phase {

// Linux XP2 RVA 0x2b5caa0
void Processor::PlayerTypeChanged(Simulation::Id id) {
    if (Simulation::valid(*this, id) && !players[id].human && players[id].IsTurnActive())
        SetNeedsUpdate(true);
}

// Linux XP2 RVA 0x2b52a60
void Processor::SetAsHuman(Simulation::Id id, const Simulation::AutoplayEffects& hooks) {
    if (!Simulation::living(*this, id) || players[id].human) return;
    if (hooks.config) hooks.config->slots[id].SetAsHuman();
    slot_status[id] = 3;
    players[id].human = true;
    if (hooks.control_changed) hooks.control_changed(id);
}

// Linux XP2 RVA 0x2b52af0
void Processor::SetAsAI(Simulation::Id id, const Simulation::AutoplayEffects& hooks) {
    if (!Simulation::living(*this, id) || !players[id].human) return;
    if (hooks.config) hooks.config->slots[id].SetAsAI();
    slot_status[id] = 1;
    players[id].human = false;
    if (hooks.control_changed) hooks.control_changed(id);
    PlayerTypeChanged(id);
}

// Linux XP2 RVA 0x2b52c30
bool Processor::SetLocalObserverTo(Simulation::Id observer, const Simulation::AutoplayEffects& hooks) {
    if (observer != local_observer) {
        const auto old = local_observer;
        local_observer = observer;
        if (hooks.swap_visibility) hooks.swap_visibility(old);
    }
    return true;
}

// Linux XP2 RVA 0x2b52c60
bool Processor::SetLocalPlayerToObserver(const Simulation::AutoplayEffects& hooks) {
    if (local_player != -1) SetAsAI(local_player, hooks);
    return true;
}

// Linux XP2 RVA 0x2b52c80
bool Processor::SetLocalPlayerTo(Simulation::Id id, const Simulation::AutoplayEffects& hooks) {
    SetLocalPlayerAndObserver(id, local_observer, false, hooks);
    return true;
}

// Linux XP2 RVA 0x2b52ca0
bool Processor::SetLocalPlayerAndObserver(Simulation::Id id, Simulation::Id observer, bool control,
                                          const Simulation::AutoplayEffects& hooks) {
    const bool changed = local_player != id;
    if (changed) {
        if (control) {
            if (local_player != -1) SetAsAI(local_player, hooks);
            if (id != -1) SetAsHuman(id, hooks);
        }
        local_player = id;
    }
    const Simulation::Id next = id == -1 ? observer : id;
    if (changed || local_observer != next) {
        local_observer = next;
        if (!hooks.visibility_messages_disabled && hooks.local_changed)
            hooks.local_changed(local_player);
        if (hooks.restore_visibility) hooks.restore_visibility();
    }
    return true;
}

} // namespace GameCore::Phase

namespace GameCore::Game::Autoplay {

// Linux XP2 RVA 0x2824a30
void Manager::CheckStateChange(GameCore::Phase::Processor& game, const Simulation::AutoplayEffects& hooks) {
    if (!pending_change) return;
    pending_change = false;
    if (pending_state == active) return;

    const bool starting = pending_state;
    if (starting) {
        if (game.local_player != -1) {
            game.SetAsAI(game.local_player, hooks);
        } else {
            for (auto id : game.LivingPlayers()) {
                if (game.players.at(id).human) game.SetAsAI(id, hooks);
            }
        }
        game.SetLocalPlayerAndObserver(-1, observe_as, true, hooks);
    } else if (Simulation::living(game, resume_as)) {
        game.SetAsHuman(resume_as, hooks);
        game.SetLocalPlayerTo(resume_as, hooks);
    } else if (game.local_observer == -1) {
        game.SetLocalObserverTo(observe_as == -1 ? 1000 : observe_as, hooks);
    }
    if (auto* scripts = Context::Globals::GetScriptSystem(); scripts && Context::Globals::GetEngineUtility()) {
        Lua::Utility::SendLuaEvent(scripts, Interfaces::IScriptSystem1::EventTarget::UI,
                                   starting ? "AutoPlayStart" : "AutoPlayEnd", nullptr);
    } else if (hooks.script) {
        hooks.script(pending_state);
    }
    // The script can change the request. XP2 reads the pending flag again.
    active = pending_state;
    if (active && turns == 0) {
        pending_change = true;
        pending_state = false;
    }
}

// Linux XP2 RVA 0x28249b0
void Manager::Update(GameCore::Phase::Processor& game, const Simulation::AutoplayEffects& hooks) {
    if (end_turn_signaled || (Simulation::valid(game, game.local_player)
            ? game.players[game.local_player].IsTurnActive() : pending_change && pending_state))
        CheckStateChange(game, hooks);
    end_turn_signaled = false;
}

} // namespace GameCore::Game::Autoplay
