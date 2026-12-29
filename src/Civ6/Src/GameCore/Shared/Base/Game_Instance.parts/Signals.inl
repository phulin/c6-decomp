#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x1fe3900
inline Signals& Instance::GetSignals() {
    return *m_pkGameSignals.get();
}

} // namespace GameCore::Game
