#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "GameCore/Message/SignalBase/CollectorDefault.hpp"
#include "GameCore/Message/SignalBase/CollectorInvocation.hpp"

#include <utility>
#include <cstdint>
#include <functional>
#include <memory>

namespace GameCore::Map { struct Instance; }

namespace Simulation::Initialization {

using MessageHandle = GameCore::Message::Handle;

// The return value of a collector determines whether the next callback runs.
using NotifyAll = GameCore::Message::SignalBase::CollectorDefault<void>;

template<class Signature, class Collector = NotifyAll>
class ProtoSignal : public GameCore::Message::ISignal {
public:
    using Callback = std::function<Signature>;

private:
    // A connection owns one reference. Traversal pins its current position.
    // Linux XP2 template ProtoSignal.SignalLink.~SignalLink
    struct SignalLink {
        SignalLink *next = nullptr, *previous = nullptr;
        std::shared_ptr<Callback> callback;
        std::uint32_t references = 1;

        // Linux XP2 template ProtoSignal.SignalLink.SignalLink
        explicit SignalLink(const Callback& fn) : callback(fn ? std::make_shared<Callback>(fn) : nullptr) {}

        // Linux XP2 template ProtoSignal.SignalLink.AddBefore
        SignalLink* AddBefore(const Callback& fn) {
            auto* link = new SignalLink(fn);
            link->previous = previous;
            link->next = this;
            previous->next = link;
            previous = link;
            return link;
        }

        // Linux XP2 template ProtoSignal.SignalLink.Unlink
        void Unlink() {
            callback.reset();
            if (next) next->previous = previous;
            if (previous) previous->next = next;
            next = previous = nullptr;
        }
        // Linux XP2 template ProtoSignal.SignalLink.Inc_Ref
        void Inc_Ref() { ++references; }
        // Linux XP2 template ProtoSignal.SignalLink.Dec_Ref
        void Dec_Ref() {
            if (--references) return;
            Unlink();
            delete this;
        }
    };
    SignalLink* ring = nullptr;

    // Linux XP2 template ProtoSignal.EnsureRing
    void EnsureRing() {
        if (ring) return;
        ring = new SignalLink({});
        ring->Inc_Ref();
        ring->next = ring->previous = ring;
    }

public:
    std::uint32_t count = 0;

    // Linux XP2 template ProtoSignal.ProtoSignal
    explicit ProtoSignal(Callback initial = {}) {
        if (initial) {
            auto method = std::make_shared<Callback>(initial);
            EnsureRing();
            ring->callback = std::move(method);
        }
    }
    ProtoSignal(const ProtoSignal&) = delete;
    ProtoSignal& operator=(const ProtoSignal&) = delete;
    // Linux XP2 template ProtoSignal.~ProtoSignal
    ~ProtoSignal() {
        if (!ring) return;
        while (ring->next != ring) ring->next->Dec_Ref();
        ring->Dec_Ref();
        ring->Dec_Ref();
    }
    // Linux XP2 template ProtoSignal.GetSubscriptionCount
    std::uint32_t GetSubscriptionCount() const { return count; }

    // Linux XP2 RVA 0x2667740
    // Linux XP2 template ProtoSignal.Subscribe
    MessageHandle Subscribe(Callback callback) {
        ++count;
        EnsureRing();
        return {reinterpret_cast<std::uintptr_t>(ring->AddBefore(callback)), this};
    }

    // Linux XP2 RVA 0x268e9d0
    // Linux XP2 template ProtoSignal.Unsubscribe
    bool Unsubscribe(MessageHandle& handle) override {
        // A nonempty handle must belong to this signal. Handle::Unsubscribe routes it.
        auto* link = reinterpret_cast<SignalLink*>(handle.clear());
        if (!link) return false;
        --count;
        link->callback.reset();
        link->Dec_Ref();
        return true;
    }

    // Linux XP2 RVA 0x2a492b0
    // Linux XP2 template ProtoSignal.Dispatch
    auto Dispatch(auto&&... args) {
        Collector collector;
        if (ring) {
            auto* current = ring;
            current->Inc_Ref();
            struct Pin {
                SignalLink*& link;
                ~Pin() { link->Dec_Ref(); }
            } pin{current};
            do {
                // Retain the callable itself if the callback drops its own handle.
                if (auto invoke = current->callback) {
                    using Invocation = GameCore::Message::SignalBase::CollectorInvocation<Collector, Signature>;
                    if (!Invocation{}.Invoke(collector, *invoke, args...)) break;
                }
                // Read next after invocation. A new tail is visible in this dispatch.
                auto* next = current->next;
                next->Inc_Ref();
                current->Dec_Ref();
                current = next;
            } while (current != ring);
        }
        return collector.Result();
    }
};

using MapInitializedSignal = ProtoSignal<void(GameCore::Map::Instance*)>;

} // namespace Simulation::Initialization
