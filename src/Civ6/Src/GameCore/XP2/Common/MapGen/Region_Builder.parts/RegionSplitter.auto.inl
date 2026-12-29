#pragma once
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/RegionSplitter.hpp"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.inl"
namespace GameCore::Map::Region {
}
namespace GameCore::Map::Region {
inline void RegionSplitter::SetFloodfillSeedLocation(
    uint nPosition, HEXVec_i hiSeed, MarkGrid &kGrid, uint8 mMark) {
    m_aStack[nPosition] = hiSeed;
    kGrid.GetValue(hiSeed).mMark = mMark;
}
}
namespace GameCore::Map {
inline HEXVec_i Region::RegionSplitter::ToHexFromGrid(FGXInt2 i2Pos) {
    return m_kTerrainGrid.ToHexFromGrid(i2Pos);
}
}
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/HeapAllocator.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/AreaContinentPair.hpp"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/ContinentMarking.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Reconstruction/inc/Math/Functions.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/DynamicHexGrid.inl"
#include "CivTech/Libs/Types/Types_Array.parts/DynamicArray.inl"
namespace GameCore::Map::Region {
inline RegionSplitter::RegionSplitter(GameCore::Map::Instance *pMap)
    : m_aStack(Platform::HeapAllocator<0, 0>()) {
    FGXInt2 dimensions = pMap->GetGridDimensions();
    m_pMap = pMap;
    m_kTerrainGrid.Resize(dimensions);
    m_kTerrainGrid.SetWrapX(m_pMap->IsWrapX());
    m_kTempGridA.Resize(dimensions);
    m_kTempGridA.SetWrapX(m_pMap->IsWrapX());
    m_kTempGridB.Resize(dimensions);
    m_kTempGridB.SetWrapX(m_pMap->IsWrapX());
    m_aStack.resize(static_cast<size_t>(dimensions.j) * dimensions.i);
}
}
namespace GameCore::Map::Region {
inline void RegionSplitter::AssignAreasToContinents(
    ::Types::ArrayWrapper<GameCore::Map::Region::AreaContinentPair> aInOutAreasToAssign,
    const ContinentList &aContinentList) {
    m_kTerrainGrid.SetAll(MarkData(254));
    for (uint8 i = 0; i < aContinentList.size(); ++i) {
        MarkContinentTiles(aContinentList[i].ContinentType, m_kTerrainGrid, i);
    }
    uint nSeedLocations = 0;
    for (uint8 i = 0; i < aContinentList.size(); ++i) {
        nSeedLocations = AppendFloodfillSeedLocationsFromMarkBoundary(
            nSeedLocations, i, 254, m_kTerrainGrid, i);
    }
    ExecuteFloodfill(m_kTerrainGrid, nSeedLocations, 254);
    for (uint i = 0; i < aInOutAreasToAssign.size(); ++i) {
        aInOutAreasToAssign[i].eContinent = static_cast<GameCore::ContinentTypes>(-1);
        if (!m_kTerrainGrid.IsPositionValid(aInOutAreasToAssign[i].hiCentroid)) continue;
        uint8 iContinent = m_kTerrainGrid.GetValue(aInOutAreasToAssign[i].hiCentroid).mMark;
        if (iContinent < aContinentList.size()) {
            aInOutAreasToAssign[i].eContinent = aContinentList[iContinent].ContinentType;
        }
    }
}
}
namespace GameCore::Map::Region {
inline uint RegionSplitter::AppendFloodfillSeedLocationsFromMarkBoundary(
    uint nStartPosition, uint8 mFirstMark, uint8 mSecondMark,
    MarkGrid &kGrid, uint8 mMark) {
    FGXInt2 dimensions = kGrid.GetDims();
    FGXInt2 position;
    position.j = 0;
    for (; position.j < dimensions.j; ++position.j) {
        position.i = 0;
        for (; position.i < dimensions.i; ++position.i) {
            if (kGrid.GetValue(position).mMark != mFirstMark) continue;
            HEXVec_i hex = kGrid.ToHexFromGrid(position);
            bool bBordersSecondMark = false;
            for (uint direction = 0; direction < 6; ++direction) {
                const HEXVec_i &translation = HEXVec_i::TRANSLATIONS[direction];
                HEXVec_i neighbor(hex.i + translation.i, hex.j + translation.j,
                                  hex.k + translation.k);
                FGXInt2 neighborIndex = kGrid.ToGridFromHex(neighbor);
                if (!kGrid.IsPositionValid(neighborIndex)) continue;
                if (kGrid.GetValue(neighborIndex).mMark == mSecondMark) {
                    bBordersSecondMark = true;
                    break;
                }
            }
            if (!bBordersSecondMark) continue;
            m_aStack[nStartPosition++] = hex;
            kGrid.GetValue(position).mMark = mMark;
        }
    }
    return nStartPosition;
}
}
namespace GameCore::Map::Region {
inline uint RegionSplitter::ExecuteFloodfill(MarkGrid &kGrid, uint nSeedLocations, uint8 mOld) {
    uint iStart = 0;
    uint iEnd = nSeedLocations;
    while (iEnd > iStart) {
        HEXVec_i hiCurr = m_aStack[iStart];
        ++iStart;
        FGXInt2 i2Curr = kGrid.ToGridFromHex(hiCurr);
        for (uint i = 0; i < 6; ++i) {
            HEXVec_i hiNeighbor = hiCurr + HEXVec_i::TRANSLATIONS[i];
            FGXInt2 i2Neighbor = kGrid.ToGridFromHex(hiNeighbor);
            if (kGrid.IsPositionValid(i2Neighbor)) {
                MarkData &kCell = kGrid.GetValue(i2Neighbor);
                if (kCell.mMark == mOld) {
                    kCell.mMark = kGrid.GetValue(i2Curr).mMark;
                    m_aStack[iEnd++] = hiNeighbor;
                }
            }
        }
    }
    return iEnd;
}
}
namespace GameCore::Map::Region {
inline bool RegionSplitter::FindMark(HEXVec_i &hOut, const MarkGrid &kGrid, uint8 mMark) {
    FGXInt2 dimensions = kGrid.GetDims();
    FGXInt2 position;
    position.j = 0;
    for (; position.j < dimensions.j; ++position.j) {
        position.i = 0;
        for (; position.i < dimensions.i; ++position.i) {
            if (kGrid.GetValue(position).mMark != mMark) continue;
            hOut = kGrid.ToHexFromGrid(position);
            return true;
        }
    }
    return false;
}
}
namespace GameCore::Map::Region {
inline uint RegionSplitter::MarkPassableAreaTiles(
    GameCore::IDType nAreaID, MarkGrid &kGrid, uint8 mOutMark) {
    const FGXInt2 i2Dims = m_pMap->GetGridDimensions();
    uint nMarked = 0;
    MarkData kPlotData;
    kPlotData.mMark = mOutMark;
    FGXInt2 i2Curr;
    i2Curr.j = 0;
    for (; i2Curr.j < i2Dims.j; ++i2Curr.j) {
        i2Curr.i = 0;
        for (; i2Curr.i < i2Dims.i; ++i2Curr.i) {
            const HEXVec_i hiPos = kGrid.ToHexFromGrid(i2Curr);
            const auto *pMap = m_pMap;
            const GameCore::PlotCoord kLocation(GameCore::Map::Hexspace::XToPlotX(hiPos.i, hiPos.j), hiPos.j);
            const GameCore::Map::Plot::Instance *pPlot = pMap->GetPlot(kLocation);
            const auto *pArea = pPlot->GetArea();
            if (pArea->GetID() == nAreaID) {
                if (!pPlot->IsWater() && !pPlot->IsImpassable()) {
                    kGrid.SetValue(i2Curr, kPlotData);
                    ++nMarked;
                }
            }
        }
    }
    return nMarked;
}
}
namespace GameCore::Map::Region {
inline uint RegionSplitter::MarkContinentTiles(
    GameCore::ContinentTypes eContinent, MarkGrid &kGrid, uint8 mPassableMark) {
    const FGXInt2 i2Dims = kGrid.GetDims();
    uint nMarked = 0;
    MarkData kPlotData;
    FGXInt2 i2Curr;
    i2Curr.j = 0;
    for (; i2Curr.j < i2Dims.j; ++i2Curr.j) {
        i2Curr.i = 0;
        for (; i2Curr.i < i2Dims.i; ++i2Curr.i) {
            const HEXVec_i hiPos = kGrid.ToHexFromGrid(i2Curr);
            const auto *pMap = m_pMap;
            const GameCore::PlotCoord kLocation(
                GameCore::Map::Hexspace::XToPlotX(hiPos.i, hiPos.j), hiPos.j);
            const GameCore::Map::Plot::Instance *pPlot = pMap->GetPlot(kLocation);
            if (pPlot->GetContinentType() != eContinent || pPlot->IsWater() || pPlot->IsImpassable()) continue;
            kPlotData.mMark = mPassableMark;
            kGrid.SetValue(i2Curr, kPlotData);
            ++nMarked;
        }
    }
    return nMarked;
}
}
namespace GameCore::Map::Region {
inline uint RegionSplitter::MarkContinentListTiles(
    MarkGrid &kGrid, const ::Types::ArrayWrapper<GameCore::ContinentTypes> aContinentIndices) {
    const FGXInt2 i2Dims = m_pMap->GetGridDimensions();
    uint nMarked = 0;
    MarkData kPlotData;
    FGXInt2 i2Curr;
    i2Curr.j = 0;
    for (; i2Curr.j < i2Dims.j; ++i2Curr.j) {
        i2Curr.i = 0;
        for (; i2Curr.i < i2Dims.i; ++i2Curr.i) {
            const GameCore::Map::Plot::Instance *pPlot =
                m_pMap->GetPlotUnchecked(i2Curr.i, i2Curr.j);
            const GameCore::ContinentTypes eCurrType = pPlot->GetContinentType();
            for (uint8 i = 0;
                 i < (aContinentIndices.size() <= 253 ? aContinentIndices.size() : 253);
                 ++i) {
                if (eCurrType != aContinentIndices[i]) continue;
                kPlotData.mMark = i;
                kGrid.SetValue(i2Curr, kPlotData);
                ++nMarked;
            }
        }
    }
    return nMarked;
}
}
namespace GameCore::Map::Region {
inline void RegionSplitter::BuildContinentFromArea(
    ContinentList &aOutContinentList, GameCore::IDType nAreaID,
    const ::Types::ArrayWrapper<GameCore::ContinentTypes> aContinentIndices) {
    MarkGrid &kGrid = m_kTerrainGrid;
    MarkData kBlank;
    kGrid.SetAll(kBlank);
    if (MarkPassableAreaTiles(nAreaID, kGrid, 0)) {
        BuildContinentFromMark(aOutContinentList, aContinentIndices, kGrid, 0);
    }
}
}
namespace GameCore::Map::Region {
inline void RegionSplitter::BuildContinentFromMark(
    ContinentList &aOutContinentList,
    const ::Types::ArrayWrapper<GameCore::ContinentTypes> aContinentIndices,
    const MarkGrid &kGrid, uint8 mMark) {
    int nPlots = 0;
    const FGXInt2 i2Dims = m_pMap->GetGridDimensions();
    FGXInt2 i2Centroid(0, 0);
    const GameCore::ContinentTypes eNewContinentType =
        aContinentIndices[aOutContinentList.size()];
    FGXInt2 i2Curr;
    i2Curr.j = 0;
    for (; i2Curr.j < i2Dims.j; ++i2Curr.j) {
        i2Curr.i = 0;
        for (; i2Curr.i < i2Dims.i; ++i2Curr.i) {
            if (kGrid.GetValue(i2Curr).mMark != mMark) continue;
            i2Centroid += i2Curr;
            ++nPlots;
            m_pMap->GetTerrainBuilder().SetContinentType(
                m_pMap->EditPlotUnchecked(i2Curr.i, i2Curr.j), eNewContinentType);
        }
    }
    if (nPlots > 0) {
        i2Centroid.i /= nPlots;
        i2Centroid.j /= nPlots;
    }
    GameCore::Map::Region::ContinentMarking &kNewContinent = aOutContinentList.emplace_back();
    kNewContinent.NumPlots = nPlots;
    kNewContinent.Centroid.set(i2Centroid.i, i2Centroid.j);
    kNewContinent.ContinentType = eNewContinentType;
}
}
