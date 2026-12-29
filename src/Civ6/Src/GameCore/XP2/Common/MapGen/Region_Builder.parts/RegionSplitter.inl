#pragma once

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/RegionSplitter.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/ContinentMarking.hpp"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/DynamicHexGrid.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"

#include <EASTL/sort.h>

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d06670
inline void RegionSplitter::SplitAreaIntoContinents(
    ContinentList &aOutContinentList, GameCore::IDType nAreaID,
    uint nSplits, uint nMinContinentSize,
    const ::Types::ArrayWrapper<GameCore::ContinentTypes> aContinentIndices) {
    if (nSplits > 253) nSplits = 253;
    switch (static_cast<uint8>(nSplits)) {
    case 0: return;
    case 1:
        BuildContinentFromArea(aOutContinentList, nAreaID, aContinentIndices);
        return;
    }

    m_kTerrainGrid.SetAll(MarkData());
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

    uint nSingularPoints = 0;
    ContinentData aSingularPoints[253];
    while (nSingularPoints < nSplits) {
        CopyMarkGrid(m_kTempGridA, m_kTerrainGrid);
        m_kTempGridB.SetAll(MarkData());
        uint nSeeds = AppendFloodfillSeedLocationsFromMarkBoundary(
            0, 255, 254, m_kTempGridA, 0);
        for (uint i = 0; i < nSingularPoints; ++i) {
            SetFloodfillSeedLocation(nSeeds++, aSingularPoints[i].hiSingularPoint,
                                     m_kTempGridA, 0);
        }
        nSeeds = ExecuteFloodfill(m_kTempGridA, nSeeds, 255);
        HEXVec_i hiLastSeed = m_aStack[nSeeds - 1];
        uint iFound = 0;
        for (; iFound < nSingularPoints; ++iFound) {
            if (aSingularPoints[iFound].hiSingularPoint.i == hiLastSeed.i &&
                aSingularPoints[iFound].hiSingularPoint.j == hiLastSeed.j &&
                aSingularPoints[iFound].hiSingularPoint.k == hiLastSeed.k) {
                break;
            }
        }
        if (iFound == nSingularPoints)
            aSingularPoints[nSingularPoints++].hiSingularPoint = hiLastSeed;
        else
            break;
    }

    nSingularPoints = nSplits < nSingularPoints ? nSplits : nSingularPoints;
    CopyMarkGrid(m_kTempGridA, m_kTerrainGrid);
    FloodfillFromSingularPoints(m_kTempGridA,
                                ::Types::ArrayWrapper<ContinentData>(aSingularPoints, nSingularPoints));
    eastl::sort(aSingularPoints, aSingularPoints + nSingularPoints,
                // Linux XP2 RVA 0x2d08ad0
                [](const ContinentData &a, const ContinentData &b) {
                    return a.nPlots < b.nPlots;
                });
    for (uint8 i = 0; i < nSingularPoints; ++i) {
        static_cast<void>(CountMark(m_kTempGridA, i));
        BuildContinentFromMark(aOutContinentList, aContinentIndices,
                               m_kTempGridA, i);
    }
    if (!aOutContinentList.size()) {
        BuildContinentFromArea(aOutContinentList, nAreaID, aContinentIndices);
    }
}

// Linux XP2 RVA 0x2d07f00
inline void RegionSplitter::FloodfillFromSingularPoints(
    MarkGrid &kOut, ::Types::ArrayWrapper<ContinentData> aSingularPoints) {
    for (uint8 i = 0; i < aSingularPoints.size(); ++i) {
        SetFloodfillSeedLocation(i, aSingularPoints[i].hiSingularPoint, kOut, i);
    }
    ExecuteFloodfill(m_kTempGridA, aSingularPoints.size(), 255);
    for (uint i = 0; i < aSingularPoints.size(); ++i) {
        aSingularPoints[i].nPlots = CountMark(kOut, i);
    }
}

// Linux XP2 RVA 0x2d08020
inline uint RegionSplitter::CountMark(const MarkGrid &kGrid, uint mMark) {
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

} // namespace GameCore::Map::Region
