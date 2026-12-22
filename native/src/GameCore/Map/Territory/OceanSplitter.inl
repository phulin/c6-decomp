#pragma once

#include "GameCore/Map/Territory/OceanSplitter.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "Hex/HexGridData.inl"
#include "Types/DynamicArray.inl"

// Linux XP2 RVA 0x2d1d0a0
// Linux XP2 RVA 0x2d1dab0
template<class MethodT0>
uint GameCore::Map::Territory::OceanSplitter::MarkTiles(MarkGrid& kGrid, uint8 mOutMark,
                                                        const MethodT0 kPredicate) {
    const FGXInt2 dimensions = m_pMap->GetGridDimensions();
    uint count = 0;
    for (int y = 0; y < dimensions.j; ++y) {
        for (int x = 0; x < dimensions.i; ++x) {
            if (kPredicate(x, y)) {
                kGrid.SetValueFromIndex(x, y, MarkData(mOutMark));
                ++count;
            }
        }
    }
    return count;
}

// Linux XP2 RVA 0x2d1c140
inline bool GameCore::Map::Territory::OceanSplitter::SubdivideLandmassIntoTerritories(int iLandmassID) {
    const uint8 water = 0xff;
    const uint8 outside = 0xfe;
    const uint8 fringe = 0xfd;
    const uint8 deep = 0xfc;
    const uint8 margin = 0xfb;
    const uint8 shallow = 0xfa;
    m_kTerrainGrid.SetAll(MarkData(outside));
    if (!MarkTiles(m_kTerrainGrid, water, [this, iLandmassID](int x, int y) {
            const GameCore::Map::Plot::Instance* plot = m_pMap->GetPlot(x, y);
            return plot->GetLandmass()->GetID() == iLandmassID;
        })) return false;
    MarkGrid& grid = m_kTempGridA;
    CopyMarkGrid(grid, m_kTerrainGrid);

    HEXVec_i hex;
    uint seeds = AppendFloodfillSeedLocationsFromMarkBoundary(0, water, outside, grid, fringe);
    ExecuteFloodfillWithRange(grid, seeds, 3, water);
    while (FindMark(hex, grid, water)) {
        SetFloodfillSeedLocation(0, hex, grid, deep);
        if (ExecuteFloodfill(grid, 1, water) <= 4) {
            SetFloodfillSeedLocation(0, hex, grid, fringe);
            ExecuteFloodfill(grid, 1, deep);
        }
    }
    seeds = AppendFloodfillSeedLocationsFromMarkBoundary(0, fringe, deep, grid, margin);
    ExecuteFloodfillWithRange(grid, seeds, 3, fringe);
    seeds = AppendFloodfillSeedLocationsFromMarkBoundary(0, margin, fringe, grid, water);
    ExecuteFloodfillWithRange(grid, seeds, 2, fringe);
    while (FindMark(hex, grid, fringe)) {
        SetFloodfillSeedLocation(0, hex, grid, shallow);
        if (ExecuteFloodfill(grid, 1, fringe) <= 4) {
            SetFloodfillSeedLocation(0, hex, grid, water);
            ExecuteFloodfill(grid, 1, shallow);
        }
    }

    seeds = AppendFloodfillSeedLocationsFromMarkBoundary(0, margin, water, grid, margin);
    seeds = AppendFloodfillSeedLocationsFromMarkBoundary(seeds, shallow, water, grid, shallow);
    ExecuteFloodfill(grid, seeds, water);
    AppendFloodfillSeedLocationsFromMarkBoundary(0, shallow, outside, grid, fringe);
    uint seas = 0;
    while (FindMark(hex, grid, shallow)) {
        SetFloodfillSeedLocation(0, hex, grid, static_cast<uint8>(seas));
        if (ExecuteFloodfill(grid, 1, shallow) <= 2) {
            SetFloodfillSeedLocation(0, hex, grid, fringe);
            ExecuteFloodfill(grid, 1, static_cast<uint8>(seas));
        } else if (++seas > 0xf8) {
            break;
        }
    }
    seeds = 0;
    for (uint8 mark = 0; mark < seas; ++mark)
        seeds = AppendFloodfillSeedLocationsFromMarkBoundary(seeds, mark, fringe, grid, mark);
    ExecuteFloodfill(grid, seeds, fringe);
    for (uint8 mark = 0; mark < seas; ++mark) {
        if (!FindMark(hex, grid, mark)) continue;
        BuildTerritoryFromMark(grid, mark, true);
        SetFloodfillSeedLocation(0, hex, grid, outside);
        ExecuteFloodfill(grid, 1, mark);
    }
    while (FindMark(hex, grid, fringe)) {
        SetFloodfillSeedLocation(0, hex, grid, 0);
        ExecuteFloodfill(grid, 1, fringe);
        BuildTerritoryFromMark(grid, 0, true);
        SetFloodfillSeedLocation(0, hex, grid, outside);
        ExecuteFloodfill(grid, 1, 0);
    }

    ReplaceMark(grid, deep, water);
    ReplaceMark(grid, margin, water);
    CopyMarkGrid(m_kTerrainGrid, grid);
    MarkTiles(grid, 1, [this](int x, int y) {
        if (m_kTempGridA.GetValueFromIndex(x, y).mMark == 0xfe) return false;
        return m_pMap->GetPlot(x, y)->IsImpassable();
    });
    seeds = AppendFloodfillSeedLocationsFromMarkBoundary(0, water, outside, grid, 0);
    seeds = AppendFloodfillSeedLocationsFromMarkBoundary(seeds, water, 1, grid, 0);
    const uint points = FindSingularPoints(grid, seeds, water);
    if (!points) {
        BuildTerritoryFromMark(grid, 0, true);
        return true;
    }

    CopyMarkGrid(grid, m_kTerrainGrid);
    for (uint i = 0; i < points; ++i) {
        const FloodFillNode& point = m_aSingularPoints[i];
        if (point.iDistance >= 4) grid.GetValue(point.hiPos).mMark = 0;
    }
    uint8 limit = 1;
    while (FindMark(hex, grid, 0)) {
        SetFloodfillSeedLocation(0, hex, grid, limit++);
        ExecuteFloodfill(grid, 1, 0);
    }
    const FGXInt2 dimensions = m_pMap->GetGridDimensions();
    seeds = 0;
    for (int y = 0; y < dimensions.j; ++y) {
        for (int x = 0; x < dimensions.i; ++x) {
            const uint8 mark = grid.GetValueFromIndex(x, y).mMark;
            if (mark < limit)
                SetFloodfillSeedLocation(seeds++, grid.ToHexFromGrid(FGXInt2(x, y)), grid, mark);
        }
    }
    const uint ends = FindSingularPoints(grid, seeds, water);
    for (uint i = 0; i < ends; ++i) {
        const FloodFillNode& point = m_aSingularPoints[i];
        if (point.iDistance > 2) break;
        const uint8 mark = grid.GetValue(point.hiPos).mMark;
        if (mark >= limit) continue;
        for (int direction = 0; direction < 6; ++direction) {
            const HEXVec_i& translation = HEXVec_i::TRANSLATIONS_CLOCKWISE[direction];
            HEXVec_i neighbor(point.hiPos.i + translation.i, point.hiPos.j + translation.j,
                              point.hiPos.k + translation.k);
            const FGXInt2 neighborPosition = grid.ToGridFromHex(neighbor);
            if (!grid.IsPositionValid(neighborPosition)) continue;
            const uint8 neighborMark = grid.GetValue(neighborPosition).mMark;
            if (neighborMark >= limit || neighborMark == mark) continue;
            SetFloodfillSeedLocation(0, point.hiPos, grid, mark);
            ExecuteFloodfill(grid, 1, neighborMark);
        }
    }
    for (uint8 mark = 1; mark < limit; ++mark) {
        if (CountMark(grid, mark)) BuildTerritoryFromMark(grid, mark, false);
    }
    return true;
}
