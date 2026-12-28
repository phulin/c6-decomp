#pragma once
#include "GameCore/Game/Climate/Drought.hpp"
namespace GameCore::Game::Climate {
inline Drought::Drought()
    : m_eDroughtType(GameCore::RandomEventTypes::NO_RANDOM_EVENT),
      m_iStartTurn(0),
      m_bActive(true),
      m_eSeverity(static_cast<GameCore::RandomEventSeverityTypes>(-1)) {}
}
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
#include "AutoVariableString.hpp"
namespace GameCore::Game::Climate {
inline Drought & Drought::operator=(const Drought& rhs) {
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
}
namespace GameCore::Game::Climate {
inline Drought & Drought::operator=(Drought&& rhs) {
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
}
namespace GameCore::Game::Climate {
inline Drought::Drought(Drought&&) = default;
}
namespace GameCore::Game::Climate {
inline Drought::Drought(const Drought&) = default;
}
namespace GameCore::Game::Climate {
inline AutoVariableString Drought::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDroughtType=%i, m_iStartTurn=%i, m_bActive=%i, m_eSeverity=%i, m_szName=%s",
        m_eDroughtType, m_iStartTurn, m_bActive, m_eSeverity, m_szName.c_str());
    return text;
}
}
