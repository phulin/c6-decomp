#pragma once

#include "GameCore/Map/Signal.hpp"

namespace GameCore::Message {

template<class Signature, class Collector = Simulation::Initialization::NotifyAll>
class Signal : public Simulation::Initialization::ProtoSignal<Signature, Collector> {
    using Base = Simulation::Initialization::ProtoSignal<Signature, Collector>;

public:
    using CallbackFunction = typename Base::Callback;

    // Linux XP2 template Signal.Signal
    explicit Signal(const CallbackFunction& method = {}) : Base(method) {}
};

} // namespace GameCore::Message
