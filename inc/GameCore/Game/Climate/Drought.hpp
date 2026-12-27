#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/Game/Climate/PlotIndexVector.hpp"
#include "GameCore/RandomEventSeverityTypes.hpp"
#include "GameCore/RandomEventTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameCore::Game::Climate {

class Drought {
public:
    GameCore::RandomEventTypes m_eDroughtType;
    int m_iStartTurn;
    int m_iStartPlot;
    int m_iEndTurn;
    int m_iCurrentPlot;
    GameCore::Game::Climate::PlotIndexVector m_aTurnEndPlots;
    bool m_bActive;
    GameCore::RandomEventSeverityTypes m_eSeverity;
    ::String::Basic m_szName;
    // XP2 declaration 0x2975140
    AutoVariableString toString() const;
    // XP2 declaration 0x2974040
    int GetTurnEndPlot() const;
    // XP2 declaration 0x27338f0
    Drought();
    // XP2 declaration 0x273b950
    Drought(const GameCore::Game::Climate::Drought &);
    // XP2 declaration 0x2733880
    Drought(GameCore::Game::Climate::Drought &&);
    // XP2 declaration 0x2730720
    GameCore::Game::Climate::Drought & operator=(const GameCore::Game::Climate::Drought & rhs);
    // XP2 declaration 0x2730790
    GameCore::Game::Climate::Drought & operator=(GameCore::Game::Climate::Drought && rhs);
    // XP2 declaration 0x2974030
    bool IsActive() const;
    GameCore::RandomEventTypes GetType() const;
    // XP2 declaration 0x2974c50
    int GetEndTurn() const;
    GameCore::RandomEventSeverityTypes GetSeverity() const;
    // XP2 declaration 0x2974c30
    int GetCurrentPlot() const;
    const GameCore::Game::Climate::PlotIndexVector & GetPlots() const;
    const char * GetName() const;
};

} // namespace GameCore::Game::Climate
