#pragma once

#include "Libraries.hpp"

#include "GameCore/Map/Plot/PackedEraType.hpp"
#include "GameCore/Map/Plot/PackedFeatureType.hpp"
#include "GameCore/Map/Plot/PackedImprovementType.hpp"
#include "GameCore/Map/Plot/PackedPlayerType.hpp"
#include "GameCore/Map/Plot/PackedResourceType.hpp"
#include "GameCore/Map/Plot/PackedRouteType.hpp"
#include "int16.hpp"
#include "uint16.hpp"

namespace GameCore::Map::Plot::Reflection {

struct Variants1 {
    GameCore::Map::Plot::PackedFeatureType m_eFeatureType;
    uint16 m_uiFeatureLayoutIndex;
    GameCore::Map::Plot::PackedResourceType m_eResourceType;
    uint16 m_iResourceNum;
    GameCore::Map::Plot::PackedImprovementType m_eImprovementType;
    GameCore::Map::Plot::PackedPlayerType m_eImprovementOwner;
    GameCore::Map::Plot::PackedRouteType m_eRouteType;
    GameCore::Map::Plot::PackedEraType m_eRouteEra;
    int16 m_iPlotAppeal;
    char m_cUnitCount;
    bool m_bImprovementPillaged : 1;
    bool m_bRoutePillaged : 1;
    bool m_bRouteIsBridgey : 1;
    bool m_bStartingPlot : 1;
    bool m_bValidFoundLocation : 1;
    bool m_bFeatureAdded : 1;
    bool m_bIsFeatureVolatile : 1;
};

} // namespace GameCore::Map::Plot::Reflection
