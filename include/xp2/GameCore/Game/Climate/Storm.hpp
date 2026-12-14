#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Climate {

class Storm {
public:
    // XP2 declaration 0x2730510
    GameCore::Game::Climate::Storm & operator=(const GameCore::Game::Climate::Storm & rhs);
    // XP2 declaration 0x2730580
    GameCore::Game::Climate::Storm & operator=(GameCore::Game::Climate::Storm && rhs);
    // XP2 declaration 0x2734ab0
    ~Storm();
    // XP2 declaration 0x29750b0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::RandomEventTypes m_eStormType;  // 0x0
    int m_iStartTurn;  // 0x4
    int m_iStartPlot;  // 0x8
    int m_iCurrentPlot;  // 0xc
    GameCore::DirectionTypes m_eCurrentDirection;  // 0x10
    GameCore::Game::Climate::PlotIndexVector m_aTurnEndPlots;  // 0x18
    GameCore::Game::Climate::PlotIndexVector m_aPlotsAffected;  // 0x38
    bool m_bActive;  // 0x58
    GameCore::RandomEventSeverityTypes m_eSeverity;  // 0x5c
    String::Basic m_szName;  // 0x60
};

} // namespace xp2::GameCore::Game::Climate
