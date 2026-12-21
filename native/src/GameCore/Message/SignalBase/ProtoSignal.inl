#pragma once

#include "GameCore/Message/SignalBase/ProtoSignal.hpp"
#include "GameCore/Message/Handle.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Message/SignalBase/CollectorInvocation.inl"

namespace GameCore::Message::SignalBase {

// Linux XP2 template ProtoSignal.SignalLink.SignalLink
template<class Collector, class R, class... Args>
ProtoSignal<R(Args...), Collector>::SignalLink::SignalLink(const CallbackFunction& cbf)
    : Next(nullptr), Prev(nullptr), Function(cbf), RefCount(1) {}

// Linux XP2 template ProtoSignal.SignalLink.~SignalLink
template<class Collector, class R, class... Args>
ProtoSignal<R(Args...), Collector>::SignalLink::~SignalLink() = default;

// Linux XP2 template ProtoSignal.SignalLink.Inc_Ref
template<class Collector, class R, class... Args>
void ProtoSignal<R(Args...), Collector>::SignalLink::Inc_Ref() {
    ++RefCount;
}

// Linux XP2 template ProtoSignal.SignalLink.Dec_Ref
template<class Collector, class R, class... Args>
void ProtoSignal<R(Args...), Collector>::SignalLink::Dec_Ref() {
    if (--RefCount) return;
    Unlink();
    delete this;
}

// Linux XP2 template ProtoSignal.SignalLink.Unlink
template<class Collector, class R, class... Args>
void ProtoSignal<R(Args...), Collector>::SignalLink::Unlink() {
    Function = nullptr;
    if (Next) Next->Prev = Prev;
    if (Prev) Prev->Next = Next;
    Next = Prev = nullptr;
}

// Linux XP2 template ProtoSignal.SignalLink.AddBefore
template<class Collector, class R, class... Args>
size_t ProtoSignal<R(Args...), Collector>::SignalLink::AddBefore(const CallbackFunction& callback) {
    auto* link = new (Platform::GetMemBlockType(),
        "../../../Civ6/Src/GameCore/Shared/Signals.h", 117, 51, 0) SignalLink(callback);
    link->Prev = Prev;
    link->Next = this;
    Prev->Next = link;
    Prev = link;
    return reinterpret_cast<size_t>(link);
}

// Linux XP2 template ProtoSignal.EnsureRing
template<class Collector, class R, class... Args>
void ProtoSignal<R(Args...), Collector>::EnsureRing() {
    if (m_callbackRing) return;
    m_callbackRing = new (Platform::GetMemBlockType(),
        "../../../Civ6/Src/GameCore/Shared/Signals.h", 148, 51, 0) SignalLink({});
    m_callbackRing->Inc_Ref();
    m_callbackRing->Next = m_callbackRing;
    m_callbackRing->Prev = m_callbackRing;
}

// Linux XP2 template ProtoSignal.ProtoSignal
template<class Collector, class R, class... Args>
ProtoSignal<R(Args...), Collector>::ProtoSignal(const CallbackFunction method)
    : m_callbackRing(nullptr), m_count(0) {
    if (method) {
        EnsureRing();
        std::unique_ptr<SignalLink> guard(m_callbackRing);
        m_callbackRing->Function = method;
        guard.release();
    }
}

// Linux XP2 template ProtoSignal.~ProtoSignal
template<class Collector, class R, class... Args>
ProtoSignal<R(Args...), Collector>::~ProtoSignal() {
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
template<class Collector, class R, class... Args>
Handle ProtoSignal<R(Args...), Collector>::Subscribe(const CallbackFunction cb) {
    ++m_count;
    EnsureRing();
    return {m_callbackRing->AddBefore(cb), this};
}

// Linux XP2 RVA 0x268e9d0
// Linux XP2 template ProtoSignal.Unsubscribe
template<class Collector, class R, class... Args>
bool ProtoSignal<R(Args...), Collector>::Unsubscribe(Handle& connection) {
    auto* link = reinterpret_cast<SignalLink*>(connection.clear());
    if (!link) return false;
    --m_count;
    // The traversal holds a link reference, but XP2 releases the target immediately.
    link->Function = nullptr;
    link->Dec_Ref();
    return true;
}

// Linux XP2 template ProtoSignal.GetSubscriptionCount
template<class Collector, class R, class... Args>
uint ProtoSignal<R(Args...), Collector>::GetSubscriptionCount() {
    return m_count;
}

// Linux XP2 RVA 0x2a492b0
// Linux XP2 template ProtoSignal.Dispatch
template<class Collector, class R, class... Args>
auto ProtoSignal<R(Args...), Collector>::Dispatch(Args... args) -> CollectorResult {
    Collector collector;
    if (m_callbackRing) {
        auto* current = m_callbackRing;
        current->Inc_Ref();
        struct Pin {
            SignalLink*& link;
            ~Pin() { link->Dec_Ref(); }
        } pin{current};
        do {
            if (current->Function && !this->Invoke(collector, current->Function, args...)) break;
            // A callback may have removed its successor or appended a new tail.
            auto* next = current->Next;
            next->Inc_Ref();
            current->Dec_Ref();
            current = next;
        } while (current != m_callbackRing);
    }
    return collector.Result();
}

} // namespace GameCore::Message::SignalBase
