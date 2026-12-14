#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Climate {

class OneOff {
public:
    // XP2 declaration 0x2730a40
    GameCore::Game::Climate::OneOff & operator=(const GameCore::Game::Climate::OneOff & rhs);
    // XP2 declaration 0x2731e90
    ~OneOff();
    // XP2 declaration 0x2732430
    GameCore::Game::Climate::OneOff & operator=(GameCore::Game::Climate::OneOff && rhs);
    // XP2 declaration 0x2974680
    const char * GetName() const;
    // XP2 declaration 0x29751d0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::RandomEventTypes m_eEventType;  // 0x0
    int m_iStartTurn;  // 0x4
    int m_iStartPlot;  // 0x8
    GameCore::Game::Climate::PlotIndexVector m_vPlots;  // 0x10
    GameCore::RandomEventSeverityTypes m_eSeverity;  // 0x30
    String::Basic m_szName;  // 0x38
};

} // namespace xp2::GameCore::Game::Climate
