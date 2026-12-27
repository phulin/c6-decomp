#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/Game/Climate/PlotIndexVector.hpp"
#include "GameCore/RandomEventSeverityTypes.hpp"
#include "GameCore/RandomEventTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameCore::Game::Climate {

class OneOff {
public:
    GameCore::RandomEventTypes m_eEventType;
    int m_iStartTurn;
    int m_iStartPlot;
    GameCore::Game::Climate::PlotIndexVector m_vPlots;
    GameCore::RandomEventSeverityTypes m_eSeverity;
    ::String::Basic m_szName;
    // XP2 declaration 0x29751d0
    AutoVariableString toString() const;
    // XP2 declaration 0x27322c0
    OneOff();
    // XP2 declaration 0x273bf50
    OneOff(const GameCore::Game::Climate::OneOff &);
    // XP2 declaration 0x2732250
    OneOff(GameCore::Game::Climate::OneOff &&);
    // XP2 declaration 0x2730a40
    GameCore::Game::Climate::OneOff & operator=(const GameCore::Game::Climate::OneOff & rhs);
    // XP2 declaration 0x2732430
    GameCore::Game::Climate::OneOff & operator=(GameCore::Game::Climate::OneOff && rhs);
    // XP2 declaration 0x2974dc0
    GameCore::RandomEventTypes GetType() const;
    GameCore::RandomEventSeverityTypes GetSeverity() const;
    // XP2 declaration 0x29740e0
    const GameCore::Game::Climate::PlotIndexVector & GetPlots() const;
    // XP2 declaration 0x2974680
    const char * GetName() const;
};

} // namespace GameCore::Game::Climate
