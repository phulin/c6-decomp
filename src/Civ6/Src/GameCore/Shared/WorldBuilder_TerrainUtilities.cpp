#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Reconstruction/inc/GameCore/WorldBuilder/Terrain/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"

namespace Platform { int strcmp(const char*, const char*); }

namespace String {

// Linux XP2 RVA 0x2d73a10
static bool Equals(const char* left, const char* right) { return Platform::strcmp(left, right) == 0; }

} // namespace String

namespace GameCore::WorldBuilder::Terrain {

// The feature covers this plot and its eastern neighbour.
// Linux XP2 RVA 0x2d73a20
static PlacementResult GetCustomPlacementPlots_Horizontal2(
        const GameCore::Map::Instance* pkMap, const GameCore::Map::Plot::Instance* pkPlot, FeatureTypes eFeatureType,
        PlotIndexArray* pOutputPlotList, ResultsType*) {
    using Builder = GameCore::Map::Terrain::Builder;
    using CheckMultiTiled = Builder::FeatureCheckOptions::CheckMultiTiled;
    const Builder& kBuilder = pkMap->GetTerrainBuilder();
    const GameCore::Map::Plot::Instance* pkEast = pkMap->GetAdjacentPlot(pkPlot->GetX(), pkPlot->GetY(), static_cast<DirectionTypes>(1));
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
        const GameCore::Map::Instance* pkMap, const GameCore::Map::Plot::Instance* pkPlot, FeatureTypes eFeatureType,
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
