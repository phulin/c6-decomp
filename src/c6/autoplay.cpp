#include "c6/initialization/initialization.hpp"

#include <iterator>

namespace c6 {
using Id = std::int32_t;

namespace initialization {

// Linux XP2 RVA 0x28ebd80
void Slot::SetAsHuman() noexcept {
    status = 3;
}

// Linux XP2 RVA 0x28ebd90
void Slot::SetAsAI() noexcept {
    status = 1;
}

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

} // namespace initialization

// Linux XP2 RVA 0x2a0d490
void Processor::PostInitialize(bool loaded, const AutoplayEffects& hooks) {
    autoplay.OnPostGameInitialize(loaded, *this, hooks);
}

// Linux XP2 RVA 0x2824c20
void Autoplay::OnPostGameInitialize(bool, Processor& game, const AutoplayEffects& hooks) {
    CheckStateChange(game, hooks);
}

// Linux XP2 RVA 0x2824820
void Autoplay::SetTurns(Id value) noexcept {
    turns = value;
}

// Linux XP2 RVA 0x2824860
void Autoplay::SetReturnAsPlayer(Id id) noexcept {
    resume_as = id;
}

// Linux XP2 RVA 0x2824870
void Autoplay::SetObserveAsPlayer(Id id) noexcept {
    observe_as = id;
}

static bool valid(const Processor& game, Id id) {
    return id >= 0 && id < std::ssize(game.players) && game.players[id].valid;
}

static bool living(const Processor& game, Id id) {
    return valid(game, id) && game.players[id].alive;
}

// Linux XP2 RVA 0x2b5caa0
void Processor::PlayerTypeChanged(Id id) {
    if (valid(*this, id) && !players[id].human && players[id].IsTurnActive())
        SetNeedsUpdate(true);
}

// Linux XP2 RVA 0x2b52a60
void Processor::SetAsHuman(Id id, const AutoplayEffects& hooks) {
    if (!living(*this, id) || players[id].human) return;
    if (hooks.config) hooks.config->slots[id].SetAsHuman();
    slot_status[id] = 3;
    players[id].human = true;
    if (hooks.control_changed) hooks.control_changed(id);
}

// Linux XP2 RVA 0x2b52af0
void Processor::SetAsAI(Id id, const AutoplayEffects& hooks) {
    if (!living(*this, id) || !players[id].human) return;
    if (hooks.config) hooks.config->slots[id].SetAsAI();
    slot_status[id] = 1;
    players[id].human = false;
    if (hooks.control_changed) hooks.control_changed(id);
    PlayerTypeChanged(id);
}

// Linux XP2 RVA 0x2b52c30
bool Processor::SetLocalObserverTo(Id observer, const AutoplayEffects& hooks) {
    if (observer != local_observer) {
        const auto old = local_observer;
        local_observer = observer;
        if (hooks.swap_visibility) hooks.swap_visibility(old);
    }
    return true;
}

// Linux XP2 RVA 0x2b52c60
bool Processor::SetLocalPlayerToObserver(const AutoplayEffects& hooks) {
    if (local_player != -1) SetAsAI(local_player, hooks);
    return true;
}

// Linux XP2 RVA 0x2b52c80
bool Processor::SetLocalPlayerTo(Id id, const AutoplayEffects& hooks) {
    SetLocalPlayerAndObserver(id, local_observer, false, hooks);
    return true;
}

// Linux XP2 RVA 0x2b52ca0
bool Processor::SetLocalPlayerAndObserver(Id id, Id observer, bool control,
                                          const AutoplayEffects& hooks) {
    const bool changed = local_player != id;
    if (changed) {
        if (control) {
            if (local_player != -1) SetAsAI(local_player, hooks);
            if (id != -1) SetAsHuman(id, hooks);
        }
        local_player = id;
    }
    const Id next = id == -1 ? observer : id;
    if (changed || local_observer != next) {
        local_observer = next;
        if (!hooks.visibility_messages_disabled && hooks.local_changed)
            hooks.local_changed(local_player);
        if (hooks.restore_visibility) hooks.restore_visibility();
    }
    return true;
}

// Linux XP2 RVA 0x2824a30
void Autoplay::CheckStateChange(Processor& game, const AutoplayEffects& hooks) {
    if (!pending_change) return;
    pending_change = false;
    if (pending_state == active) return;

    if (pending_state) {
        if (game.local_player != -1) {
            game.SetAsAI(game.local_player, hooks);
        } else {
            for (auto id : game.LivingPlayers()) {
                if (game.players.at(id).human) game.SetAsAI(id, hooks);
            }
        }
        game.SetLocalPlayerAndObserver(-1, observe_as, true, hooks);
    } else if (living(game, resume_as)) {
        game.SetAsHuman(resume_as, hooks);
        game.SetLocalPlayerTo(resume_as, hooks);
    } else if (game.local_observer == -1) {
        game.SetLocalObserverTo(observe_as == -1 ? 1000 : observe_as, hooks);
    }
    if (hooks.script) hooks.script(pending_state);
    // The script can change the request. XP2 reads the pending flag again.
    active = pending_state;
    if (active && turns == 0) {
        pending_change = true;
        pending_state = false;
    }
}

// Linux XP2 RVA 0x28249b0
void Autoplay::Update(Processor& game, const AutoplayEffects& hooks) {
    if (end_turn_signaled || (valid(game, game.local_player)
            ? game.players[game.local_player].IsTurnActive() : pending_change && pending_state))
        CheckStateChange(game, hooks);
    end_turn_signaled = false;
}

} // namespace c6
