#pragma once

#include "GameCore/Message/ISignal.hpp"

#include <algorithm>
#include <cstdint>
#include <functional>
#include <memory>
#include <utility>
#include <vector>

namespace Simulation::Requirements {
using Unsubscribe = std::function<void()>;

// Synchronous local signal adapter. A subscriber may remove itself or another
// pending listener. New subscriptions take effect on the next dispatch.
template <class... Args>
class Signal {
public:
    using Callback = std::function<void(Args...)>;

    Unsubscribe Subscribe(Callback fn) {
        std::erase_if(slots_, [](const auto& slot) { return !*slot; });
        auto slot = std::make_shared<Callback>(std::move(fn));
        slots_.push_back(slot);
        return [weak = std::weak_ptr(slot)] {
            if (auto live = weak.lock()) {
                *live = {};
            }
        };
    }

    // A collection or child set stays alive until its handle has been cleared.
    // Alias the callback so both subscription APIs share the same dispatch order.
    // A caller whose source can disappear earlier can retain the endpoint.
    GameCore::Message::Handle SubscribeHandle(Callback fn,
            std::shared_ptr<GameCore::Message::ISignal>* endpoint = nullptr) {
        struct Slot final : GameCore::Message::ISignal {
            Callback callback;
            bool Unsubscribe(GameCore::Message::Handle& handle) override {
                if (!handle.clear()) return false;
                callback = {};
                return true;
            }
        };
        if (!fn) return {};
        auto slot = std::make_shared<Slot>();
        slot->callback = std::move(fn);
        std::erase_if(slots_, [](const auto& current) { return !*current; });
        slots_.emplace_back(slot, &slot->callback);
        if (endpoint) *endpoint = slot;
        return {reinterpret_cast<std::uintptr_t>(slot.get()), slot.get()};
    }

    [[nodiscard]] bool Empty() const {
        return std::none_of(slots_.begin(), slots_.end(), [](const auto& slot) { return bool(*slot); });
    }

    void Emit(Args... args) const {
        const auto snapshot = slots_;
        for (const auto& slot : snapshot) {
            if (auto invoke = *slot) {
                invoke(args...);
            }
        }
    }

private:
    std::vector<std::shared_ptr<Callback>> slots_;
};

} // namespace Simulation::Requirements
