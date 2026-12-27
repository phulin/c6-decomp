#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/DirectionTypes.hpp"
#include "GameCore/Game/Climate/PlotIndexVector.hpp"
#include "GameCore/RandomEventSeverityTypes.hpp"
#include "GameCore/RandomEventTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameCore::Game::Climate {

class Storm {
public:
    GameCore::RandomEventTypes m_eStormType;
    int m_iStartTurn;
    int m_iStartPlot;
    int m_iCurrentPlot;
    GameCore::DirectionTypes m_eCurrentDirection;
    GameCore::Game::Climate::PlotIndexVector m_aTurnEndPlots;
    GameCore::Game::Climate::PlotIndexVector m_aPlotsAffected;
    bool m_bActive;
    GameCore::RandomEventSeverityTypes m_eSeverity;
    ::String::Basic m_szName;
    // XP2 declaration 0x29750b0
    AutoVariableString toString() const;
    // XP2 declaration 0x2973f90
    int GetTurnEndPlot() const;
    // XP2 declaration 0x2734f20
    Storm();
    // XP2 declaration 0x273b300
    Storm(const GameCore::Game::Climate::Storm &);
    // XP2 declaration 0x2734e80
    Storm(GameCore::Game::Climate::Storm &&);
    // XP2 declaration 0x2730510
    GameCore::Game::Climate::Storm & operator=(const GameCore::Game::Climate::Storm & rhs);
    // XP2 declaration 0x2730580
    GameCore::Game::Climate::Storm & operator=(GameCore::Game::Climate::Storm && rhs);
};

} // namespace GameCore::Game::Climate
