#pragma once

#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include <algorithm>

namespace Simulation {

// XP2 subscribes to player signals at startup. The priority loop uses
// cached slots after InitializePostLoad. Both routes share the receiver's
// lifetime, including a reload at the same address.
template<class Receiver> struct UnitAiTurns final : GameCore::Message::ISignal {
    using Manager = GameCore::AI::Control::Manager;
    using Priority = GameCore::AI::Control::ControlPriority;
    using Player = GameCore::Player::Instance;
    using Handle = GameCore::Message::Handle;

    struct Slot {
        std::weak_ptr<Receiver> receiver;
        std::weak_ptr<Manager> control;
        std::weak_ptr<Initialization::PlayerStorage> storage;
        Player* player;
        Receiver* Player::*binding;

        std::shared_ptr<Receiver> active() const {
            auto ai = receiver.lock();
            auto manager = control.lock();
            auto players = storage.lock();
            if (!ai || !manager || !players || !players->view || !player->player_signals ||
                player->ai_control != manager.get() ||
                (binding && player->*binding != ai.get()) || (manager->owner && manager->owner != player)) return {};
            return ai;
        }
    };
    struct Activate : Slot {
        void operator()(int priority, bool first, GameCore::Random&) const {
            if (auto ai = this->active()) ai->DoTurnActivate(Priority{priority}, first);
        }
    };
    struct Poll : Slot {
        bool operator()(int priority) const {
            auto ai = this->active();
            return !ai || ai->DoTurn(Priority{priority});
        }
    };
    struct Finish : Slot {
        void operator()(int priority) const {
            if (auto ai = this->active(); ai && priority >= 0) ai->DoTurnEnd(Priority{priority});
        }
    };

    std::shared_ptr<Receiver> receiver;
    Slot slot;
    std::function<void()> disconnectActivate, disconnectEnd, disconnectDeactivate;
    enum Signal : std::size_t { activation = 1, poll, finish, deactivate };

    // Standalone hosts supply the components that native player construction owns.
    static bool canBind(Player& player, Receiver* ai, Receiver* Player::*binding) {
        auto* control = player.ai_control;
        return player.game && player.player_signals && control && (!control->owner || control->owner == &player) &&
               (!(player.*binding) || player.*binding == ai);
    }

    UnitAiTurns(Player& player, Receiver& ai, Receiver* Player::*binding)
        : receiver(std::make_shared<int>(), &ai),
          slot{receiver, std::shared_ptr<Manager>(player.ai_control->signal_lifetime, player.ai_control),
               player.game->player_view.storage, &player, binding} {}

    Handle activate() {
        disconnectActivate = slot.player->GetSignals().turn_activate.Subscribe([entry = slot](int priority, bool first) {
            if (auto ai = entry.active()) ai->DoTurnActivate(Priority{priority}, first);
        });
        return {activation, this};
    }
    Handle update() {
        slot.player->GetSignals().do_turn.emplace_back(Poll{slot});
        slot.player->GetAiControlManager().update.emplace_back(Poll{slot});
        return {poll, this};
    }
    Handle end() {
        disconnectEnd = slot.player->GetSignals().turn_end.Subscribe(Finish{slot});
        slot.player->GetAiControlManager().finish.emplace_back(Finish{slot});
        return {finish, this};
    }
    Handle onDeactivate(void (Receiver::*method)(Priority)) {
        disconnectDeactivate = slot.player->GetSignals().turn_deactivate.Subscribe([entry = slot, method](int priority) {
            if (auto ai = entry.active()) ((*ai).*method)(Priority{priority});
        });
        return {deactivate, this};
    }

    Player* player() const {
        auto players = slot.storage.lock();
        return players && players->view ? slot.player : nullptr;
    }
    bool Unsubscribe(Handle& handle) override {
        // A reload can subscribe the same AI before releasing the old handles.
        // Compare ownership, since both aliasing pointers target that AI.
        auto mine = [this](const Slot* entry) {
            return entry && !entry->receiver.owner_before(receiver) && !receiver.owner_before(entry->receiver);
        };
        auto manager = slot.control.lock();
        switch (handle.clear()) {
        case activation:
            disconnectActivate();
            if (manager) std::erase_if(manager->listeners, [&](const auto& entry) {
                const auto* fn = std::get_if<Manager::Listener>(&entry);
                return fn && mine(fn->template target<Activate>());
            });
            break;
        case poll: {
            auto match = [&](const auto& fn) { return mine(fn.template target<Poll>()); };
            if (auto* p = player(); p && p->player_signals) std::erase_if(p->GetSignals().do_turn, match);
            if (manager) std::erase_if(manager->update, match);
            break;
        }
        case finish:
            disconnectEnd();
            if (manager) std::erase_if(manager->finish, [&](const auto& fn) { return mine(fn.template target<Finish>()); });
            break;
        case deactivate: disconnectDeactivate(); break;
        default: return false;
        }
        return true;
    }
};

} // namespace Simulation
