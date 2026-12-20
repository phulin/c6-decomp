#pragma once

#include "GameCore/Message/SignalBase/CollectorInvocation.hpp"

namespace GameCore::Message::SignalBase {

// Linux XP2 template CollectorInvocation.Invoke
template<class Collector, class R, class... Args>
bool CollectorInvocation<Collector, R(Args...)>::Invoke(
    Collector& collector, const std::function<R(Args...)>& cbf, Args... args) {
    if constexpr (std::is_void_v<R>) {
        cbf(args...);
        return collector();
    } else {
        return collector(cbf(args...));
    }
}

} // namespace GameCore::Message::SignalBase
