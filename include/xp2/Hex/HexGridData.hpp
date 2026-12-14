#pragma once

#include "xp2/types.hpp"
#include "xp2/Hex/SquareGridPolicyX_OptionalWrapX.hpp"

namespace xp2::Hex {

template<> class HexGridData<xp2::Type<"CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX">> : public Hex::SquareGridPolicyX_OptionalWrapX {
public:
    // XP2 declaration 0x2d1b280
    // DWARF: CachedPlotData & GetValue(FGXInt2 i2Pos) const;
    xp2::Type<"CachedPlotData"> & GetValue(xp2::Type<"FGXInt2"> i2Pos) const;
    // XP2 declaration 0x2d1b2e0
    // DWARF: CachedPlotData & GetValueFromIndex(int i, int j) const;
    xp2::Type<"CachedPlotData"> & GetValueFromIndex(int i, int j) const;
    // XP2 declaration 0x2d1b570
    HexGridData();
private:
    xp2::Type<"CachedPlotData"> * m_pData;  // 0x10
};

template<> class HexGridData<xp2::Type<"GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX">> : public Hex::SquareGridPolicyX_OptionalWrapX {
public:
    // XP2 declaration 0x2d07490
    HexGridData();
    // XP2 declaration 0x2d07770
    // DWARF: void SetAll(const GameCore::Map::Region::RegionSplitter::MarkData & kVal);
    void SetAll(const xp2::Type<"GameCore::Map::Region::RegionSplitter::MarkData"> & kVal);
    // XP2 declaration 0x2d083e0
    // DWARF: void SetValue(FGXInt2 i2Pos, const GameCore::Map::Region::RegionSplitter::MarkData & kVal);
    void SetValue(xp2::Type<"FGXInt2"> i2Pos, const xp2::Type<"GameCore::Map::Region::RegionSplitter::MarkData"> & kVal);
    // XP2 declaration 0x2d08450
    // DWARF: void SetValueFromIndex(const int i, const int j, const GameCore::Map::Region::RegionSplitter::MarkData & kVal);
    void SetValueFromIndex(const int i, const int j, const xp2::Type<"GameCore::Map::Region::RegionSplitter::MarkData"> & kVal);
    // XP2 declaration 0x2d08590
    // DWARF: GameCore::Map::Region::RegionSplitter::MarkData & GetValue(FGXInt2 i2Pos) const;
    xp2::Type<"GameCore::Map::Region::RegionSplitter::MarkData"> & GetValue(xp2::Type<"FGXInt2"> i2Pos) const;
    // XP2 declaration 0x2d085b0
    // DWARF: GameCore::Map::Region::RegionSplitter::MarkData & GetValueFromIndex(int i, int j) const;
    xp2::Type<"GameCore::Map::Region::RegionSplitter::MarkData"> & GetValueFromIndex(int i, int j) const;
    // XP2 declaration 0x2d085c0
    // DWARF: GameCore::Map::Region::RegionSplitter::MarkData & GetValue(const HEXVec_i & hiPos) const;
    xp2::Type<"GameCore::Map::Region::RegionSplitter::MarkData"> & GetValue(const xp2::Type<"HEXVec_i"> & hiPos) const;
private:
    xp2::Type<"GameCore::Map::Region::RegionSplitter::MarkData"> * m_pData;  // 0x10
};

template<> class HexGridData<xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX">> : public Hex::SquareGridPolicyX_OptionalWrapX {
public:
    // XP2 declaration 0x2d1cec0
    HexGridData();
    // XP2 declaration 0x2d1d060
    // DWARF: void SetAll(const GameCore::Map::Territory::OceanSplitter::MarkData & kVal);
    void SetAll(const xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData"> & kVal);
    // XP2 declaration 0x2d1dd90
    // DWARF: void SetValue(const HEXVec_i & hiPos, const GameCore::Map::Territory::OceanSplitter::MarkData & kVal);
    void SetValue(const xp2::Type<"HEXVec_i"> & hiPos, const xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData"> & kVal);
    // XP2 declaration 0x2d1ddd0
    // DWARF: GameCore::Map::Territory::OceanSplitter::MarkData & GetValue(FGXInt2 i2Pos) const;
    xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData"> & GetValue(xp2::Type<"FGXInt2"> i2Pos) const;
    // XP2 declaration 0x2d1ddf0
    // DWARF: GameCore::Map::Territory::OceanSplitter::MarkData & GetValue(const HEXVec_i & hiPos) const;
    xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData"> & GetValue(const xp2::Type<"HEXVec_i"> & hiPos) const;
    // XP2 declaration 0x2d1de60
    // DWARF: void SetValueFromIndex(const int i, const int j, const GameCore::Map::Territory::OceanSplitter::MarkData & kVal);
    void SetValueFromIndex(const int i, const int j, const xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData"> & kVal);
    // XP2 declaration 0x2d1de80
    // DWARF: GameCore::Map::Territory::OceanSplitter::MarkData & GetValueFromIndex(int i, int j) const;
    xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData"> & GetValueFromIndex(int i, int j) const;
    // XP2 declaration 0x2d1dee0
    // DWARF: void SetValue(FGXInt2 i2Pos, const GameCore::Map::Territory::OceanSplitter::MarkData & kVal);
    void SetValue(xp2::Type<"FGXInt2"> i2Pos, const xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData"> & kVal);
private:
    xp2::Type<"GameCore::Map::Territory::OceanSplitter::MarkData"> * m_pData;  // 0x10
};

} // namespace xp2::Hex
