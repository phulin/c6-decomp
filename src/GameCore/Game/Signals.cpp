#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.inl"
#include "au/GameCore/Game/Signals.cpp.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x2661e50
uint Instance::IncrementGameStateLock() {
    if (m_uiGameStateLock++ == 0)
        GetSignals().OnGameStateLocked.Dispatch(true);
    return m_uiGameStateLock;
}

// Linux XP2 RVA 0x2661e90
uint Instance::DecrementGameStateLock() {
    if (m_uiGameStateLock == 1) {
        m_uiGameStateLock = 0;
        GetSignals().OnGameStateLocked.Dispatch(false);
    } else if (m_uiGameStateLock != 0) {
        --m_uiGameStateLock;
    }
    return m_uiGameStateLock;
}

} // namespace GameCore::Game
