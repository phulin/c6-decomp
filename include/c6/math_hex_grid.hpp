#pragma once

#if 0 // XP2 scaffold
// Hex::DynamicHexGrid<Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >
namespace Hex {
class DynamicHexGrid<Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > : public Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX> {
private:
    /* template argument HEX_GRID = Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX> */
    /* template argument MEM_HOOK = Platform::HeapAllocator<0, 0> */
    using DATA_T = Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>::DATA_T;
public:
    // XP2 declaration 0x2d1b190
    DynamicHexGrid();
    // No separate body
    DynamicHexGrid(const FGXInt2 &, Platform::HeapAllocator<0, 0>);
    // XP2 declaration 0x2d1b530
    ~DynamicHexGrid();
    // No separate body
    void SetMemHook(Platform::HeapAllocator<0, 0>);
    // XP2 declaration 0x2d1b1c0
    void Resize(const FGXInt2 & i2Dims);
    // No separate body
    void Destroy();
private:
    Platform::HeapAllocator<0, 0> m_kMemHook;  // offset 0x18
    int m_nAllocated;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >
namespace Hex {
class DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > : public Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX> {
private:
    /* template argument HEX_GRID = Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX> */
    /* template argument MEM_HOOK = Platform::HeapAllocator<0, 0> */
    using DATA_T = Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::DATA_T;
public:
    // XP2 declaration 0x2d07250
    DynamicHexGrid();
    // No separate body
    DynamicHexGrid(const FGXInt2 &, Platform::HeapAllocator<0, 0>);
    // XP2 declaration 0x2d07450
    ~DynamicHexGrid();
    // No separate body
    void SetMemHook(Platform::HeapAllocator<0, 0>);
    // XP2 declaration 0x2d07300
    void Resize(const FGXInt2 & i2Dims);
    // No separate body
    void Destroy();
private:
    Platform::HeapAllocator<0, 0> m_kMemHook;  // offset 0x18
    int m_nAllocated;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >
namespace Hex {
class DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > : public Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX> {
private:
    /* template argument HEX_GRID = Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX> */
    /* template argument MEM_HOOK = Platform::HeapAllocator<0, 0> */
    using DATA_T = Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::DATA_T;
public:
    // XP2 declaration 0x2d1cce0
    DynamicHexGrid();
    // No separate body
    DynamicHexGrid(const FGXInt2 &, Platform::HeapAllocator<0, 0>);
    // XP2 declaration 0x2d1ce80
    ~DynamicHexGrid();
    // No separate body
    void SetMemHook(Platform::HeapAllocator<0, 0>);
    // XP2 declaration 0x2d1cd40
    void Resize(const FGXInt2 & i2Dims);
    // No separate body
    void Destroy();
private:
    Platform::HeapAllocator<0, 0> m_kMemHook;  // offset 0x18
    int m_nAllocated;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// Hex::GridPolicy_Base
namespace Hex {
struct GridPolicy_Base {
public:
    // XP2 declaration 0x2d074f0
    GridPolicy_Base();
    // XP2 declaration 0x2d08470
    FGXInt2 GetDims() const;
    // XP2 declaration 0x2d08570
    bool IsIndexValid(const FGXInt2 & i2Index) const;
    FGXInt2 m_i2Dims;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>
namespace Hex {
struct HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX> : public Hex::SquareGridPolicyX_OptionalWrapX {
public:
    /* template argument T = CachedPlotData */
    /* template argument GRID_POLICY_T = Hex::SquareGridPolicyX_OptionalWrapX */
    using DATA_T = CachedPlotData;
    // XP2 declaration 0x2d1b570
    HexGridData();
    // No separate body
    HexGridData(CachedPlotData *, FGXInt2);
    // No separate body
    void Reset(CachedPlotData *, FGXInt2);
    // XP2 declaration 0x2d1b2e0
    CachedPlotData & GetValueFromIndex(int i, int j) const;
    // XP2 declaration 0x2d1b280
    CachedPlotData & GetValue(FGXInt2 i2Pos) const;
    // No separate body
    CachedPlotData & GetValue(const HEXVec_i &) const;
    // No separate body
    void SetValueFromIndex(const int, const int, const CachedPlotData &);
    // No separate body
    void SetValue(FGXInt2, const CachedPlotData &);
    // No separate body
    void SetValue(const HEXVec_i &, const CachedPlotData &);
    // No separate body
    void SetAll(const CachedPlotData &);
    CachedPlotData * m_pData;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>
namespace Hex {
struct HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX> : public Hex::SquareGridPolicyX_OptionalWrapX {
public:
    /* template argument T = GameCore::Map::Region::RegionSplitter::MarkData */
    /* template argument GRID_POLICY_T = Hex::SquareGridPolicyX_OptionalWrapX */
    using DATA_T = GameCore::Map::Region::RegionSplitter::MarkData;
    // XP2 declaration 0x2d07490
    HexGridData();
    // No separate body
    HexGridData(GameCore::Map::Region::RegionSplitter::MarkData *, FGXInt2);
    // No separate body
    void Reset(GameCore::Map::Region::RegionSplitter::MarkData *, FGXInt2);
    // XP2 declaration 0x2d085b0
    GameCore::Map::Region::RegionSplitter::MarkData & GetValueFromIndex(int i, int j) const;
    // XP2 declaration 0x2d08590
    GameCore::Map::Region::RegionSplitter::MarkData & GetValue(FGXInt2 i2Pos) const;
    // XP2 declaration 0x2d085c0
    GameCore::Map::Region::RegionSplitter::MarkData & GetValue(const HEXVec_i & hiPos) const;
    // XP2 declaration 0x2d08450
    void SetValueFromIndex(const int i, const int j, const GameCore::Map::Region::RegionSplitter::MarkData & kVal);
    // XP2 declaration 0x2d083e0
    void SetValue(FGXInt2 i2Pos, const GameCore::Map::Region::RegionSplitter::MarkData & kVal);
    // No separate body
    void SetValue(const HEXVec_i &, const GameCore::Map::Region::RegionSplitter::MarkData &);
    // XP2 declaration 0x2d07770
    void SetAll(const GameCore::Map::Region::RegionSplitter::MarkData & kVal);
    GameCore::Map::Region::RegionSplitter::MarkData * m_pData;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>
namespace Hex {
struct HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX> : public Hex::SquareGridPolicyX_OptionalWrapX {
public:
    /* template argument T = GameCore::Map::Territory::OceanSplitter::MarkData */
    /* template argument GRID_POLICY_T = Hex::SquareGridPolicyX_OptionalWrapX */
    using DATA_T = GameCore::Map::Territory::OceanSplitter::MarkData;
    // XP2 declaration 0x2d1cec0
    HexGridData();
    // No separate body
    HexGridData(GameCore::Map::Territory::OceanSplitter::MarkData *, FGXInt2);
    // No separate body
    void Reset(GameCore::Map::Territory::OceanSplitter::MarkData *, FGXInt2);
    // XP2 declaration 0x2d1de80
    GameCore::Map::Territory::OceanSplitter::MarkData & GetValueFromIndex(int i, int j) const;
    // XP2 declaration 0x2d1ddd0
    GameCore::Map::Territory::OceanSplitter::MarkData & GetValue(FGXInt2 i2Pos) const;
    // XP2 declaration 0x2d1ddf0
    GameCore::Map::Territory::OceanSplitter::MarkData & GetValue(const HEXVec_i & hiPos) const;
    // XP2 declaration 0x2d1de60
    void SetValueFromIndex(const int i, const int j, const GameCore::Map::Territory::OceanSplitter::MarkData & kVal);
    // XP2 declaration 0x2d1dee0
    void SetValue(FGXInt2 i2Pos, const GameCore::Map::Territory::OceanSplitter::MarkData & kVal);
    // XP2 declaration 0x2d1dd90
    void SetValue(const HEXVec_i & hiPos, const GameCore::Map::Territory::OceanSplitter::MarkData & kVal);
    // XP2 declaration 0x2d1d060
    void SetAll(const GameCore::Map::Territory::OceanSplitter::MarkData & kVal);
    GameCore::Map::Territory::OceanSplitter::MarkData * m_pData;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// Hex::SquareGridPolicyX_OptionalWrapX
namespace Hex {
struct SquareGridPolicyX_OptionalWrapX : public Hex::GridPolicy_Base {
public:
    // XP2 declaration 0x2d074d0
    SquareGridPolicyX_OptionalWrapX();
    // XP2 declaration 0x2d083a0
    HEXVec_i ToHexFromGrid(FGXInt2 i2Pos) const;
    // XP2 declaration 0x2d08540
    FGXInt2 ToGridFromHex(const HEXVec_i hiPos) const;
    // XP2 declaration 0x2d08480
    FGXInt2 ToIndexFromHex(const HEXVec_i hiPos) const;
    // XP2 declaration 0x2d08410
    FGXInt2 ToIndexFromGrid(FGXInt2 i2Grid) const;
    // XP2 declaration 0x2d09260
    bool IsPositionValid(const HEXVec_i & hiPos) const;
    // XP2 declaration 0x2d084c0
    bool IsPositionValid(const FGXInt2 & i2Pos) const;
    // XP2 declaration 0x2d073c0
    void SetWrapX(bool bWrapX);
    // No separate body
    bool GetWrapX() const;
private:
    bool m_bWrapX;  // offset 0x8
};
}
#endif // XP2 scaffold
