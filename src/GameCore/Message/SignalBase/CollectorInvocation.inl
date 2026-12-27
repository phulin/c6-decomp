#pragma once

#include "GameCore/Message/SignalBase/CollectorInvocation.hpp"

namespace GameCore::Message::SignalBase {

// Linux XP2 template CollectorInvocation.Invoke
template<class Collector, class F, class... Args>
__forceinline bool InvokeImpl(std::true_type, Collector& collector, const F& cbf, Args&... args) {
    cbf(args...);
    return collector();
}
template<class Collector, class F, class... Args>
__forceinline bool InvokeImpl(std::false_type, Collector& collector, const F& cbf, Args&... args) {
    return collector(cbf(args...));
}

template<class Collector, class R, class... Args>
bool CollectorInvocation<Collector, R(Args...)>::Invoke(
    Collector& collector, const std::function<R(Args...)>& cbf, Args... args) {
    return InvokeImpl(std::is_void<R>(), collector, cbf, args...);
}

} // namespace GameCore::Message::SignalBase
