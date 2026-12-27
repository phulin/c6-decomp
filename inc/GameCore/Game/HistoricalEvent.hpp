#pragma once

#include "Libraries.hpp"

#include "GameCore/DirectionTypes.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/NamedRiverTypes.hpp"
#include "GameCore/NamedVolcanoTypes.hpp"
#include "GameCore/RandomEventTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameCore::Game {

struct HistoricalEvent {
    GameCore::RandomEventTypes m_eRandomEvent;
    GameCore::NamedRiverTypes m_eRiver;
    GameCore::NamedVolcanoTypes m_eVolcano;
    GameCore::FeatureTypes m_eNaturalWonderVolcano;
    int m_iStartPlot;
    int m_iCurrentPlot;
    GameCore::DirectionTypes m_eCurrentDirection;
    int m_iStartTurn;
    int m_iEndTurn;
    int m_iTilesDamaged;
    int m_iPopLost;
    int m_iUnitsLost;
    int m_iFertilityAdded;
    ::String::Basic m_szName;
    bool m_bSpread;
    // XP2 declaration 0x2a13760
    HistoricalEvent();
};

} // namespace GameCore::Game
