#pragma once
#include "GameCore/Game/Climate/Storm.hpp"
namespace GameCore::Game::Climate {
inline Storm::Storm()
    : m_eStormType(GameCore::RandomEventTypes::NO_RANDOM_EVENT),
      m_iStartTurn(0),
      m_bActive(true),
      m_eSeverity(static_cast<GameCore::RandomEventSeverityTypes>(-1)) {}
}
namespace GameCore::Game::Climate {
inline int Storm::GetTurnEndPlot() const {
    return m_aTurnEndPlots.size() ? m_aTurnEndPlots[m_aTurnEndPlots.size() - 1] : -1;
}
}
