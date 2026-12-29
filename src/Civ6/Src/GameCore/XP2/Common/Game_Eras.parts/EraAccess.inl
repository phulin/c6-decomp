#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x20de3f0
inline GameCore::EraTypes Eras::GetCurrentEra() const {
    return m_eCurrentGameEra.get();
}

// Linux XP2 RVA 0x274c3c0
inline int Eras::GetCurrentEraStartTurn() const {
    return m_iCurrentEraStartTurn.get();
}

} // namespace GameCore::Game
