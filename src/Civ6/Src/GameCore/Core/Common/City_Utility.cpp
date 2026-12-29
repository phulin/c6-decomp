#include "Civ6/Src/GameCore/Core/Common/City_Utility.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/WrapCoordDifference.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Coordinates.inl"

namespace GameCore::City {

// Linux XP2 RVA 0x28c9030
int CityHexspace::GetCityIndexFromPlot(const GameCore::City::Instance * pCity, GameCore::PlotCoord kPlotLocation) {
    const GameCore::Map::Instance & kMap = GameCore::Map::Get();
    return GetCityIndexFromPlot(pCity->GetLocation(), kPlotLocation, kMap.GetGridWidth(),
        kMap.GetGridHeight(), kMap.IsWrapX(), kMap.IsWrapY());
}

// Linux XP2 RVA 0x28c90d0
int CityHexspace::GetCityIndexFromPlot(GameCore::PlotCoord kCityLocation, GameCore::PlotCoord kPlotLocation,
    int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY) {
    const int iDX = kPlotLocation.x - kCityLocation.x;
    const int iWrappedDX = GameCore::Map::WrapCoordDifference(iDX, static_cast<uint>(iMapWidth), bWrapX);
    const int iDY = kPlotLocation.y - kCityLocation.y;
    int iWrappedDY = GameCore::Map::WrapCoordDifference(iDY, static_cast<uint>(iMapHeight), bWrapY);
    const int iCityHexX = GameCore::Map::Hexspace::PlotXToX(kCityLocation);
    const int iPlotHexX = GameCore::Map::Hexspace::PlotXToX(kCityLocation.x + iWrappedDX,
        kCityLocation.y + iWrappedDY) - iCityHexX;
    int iWrappedHexX = GameCore::Map::WrapCoordDifference(iPlotHexX, static_cast<uint>(iMapWidth), bWrapX);
    const int iDistance = GameCore::Map::Hexspace::Distance(iWrappedHexX, iWrappedDY);
    if (iDistance > 4) return -1;
    const uint uiRow = static_cast<uint>(iWrappedHexX + 4);
    const uint uiColumn = static_cast<uint>(iWrappedDY + 4);
    return m_aaiXYCityPlot[uiRow][uiColumn];
}

// Linux XP2 RVA 0x28c9190
int CityHexspace::GetCityIndexFromPlot(const GameCore::City::Instance * pCity,
    const GameCore::Map::Plot::Instance * pPlot) {
    const GameCore::Map::Instance & kMap = GameCore::Map::Get();
    return GetCityIndexFromPlot(pCity->GetLocation(), pPlot->GetLocation(), kMap.GetGridWidth(),
        kMap.GetGridHeight(), kMap.IsWrapX(), kMap.IsWrapY());
}

// Linux XP2 RVA 0x28c9230
const GameCore::Map::Plot::Instance * CityHexspace::GetPlotFromCityIndex(const GameCore::City::Instance * pCity,
    int iIndex) {
    return GetPlotFromCenterLocation(pCity->GetLocation(), iIndex);
}

// Linux XP2 RVA 0x28c9260
const GameCore::Map::Plot::Instance * CityHexspace::GetPlotFromCenterLocation(GameCore::PlotCoord kCityLocation,
    int iIndex) {
    if (!kCityLocation.IsValid()) return nullptr;
    const GameCore::Map::Instance & kMap = GameCore::Map::Get();
    if ((iIndex < 0 || iIndex >= static_cast<int>(GetNumPlots()))) return nullptr;
    const int iDeltaHexX = m_aiCityPlotX[iIndex];
    const int iDeltaHexY = m_aiCityPlotY[iIndex];
    const int iCityHexX = GameCore::Map::Hexspace::PlotXToX(kCityLocation);
    const int iPlotHexX = iCityHexX + iDeltaHexX;
    const int iPlotY = kCityLocation.y + iDeltaHexY;
    int iGridWidth;
    int iGridHeight;
    bool bWrapX;
    bool bWrapY;
    int iWrappedPlotX;
    int iWrappedPlotY;
    return kMap.GetPlot((iGridWidth = kMap.GetGridWidth(),
        iGridHeight = kMap.GetGridHeight(), bWrapX = kMap.IsWrapX(), bWrapY = kMap.IsWrapY(),
        iWrappedPlotX = GameCore::Map::CoordRange(GameCore::Map::Hexspace::XToPlotX(iPlotHexX, iPlotY), iGridWidth, bWrapX),
        iWrappedPlotY = GameCore::Map::CoordRange(iPlotY, iGridHeight, bWrapY),
        iWrappedPlotX < 0 || iWrappedPlotY >= iGridHeight || iWrappedPlotX >= iGridWidth || iWrappedPlotY < 0
            ? GameCore::PlotCoord()
            : GameCore::PlotCoord(iWrappedPlotX, iWrappedPlotY)));
}

// Linux XP2 RVA 0x28c9370
GameCore::Map::Plot::Instance * CityHexspace::EditPlotFromCityIndex(const GameCore::City::Instance * pCity,
    int iIndex) {
    return EditPlotFromCenterLocation(pCity->GetLocation(), iIndex);
}

// Linux XP2 RVA 0x28c93a0
GameCore::Map::Plot::Instance * CityHexspace::EditPlotFromCenterLocation(GameCore::PlotCoord kCityLocation,
    int iIndex) {
    if (!kCityLocation.IsValid()) return nullptr;
    GameCore::Map::Instance & kMap = GameCore::Map::Edit();
    if ((iIndex < 0 || iIndex >= static_cast<int>(GetNumPlots()))) return nullptr;
    const int iDeltaHexX = m_aiCityPlotX[iIndex];
    const int iDeltaHexY = m_aiCityPlotY[iIndex];
    const int iCityHexX = GameCore::Map::Hexspace::PlotXToX(kCityLocation);
    const int iPlotHexX = iCityHexX + iDeltaHexX;
    const int iPlotY = kCityLocation.y + iDeltaHexY;
    int iGridWidth;
    int iGridHeight;
    bool bWrapX;
    bool bWrapY;
    int iWrappedPlotX;
    int iWrappedPlotY;
    return kMap.EditPlot((iGridWidth = kMap.GetGridWidth(),
        iGridHeight = kMap.GetGridHeight(), bWrapX = kMap.IsWrapX(), bWrapY = kMap.IsWrapY(),
        iWrappedPlotX = GameCore::Map::CoordRange(GameCore::Map::Hexspace::XToPlotX(iPlotHexX, iPlotY), iGridWidth, bWrapX),
        iWrappedPlotY = GameCore::Map::CoordRange(iPlotY, iGridHeight, bWrapY),
        iWrappedPlotX < 0 || iWrappedPlotY >= iGridHeight || iWrappedPlotX >= iGridWidth || iWrappedPlotY < 0
            ? GameCore::PlotCoord()
            : GameCore::PlotCoord(iWrappedPlotX, iWrappedPlotY)));
}

// Offsets of each city plot from the center, ordered by ring.
int CityHexspace::m_aiCityPlotX[61] = {
    0,
    0, 1, 1, 0, -1, -1,
    0, 1, 2, 2, 2, 1, 0, -1, -2, -2, -2, -1,
    0, 1, 2, 3, 3, 3, 3, 2, 1, 0, -1, -2, -3, -3, -3, -3, -2, -1,
    0, 1, 2, 3, 4, 4, 4, 4, 4, 3, 2, 1, 0, -1, -2, -3, -4, -4, -4, -4, -4, -3, -2, -1,
};

int CityHexspace::m_aiCityPlotY[61] = {
    0,
    1, 0, -1, -1, 0, 1,
    2, 1, 0, -1, -2, -2, -2, -1, 0, 1, 2, 2,
    3, 2, 1, 0, -1, -2, -3, -3, -3, -3, -2, -1, 0, 1, 2, 3, 3, 3,
    4, 3, 2, 1, 0, -1, -2, -3, -4, -4, -4, -4, -4, -3, -2, -1, 0, 1, 2, 3, 4, 4, 4, 4,
};

// City plot index by column and row, or -1 outside the city.
int CityHexspace::m_aaiXYCityPlot[9][9] = {
    {-1, -1, -1, -1, 53, 54, 55, 56, 57},
    {-1, -1, -1, 52, 31, 32, 33, 34, 58},
    {-1, -1, 51, 30, 15, 16, 17, 35, 59},
    {-1, 50, 29, 14, 5, 6, 18, 36, 60},
    {49, 28, 13, 4, 0, 1, 7, 19, 37},
    {48, 27, 12, 3, 2, 8, 20, 38, -1},
    {47, 26, 11, 10, 9, 21, 39, -1, -1},
    {46, 25, 24, 23, 22, 40, -1, -1, -1},
    {45, 44, 43, 42, 41, -1, -1, -1, -1},
};

// Linux XP2 RVA 0x28c94b0
const GameCore::Map::Plot::Instance * CityHexspace::FindClosestCityPlot(const GameCore::City::Instance & kCity,
    GameCore::PlotCoord kToLocation) {
    if (!kToLocation.IsValid()) return nullptr;
    const GameCore::Map::Instance & kMap = GameCore::Map::Get();
    const GameCore::PlayerTypes ePlayer = kCity.GetOwner();
    const int iNumPlotsAroundCity = GetNumPlots();
    const GameCore::Map::Plot::Instance * pkClosestPlot = nullptr;
    int iClosestDistance = 0x7fffffff;
    for (int iI = 0; iI < iNumPlotsAroundCity; ++iI) {
        const GameCore::Map::Plot::Instance * pPlot = GetPlotFromCityIndex(&kCity, iI);
        if (pPlot && pPlot->GetOwner() == ePlayer) {
            const int iDist = kMap.GetPlotDistance(kToLocation, pPlot->GetLocation());
            if (iDist < iClosestDistance) {
                iClosestDistance = iDist;
                pkClosestPlot = pPlot;
            }
        }
    }
    return pkClosestPlot;
}

// Linux XP2 RVA 0x28c9590
GameCore::Map::Plot::Instance * CityHexspace::EditClosestCityPlot(const GameCore::City::Instance & kCity,
    GameCore::PlotCoord kToLocation) {
    if (!kToLocation.IsValid()) return nullptr;
    const GameCore::Map::Instance & kMap = GameCore::Map::Get();
    const int iNumPlotsAroundCity = GetNumPlots();
    GameCore::Map::Plot::Instance * pkClosestPlot = nullptr;
    int iClosestDistance = 0x7fffffff;
    for (int iI = 0; iI < iNumPlotsAroundCity; ++iI) {
        GameCore::Map::Plot::Instance * pPlot = EditPlotFromCityIndex(&kCity, iI);
        if (pPlot) {
            const int iDist = kMap.GetPlotDistance(kToLocation, pPlot->GetLocation());
            if (iDist < iClosestDistance) {
                iClosestDistance = iDist;
                pkClosestPlot = pPlot;
            }
        }
    }
    return pkClosestPlot;
}

} // namespace GameCore::City
