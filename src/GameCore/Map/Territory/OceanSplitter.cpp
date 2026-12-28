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
#include "au/GameCore/Map/Territory/OceanSplitter.cpp.h"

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













#include "Types/DynamicArray.inl"

namespace GameCore::Map::Territory {

}
