#include "GameCore/Game/Climate/Storm.hpp"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2973f90
int Storm::GetTurnEndPlot() const {
    return m_aTurnEndPlots.size() ? m_aTurnEndPlots[m_aTurnEndPlots.size() - 1] : -1;
}

} // namespace GameCore::Game::Climate
