#pragma once

#include <cstdint>

namespace GameCore::Map::Plot::Reflection {

struct Constants1 {
    std::int16_t m_iX, m_iY, m_eTerrainType;
    std::int32_t m_eContinentType;
    std::int8_t m_eRiverEFlowDirection, m_eRiverSEFlowDirection, m_eRiverSWFlowDirection;
    std::int8_t m_iRiverCrossingCount, m_cRiverCrossing, m_cCliffCrossing;
    bool m_bHills : 1, m_bRoughFeature : 1, m_bIsAdjacentToLand : 1, m_bIsImpassable : 1;
    bool m_bNEOfRiver : 1, m_bWOfRiver : 1, m_bNWOfRiver : 1;
    bool m_bNEOfCliff : 1, m_bWOfCliff : 1, m_bNWOfCliff : 1;
};

struct Variants1 {
    std::int16_t m_eFeatureType;
    std::uint16_t m_uiFeatureLayoutIndex;
    std::int16_t m_eResourceType;
    std::uint16_t m_iResourceNum;
    std::int16_t m_eImprovementType;
    std::int8_t m_eImprovementOwner, m_eRouteType, m_eRouteEra;
    std::int16_t m_iPlotAppeal;
    std::int8_t m_cUnitCount;
    bool m_bImprovementPillaged : 1, m_bRoutePillaged : 1, m_bRouteIsBridgey : 1;
    bool m_bStartingPlot : 1, m_bValidFoundLocation : 1, m_bFeatureAdded : 1, m_bIsFeatureVolatile : 1;
};

struct CacheVariants1 {
    bool m_bValidFoundLocation : 1, m_bChokepoint : 1, m_bWorkedOverride : 1;
    std::int8_t m_cWorkerCount, m_iMovementCost, m_iDefenseModifier;
};

static_assert(sizeof(Constants1) == 20 && sizeof(Variants1) == 18 && sizeof(CacheVariants1) == 4);

} // namespace GameCore::Map::Plot::Reflection
