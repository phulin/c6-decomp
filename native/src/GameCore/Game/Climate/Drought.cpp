#include "GameCore/Game/Climate/Drought.hpp"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2974040
int Drought::GetTurnEndPlot() const {
    return m_aTurnEndPlots.size() ? m_aTurnEndPlots[m_aTurnEndPlots.size() - 1] : -1;
}

// Linux XP2 RVA 0x2974030
bool Drought::IsActive() const {
    return m_bActive;
}

// Linux XP2 RVA 0x2974c50
int Drought::GetEndTurn() const {
    return m_iEndTurn;
}

// Linux XP2 RVA 0x2974c30
int Drought::GetCurrentPlot() const {
    return m_iCurrentPlot;
}

} // namespace GameCore::Game::Climate
