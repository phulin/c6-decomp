#pragma once

#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Message/ISignal.hpp"
#include <algorithm>

namespace Simulation {

// The simulator stores these three player signals in Control::Manager.
// Preserve the native handles and remove only this receiver's entries.
template<class Receiver> struct UnitAiTurns final : GameCore::Message::ISignal {
    using Manager = GameCore::AI::Control::Manager;
    using Priority = GameCore::AI::Control::ControlPriority;
    std::weak_ptr<Manager> control;
    std::shared_ptr<Receiver> receiver;

    UnitAiTurns(Manager& manager, Receiver& ai)
        : control(std::shared_ptr<Manager>(manager.signal_lifetime, &manager)),
          receiver(std::make_shared<int>(), &ai) {}

    struct Slot {
        std::weak_ptr<Receiver> receiver;
        std::weak_ptr<Manager> control;
        std::shared_ptr<Receiver> active() const {
            return control.expired() ? nullptr : receiver.lock();
        }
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

    // The deactivation signal is owned by the player, which can be reset first.
    std::function<void()> disconnect;
    enum Signal : std::size_t { activation = 1, poll, finish, deactivate };
    bool Unsubscribe(GameCore::Message::Handle& handle) override {
        const auto signal = handle.clear();
        if (signal == deactivate) {
            disconnect();
            return true;
        }
        auto manager = control.lock();
        if (!manager) return false;
        auto mine = [this](const Slot* slot) { return slot && slot->receiver.lock() == receiver; };
        if (signal == activation)
            return std::erase_if(manager->listeners, [&](const auto& entry) {
                auto* callback = std::get_if<Manager::Listener>(&entry);
                return callback && mine(callback->template target<Slot>());
            }) != 0;
        if (signal == poll)
            return std::erase_if(manager->update, [&](const auto& fn) { return mine(fn.template target<Poll>()); }) != 0;
        if (signal == finish)
            return std::erase_if(manager->finish, [&](const auto& fn) { return mine(fn.template target<Finish>()); }) != 0;
        return false;
    }
};

} // namespace Simulation
