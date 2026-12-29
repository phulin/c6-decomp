#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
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
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Game::Climate {
inline Storm & Storm::operator=(const Storm& rhs) {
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
}
namespace GameCore::Game::Climate {
inline Storm & Storm::operator=(Storm&& rhs) {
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
}
namespace GameCore::Game::Climate {
inline Storm::Storm(Storm&&) = default;
}
namespace GameCore::Game::Climate {
inline Storm::Storm(const Storm&) = default;
}
namespace GameCore::Game::Climate {
inline AutoVariableString Storm::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eStormType=%i, m_iStartTurn=%i, m_bActive=%i, m_eSeverity=%i, m_szName=%s",
        m_eStormType, m_iStartTurn, m_bActive, m_eSeverity, m_szName.c_str());
    return text;
}
}
