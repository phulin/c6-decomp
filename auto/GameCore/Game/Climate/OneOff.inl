#pragma once
#include "GameCore/Game/Climate/OneOff.hpp"
#include "GameCore/Game/Climate/OneOff.inl"
namespace GameCore::Game::Climate {
inline OneOff::OneOff()
    : m_eEventType(static_cast<GameCore::RandomEventTypes>(-1)), m_iStartTurn(0), m_vPlots(),
      m_eSeverity(static_cast<GameCore::RandomEventSeverityTypes>(-1)), m_szName() {}
}
namespace GameCore::Game::Climate {
inline OneOff& OneOff::operator=(const OneOff& rhs) {
    m_eEventType = rhs.m_eEventType;
    m_iStartTurn = rhs.m_iStartTurn;
    m_iStartPlot = rhs.m_iStartPlot;
    m_vPlots = rhs.m_vPlots;
    m_eSeverity = rhs.m_eSeverity;
    m_szName = rhs.m_szName;
    return *this;
}
}
namespace GameCore::Game::Climate {
inline GameCore::Game::Climate::OneOff & OneOff::operator=(GameCore::Game::Climate::OneOff && rhs) {
    m_eEventType = rhs.m_eEventType;
    m_iStartTurn = rhs.m_iStartTurn;
    m_iStartPlot = rhs.m_iStartPlot;
    m_vPlots = rhs.m_vPlots;
    m_eSeverity = rhs.m_eSeverity;
    m_szName = rhs.m_szName;
    return *this;
}
}
namespace GameCore::Game::Climate {
inline const char * OneOff::GetName() const {
    return m_szName.c_str();
}
}
