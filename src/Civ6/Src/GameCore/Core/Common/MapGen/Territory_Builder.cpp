#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Builder.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Reconstruction/src/GameCore/Map/HexPlot.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.parts/Container.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Builder.parts/OceanSplitter.inl"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "EASTL/sort.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/DynamicHexGrid.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/HexGridData.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/SquareGridIndex.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/SquareGridPolicyX_OptionalWrapX.inl"
#include "CivTech/Libs/Platform/Common/Platform_dprintf.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/HeapAllocator.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Platform/Common/Platform_Time.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.inl"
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
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.parts/FeatureLayout.auto.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Container.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.parts/Instance.auto.inl"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Builder.parts/OceanSplitter.hpp"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "CivTech/Libs/Types/Types_Array.parts/DynamicArray.inl"
inline void GameCore::Map::Territory::OceanSplitter::SetFloodfillSeedLocation(
    uint nPosition, HEXVec_i hiSeed, MarkGrid& kGrid, uint8 mMark) {
    m_aStack[nPosition].hiPos = hiSeed;
    m_aStack[nPosition].iDistance = 0;
    kGrid.GetValue(hiSeed).mMark = mMark;
}
inline uint GameCore::Map::Territory::OceanSplitter::ReplaceMark(
    MarkGrid& kGrid, uint8 mOldMark, uint8 mNewMark) {
    const FGXInt2 dimensions = m_pMap->GetGridDimensions();
    uint count = 0;
    for (int y = 0; y < dimensions.j; ++y) {
        for (int x = 0; x < dimensions.i; ++x) {
            if (kGrid.GetValueFromIndex(x, y).mMark != mOldMark) continue;
            kGrid.SetValueFromIndex(x, y, MarkData(mNewMark));
            ++count;
        }
    }
    return count;
}
inline GameCore::Map::Territory::OceanSplitter::OceanSplitter(GameCore::Map::Territory::Builder* pBuilder)
    : m_pBuilder(pBuilder), m_kTerrainGrid(), m_kTempGridA(), m_kTempGridB(),
      m_aStack(Platform::HeapAllocator<0, 0>()),
      m_aSingularPoints(Platform::HeapAllocator<0, 0>()) {
    m_pMap = &pBuilder->EditParent();
    const FGXInt2 dimensions = m_pMap->GetGridDimensions();
    const bool wrapX = m_pMap->IsWrapX();
    m_kTerrainGrid.Resize(dimensions);
    m_kTerrainGrid.SetWrapX(wrapX);
    m_kTempGridA.Resize(dimensions);
    m_kTempGridA.SetWrapX(wrapX);
    m_kTempGridB.Resize(dimensions);
    m_kTempGridB.SetWrapX(wrapX);
    m_aStack.resize(static_cast<size_t>(static_cast<std::int64_t>(dimensions.j) * dimensions.i));
    m_aSingularPoints.resize(static_cast<size_t>(static_cast<std::int64_t>(dimensions.j) * dimensions.i));
}
inline uint GameCore::Map::Territory::OceanSplitter::AppendFloodfillSeedLocationsFromMarkBoundary(
    uint nStartPosition, uint8 mFirstMark, uint8 mSecondMark, MarkGrid& kGrid, uint8 mMark) {
    const FGXInt2 dimensions = kGrid.GetDims();
    FGXInt2 position;
    position.j = 0;
    for (; position.j < dimensions.j; ++position.j) {
        position.i = 0;
        for (; position.i < dimensions.i; ++position.i) {
            if (kGrid.GetValue(position).mMark != mFirstMark) continue;
            HEXVec_i hex = kGrid.ToHexFromGrid(position);
            for (uint direction = 0; direction < 6; ++direction) {
                const HEXVec_i& translation = HEXVec_i::TRANSLATIONS[direction];
                HEXVec_i neighbor(hex.i + translation.i, hex.j + translation.j,
                                  hex.k + translation.k);
                const FGXInt2 neighborPosition = kGrid.ToGridFromHex(neighbor);
                if (!kGrid.IsPositionValid(neighborPosition)) continue;
                if (kGrid.GetValue(neighborPosition).mMark != mSecondMark) continue;
                m_aStack[nStartPosition].hiPos = hex;
                m_aStack[nStartPosition].iDistance = 0;
                ++nStartPosition;
                kGrid.GetValue(position).mMark = mMark;
                break;
            }
        }
    }
    return nStartPosition;
}
inline bool GameCore::Map::Territory::OceanSplitter::FindMark(
    HEXVec_i& hOut, const MarkGrid& kGrid, uint8 mMark) {
    const FGXInt2 dimensions = kGrid.GetDims();
    FGXInt2 position;
    position.j = 0;
    for (; position.j < dimensions.j; ++position.j) {
        position.i = 0;
        for (; position.i < dimensions.i; ++position.i) {
            if (kGrid.GetValue(position).mMark == mMark) {
                hOut = kGrid.ToHexFromGrid(position);
                return true;
            }
        }
    }
    return false;
}
inline uint GameCore::Map::Territory::OceanSplitter::CountMark(const MarkGrid& kGrid, uint mMark) {
    const FGXInt2 dimensions = kGrid.GetDims();
    FGXInt2 position;
    position.j = 0;
    uint count = 0;
    for (; position.j < dimensions.j; ++position.j) {
        position.i = 0;
        for (; position.i < dimensions.i; ++position.i) {
            if (kGrid.GetValue(position).mMark == mMark) ++count;
        }
    }
    return count;
}
inline uint GameCore::Map::Territory::OceanSplitter::ExecuteFloodfillWithRange(
    MarkGrid& kGrid, uint nSeedLocations, int iMaxDistance, uint8 mOld) {
    uint iStart = 0;
    uint iEnd = nSeedLocations;
    while (iEnd > iStart) {
        const FloodFillNode& kCurr = m_aStack[iStart];
        const HEXVec_i hiCurr = kCurr.hiPos;
        FGXInt2 i2Curr = kGrid.ToGridFromHex(hiCurr);
        ++iStart;
        if (kCurr.iDistance + 1 >= iMaxDistance) break;
        for (uint i = 0; i < 6; ++i) {
            const HEXVec_i& translation = HEXVec_i::TRANSLATIONS[i];
            HEXVec_i hiNeighbor(hiCurr.i + translation.i, hiCurr.j + translation.j,
                                hiCurr.k + translation.k);
            FGXInt2 i2Neighbor = kGrid.ToGridFromHex(hiNeighbor);
            if (!kGrid.IsPositionValid(i2Neighbor)) continue;
            MarkData& kCell = kGrid.GetValue(i2Neighbor);
            if (kCell.mMark != mOld) continue;
            kCell.mMark = kGrid.GetValue(i2Curr).mMark;
            m_aStack[iEnd].hiPos = hiNeighbor;
            m_aStack[iEnd].iDistance = kCurr.iDistance + 1;
            ++iEnd;
        }
    }
    return iEnd;
}
inline uint GameCore::Map::Territory::OceanSplitter::ExecuteFloodfill(
    MarkGrid& kGrid, uint nSeedLocations, uint8 mOld) {
    uint iStart = 0;
    uint iEnd = nSeedLocations;
    while (iEnd > iStart) {
        const FloodFillNode& kCurr = m_aStack[iStart];
        const HEXVec_i hiCurr = kCurr.hiPos;
        FGXInt2 i2Curr = kGrid.ToGridFromHex(hiCurr);
        ++iStart;
        for (uint i = 0; i < 6; ++i) {
            const HEXVec_i& translation = HEXVec_i::TRANSLATIONS[i];
            HEXVec_i hiNeighbor(hiCurr.i + translation.i, hiCurr.j + translation.j,
                                hiCurr.k + translation.k);
            FGXInt2 i2Neighbor = kGrid.ToGridFromHex(hiNeighbor);
            if (!kGrid.IsPositionValid(i2Neighbor)) continue;
            MarkData& kCell = kGrid.GetValue(i2Neighbor);
            if (kCell.mMark != mOld) continue;
            kCell.mMark = kGrid.GetValue(i2Curr).mMark;
            m_aStack[iEnd].hiPos = hiNeighbor;
            m_aStack[iEnd].iDistance = kCurr.iDistance + 1;
            ++iEnd;
        }
    }
    return iEnd;
}
inline uint GameCore::Map::Territory::OceanSplitter::FindSingularPoints(
    MarkGrid& kGrid, uint nSeedLocations, uint8 mOld) {
    uint iSingularPoints = 0;
    uint iStart = 0;
    uint iEnd = nSeedLocations;
    while (iEnd > iStart) {
        const FloodFillNode& kCurr = m_aStack[iStart];
        const HEXVec_i hiCurr = kCurr.hiPos;
        FGXInt2 i2Curr = kGrid.ToGridFromHex(hiCurr);
        ++iStart;
        uint iAddedNeighbors = 0;
        for (uint i = 0; i < 6; ++i) {
            const HEXVec_i& translation = HEXVec_i::TRANSLATIONS[i];
            HEXVec_i hiNeighbor(hiCurr.i + translation.i, hiCurr.j + translation.j,
                                hiCurr.k + translation.k);
            FGXInt2 i2Neighbor = kGrid.ToGridFromHex(hiNeighbor);
            if (!kGrid.IsPositionValid(i2Neighbor)) continue;
            MarkData& kCell = kGrid.GetValue(i2Neighbor);
            if (kCell.mMark != mOld) continue;
            kCell.mMark = kGrid.GetValue(i2Curr).mMark;
            m_aStack[iEnd].hiPos = hiNeighbor;
            m_aStack[iEnd].iDistance = kCurr.iDistance + 1;
            ++iEnd;
            ++iAddedNeighbors;
        }
        if (!iAddedNeighbors && kCurr.iDistance > 0) {
            m_aSingularPoints[iSingularPoints] = kCurr;
            ++iSingularPoints;
        }
    }
    return iSingularPoints;
}
inline void GameCore::Map::Territory::OceanSplitter::BuildTerritoryFromMark(
    const MarkGrid& kGrid, uint8 mMark, bool bIsSea) {
    const GameCore::TerrainClassTypes terrainClass =
        GameCore::Types::GetIndex(GameCore::TerrainClassTypes::TERRAIN_CLASS_WATER);
    GameCore::Map::Territory::Container& container =
        GameCore::Map::Territory::Container::Edit(m_pMap);
    GameCore::Map::Territory::Instance* territory = container.Add();
    territory->Initialize(territory->GetID(), terrainClass);
    territory->SetIsSea(bIsSea);
    const FGXInt2 dimensions = m_pMap->GetGridDimensions();
    for (int y = 0; y < dimensions.j; ++y) {
        for (int x = 0; x < dimensions.i; ++x) {
            if (kGrid.GetValueFromIndex(x, y).mMark != mMark) continue;
            GameCore::PlotCoord plot(x, y);
            m_pBuilder->AddPlotToTerritory(&container, territory, plot);
        }
    }
}
namespace GameCore::Map::Territory {
inline OceanSplitter::~OceanSplitter() {}
}

