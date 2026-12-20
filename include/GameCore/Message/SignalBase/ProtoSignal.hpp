#pragma once

#include "GameCore/Message/ISignal.hpp"
#include "GameCore/Message/SignalBase/CollectorDefault.hpp"
#include "GameCore/Message/SignalBase/CollectorInvocation.hpp"

#include <cstddef>
#include <functional>
#include <memory>

namespace GameCore::Message::SignalBase {

template<class Signature, class Collector> class ProtoSignal;

template<class Collector, class R, class... Args>
class ProtoSignal<R(Args...), Collector> : private CollectorInvocation<Collector, R(Args...)>,
                                           public ISignal {
    using CallbackFunction = std::function<R(Args...)>;
    using CollectorResult = typename Collector::CollectorResult;

    struct SignalLink {
        SignalLink* Next = nullptr;
        SignalLink* Prev = nullptr;
        CallbackFunction Function;
        int RefCount = 1;
        // Disconnect immediately, but keep captures alive until active calls return.
        bool disconnected = false;

        // Linux XP2 template ProtoSignal.SignalLink.SignalLink
        explicit SignalLink(const CallbackFunction& cbf) : Function(cbf) {}
        // Linux XP2 template ProtoSignal.SignalLink.~SignalLink
        ~SignalLink() = default;

        // Linux XP2 template ProtoSignal.SignalLink.Inc_Ref
        void Inc_Ref() { ++RefCount; }

        // Linux XP2 template ProtoSignal.SignalLink.Dec_Ref
        void Dec_Ref() {
            if (--RefCount) return;
            Unlink();
            delete this;
        }

        // Linux XP2 template ProtoSignal.SignalLink.Unlink
        void Unlink() {
            Function = nullptr;
            if (Next) Next->Prev = Prev;
            if (Prev) Prev->Next = Next;
            Next = Prev = nullptr;
        }

        // Linux XP2 template ProtoSignal.SignalLink.AddBefore
        std::size_t AddBefore(const CallbackFunction& callback) {
            auto* link = new SignalLink(callback);
            link->Prev = Prev;
            link->Next = this;
            Prev->Next = link;
            Prev = link;
            return reinterpret_cast<std::size_t>(link);
        }
    };

    SignalLink* m_callbackRing = nullptr;
    unsigned m_count = 0;

    // Linux XP2 template ProtoSignal.EnsureRing
    void EnsureRing() {
        if (m_callbackRing) return;
        m_callbackRing = new SignalLink({});
        m_callbackRing->Inc_Ref();
        m_callbackRing->Next = m_callbackRing->Prev = m_callbackRing;
    }

public:
    // Linux XP2 template ProtoSignal.ProtoSignal
    explicit ProtoSignal(const CallbackFunction method) {
        if (method) {
            EnsureRing();
            std::unique_ptr<SignalLink> guard(m_callbackRing);
            m_callbackRing->Function = method;
            guard.release();
        }
    }

    ProtoSignal(const ProtoSignal&) = delete;
    ProtoSignal(ProtoSignal&&) = delete;
    ProtoSignal& operator=(const ProtoSignal&) = delete;
    ProtoSignal& operator=(ProtoSignal&&) = delete;

    // Linux XP2 template ProtoSignal.~ProtoSignal
    ~ProtoSignal() {
        if (!m_callbackRing) return;
        while (m_callbackRing->Next != m_callbackRing) {
            auto* link = m_callbackRing->Next;
            link->Unlink();
            delete link;
        }
        m_callbackRing->Dec_Ref();
        m_callbackRing->Dec_Ref();
    }

    // Linux XP2 RVA 0x2667740
    // Linux XP2 template ProtoSignal.Subscribe
    Handle Subscribe(const CallbackFunction cb) {
        ++m_count;
        EnsureRing();
        return {m_callbackRing->AddBefore(cb), this};
    }

    // Linux XP2 RVA 0x268e9d0
    // Linux XP2 template ProtoSignal.Unsubscribe
    bool Unsubscribe(Handle& connection) override {
        // Handle::Unsubscribe routes each nonempty connection to its owner.
        auto* link = reinterpret_cast<SignalLink*>(connection.clear());
        if (!link) return false;
        --m_count;
        link->disconnected = true;
        if (link->RefCount == 1) link->Function = nullptr;
        link->Dec_Ref();
        return true;
    }

    // Linux XP2 template ProtoSignal.GetSubscriptionCount
    unsigned GetSubscriptionCount() { return m_count; }

    // Linux XP2 RVA 0x2a492b0
    // Linux XP2 template ProtoSignal.Dispatch
    CollectorResult Dispatch(Args... args) {
        Collector collector;
        if (m_callbackRing) {
            auto* current = m_callbackRing;
            current->Inc_Ref();
            struct Pin {
                SignalLink*& link;
                ~Pin() { link->Dec_Ref(); }
            } pin{current};
            do {
                if (!current->disconnected && current->Function &&
                    !this->Invoke(collector, current->Function, args...)) break;
                // A callback may have removed the old successor or appended a new tail.
                auto* next = current->Next;
                next->Inc_Ref();
                current->Dec_Ref();
                current = next;
            } while (current != m_callbackRing);
        }
        return collector.Result();
    }
};

} // namespace GameCore::Message::SignalBase
