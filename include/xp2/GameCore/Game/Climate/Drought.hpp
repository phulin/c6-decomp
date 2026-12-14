#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Climate {

class Drought {
public:
    // XP2 declaration 0x2730720
    GameCore::Game::Climate::Drought & operator=(const GameCore::Game::Climate::Drought & rhs);
    // XP2 declaration 0x2730790
    GameCore::Game::Climate::Drought & operator=(GameCore::Game::Climate::Drought && rhs);
    // XP2 declaration 0x27334a0
    ~Drought();
    // XP2 declaration 0x2975140
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::RandomEventTypes m_eDroughtType;  // 0x0
    int m_iStartTurn;  // 0x4
    int m_iStartPlot;  // 0x8
    int m_iEndTurn;  // 0xc
    int m_iCurrentPlot;  // 0x10
    GameCore::Game::Climate::PlotIndexVector m_aTurnEndPlots;  // 0x18
    bool m_bActive;  // 0x38
    GameCore::RandomEventSeverityTypes m_eSeverity;  // 0x3c
    String::Basic m_szName;  // 0x40
};

} // namespace xp2::GameCore::Game::Climate
