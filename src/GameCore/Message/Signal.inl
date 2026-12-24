#pragma once

#include "GameCore/Message/Signal.hpp"
#include "GameCore/Message/SignalBase/ProtoSignal.inl"

namespace GameCore::Message {

// Linux XP2 template Signal.Signal
template<class Signature, class Collector>
Signal<Signature, Collector>::Signal(const CallbackFunction& method)
    : SignalBase::ProtoSignal<Signature, Collector>(method) {}

} // namespace GameCore::Message
