#pragma once

#include "Libraries.hpp"

#include "GameCore/DeforestationTypes.hpp"

namespace GameCore::Cache::Game::Climate {

struct ClimateEventUpdateData {
    int m_iClimateChangeForLastSeaLevelEvent;
    int m_iSeverityForLastSeaLevelEvent;
    int m_iTilesFlooded;
    int m_iTilesSubmerged;
    int m_iTotalForestedTiles;
    int m_iTurnFirstResourceConsumed;
    int m_iCumulativeDeforestationPoints;
    int m_iCO2FootprintModifier;
    GameCore::DeforestationTypes m_eDeforestationType;
    int m_iNextIceLossTurns;
    int m_iNextSeaLevelRiseTurns;
    bool m_bHaltFloodFertility;
    bool m_bHaltStormFertility;
    int m_iFertilityRemovalChance;
};

} // namespace GameCore::Cache::Game::Climate