#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/PackedCoord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNodeCacheData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/GridPolicy_Base.auto.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/SquareGridPolicyX_OptionalWrapX.auto.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/Allocator.auto.inl"
#include "Reconstruction/auto/Platform/Functions.inl"
#include "CivTech/Libs/Platform/Common/Platform_Time.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Builder.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.parts/Instance.auto.inl"

// Use the existing instantiation in Platform/StaticHeapAllocator.cpp for the water region vector.

// Linux XP2 RVA 0x2d1a340
void GameCore::Map::Territory::Builder::RegisterComponent(
    const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = GameCore::Map::EditInstance().RegisterComponent(pszComponentID, kFunc);
}

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d1a3b0
GameCore::Map::Territory::Builder * Builder::CreateComponent(GameCore::Map::IInstance * owner) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_CORE_COMMON_MAP_GEN("Territory_Builder.cpp"),
        29, 0x33, 0) Builder(owner);
}

// Linux XP2 RVA 0x2d1a4e0
void Builder::Initialize(GameCore::Map::IInstance * pkParent) {
    m_pkParent = pkParent;
    if (!GetParent().GetPlotCount()) return;

    if (m_pkTerritoryFinder) {
        if (m_pkTerritoryFinder->GetWidth() != m_pkParent->GetGridWidth() ||
            m_pkTerritoryFinder->GetHeight() != m_pkParent->GetGridHeight()) {
            delete m_pkTerritoryFinder;
            m_pkTerritoryFinder = nullptr;
        } else {
            m_pkTerritoryFinder->SetWrap(m_pkParent->IsWrapX(), m_pkParent->IsWrapY());
            m_pkTerritoryFinder->ForceReset();
        }
    }

    if (!m_pkTerritoryFinder) {
        m_pkTerritoryFinder = new GameCore::Pathfinder::Instance;
        GameCore::Pathfinder::InitializationParameters kParams;
        kParams.iColumns = m_pkParent->GetGridWidth();
        kParams.iRows = m_pkParent->GetGridHeight();
        kParams.bWrapX = m_pkParent->IsWrapX();
        kParams.bWrapY = m_pkParent->IsWrapY();
        kParams.IsPathDestDelegate = fastdelegate::MakeDelegate(this, &Builder::PathDest);
        kParams.ValidDelegate = fastdelegate::MakeDelegate(this, &Builder::TerritoryValid);
        kParams.NotifyListDelegate = fastdelegate::MakeDelegate(this, &Builder::JoinTerritory);
        m_pkTerritoryFinder->Initialize(kParams);
    }

    m_MapGenerationCompleteSignal.Unsubscribe();
    m_MapGenerationCompleteSignal = EditParent().GetGame()->GetSignals().OnMapGenerationComplete.Subscribe(
        GameCore::Message::Slot<Builder, void, GameCore::Configuration::MapSourceTypes>(
            this, &Builder::OnMapGenerationComplete));
}

} // namespace GameCore::Map::Territory

