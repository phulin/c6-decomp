#include "GameCore/Game/Climate/Storm.hpp"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2730510
Storm & Storm::operator=(const Storm& rhs) {
    m_eStormType = rhs.m_eStormType;
    m_iStartTurn = rhs.m_iStartTurn;
    m_iStartPlot = rhs.m_iStartPlot;
    m_iCurrentPlot = rhs.m_iCurrentPlot;
    m_eCurrentDirection = rhs.m_eCurrentDirection;
    m_aTurnEndPlots = rhs.m_aTurnEndPlots;
    m_aPlotsAffected = rhs.m_aPlotsAffected;
    m_bActive = rhs.m_bActive;
    m_eSeverity = rhs.m_eSeverity;
    m_szName = rhs.m_szName;
    return *this;
}

// Linux XP2 RVA 0x2730580
Storm & Storm::operator=(Storm&& rhs) {
    m_eStormType = rhs.m_eStormType;
    m_iStartTurn = rhs.m_iStartTurn;
    m_iStartPlot = rhs.m_iStartPlot;
    m_iCurrentPlot = rhs.m_iCurrentPlot;
    m_eCurrentDirection = rhs.m_eCurrentDirection;
    m_aTurnEndPlots = static_cast<Storm&&>(rhs).m_aTurnEndPlots;
    m_aPlotsAffected = static_cast<Storm&&>(rhs).m_aPlotsAffected;
    m_bActive = rhs.m_bActive;
    m_eSeverity = rhs.m_eSeverity;
    m_szName = static_cast<Storm&&>(rhs).m_szName;
    return *this;
}

// Linux XP2 RVA 0x2734e80
Storm::Storm(Storm&&) = default;

// Linux XP2 RVA 0x2734f20
Storm::Storm()
    : m_eStormType(GameCore::RandomEventTypes::NO_RANDOM_EVENT),
      m_iStartTurn(-1),
      m_bActive(true),
      m_eSeverity(static_cast<GameCore::RandomEventSeverityTypes>(-1)) {}

// Linux XP2 RVA 0x273b300
Storm::Storm(const Storm&) = default;

// Linux XP2 RVA 0x2973f90
int Storm::GetTurnEndPlot() const {
    return m_aTurnEndPlots.size() ? m_aTurnEndPlots[m_aTurnEndPlots.size() - 1] : -1;
}

} // namespace GameCore::Game::Climate
