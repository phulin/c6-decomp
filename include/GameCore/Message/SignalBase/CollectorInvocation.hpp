#pragma once

#include <functional>
#include <type_traits>

namespace GameCore::Message::SignalBase {

template<class Collector, class Signature> class CollectorInvocation;

template<class Collector, class R, class... Args>
class CollectorInvocation<Collector, R(Args...)> {
public:
    // Linux XP2 template CollectorInvocation.Invoke
    bool Invoke(Collector& collector, const std::function<R(Args...)>& cbf, Args... args) {
        if constexpr (std::is_void_v<R>) {
            cbf(args...);
            return collector();
        } else {
            return collector(cbf(args...));
        }
    }
};

} // namespace GameCore::Message::SignalBase
