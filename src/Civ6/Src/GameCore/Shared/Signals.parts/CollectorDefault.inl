#pragma once

#include "Civ6/Src/GameCore/Shared/Signals.h"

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
