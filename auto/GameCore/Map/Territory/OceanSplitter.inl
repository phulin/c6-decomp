#pragma once
#include "GameCore/Map/Territory/OceanSplitter.hpp"
#include "HEXVec_i.hpp"
#include "GameCore/PlotCoordXY.inl"
#include "HEXVecConstructors.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Map/Territory/Builder.inl"
#include "Platform/HeapAllocator.inl"
#include "Types/ArrayWrapper.inl"
#include "Hex/HexGridData.inl"
#include "Hex/DynamicHexGrid.inl"
#include "TFGXInt2.inl"
#include "GameCore/PlotCoordOperations.inl"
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
#include "Types/DynamicArray.inl"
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
