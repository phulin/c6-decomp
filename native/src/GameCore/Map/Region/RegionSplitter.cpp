#include "GameCore/PlotCoord.inl"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Region/AreaContinentPair.hpp"
#include "GameCore/Map/Region/ContinentMarking.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Map/Region/RegionSplitter.hpp"
#include "Math/Functions.hpp"
#include "Platform/Functions.hpp"
#include "Hex/DynamicHexGrid.inl"
#include "Platform/HeapAllocator.inl"
#include "Types/ArrayWrapper.inl"
#include "Types/DynamicArray.inl"
#include <EASTL/sort.h>

namespace Platform {
void *memcpy(void *pDestination, const void *pSource, size_t nSize);
}

// Linux XP2 RVA 0x2d075e0
GameCore::Map::Region::RegionSplitter::MarkData::MarkData() : mMark(254) {}

// Linux XP2 RVA 0x2d090a0
GameCore::Map::Region::RegionSplitter::MarkData::MarkData(uint8 mark) : mMark(mark) {}

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d064e0
RegionSplitter::RegionSplitter(GameCore::Map::Instance *pMap)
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

// Linux XP2 RVA 0x2d07140
RegionSplitter::~RegionSplitter() = default;

// Linux XP2 RVA 0x2d06670
void RegionSplitter::SplitAreaIntoContinents(
    ContinentList &aOutContinentList, GameCore::IDType nAreaID,
    uint nSplits, uint nMinContinentSize,
    const ::Types::ArrayWrapper<GameCore::ContinentTypes> aContinentIndices) {
    if (nSplits > 253) nSplits = 253;
    if (!nSplits) return;
    if (nSplits == 1) {
        BuildContinentFromArea(aOutContinentList, nAreaID, aContinentIndices);
        return;
    }

    MarkData kBlank;
    m_kTerrainGrid.SetAll(kBlank);
    MarkPassableAreaTiles_Padded(nAreaID, m_kTerrainGrid, 0);

    HEXVec_i hiSeed;
    if (!FindMark(hiSeed, m_kTerrainGrid, 0)) {
        BuildContinentFromArea(aOutContinentList, nAreaID, aContinentIndices);
        return;
    }
    SetFloodfillSeedLocation(0, hiSeed, m_kTerrainGrid, 255);
    ExecuteFloodfill(m_kTerrainGrid, 1, 0);
    if (FindMark(hiSeed, m_kTerrainGrid, 0)) {
        BuildContinentFromArea(aOutContinentList, nAreaID, aContinentIndices);
        return;
    }

    ContinentData aSingularPoints[253];
    uint nSingularPoints = 0;
    while (nSingularPoints < nSplits) {
        CopyMarkGrid(m_kTempGridA, m_kTerrainGrid);
        m_kTempGridB.SetAll(kBlank);
        uint nSeeds = AppendFloodfillSeedLocationsFromMarkBoundary(
            0, 255, 254, m_kTempGridA, 0);
        for (uint i = 0; i < nSingularPoints; ++i) {
            SetFloodfillSeedLocation(nSeeds++, aSingularPoints[i].hiSingularPoint,
                                     m_kTempGridA, 0);
        }
        nSeeds = ExecuteFloodfill(m_kTempGridA, nSeeds, 255);
        if (!nSeeds) break;
        HEXVec_i hiLastSeed = m_aStack[nSeeds - 1];
        bool bAlreadyPresent = false;
        for (uint i = 0; i < nSingularPoints; ++i) {
            if (aSingularPoints[i].hiSingularPoint.i == hiLastSeed.i &&
                aSingularPoints[i].hiSingularPoint.j == hiLastSeed.j &&
                aSingularPoints[i].hiSingularPoint.k == hiLastSeed.k) {
                bAlreadyPresent = true;
                break;
            }
        }
        if (bAlreadyPresent) break;
        aSingularPoints[nSingularPoints].nPlots = 0;
        aSingularPoints[nSingularPoints].hiSingularPoint = hiLastSeed;
        ++nSingularPoints;
    }

    CopyMarkGrid(m_kTempGridA, m_kTerrainGrid);
    FloodfillFromSingularPoints(m_kTempGridA,
                                ::Types::ArrayWrapper<ContinentData>(aSingularPoints, nSingularPoints));
    eastl::sort(aSingularPoints, aSingularPoints + nSingularPoints,
                // Linux XP2 RVA 0x2d08ad0
                [](const ContinentData &a, const ContinentData &b) {
                    return a.nPlots < b.nPlots;
                });
    for (uint i = 0; i < nSingularPoints; ++i) {
        BuildContinentFromMark(aOutContinentList, aContinentIndices,
                               m_kTempGridA, static_cast<uint8>(i));
    }
    if (!aOutContinentList.size()) {
        BuildContinentFromArea(aOutContinentList, nAreaID, aContinentIndices);
    }
}

