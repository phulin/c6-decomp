#include "GameCore/PlotCoordXY.inl"
#include "HEXVecConstructors.inl"
#include "HEXVec_i.inl"
#include "GameCore/PlotCoordOperations.inl"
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
#include "au/GameCore/Map/Region/RegionSplitter.cpp.h"

namespace Platform {
void *memcpy(void *pDestination, const void *pSource, size_t nSize);
}

// Linux XP2 RVA 0x2d075e0
GameCore::Map::Region::RegionSplitter::MarkData::MarkData() : mMark(254) {}

// Linux XP2 RVA 0x2d090a0
GameCore::Map::Region::RegionSplitter::MarkData::MarkData(uint8 mark) : mMark(mark) {}

namespace GameCore::Map::Region {







// Linux XP2 RVA 0x2d06de0
void RegionSplitter::FillRemainingLandTiles(
    const ::Types::ArrayWrapper<GameCore::ContinentTypes> aContinentIndices) {
    const FGXInt2 i2Dims = m_kTerrainGrid.GetDims();
    m_kTerrainGrid.SetAll(MarkData(254));
    MarkContinentListTiles(m_kTerrainGrid, aContinentIndices);
    uint nSeedPos = 0;
    FGXInt2 i2Curr;
    i2Curr.j = 0;
    for (; i2Curr.j < i2Dims.j; ++i2Curr.j) {
        i2Curr.i = 0;
        for (; i2Curr.i < i2Dims.i; ++i2Curr.i) {
            if (m_kTerrainGrid.GetValue(i2Curr).mMark == 254) continue;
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
                    bFound = true;
                    break;
                }
            }
            if (bFound) {
                SetFloodfillSeedLocation(nSeedPos++, hiCurr, m_kTerrainGrid,
                                         m_kTerrainGrid.GetValue(i2Curr).mMark);
            }
        }
    }
    ExecuteFloodfill(m_kTerrainGrid, nSeedPos, 254);

    FGXInt2 i2Plot;
    i2Plot.j = 0;
    for (; i2Plot.j < i2Dims.j; ++i2Plot.j) {
        i2Plot.i = 0;
        for (; i2Plot.i < i2Dims.i; ++i2Plot.i) {
            const GameCore::Map::Plot::Instance *plot = m_pMap->GetPlotUnchecked(i2Plot.i, i2Plot.j);
            if ((plot->IsWater() && !plot->IsLake()) ||
                m_pMap->GetPlotUnchecked(i2Plot.i, i2Plot.j)->GetContinentType() != static_cast<GameCore::ContinentTypes>(-1)) continue;
            const GameCore::ContinentTypes eNewContinent =
                aContinentIndices[m_kTerrainGrid.GetValue(i2Plot).mMark];
            m_pMap->GetTerrainBuilder().SetContinentType(
                m_pMap->EditPlotUnchecked(i2Plot.i, i2Plot.j), eNewContinent);
        }
    }
}









// Linux XP2 RVA 0x2d07ce0
void RegionSplitter::CopyMarkGrid(MarkGrid &kDst, MarkGrid &kSrc) {
    MarkData *pDst = kDst.m_pData;
    MarkData *pSrc = kSrc.m_pData;
    Platform::memcpy(pDst, pSrc,
                     static_cast<size_t>(kDst.GetDims().i) * kDst.GetDims().j);
}



// Linux XP2 RVA 0x2d077a0
uint RegionSplitter::MarkPassableAreaTiles_Padded(
    GameCore::IDType nAreaID, MarkGrid &kGrid, uint8 mOutMark) {
    const FGXInt2 i2Dims = kGrid.GetDims();
    uint nMarked = 0;
    MarkData kPlotData;
    kPlotData.mMark = mOutMark;
    FGXInt2 i2Curr;
    i2Curr.j = 0;
    for (; i2Curr.j < i2Dims.j; ++i2Curr.j) {
        i2Curr.i = 0;
        for (; i2Curr.i < i2Dims.i; ++i2Curr.i) {
            const HEXVec_i hiPos = kGrid.ToHexFromGrid(i2Curr);
            const GameCore::Map::Plot::Instance *pPlot;
            {
                const auto *pMap = m_pMap;
                const GameCore::PlotCoord kLocation(
                    GameCore::Map::Hexspace::XToPlotX(hiPos.i, hiPos.j), hiPos.j);
                pPlot = pMap->GetPlot(kLocation);
            }
            if (pPlot->GetArea()->GetID() == nAreaID) {
                kGrid.SetValue(i2Curr, kPlotData);
                ++nMarked;
                continue;
            }
            if (pPlot->IsWater()) continue;
            int mImpassibleNeighbors = 0;
            for (int i = 0; i < 6; ++i) {
                const HEXVec_i hiNeighbor = hiPos + HEXVec_i::TRANSLATIONS_CLOCKWISE[i];
                const FGXInt2 i2NeighborIndex = kGrid.ToIndexFromHex(hiNeighbor);
                if (!kGrid.IsPositionValid(i2NeighborIndex)) continue;
                const GameCore::Map::Plot::Instance *pNeighborPlot =
                    m_pMap->GetPlot(GameCore::PlotCoord(i2NeighborIndex));
                if (pNeighborPlot->GetArea()->GetID() == nAreaID) mImpassibleNeighbors |= 1 << i;
            }
            const uint8 mChar = Math::count_bits_set(mImpassibleNeighbors);
            if (mChar > 4) {
                kGrid.SetValue(i2Curr, kPlotData);
                ++nMarked;
            }
        }
    }
    return nMarked;
}









} // namespace GameCore::Map::Region

namespace GameCore::Map {



} // namespace GameCore::Map