namespace GameCore::Map {

// Linux XP2 RVA 0x2d1a8f0
void Territory::Builder::Uninitialize() {
    m_MapGenerationCompleteSignal.Unsubscribe();
}

} // namespace GameCore::Map

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d1a730
int Builder::PathDest(int iToX, int iToY, const void *, GameCore::Pathfinder::Instance * pkFinder) {
    if (pkFinder->GetDestX() == iToX) {
        if (pkFinder->GetDestY() == iToY) return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2d1a770
int Builder::TerritoryValid(GameCore::Pathfinder::WorkingNode * parent,
                            GameCore::Pathfinder::WorkingNode * node,
                            int,
                            const void *,
                            GameCore::Pathfinder::Instance *) {
    const GameCore::PlotCoord kPlotCoord(node->m_iX, node->m_iY);
    const GameCore::Map::Territory::Container & kTerritoryContainer = Container::Get(GetParent());
    if (kTerritoryContainer.GetAtPlot(kPlotCoord)) return 0;
    if (!parent) return 1;

    const GameCore::Map::Instance & kMap = GetParent();
    const GameCore::TerrainClassTypes eParentType =
        kMap.GetPlotUnchecked(parent->m_iX, parent->m_iY)->GetTerrainClassType();
    const GameCore::TerrainClassTypes eChildType =
        kMap.GetPlotUnchecked(node->m_iX, node->m_iY)->GetTerrainClassType();
    return eParentType == eChildType;
}

// Linux XP2 RVA 0x2d1a830
int Builder::JoinTerritory(GameCore::Pathfinder::WorkingNode *,
                           GameCore::Pathfinder::WorkingNode * node,
                           int data,
                           const void *,
                           GameCore::Pathfinder::Instance *) {
    if (data == 3) {
        const GameCore::PlotCoord kPlotCoord(node->m_iX, node->m_iY);
        GameCore::Map::Territory::Container & kTerritoryContainer = Container::Edit(EditParent());
        AddPlotToTerritory(&kTerritoryContainer, m_pkBuildTerritory, kPlotCoord);
    }
    return 1;
}

// Linux XP2 RVA 0x2d1a8b0
void Builder::OnMapGenerationComplete(GameCore::Configuration::MapSourceTypes eSourceType) {
    if (eSourceType != static_cast<GameCore::Configuration::MapSourceTypes>(0x19a71e52) &&
        eSourceType != static_cast<GameCore::Configuration::MapSourceTypes>(0x1386bf43)) return;
    GameCore::Map::Territory::Container & kTerritories = Container::Edit(EditParent());
    if (kTerritories.GetCount() == 0) Recalculate();
}

// Linux XP2 RVA 0x2d1a940
void Builder::Calculate() {
    {
        Platform::SimpleTimer kTimer;
        BuildBodiesOfWater();
        Platform::dprintf("Territory::Builder::BuildBodiesOfWater() took %0.3fms\n", kTimer.Peek() * 1000.0);
    }

    const int iPlotCount = m_pkParent->GetPlotCount();
    m_pkTerritoryFinder->SetValidDelegate(fastdelegate::MakeDelegate(this, &Builder::TerritoryValid));
    m_pkTerritoryFinder->SetNotifyListDelegate(fastdelegate::MakeDelegate(this, &Builder::JoinTerritory));
    GameCore::Map::Territory::Container & kTerritoryContainer = Container::Edit(EditParent());

    for (int iI = 0; iI < iPlotCount; ++iI) {
        GameCore::Map::Plot::Instance * pLoopPlot = m_pkParent->EditPlotUnchecked(iI);
        if (!pLoopPlot) continue;

        GameCore::Map::Territory::Instance * pTerritory = kTerritoryContainer.EditAtPlot(iI);
        if (!pTerritory) {
            pTerritory = kTerritoryContainer.Add();
            pTerritory->Initialize(pTerritory->GetID(), pLoopPlot->GetTerrainClassType());
            kTerritoryContainer.SetAtPlot(iI, pTerritory);
            m_pkBuildTerritory = pTerritory;
            m_pkTerritoryFinder->GeneratePath(pLoopPlot->GetX(), pLoopPlot->GetY(), -1, -1, 0, false);
            GameCore::Map::Territory::Boundaries boundaries;
            boundaries.m_iEastEdge = pLoopPlot->GetX();
            boundaries.m_iWestEdge = pLoopPlot->GetX();
            boundaries.m_iNorthEdge = pLoopPlot->GetY();
            boundaries.m_iSouthEdge = pLoopPlot->GetY();
            pTerritory->SetBoundaries(boundaries);
        } else {
            GameCore::Map::Territory::Boundaries boundaries = pTerritory->GetBoundaries();
            const int iX = pLoopPlot->GetX();
            const int iY = pLoopPlot->GetY();
            if (iX < boundaries.m_iWestEdge) boundaries.m_iWestEdge = iX;
            else if (iX > boundaries.m_iEastEdge) boundaries.m_iEastEdge = iX;
            else if (iY < boundaries.m_iSouthEdge) boundaries.m_iSouthEdge = iY;
            else if (iY > boundaries.m_iNorthEdge) boundaries.m_iNorthEdge = iY;
            pTerritory->SetBoundaries(boundaries);
        }
    }
}

// Linux XP2 RVA 0x2d1abc0
void Builder::BuildBodiesOfWater() {
    struct CachedPlotData {
        int iLandmassID;
    };
    using DynamicCachedPlotGrid = Hex::DynamicHexGrid<
        Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0>>;
    struct WaterRegion {
        int iLandmassID;
        int iPlotCount;
    };

    const FGXInt2 i2Dims = m_pkParent->GetGridDimensions();
    DynamicCachedPlotGrid kPlotCache;
    kPlotCache.Resize(i2Dims);
    kPlotCache.SetWrapX(m_pkParent->IsWrapX());

    {
        FGXInt2 i2Curr;
        for (i2Curr.j = 0; i2Curr.j < i2Dims.j; ++i2Curr.j) {
            for (i2Curr.i = 0; i2Curr.i < i2Dims.i; ++i2Curr.i) {
                const HEXVec_i hiPos = kPlotCache.ToHexFromGrid(i2Curr);
                const auto * pPlot = m_pkParent->GetPlot(hiPos);
                if (pPlot->IsWater()) {
                    const GameCore::Map::Landmass::Instance * pLandmass = pPlot->GetLandmass();
                    CachedPlotData & rValue = kPlotCache.GetValue(i2Curr);
                    rValue.iLandmassID = pLandmass->GetID();
                } else {
                    CachedPlotData & rValue = kPlotCache.GetValue(i2Curr);
                    rValue.iLandmassID = -1;
                }
            }
        }
    }

    ::Types::Vector<WaterRegion, ::Types::LinearAlloc::DefaultInline<WaterRegion, 16, 1, 0>> aWaterRegions;
    {
        GameCore::Map::IInstance * pMap = &EditParent();
        const GameCore::Map::Landmass::Container & kLandmasses = pMap->GetLandmasses();
        for (const GameCore::Map::Landmass::Instance & kLandmass : kLandmasses.GetLandmasses()) {
            if (kLandmass.IsWater()) {
                if (kLandmass.IsLake()) {
                    const int iLandmassID = kLandmass.GetID();
                    const GameCore::TerrainClassTypes eWaterClassType =
                        GameCore::Types::GetIndex(GameCore::TerrainClassTypes::TERRAIN_CLASS_WATER);
                    GameCore::Map::Territory::Container & kTerritoryContainer = Container::Edit(pMap);
                    GameCore::Map::Territory::Instance * pNewTerritory = kTerritoryContainer.Add();
                    pNewTerritory->Initialize(pNewTerritory->GetID(), eWaterClassType);
                    pNewTerritory->SetIsLake(true);
                    const FGXInt2 i2Dims = pMap->GetGridDimensions();
                    for (int j = 0; j < i2Dims.j; ++j) {
                        for (int i = 0; i < i2Dims.i; ++i) {
                            if (kPlotCache.GetValueFromIndex(i, j).iLandmassID != iLandmassID) continue;
                            const GameCore::PlotCoord kPlotCoord(i, j);
                            AddPlotToTerritory(&kTerritoryContainer, pNewTerritory, kPlotCoord);
                        }
                    }
                } else {
                    WaterRegion & rNewRegion = aWaterRegions.emplace_back();
                    rNewRegion.iLandmassID = kLandmass.GetID();
                    rNewRegion.iPlotCount = kLandmass.GetPlotCount();
                }
            }
        }

        const auto kComparator = [](const WaterRegion & lhs, const WaterRegion & rhs) {
            return lhs.iPlotCount > rhs.iPlotCount;
        };
        eastl::sort(aWaterRegions.begin(), aWaterRegions.end(), kComparator);
        for (const WaterRegion & kWaterRegion : aWaterRegions)
            Platform::dprintf("[BuildBodiesOfWater] WaterRegion %i has %i plots\n",
                              kWaterRegion.iLandmassID, kWaterRegion.iPlotCount);
    }

    GameCore::Map::Territory::OceanSplitter kSplitter(this);
    for (const WaterRegion & kWaterRegion : aWaterRegions) {
        const bool bSuccess = kSplitter.SubdivideLandmassIntoTerritories(kWaterRegion.iLandmassID);
        if (!bSuccess) {
            GameCore::Map::IInstance * pMap = &EditParent();
            const int iLandmassID = kWaterRegion.iLandmassID;
            const GameCore::TerrainClassTypes eWaterClassType =
                GameCore::Types::GetIndex(GameCore::TerrainClassTypes::TERRAIN_CLASS_WATER);
            GameCore::Map::Territory::Container & kTerritoryContainer = Container::Edit(pMap);
            GameCore::Map::Territory::Instance * pNewTerritory = kTerritoryContainer.Add();
            pNewTerritory->Initialize(pNewTerritory->GetID(), eWaterClassType);
            pNewTerritory->SetIsSea(true);
            const FGXInt2 i2Dims = pMap->GetGridDimensions();
            for (int j = 0; j < i2Dims.j; ++j) {
                for (int i = 0; i < i2Dims.i; ++i) {
                    if (kPlotCache.GetValueFromIndex(i, j).iLandmassID != iLandmassID) continue;
                    const GameCore::PlotCoord kPlotCoord(i, j);
                    AddPlotToTerritory(&kTerritoryContainer, pNewTerritory, kPlotCoord);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2d1b300
void Builder::AddPlotToTerritory(GameCore::Map::Territory::Container * pContainer,
                                 GameCore::Map::Territory::Instance * pTerritory,
                                 GameCore::PlotCoord kPlotCoord) const {
    if (pContainer->GetAtPlot(kPlotCoord)) return;
    pContainer->SetAtPlot(kPlotCoord, pTerritory);
    pTerritory->ChangePlotCount(1);
    pTerritory->ChangeCentroid(kPlotCoord);

    const GameCore::Map::Plot::Instance * pkPlot = m_pkParent->GetPlotUnchecked(kPlotCoord);
    if (pkPlot->IsCoastalLand(-1)) {
        pTerritory->ChangeCoastalPlotCount(1);
        if (pkPlot->IsHills() || pkPlot->IsMountain())
            pTerritory->ChangeCoastalHillMountainCount(1);
    }
    if (pkPlot->IsNEOfRiver() || pkPlot->IsWOfRiver() || pkPlot->IsNWOfRiver())
        pTerritory->ChangeRiverEdgeCount(1);

    if (pkPlot->IsNaturalWonder()) {
        const GameCore::Map::FeatureLayout * pkFeatureLayout = pkPlot->GetFeatureLayout();
        if (!pkFeatureLayout || pkPlot->GetIndex() == pkFeatureLayout->GetLowestPlotIndex()) {
            pTerritory->ChangeNaturalWonderCount(1);
            pTerritory->ChangeFeatureCount(pkPlot->GetFeatureType(), 1);
        }
    } else {
        const GameCore::FeatureTypes eFeature = pkPlot->GetFeatureType();
        if (eFeature != GameCore::FeatureTypes::NO_FEATURE)
            pTerritory->ChangeFeatureCount(eFeature, 1);
    }

    GameCore::Map::Territory::Boundaries kBoundaries = pTerritory->GetBoundaries();
    kBoundaries.m_iNorthEdge = kBoundaries.m_iNorthEdge > kPlotCoord.y ? kBoundaries.m_iNorthEdge : kPlotCoord.y;
    kBoundaries.m_iSouthEdge = kBoundaries.m_iSouthEdge < kPlotCoord.y ? kBoundaries.m_iSouthEdge : kPlotCoord.y;
    kBoundaries.m_iEastEdge = kBoundaries.m_iEastEdge > kPlotCoord.x ? kBoundaries.m_iEastEdge : kPlotCoord.x;
    kBoundaries.m_iWestEdge = kBoundaries.m_iWestEdge < kPlotCoord.x ? kBoundaries.m_iWestEdge : kPlotCoord.x;
    pTerritory->SetBoundaries(kBoundaries);
}

// Linux XP2 RVA 0x3c00594
uint Builder::ms_uiComponentIndex = ~0u;

} // namespace GameCore::Map::Territory

namespace Platform {
void* memcpy(void* destination, const void* source, size_t bytes);
}

// Linux XP2 RVA 0x2d1cf70
GameCore::Map::Territory::OceanSplitter::MarkData::MarkData() : mMark(0) {}

// Linux XP2 RVA 0x2d1d090
GameCore::Map::Territory::OceanSplitter::MarkData::MarkData(uint8 mark) : mMark(mark) {}

// Linux XP2 RVA 0x2d1d160
void GameCore::Map::Territory::OceanSplitter::CopyMarkGrid(MarkGrid& kDst, MarkGrid& kSrc) {
    MarkData* destination = kDst.m_pData;
    MarkData* source = kSrc.m_pData;
    const std::int64_t width = kDst.GetDims().i;
    const std::int64_t height = kDst.GetDims().j;
    const size_t count = static_cast<size_t>(width * height);
    Platform::memcpy(destination, source, count);
}

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d1a430
Builder::Builder(GameCore::Map::IInstance * owner)
    : IInstance(owner), m_pkTerritoryFinder(nullptr) {}

} // namespace GameCore::Map::Territory

// Linux XP2 RVA 0x2d1a900
void GameCore::Map::Territory::Builder::Reset() {
}

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d1a910
void Builder::Recalculate() {
    Container::Edit(EditParent()).Reset();
    Calculate();
}

} // namespace GameCore::Map::Territory
