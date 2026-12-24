#pragma once

#include "GameCore/Game/Climate/OneOff.hpp"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x29740e0
inline const GameCore::Game::Climate::PlotIndexVector & OneOff::GetPlots() const {
    return m_vPlots;
}

// Linux XP2 RVA 0x2974dc0
inline GameCore::RandomEventTypes OneOff::GetType() const {
    return m_eEventType;
}

} // namespace GameCore::Game::Climate
