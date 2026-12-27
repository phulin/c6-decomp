#pragma once
#include "GameCore/Game/Climate/Storm.hpp"
namespace GameCore::Game::Climate {
inline int Storm::GetTurnEndPlot() const {
    return m_aTurnEndPlots.size() ? m_aTurnEndPlots[m_aTurnEndPlots.size() - 1] : -1;
}
}
