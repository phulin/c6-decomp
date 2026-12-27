#pragma once
#include "GameCore/Game/Climate/Drought.hpp"
namespace GameCore::Game::Climate {
inline int Drought::GetTurnEndPlot() const {
    return m_aTurnEndPlots.size() ? m_aTurnEndPlots[m_aTurnEndPlots.size() - 1] : -1;
}
}
namespace GameCore::Game::Climate {
inline int Drought::GetEndTurn() const {
    return m_iEndTurn;
}
}
namespace GameCore::Game::Climate {
inline int Drought::GetCurrentPlot() const {
    return m_iCurrentPlot;
}
}
