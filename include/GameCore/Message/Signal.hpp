#pragma once

#include "GameCore/Message/SignalBase/ProtoSignal.hpp"

namespace GameCore::Message {

template<class Signature, class Collector = SignalBase::CollectorDefault<void>>
class Signal : public SignalBase::ProtoSignal<Signature, Collector> {
public:
    using CallbackFunction = std::function<Signature>;

    // Linux XP2 template Signal.Signal
    explicit Signal(const CallbackFunction& method = {}) : SignalBase::ProtoSignal<Signature, Collector>(method) {}
};

} // namespace GameCore::Message
