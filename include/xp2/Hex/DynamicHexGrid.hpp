#pragma once

#include "xp2/types.hpp"
#include "xp2/Hex/HexGridData.hpp"

namespace xp2::Hex {

template<> class DynamicHexGrid<xp2::Type<"Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0>">> : public Hex::HexGridData<xp2::Type<"CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX">> {
public:
    // XP2 declaration 0x2d1b190
    DynamicHexGrid();
    // XP2 declaration 0x2d1b1c0
    // DWARF: void Resize(const FGXInt2 & i2Dims);
    void Resize(const xp2::Type<"FGXInt2"> & i2Dims);
    // XP2 declaration 0x2d1b530
    ~DynamicHexGrid();
private:
    xp2::Type<"Platform::HeapAllocator<0, 0>"> m_kMemHook;  // 0x18
    int m_nAllocated;  // 0x20
};

template<> class DynamicHexGrid<xp2::Type<"Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0>">> : public Hex::HexGridData<xp2::Type<"GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX">> {
public:
    // XP2 declaration 0x2d07250
    DynamicHexGrid();
    // XP2 declaration 0x2d07300
    // DWARF: void Resize(const FGXInt2 & i2Dims);
    void Resize(const xp2::Type<"FGXInt2"> & i2Dims);
    // XP2 declaration 0x2d07450
    ~DynamicHexGrid();
private:
    xp2::Type<"Platform::HeapAllocator<0, 0>"> m_kMemHook;  // 0x18
    int m_nAllocated;  // 0x20
};

template<> class DynamicHexGrid<xp2::Type<"Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0>">> : public Hex::HexGridData<xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX">> {
public:
    // XP2 declaration 0x2d1cce0
    DynamicHexGrid();
    // XP2 declaration 0x2d1cd40
    // DWARF: void Resize(const FGXInt2 & i2Dims);
    void Resize(const xp2::Type<"FGXInt2"> & i2Dims);
    // XP2 declaration 0x2d1ce80
    ~DynamicHexGrid();
private:
    xp2::Type<"Platform::HeapAllocator<0, 0>"> m_kMemHook;  // 0x18
    int m_nAllocated;  // 0x20
};

} // namespace xp2::Hex
