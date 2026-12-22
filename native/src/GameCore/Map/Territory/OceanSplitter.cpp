#include "Platform/HeapAllocator.inl"
#include "Types/ArrayWrapper.inl"
#include "Hex/HexGridData.inl"
#include "Hex/DynamicHexGrid.inl"
#include "TFGXInt2.inl"
#include "GameCore/PlotCoord.inl"

#include "GameCore/Map/Territory/OceanSplitter.hpp"
#include "GameCore/Map/Territory/Builder.hpp"
#include "GameCore/Map/Territory/Container.hpp"
#include "GameCore/Map/Territory/Instance.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/TerrainClassTypes.hpp"
#include "GameCore/Types/Functions.hpp"
#include "Platform/Memory.hpp"
#include "HEXVec_i.hpp"

namespace Platform {
void* memcpy(void* destination, const void* source, size_t bytes);
}

// Linux XP2 RVA 0x2d1cf70
GameCore::Map::Territory::OceanSplitter::MarkData::MarkData() : mMark(0) {}

// Linux XP2 RVA 0x2d1d090
GameCore::Map::Territory::OceanSplitter::MarkData::MarkData(uint8 mark) : mMark(mark) {}

// Linux XP2 RVA 0x2d1bfc0
GameCore::Map::Territory::OceanSplitter::OceanSplitter(GameCore::Map::Territory::Builder* pBuilder)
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
    m_aStack.resize(static_cast<size_t>(static_cast<long>(dimensions.j) * dimensions.i));
    m_aSingularPoints.resize(static_cast<size_t>(static_cast<long>(dimensions.j) * dimensions.i));
}

// Linux XP2 RVA 0x2d1cca0
GameCore::Map::Territory::OceanSplitter::~OceanSplitter() {}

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

// Linux XP2 RVA 0x2d1d1b0
uint GameCore::Map::Territory::OceanSplitter::AppendFloodfillSeedLocationsFromMarkBoundary(
    uint nStartPosition, uint8 mFirstMark, uint8 mSecondMark, MarkGrid& kGrid, uint8 mMark) {
    const FGXInt2 dimensions = kGrid.GetDims();
    FGXInt2 position;
    position.j = 0;
    for (; position.j < dimensions.j; ++position.j) {
        position.i = 0;
        for (; position.i < dimensions.i; ++position.i) {
            if (kGrid.GetValue(position).mMark != mFirstMark) continue;
            HEXVec_i hex = kGrid.ToHexFromGrid(position);
            for (int direction = 0; direction < 6; ++direction) {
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

// Linux XP2 RVA 0x2d1d600
void GameCore::Map::Territory::OceanSplitter::SetFloodfillSeedLocation(
    uint nPosition, HEXVec_i hiSeed, MarkGrid& kGrid, uint8 mMark) {
    m_aStack[nPosition].hiPos = hiSeed;
    m_aStack[nPosition].iDistance = 0;
    kGrid.GetValue(hiSeed).mMark = mMark;
}

// Linux XP2 RVA 0x2d1d540
bool GameCore::Map::Territory::OceanSplitter::FindMark(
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

// Linux XP2 RVA 0x2d1d160
void GameCore::Map::Territory::OceanSplitter::CopyMarkGrid(MarkGrid& kDst, MarkGrid& kSrc) {
    MarkData* destination = kDst.m_pData;
    MarkData* source = kSrc.m_pData;
    const long width = kDst.GetDims().i;
    const long height = kDst.GetDims().j;
    const size_t count = static_cast<size_t>(width * height);
    Platform::memcpy(destination, source, count);
}

// Linux XP2 RVA 0x2d1da10
uint GameCore::Map::Territory::OceanSplitter::CountMark(const MarkGrid& kGrid, uint mMark) {
    const FGXInt2 dimensions = kGrid.GetDims();
    FGXInt2 position;
    position.j = 0;
    uint count = 0;
    for (; position.j < dimensions.j; ++position.j) {
        position.i = 0;
        for (; position.i < dimensions.i; ++position.i) {
            count += kGrid.GetValue(position).mMark == mMark;
        }
    }
    return count;
}

// Linux XP2 RVA 0x2d1d950
uint GameCore::Map::Territory::OceanSplitter::ReplaceMark(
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

// Linux XP2 RVA 0x2d1d390
uint GameCore::Map::Territory::OceanSplitter::ExecuteFloodfillWithRange(
    MarkGrid& kGrid, uint nSeedLocations, int iMaxDistance, uint8 mOld) {
    uint iEnd = nSeedLocations;
    for (uint iStart = 0; iStart < iEnd; ++iStart) {
        const FloodFillNode& kCurr = m_aStack[iStart];
        const HEXVec_i hiCurr = kCurr.hiPos;
        FGXInt2 i2Curr = kGrid.ToGridFromHex(hiCurr);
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

// Linux XP2 RVA 0x2d1d660
uint GameCore::Map::Territory::OceanSplitter::ExecuteFloodfill(
    MarkGrid& kGrid, uint nSeedLocations, uint8 mOld) {
    uint iEnd = nSeedLocations;
    for (uint iStart = 0; iStart < iEnd; ++iStart) {
        const FloodFillNode& kCurr = m_aStack[iStart];
        const HEXVec_i hiCurr = kCurr.hiPos;
        FGXInt2 i2Curr = kGrid.ToGridFromHex(hiCurr);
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

// Linux XP2 RVA 0x2d1db60
uint GameCore::Map::Territory::OceanSplitter::FindSingularPoints(
    MarkGrid& kGrid, uint nSeedLocations, uint8 mOld) {
    uint iEnd = nSeedLocations;
    uint iSingularPoints = 0;
    for (uint iStart = 0; iStart < iEnd; ++iStart) {
        const FloodFillNode& kCurr = m_aStack[iStart];
        const HEXVec_i hiCurr = kCurr.hiPos;
        FGXInt2 i2Curr = kGrid.ToGridFromHex(hiCurr);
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
        if (!iAddedNeighbors && kCurr.iDistance > 0)
            m_aSingularPoints[iSingularPoints++] = kCurr;
    }
    return iSingularPoints;
}

// Linux XP2 RVA 0x2d1d820
void GameCore::Map::Territory::OceanSplitter::BuildTerritoryFromMark(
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

// Linux XP2 RVA 0x2d1c140
bool GameCore::Map::Territory::OceanSplitter::SubdivideLandmassIntoTerritories(int iLandmassID) {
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

#include "Types/DynamicArray.inl"
