#pragma once

#include "Libraries.hpp"

#include "GameCore/ContinentTypes.hpp"
#include "GameCore/Map/Plot/PackedTerrainType.hpp"
#include "int16.hpp"

namespace GameCore::Map::Plot::Reflection {

struct Constants1 {
    short m_iX;
    short m_iY;
    GameCore::Map::Plot::PackedTerrainType m_eTerrainType;
    GameCore::ContinentTypes m_eContinentType;
    char m_eRiverEFlowDirection;
    char m_eRiverSEFlowDirection;
    char m_eRiverSWFlowDirection;
    char m_iRiverCrossingCount;
    char m_cRiverCrossing;
    char m_cCliffCrossing;
    bool m_bHills : 1;
    bool m_bRoughFeature : 1;
    bool m_bIsAdjacentToLand : 1;
    bool m_bIsImpassable : 1;
    bool m_bNEOfRiver : 1;
    bool m_bWOfRiver : 1;
    bool m_bNWOfRiver : 1;
    bool m_bNEOfCliff : 1;
    bool m_bWOfCliff : 1;
    bool m_bNWOfCliff : 1;
};

} // namespace GameCore::Map::Plot::Reflection
