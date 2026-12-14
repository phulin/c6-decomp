#pragma once

#include "c6/initialization/map_signal.hpp"

namespace GameCore::Message {

template<class Signature, class Collector = c6::initialization::NotifyAll>
class Signal : public c6::initialization::ProtoSignal<Signature, Collector> {
    using Base = c6::initialization::ProtoSignal<Signature, Collector>;

public:
    using CallbackFunction = typename Base::Callback;

    // Linux XP2 template Signal.Signal
    explicit Signal(const CallbackFunction& method = {}) : Base(method) {}
};

} // namespace GameCore::Message
