#pragma once

#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Builder.parts/OceanSplitter.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/HexGridData.inl"
#include "CivTech/Libs/Types/Types_Array.parts/DynamicArray.inl"
#include "Reconstruction/inc/Platform/Functions.hpp"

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
    // Linux XP2 RVA 0x2d1de30
    if (!MarkTiles(m_kTerrainGrid, water, [this, iLandmassID](int x, int y) {
            const GameCore::Map::Plot::Instance* plot = m_pMap->GetPlotUnchecked(x, y);
            return plot->GetLandmass()->GetID() == iLandmassID;
        })) return false;
    MarkGrid& grid = m_kTempGridA;
    CopyMarkGrid(grid, m_kTerrainGrid);

    uint seeds = AppendFloodfillSeedLocationsFromMarkBoundary(0, water, outside, grid, fringe);
    ExecuteFloodfillWithRange(grid, seeds, 3, water);
    for (;;) {
        HEXVec_i hex;
        if (!FindMark(hex, grid, water)) break;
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
    for (;;) {
        HEXVec_i hex;
        if (!FindMark(hex, grid, fringe)) break;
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
    for (;;) {
        HEXVec_i hex;
        if (!FindMark(hex, grid, shallow)) break;
        SetFloodfillSeedLocation(0, hex, grid, static_cast<uint8>(seas));
        if (ExecuteFloodfill(grid, 1, shallow) <= 2) {
            SetFloodfillSeedLocation(0, hex, grid, fringe);
            ExecuteFloodfill(grid, 1, static_cast<uint8>(seas));
            continue;
        }
        ++seas;
        if (seas > 0xf8) break;
    }
    seeds = 0;
    for (uint8 mark = 0; mark < seas; ++mark)
        seeds = AppendFloodfillSeedLocationsFromMarkBoundary(seeds, mark, fringe, grid, mark);
    ExecuteFloodfill(grid, seeds, fringe);
    for (uint8 mark = 0; mark < seas; ++mark) {
        HEXVec_i hex;
        if (!FindMark(hex, grid, mark)) continue;
        BuildTerritoryFromMark(grid, mark, true);
        SetFloodfillSeedLocation(0, hex, grid, outside);
        const uint tiles = ExecuteFloodfill(grid, 1, mark);
        Platform::dprintf("Created sea %u with %u tiles\n", mark, tiles);
    }
    for (;;) {
        HEXVec_i hex;
        if (!FindMark(hex, grid, fringe)) break;
        SetFloodfillSeedLocation(0, hex, grid, 0);
        const uint tiles = ExecuteFloodfill(grid, 1, fringe);
        BuildTerritoryFromMark(grid, 0, true);
        Platform::dprintf("Reclaimed sea with %u tiles\n", tiles);
        SetFloodfillSeedLocation(0, hex, grid, outside);
        ExecuteFloodfill(grid, 1, 0);
    }

    ReplaceMark(grid, deep, water);
    ReplaceMark(grid, margin, water);
    CountMark(grid, outside);
    CountMark(grid, water);
    CopyMarkGrid(m_kTerrainGrid, grid);
    // Linux XP2 RVA 0x2d1de90
    MarkTiles(grid, 1, [this](int x, int y) {
        if (m_kTempGridA.GetValueFromIndex(x, y).mMark == 0xfe) return false;
        return m_pMap->GetPlotUnchecked(x, y)->IsImpassable();
    });
    seeds = AppendFloodfillSeedLocationsFromMarkBoundary(0, water, outside, grid, 0);
    seeds = AppendFloodfillSeedLocationsFromMarkBoundary(seeds, water, 1, grid, 0);
    const uint points = FindSingularPoints(grid, seeds, water);
    if (!points) {
        BuildTerritoryFromMark(grid, 0, true);
        Platform::dprintf("Region is too small\n");
        return true;
    }

    CopyMarkGrid(grid, m_kTerrainGrid);
    for (uint i = 0; i < points; ++i) {
        const FloodFillNode& point = m_aSingularPoints[i];
        if (point.iDistance >= 4) grid.SetValue(point.hiPos, MarkData(0));
    }
    uint8 limit = 1;
    for (;;) {
        HEXVec_i hex;
        if (!FindMark(hex, grid, 0)) break;
        SetFloodfillSeedLocation(0, hex, grid, limit);
        ExecuteFloodfill(grid, 1, 0);
        ++limit;
    }
    FGXInt2 position;
    const FGXInt2 dimensions = m_pMap->GetGridDimensions();
    seeds = 0;
    for (position.j = 0; position.j < dimensions.j; ++position.j) {
        for (position.i = 0; position.i < dimensions.i; ++position.i) {
            if (grid.GetValue(position).mMark < limit) {
                m_aStack[seeds].hiPos = grid.ToHexFromGrid(position);
                m_aStack[seeds].iDistance = 0;
                ++seeds;
            }
        }
    }
    Platform::dprintf("===========================================================\n");
    Platform::dprintf("FloodFilling %u potential ocean regions\n", limit - 1);
    const uint ends = FindSingularPoints(grid, seeds, water);
    for (uint mark = 1; mark < limit; ++mark) {
        const uint tiles = CountMark(grid, mark);
        if (tiles) Platform::dprintf("Ocean[%u]: %u tiles\n", mark, tiles);
    }
    Platform::dprintf("===========================================================\n");
    Platform::dprintf("Merging close ocean regions\n");
    for (uint i = 0; i < ends; ++i) {
        const FloodFillNode& point = m_aSingularPoints[i];
        if (point.iDistance > 2) break;
        const uint8& mark = grid.GetValue(point.hiPos).mMark;
        if (mark >= limit) continue;
        for (int direction = 0; direction < 6; ++direction) {
            const HEXVec_i& translation = HEXVec_i::TRANSLATIONS_CLOCKWISE[direction];
            HEXVec_i neighbor(point.hiPos.i + translation.i, point.hiPos.j + translation.j,
                              point.hiPos.k + translation.k);
            if (!grid.IsPositionValid(neighbor)) continue;
            const uint8& neighborMark = grid.GetValue(neighbor).mMark;
            if (neighborMark >= limit || mark == neighborMark) continue;
            Platform::dprintf("Merging %u -> %u\n", neighborMark, mark);
            SetFloodfillSeedLocation(0, point.hiPos, grid, mark);
            ExecuteFloodfill(grid, 1, neighborMark);
        }
    }
    Platform::dprintf("===========================================================\n");
    Platform::dprintf("Ocean generation complete\n");
    uint oceans = 0;
    for (uint mark = 1; mark < limit; ++mark) {
        const uint tiles = CountMark(grid, mark);
        if (tiles) {
            BuildTerritoryFromMark(grid, static_cast<uint8>(mark), false);
            Platform::dprintf("Ocean[%u]: %u tiles\n", ++oceans, tiles);
        }
    }
    return true;
}
