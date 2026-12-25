#include "String/BasicT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Climate/Drought.hpp"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2730720
Drought & Drought::operator=(const Drought& rhs) {
    m_eDroughtType = rhs.m_eDroughtType;
    m_iStartTurn = rhs.m_iStartTurn;
    m_iStartPlot = rhs.m_iStartPlot;
    m_iEndTurn = rhs.m_iEndTurn;
    m_iCurrentPlot = rhs.m_iCurrentPlot;
    m_aTurnEndPlots = rhs.m_aTurnEndPlots;
    m_bActive = rhs.m_bActive;
    m_eSeverity = rhs.m_eSeverity;
    m_szName = rhs.m_szName;
    return *this;
}

// Linux XP2 RVA 0x2730790
Drought & Drought::operator=(Drought&& rhs) {
    m_eDroughtType = rhs.m_eDroughtType;
    m_iStartTurn = rhs.m_iStartTurn;
    m_iStartPlot = rhs.m_iStartPlot;
    m_iEndTurn = rhs.m_iEndTurn;
    m_iCurrentPlot = rhs.m_iCurrentPlot;
    m_aTurnEndPlots = static_cast<Drought&&>(rhs).m_aTurnEndPlots;
    m_bActive = rhs.m_bActive;
    m_eSeverity = rhs.m_eSeverity;
    m_szName = static_cast<Drought&&>(rhs).m_szName;
    return *this;
}

// Linux XP2 RVA 0x2733880
Drought::Drought(Drought&&) = default;

// Linux XP2 RVA 0x27338f0
Drought::Drought()
    : m_eDroughtType(GameCore::RandomEventTypes::NO_RANDOM_EVENT),
      m_iStartTurn(0),
      m_bActive(true),
      m_eSeverity(static_cast<GameCore::RandomEventSeverityTypes>(-1)) {}

// Linux XP2 RVA 0x273b950
Drought::Drought(const Drought&) = default;

// Linux XP2 RVA 0x2974040
int Drought::GetTurnEndPlot() const {
    return m_aTurnEndPlots.size() ? m_aTurnEndPlots[m_aTurnEndPlots.size() - 1] : -1;
}

// Linux XP2 RVA 0x2974c50
int Drought::GetEndTurn() const {
    return m_iEndTurn;
}

// Linux XP2 RVA 0x2974c30
int Drought::GetCurrentPlot() const {
    return m_iCurrentPlot;
}

// Linux XP2 RVA 0x2975140
AutoVariableString Drought::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDroughtType=%i, m_iStartTurn=%i, m_bActive=%i, m_eSeverity=%i, m_szName=%s",
        m_eDroughtType, m_iStartTurn, m_bActive, m_eSeverity, m_szName.c_str());
    return text;
}

} // namespace GameCore::Game::Climate

// Linux XP2 RVA 0x2972a90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Climate::Drought & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