// Linux XP2 RVA 0x2d06b80
void RegionSplitter::AssignAreasToContinents(
    ::Types::ArrayWrapper<GameCore::Map::Region::AreaContinentPair> aInOutAreasToAssign,
    const ContinentList &aContinentList) {
    MarkData kBlank(254);
    m_kTerrainGrid.SetAll(kBlank);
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

// Linux XP2 RVA 0x2d06de0
void RegionSplitter::FillRemainingLandTiles(
    const ::Types::ArrayWrapper<GameCore::ContinentTypes> aContinentIndices) {
    const FGXInt2 i2Dims = m_kTerrainGrid.GetDims();
    MarkData kPlotData(254);
    m_kTerrainGrid.SetAll(kPlotData);
    MarkContinentListTiles(m_kTerrainGrid, aContinentIndices);
    uint nSeedPos = 0;
    FGXInt2 i2Curr;
    i2Curr.j = 0;
    for (; i2Curr.j < i2Dims.j; ++i2Curr.j) {
        i2Curr.i = 0;
        for (; i2Curr.i < i2Dims.i; ++i2Curr.i) {
            const uint8 mCurrMark = m_kTerrainGrid.GetValue(i2Curr).mMark;
            if (mCurrMark == 254) continue;
            const HEXVec_i hiCurr = m_kTerrainGrid.ToHexFromGrid(i2Curr);
            bool bFound = false;
            for (uint i = 0; i < 6; ++i) {
                const HEXVec_i &translation = HEXVec_i::TRANSLATIONS[i];
                const HEXVec_i hiNeighbor(hiCurr.i + translation.i,
                                          hiCurr.j + translation.j,
                                          hiCurr.k + translation.k);
                const FGXInt2 i2Neighbor = m_kTerrainGrid.ToIndexFromHex(hiNeighbor);
                if (!m_kTerrainGrid.IsIndexValid(i2Neighbor)) continue;
                if (m_kTerrainGrid.GetValueFromIndex(i2Neighbor.i, i2Neighbor.j).mMark == 254) {
                    SetFloodfillSeedLocation(nSeedPos++, hiCurr, m_kTerrainGrid, mCurrMark);
                    bFound = true;
                    break;
                }
            }
            if (bFound) continue;
        }
    }
    ExecuteFloodfill(m_kTerrainGrid, nSeedPos, 254);

    FGXInt2 i2Plot;
    i2Plot.j = 0;
    for (; i2Plot.j < i2Dims.j; ++i2Plot.j) {
        i2Plot.i = 0;
        for (; i2Plot.i < i2Dims.i; ++i2Plot.i) {
            const GameCore::Map::Plot::Instance *plot = m_pMap->GetPlot(i2Plot.i, i2Plot.j);
            if ((plot->IsWater() && !plot->IsLake()) ||
                plot->GetContinentType() != static_cast<GameCore::ContinentTypes>(-1)) continue;
            const GameCore::ContinentTypes eNewContinent =
                aContinentIndices[m_kTerrainGrid.GetValue(i2Plot).mMark];
            m_pMap->GetTerrainBuilder().SetContinentType(
                m_pMap->EditPlot(i2Plot.i, i2Plot.j), eNewContinent);
        }
    }
}

// Linux XP2 RVA 0x2d07f00
void RegionSplitter::FloodfillFromSingularPoints(
    MarkGrid &kOut, ::Types::ArrayWrapper<ContinentData> aSingularPoints) {
    for (uint8 i = 0; i < aSingularPoints.size(); ++i) {
        SetFloodfillSeedLocation(i, aSingularPoints[i].hiSingularPoint, kOut, i);
    }
    ExecuteFloodfill(m_kTempGridA, aSingularPoints.size(), 255);
    for (uint i = 0; i < aSingularPoints.size(); ++i) {
        aSingularPoints[i].nPlots = CountMark(kOut, i);
    }
}

// Linux XP2 RVA 0x2d07d30
uint RegionSplitter::AppendFloodfillSeedLocationsFromMarkBoundary(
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
                FGXInt2 neighborIndex = kGrid.ToIndexFromHex(neighbor);
                if (!kGrid.IsIndexValid(neighborIndex)) continue;
                if (kGrid.GetValueFromIndex(neighborIndex.i, neighborIndex.j).mMark == mSecondMark) {
                    bBordersSecondMark = true;
                    break;
                }
            }
            if (!bBordersSecondMark) continue;
            SetFloodfillSeedLocation(nStartPosition++, hex, kGrid, mMark);
        }
    }
    return nStartPosition;
}

