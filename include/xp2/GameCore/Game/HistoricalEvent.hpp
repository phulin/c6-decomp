#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game {

class HistoricalEvent {
public:
    // XP2 declaration 0x2a137c0
    ~HistoricalEvent();
    // XP2 declaration 0x2a13f20
    GameCore::Game::HistoricalEvent & operator=(const GameCore::Game::HistoricalEvent &);
    // XP2 declaration 0x2a14520
    GameCore::Game::HistoricalEvent & operator=(GameCore::Game::HistoricalEvent &&);
private:
    GameCore::RandomEventTypes m_eRandomEvent;  // 0x0
    GameCore::NamedRiverTypes m_eRiver;  // 0x4
    GameCore::NamedVolcanoTypes m_eVolcano;  // 0x8
    GameCore::FeatureTypes m_eNaturalWonderVolcano;  // 0xc
    int m_iStartPlot;  // 0x10
    int m_iCurrentPlot;  // 0x14
    GameCore::DirectionTypes m_eCurrentDirection;  // 0x18
    int m_iStartTurn;  // 0x1c
    int m_iEndTurn;  // 0x20
    int m_iTilesDamaged;  // 0x24
    int m_iPopLost;  // 0x28
    int m_iUnitsLost;  // 0x2c
    int m_iFertilityAdded;  // 0x30
    String::Basic m_szName;  // 0x38
    bool m_bSpread;  // 0x40
};

} // namespace xp2::GameCore::Game
