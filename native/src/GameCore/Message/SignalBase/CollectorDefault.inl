#pragma once

#include "GameCore/Message/SignalBase/CollectorDefault.hpp"

namespace GameCore::Message::SignalBase {

// Linux XP2 RVA 0x2027060
template<>
inline void CollectorDefault<void>::Result() {}

// Linux XP2 RVA 0x2027090
template<>
inline bool CollectorDefault<void>::operator()() {
    return true;
}

} // namespace GameCore::Message::SignalBase