// Linux XP2 RVA 0x2d07b20
void RegionSplitter::SetFloodfillSeedLocation(
    uint nPosition, HEXVec_i hiSeed, MarkGrid &kGrid, uint8 mMark) {
    m_aStack[nPosition] = hiSeed;
    kGrid.GetValue(hiSeed).mMark = mMark;
}

// Linux XP2 RVA 0x2d07b60
uint RegionSplitter::ExecuteFloodfill(MarkGrid &kGrid, uint nSeedLocations, uint8 mOld) {
    uint iStart = 0;
    uint iEnd = nSeedLocations;
    while (iStart < iEnd) {
        HEXVec_i hiCurr = m_aStack[iStart];
        FGXInt2 i2Curr = kGrid.ToGridFromHex(hiCurr);
        for (uint i = 0; i < 6; ++i) {
            const HEXVec_i &translation = HEXVec_i::TRANSLATIONS[i];
            HEXVec_i hiNeighbor(hiCurr.i + translation.i, hiCurr.j + translation.j,
                                hiCurr.k + translation.k);
            FGXInt2 i2Neighbor = kGrid.ToGridFromHex(hiNeighbor);
            if (!kGrid.IsPositionValid(i2Neighbor)) continue;
            MarkData &kCell = kGrid.GetValue(i2Neighbor);
            if (kCell.mMark != mOld) continue;
            kCell.mMark = kGrid.GetValue(i2Curr).mMark;
            m_aStack[iEnd++] = hiNeighbor;
        }
        ++iStart;
    }
    return iEnd;
}

