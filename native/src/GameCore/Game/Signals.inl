#pragma once

#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x1fe3900
inline Signals& Instance::GetSignals() {
    return *m_pkGameSignals.get();
}

} // namespace GameCore::Game
