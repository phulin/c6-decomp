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
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"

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
