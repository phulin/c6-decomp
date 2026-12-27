#pragma once

#include "Libraries.hpp"

#include "GameCore/ContinentTypes.hpp"
#include "GameCore/Map/Plot/PackedBuildingType.hpp"
#include "GameCore/Map/Plot/PackedDistrictType.hpp"
#include "int16.hpp"
#include "uint16.hpp"

namespace GameCore::Map::Plot::Reflection {

struct TerrainVis1 {
    short m_iX;
    short m_iY;
    int16 m_eTerrainType;
    int16 m_eFeatureType;
    uint16 m_uiFeatureLayoutIndex;
    GameCore::ContinentTypes m_eContinentType;
    int16 m_eResourceType;
    uint16 m_iResourceNum;
    char m_iMovementCost;
    char m_iDefenseModifier;
    int16 m_eImprovementType;
    GameCore::Map::Plot::PackedDistrictType m_eDistrictType;
    GameCore::Map::Plot::PackedBuildingType m_eWonderType;
    char m_eRouteType;
    char m_eRiverEFlowDirection;
    char m_eRiverSEFlowDirection;
    char m_eRiverSWFlowDirection;
    char m_iRiverCrossingCount;
    char m_cRiverCrossing;
    bool m_bImprovementPillaged : 1;
    bool m_bRoutePillaged : 1;
    bool m_bHills : 1;
    bool m_bNEOfRiver : 1;
    bool m_bWOfRiver : 1;
    bool m_bNWOfRiver : 1;
    bool m_bNEOfCliff : 1;
    bool m_bWOfCliff : 1;
    bool m_bNWOfCliff : 1;
    bool m_bRoughFeature : 1;
    bool m_bIsAdjacentToLand : 1;
    bool m_bIsImpassable : 1;
    bool m_bFeatureAdded : 1;
    bool m_bIsFeatureVolatile : 1;
};

} // namespace GameCore::Map::Plot::Reflection