// Linux XP2 RVA 0x2d07a60
bool RegionSplitter::FindMark(HEXVec_i &hOut, const MarkGrid &kGrid, uint8 mMark) {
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

// Linux XP2 RVA 0x2d08020
uint RegionSplitter::CountMark(const MarkGrid &kGrid, uint mMark) {
    FGXInt2 dimensions = kGrid.GetDims();
    uint nCount = 0;
    FGXInt2 position;
    position.j = 0;
    for (; position.j < dimensions.j; ++position.j) {
        position.i = 0;
        for (; position.i < dimensions.i; ++position.i) {
            if (kGrid.GetValue(position).mMark == mMark) ++nCount;
        }
    }
    return nCount;
}

// Linux XP2 RVA 0x2d07ce0
void RegionSplitter::CopyMarkGrid(MarkGrid &kDst, MarkGrid &kSrc) {
    MarkData *pDst = kDst.m_pData;
    MarkData *pSrc = kSrc.m_pData;
    Platform::memcpy(pDst, pSrc,
                     static_cast<size_t>(kDst.GetDims().i) * kDst.GetDims().j);
}

// Linux XP2 RVA 0x2d08230
uint RegionSplitter::MarkPassableAreaTiles(
    GameCore::IDType nAreaID, MarkGrid &kGrid, uint8 mOutMark) {
    const FGXInt2 i2Dims = m_pMap->GetGridDimensions();
    uint nMarked = 0;
    MarkData kPlotData;
    FGXInt2 i2Curr;
    i2Curr.j = 0;
    for (; i2Curr.j < i2Dims.j; ++i2Curr.j) {
        i2Curr.i = 0;
        for (; i2Curr.i < i2Dims.i; ++i2Curr.i) {
            const HEXVec_i hiPos = kGrid.ToHexFromGrid(i2Curr);
            GameCore::PlotCoord kLocation(
                GameCore::Map::Hexspace::XToPlotX(hiPos.i, hiPos.j), hiPos.j);
            const GameCore::Map::Plot::Instance *pPlot = m_pMap->GetPlot(kLocation);
            const GameCore::Map::Area::Instance *pArea = pPlot->GetArea();
            if (pArea->GetID() != nAreaID || pPlot->IsWater() || pPlot->IsImpassable()) continue;
            kPlotData.mMark = mOutMark;
            kGrid.SetValue(i2Curr, kPlotData);
            ++nMarked;
        }
    }
    return nMarked;
}

// Linux XP2 RVA 0x2d077a0
uint RegionSplitter::MarkPassableAreaTiles_Padded(
    GameCore::IDType nAreaID, MarkGrid &kGrid, uint8 mOutMark) {
    const FGXInt2 i2Dims = kGrid.GetDims();
    uint nMarked = 0;
    int nImpassible = 0;
    MarkData kPlotData;
    kPlotData.mMark = mOutMark;
    FGXInt2 i2Curr;
    i2Curr.j = 0;
    for (; i2Curr.j < i2Dims.j; ++i2Curr.j) {
        i2Curr.i = 0;
        for (; i2Curr.i < i2Dims.i; ++i2Curr.i) {
            const HEXVec_i hiPos = kGrid.ToHexFromGrid(i2Curr);
            GameCore::PlotCoord kLocation(
                GameCore::Map::Hexspace::XToPlotX(hiPos.i, hiPos.j), hiPos.j);
            const GameCore::Map::Plot::Instance *pPlot = m_pMap->GetPlot(kLocation);
            const GameCore::Map::Area::Instance *pArea = pPlot->GetArea();
            if (pArea->GetID() == nAreaID) {
                kGrid.SetValue(i2Curr, kPlotData);
                ++nMarked;
                continue;
            }
            if (pPlot->IsWater()) continue;
            nImpassible = 0;
            for (int i = 0; i < 6; ++i) {
                const HEXVec_i &translation = HEXVec_i::TRANSLATIONS_CLOCKWISE[i];
                const HEXVec_i hiNeighbor(hiPos.i + translation.i, hiPos.j + translation.j,
                                          hiPos.k + translation.k);
                const FGXInt2 i2NeighborIndex = kGrid.ToIndexFromHex(hiNeighbor);
                if (!kGrid.IsPositionValid(i2NeighborIndex)) continue;
                GameCore::PlotCoord kNeighborLocation(i2NeighborIndex);
                const GameCore::Map::Plot::Instance *pNeighborPlot =
                    m_pMap->GetPlot(kNeighborLocation);
                if (pNeighborPlot->GetArea()->GetID() == nAreaID) nImpassible |= 1 << i;
            }
            if (Math::count_bits_set(static_cast<uint>(nImpassible)) <= 4) continue;
            kGrid.SetValue(i2Curr, kPlotData);
            ++nMarked;
        }
    }
    return nMarked;
}

// Linux XP2 RVA 0x2d090b0
uint RegionSplitter::MarkContinentTiles(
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
            GameCore::PlotCoord kLocation(
                GameCore::Map::Hexspace::XToPlotX(hiPos.i, hiPos.j), hiPos.j);
            const GameCore::Map::Plot::Instance *pPlot = m_pMap->GetPlot(kLocation);
            if (pPlot->GetContinentType() != eContinent || pPlot->IsWater() || pPlot->IsImpassable()) continue;
            kPlotData.mMark = mPassableMark;
            kGrid.SetValue(i2Curr, kPlotData);
            ++nMarked;
        }
    }
    return nMarked;
}

// Linux XP2 RVA 0x2d092a0
uint RegionSplitter::MarkContinentListTiles(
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

// Linux XP2 RVA 0x2d076f0
void RegionSplitter::BuildContinentFromArea(
    ContinentList &aOutContinentList, GameCore::IDType nAreaID,
    const ::Types::ArrayWrapper<GameCore::ContinentTypes> aContinentIndices) {
    MarkGrid &kGrid = m_kTerrainGrid;
    MarkData kBlank;
    kGrid.SetAll(kBlank);
    if (MarkPassableAreaTiles(nAreaID, kGrid, 0)) {
        BuildContinentFromMark(aOutContinentList, aContinentIndices, kGrid, 0);
    }
}

// Linux XP2 RVA 0x2d080c0
void RegionSplitter::BuildContinentFromMark(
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

} // namespace GameCore::Map::Region

namespace GameCore::Map {

// Linux XP2 RVA 0x2d06b00
HEXVec_i Region::RegionSplitter::ToHexFromGrid(FGXInt2 i2Pos) {
    return m_kTerrainGrid.ToHexFromGrid(i2Pos);
}

} // namespace GameCore::Map
