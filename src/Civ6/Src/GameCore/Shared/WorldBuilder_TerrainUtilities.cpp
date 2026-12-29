#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Reconstruction/inc/GameCore/WorldBuilder/Terrain/Functions.hpp"
#include "au/GameCore/WorldBuilder/Terrain.cpp.h"

namespace Platform { int strcmp(const char*, const char*); }

namespace String {

// Linux XP2 RVA 0x2d73a10
static bool Equals(const char* left, const char* right) { return Platform::strcmp(left, right) == 0; }

} // namespace String

namespace GameCore::WorldBuilder::Terrain {

// The feature covers this plot and its eastern neighbour.
// Linux XP2 RVA 0x2d73a20
static PlacementResult GetCustomPlacementPlots_Horizontal2(
        const Map::Instance* pkMap, const Map::Plot::Instance* pkPlot, FeatureTypes eFeatureType,
        PlotIndexArray* pOutputPlotList, ResultsType*) {
    using Builder = Map::Terrain::Builder;
    using CheckMultiTiled = Builder::FeatureCheckOptions::CheckMultiTiled;
    const Builder& kBuilder = pkMap->GetTerrainBuilder();
    const Map::Plot::Instance* pkEast = pkMap->GetAdjacentPlot(pkPlot->GetX(), pkPlot->GetY(), static_cast<DirectionTypes>(1));
    if (pkEast && kBuilder.CanHaveFeature(pkEast, Builder::FeatureParam(eFeatureType, static_cast<DirectionTypes>(-1)),
                                          CheckMultiTiled(decltype(CheckMultiTiled::bValue)::False))) {
        if (pOutputPlotList) {
            const int iIndex = pkEast->GetIndex();
            pOutputPlotList->push_back(iIndex);
        }
        return PlacementResult::CUSTOM_PLACEMENT_RULE_SUCCEEDED;
    }
    return PlacementResult::CUSTOM_PLACEMENT_RULE_FAILED;
}

// Linux XP2 RVA 0x2d73930
PlacementResult GetCustomPlacementPlots(
        const Map::Instance* pkMap, const Map::Plot::Instance* pkPlot, FeatureTypes eFeatureType,
        const char* szCustomPlacementType, PlotIndexArray* pOutputPlotList, ResultsType* pResults) {
    if (szCustomPlacementType) {
        if (String::Equals(szCustomPlacementType, "PLACEMENT_TORRES_DEL_PAINE") ||
            String::Equals(szCustomPlacementType, "PLACEMENT_YOSEMITE"))
            return GetCustomPlacementPlots_Horizontal2(pkMap, pkPlot, eFeatureType, pOutputPlotList, pResults);
        // The game names these rules but has no custom placement for them.
        if (String::Equals(szCustomPlacementType, "PLACEMENT_CLIFFS_DOVER") ||
            String::Equals(szCustomPlacementType, "PLACEMENT_GIANTS_CAUSEWAY") ||
            String::Equals(szCustomPlacementType, "PLACEMENT_RORAIMA") ||
            String::Equals(szCustomPlacementType, "PLACEMENT_ZHANGYE_DANXIA") ||
            String::Equals(szCustomPlacementType, "PLACEMENT_PIOPIOTAHI") ||
            String::Equals(szCustomPlacementType, "PLACEMENT_PAITITI"))
            return PlacementResult::NO_CUSTOM_PLACEMENT_RULE;
    }
    return PlacementResult::NO_CUSTOM_PLACEMENT_RULE;
}

} // namespace GameCore::WorldBuilder::Terrain
