#pragma once
#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Builder.parts/OceanSplitter.hpp"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Builder.parts/Builder.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/HeapAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/HexGridData.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/DynamicHexGrid.inl"
#include "CivTech/Libs/Types/Types_BaseMath.parts/TFGXInt2.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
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
