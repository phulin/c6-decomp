#include "xp2/Hex/DynamicHexGrid.hpp"

namespace xp2::Hex {

// XP2 pending 0x2d1b190
DynamicHexGrid<xp2::Type<"Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0>">>::DynamicHexGrid() {
    /* XP2 assembly
    0x2d1b190: push   rbx
    0x2d1b191: mov    rbx,rdi
    0x2d1b194: call   2d1b570 <Hex::HexGridData<GameCore::Map::Territory::Builder::BuildBodiesOfWater()::CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>::HexGridData()>
    0x2d1b199: lea    rdi,[rbx+0x18]
    0x2d1b19d: call   1fb5f70 <Platform::HeapAllocator<0, 0>::HeapAllocator()@plt>
    0x2d1b1a2: mov    rdi,rbx
    0x2d1b1a5: call   2d1b590 <void Hex::InitializeHexGridData<Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::Builder::BuildBodiesOfWater()::CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > >(Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::Builder::BuildBodiesOfWater()::CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >*)>
    0x2d1b1aa: mov    DWORD PTR [rbx+0x20],0x0
    0x2d1b1b1: pop    rbx
    0x2d1b1b2: ret
    */
    xp2::unimplemented(0x2d1b190);
}

// XP2 pending 0x2d1b1c0
void DynamicHexGrid<xp2::Type<"Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0>">>::Resize(const xp2::Type<"FGXInt2"> & i2Dims) {
    /* XP2 assembly
    0x2d1b1c0: push   r15
    0x2d1b1c2: push   r14
    0x2d1b1c4: push   r13
    0x2d1b1c6: push   r12
    0x2d1b1c8: push   rbx
    0x2d1b1c9: sub    rsp,0x20
    0x2d1b1cd: mov    r14,rsi
    0x2d1b1d0: mov    rbx,rdi
    0x2d1b1d3: mov    r15,QWORD PTR [rbx+0x10]
    0x2d1b1d7: test   r15,r15
    0x2d1b1da: je     2d1b1e9
    0x2d1b1dc: mov    eax,DWORD PTR [r14+0x4]
    0x2d1b1e0: imul   eax,DWORD PTR [r14]
    0x2d1b1e4: cmp    DWORD PTR [rbx+0x20],eax
    0x2d1b1e7: jge    2d1b243
    0x2d1b1e9: lea    r15,[rbx+0x18]
    0x2d1b1ed: lea    r12,[rsp+0x18]
    0x2d1b1f2: mov    rdi,r12
    0x2d1b1f5: mov    rsi,r15
    0x2d1b1f8: call   1f21750 <Platform::HeapAllocator<0, 0>::HeapAllocator(Platform::HeapAllocator<0, 0> const&)@plt>
    0x2d1b1fd: mov    rdi,rbx
    0x2d1b200: mov    rsi,r12
    0x2d1b203: call   2d1b5b0 <void Hex::ReleaseHexGridData<Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::Builder::BuildBodiesOfWater()::CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >, Platform::HeapAllocator<0, 0> >(Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::Builder::BuildBodiesOfWater()::CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >*, Platform::HeapAllocator<0, 0>)>
    0x2d1b208: mov    r12,QWORD PTR [r14]
    0x2d1b20b: mov    DWORD PTR [rsp+0x8],0x0
    0x2d1b213: lea    r13,[rsp+0x10]
    0x2d1b218: mov    rdi,r13
    0x2d1b21b: mov    rsi,r15
    0x2d1b21e: call   1f21750 <Platform::HeapAllocator<0, 0>::HeapAllocator(Platform::HeapAllocator<0, 0> const&)@plt>
    0x2d1b223: lea    rdx,[rsp+0x8]
    0x2d1b228: mov    rdi,rbx
    0x2d1b22b: mov    rsi,r12
    0x2d1b22e: mov    rcx,r13
    0x2d1b231: call   2d1b5e0 <void Hex::InitializeHexGridData<Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::Builder::BuildBodiesOfWater()::CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >, Platform::HeapAllocator<0, 0> >(Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::Builder::BuildBodiesOfWater()::CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >*, TFGXInt2<int>, Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::Builder::BuildBodiesOfWater()::CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T const&, Platform::HeapAllocator<0, 0>)>
    0x2d1b236: mov    eax,DWORD PTR [r14+0x4]
    0x2d1b23a: imul   eax,DWORD PTR [r14]
    0x2d1b23e: mov    DWORD PTR [rbx+0x20],eax
    0x2d1b241: jmp    2d1b266
    0x2d1b243: mov    rdi,rbx
    0x2d1b246: call   2d1b620 <void Hex::ReleaseHexGridData<Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::Builder::BuildBodiesOfWater()::CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > >(Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::Builder::BuildBodiesOfWater()::CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >*)>
    0x2d1b24b: mov    rsi,QWORD PTR [r14]
    0x2d1b24e: mov    DWORD PTR [rsp+0x8],0x0
    0x2d1b256: lea    rdx,[rsp+0x8]
    0x2d1b25b: mov    rdi,rbx
    0x2d1b25e: mov    rcx,r15
    0x2d1b261: call   2d1b640 <void Hex::InitializeHexGridData<Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::Builder::BuildBodiesOfWater()::CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > >(Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::Builder::BuildBodiesOfWater()::CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >*, TFGXInt2<int>, Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::Builder::BuildBodiesOfWater()::CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T const&, Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::Builder::BuildBodiesOfWater()::CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T*)>
    0x2d1b266: add    rsp,0x20
    0x2d1b26a: pop    rbx
    0x2d1b26b: pop    r12
    0x2d1b26d: pop    r13
    0x2d1b26f: pop    r14
    0x2d1b271: pop    r15
    0x2d1b273: ret
    */
    xp2::unimplemented(0x2d1b1c0);
}

// XP2 pending 0x2d1b530
DynamicHexGrid<xp2::Type<"Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0>">>::~DynamicHexGrid() {
    /* XP2 assembly
    0x2d1b530: push   r14
    0x2d1b532: push   rbx
    0x2d1b533: push   rax
    0x2d1b534: mov    rbx,rdi
    0x2d1b537: cmp    QWORD PTR [rbx+0x10],0x0
    0x2d1b53c: je     2d1b558
    0x2d1b53e: lea    rsi,[rbx+0x18]
    0x2d1b542: mov    r14,rsp
    0x2d1b545: mov    rdi,r14
    0x2d1b548: call   1f21750 <Platform::HeapAllocator<0, 0>::HeapAllocator(Platform::HeapAllocator<0, 0> const&)@plt>
    0x2d1b54d: mov    rdi,rbx
    0x2d1b550: mov    rsi,r14
    0x2d1b553: call   2d1b5b0 <void Hex::ReleaseHexGridData<Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::Builder::BuildBodiesOfWater()::CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >, Platform::HeapAllocator<0, 0> >(Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::Builder::BuildBodiesOfWater()::CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >*, Platform::HeapAllocator<0, 0>)>
    0x2d1b558: add    rsp,0x8
    0x2d1b55c: pop    rbx
    0x2d1b55d: pop    r14
    0x2d1b55f: ret
    0x2d1b560: mov    rdi,rax
    0x2d1b563: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2d1b530);
}

// XP2 pending 0x2d07250
DynamicHexGrid<xp2::Type<"Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0>">>::DynamicHexGrid() {
    /* XP2 assembly
    0x2d07250: push   rbx
    0x2d07251: mov    rbx,rdi
    0x2d07254: call   1e9e420 <Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::HexGridData()@plt>
    0x2d07259: lea    rdi,[rbx+0x18]
    0x2d0725d: call   1fb5f70 <Platform::HeapAllocator<0, 0>::HeapAllocator()@plt>
    0x2d07262: mov    rdi,rbx
    0x2d07265: call   1e4f9c0 <void Hex::InitializeHexGridData<Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > >(Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >*)@plt>
    0x2d0726a: mov    DWORD PTR [rbx+0x20],0x0
    0x2d07271: pop    rbx
    0x2d07272: ret
    */
    xp2::unimplemented(0x2d07250);
}

// XP2 pending 0x2d07300
void DynamicHexGrid<xp2::Type<"Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0>">>::Resize(const xp2::Type<"FGXInt2"> & i2Dims) {
    /* XP2 assembly
    0x2d07300: push   rbp
    0x2d07301: push   r15
    0x2d07303: push   r14
    0x2d07305: push   r13
    0x2d07307: push   r12
    0x2d07309: push   rbx
    0x2d0730a: sub    rsp,0x18
    0x2d0730e: mov    r14,rsi
    0x2d07311: mov    rbx,rdi
    0x2d07314: mov    r15,QWORD PTR [rbx+0x10]
    0x2d07318: test   r15,r15
    0x2d0731b: je     2d0732a
    0x2d0731d: mov    eax,DWORD PTR [r14+0x4]
    0x2d07321: imul   eax,DWORD PTR [r14]
    0x2d07325: cmp    DWORD PTR [rbx+0x20],eax
    0x2d07328: jge    2d07385
    0x2d0732a: lea    r15,[rbx+0x18]
    0x2d0732e: lea    r12,[rsp+0x10]
    0x2d07333: mov    rdi,r12
    0x2d07336: mov    rsi,r15
    0x2d07339: call   1f21750 <Platform::HeapAllocator<0, 0>::HeapAllocator(Platform::HeapAllocator<0, 0> const&)@plt>
    0x2d0733e: mov    rdi,rbx
    0x2d07341: mov    rsi,r12
    0x2d07344: call   1f24bf0 <void Hex::ReleaseHexGridData<Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >, Platform::HeapAllocator<0, 0> >(Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >*, Platform::HeapAllocator<0, 0>)@plt>
    0x2d07349: mov    r12,QWORD PTR [r14]
    0x2d0734c: mov    r13,rsp
    0x2d0734f: mov    rdi,r13
    0x2d07352: call   1e83ff0 <GameCore::Map::Region::RegionSplitter::MarkData::MarkData()@plt>
    0x2d07357: lea    rbp,[rsp+0x8]
    0x2d0735c: mov    rdi,rbp
    0x2d0735f: mov    rsi,r15
    0x2d07362: call   1f21750 <Platform::HeapAllocator<0, 0>::HeapAllocator(Platform::HeapAllocator<0, 0> const&)@plt>
    0x2d07367: mov    rdi,rbx
    0x2d0736a: mov    rsi,r12
    0x2d0736d: mov    rdx,r13
    0x2d07370: mov    rcx,rbp
    0x2d07373: call   1e9be40 <void Hex::InitializeHexGridData<Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >, Platform::HeapAllocator<0, 0> >(Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >*, TFGXInt2<int>, Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T const&, Platform::HeapAllocator<0, 0>)@plt>
    0x2d07378: mov    eax,DWORD PTR [r14+0x4]
    0x2d0737c: imul   eax,DWORD PTR [r14]
    0x2d07380: mov    DWORD PTR [rbx+0x20],eax
    0x2d07383: jmp    2d073ac
    0x2d07385: mov    rdi,rbx
    0x2d07388: call   1e46d00 <void Hex::ReleaseHexGridData<Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > >(Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >*)@plt>
    0x2d0738d: mov    rbp,QWORD PTR [r14]
    0x2d07390: mov    r14,rsp
    0x2d07393: mov    rdi,r14
    0x2d07396: call   1e83ff0 <GameCore::Map::Region::RegionSplitter::MarkData::MarkData()@plt>
    0x2d0739b: mov    rdi,rbx
    0x2d0739e: mov    rsi,rbp
    0x2d073a1: mov    rdx,r14
    0x2d073a4: mov    rcx,r15
    0x2d073a7: call   1e10210 <void Hex::InitializeHexGridData<Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > >(Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >*, TFGXInt2<int>, Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T const&, Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T*)@plt>
    0x2d073ac: add    rsp,0x18
    0x2d073b0: pop    rbx
    0x2d073b1: pop    r12
    0x2d073b3: pop    r13
    0x2d073b5: pop    r14
    0x2d073b7: pop    r15
    0x2d073b9: pop    rbp
    0x2d073ba: ret
    */
    xp2::unimplemented(0x2d07300);
}

// XP2 pending 0x2d07450
DynamicHexGrid<xp2::Type<"Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0>">>::~DynamicHexGrid() {
    /* XP2 assembly
    0x2d07450: push   r14
    0x2d07452: push   rbx
    0x2d07453: push   rax
    0x2d07454: mov    rbx,rdi
    0x2d07457: cmp    QWORD PTR [rbx+0x10],0x0
    0x2d0745c: je     2d07478
    0x2d0745e: lea    rsi,[rbx+0x18]
    0x2d07462: mov    r14,rsp
    0x2d07465: mov    rdi,r14
    0x2d07468: call   1f21750 <Platform::HeapAllocator<0, 0>::HeapAllocator(Platform::HeapAllocator<0, 0> const&)@plt>
    0x2d0746d: mov    rdi,rbx
    0x2d07470: mov    rsi,r14
    0x2d07473: call   1f24bf0 <void Hex::ReleaseHexGridData<Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >, Platform::HeapAllocator<0, 0> >(Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >*, Platform::HeapAllocator<0, 0>)@plt>
    0x2d07478: add    rsp,0x8
    0x2d0747c: pop    rbx
    0x2d0747d: pop    r14
    0x2d0747f: ret
    0x2d07480: mov    rdi,rax
    0x2d07483: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2d07450);
}

// XP2 pending 0x2d1cce0
DynamicHexGrid<xp2::Type<"Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0>">>::DynamicHexGrid() {
    /* XP2 assembly
    0x2d1cce0: push   rbx
    0x2d1cce1: mov    rbx,rdi
    0x2d1cce4: call   1f039e0 <Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::HexGridData()@plt>
    0x2d1cce9: lea    rdi,[rbx+0x18]
    0x2d1cced: call   1fb5f70 <Platform::HeapAllocator<0, 0>::HeapAllocator()@plt>
    0x2d1ccf2: mov    rdi,rbx
    0x2d1ccf5: call   1f9d180 <void Hex::InitializeHexGridData<Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > >(Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >*)@plt>
    0x2d1ccfa: mov    DWORD PTR [rbx+0x20],0x0
    0x2d1cd01: pop    rbx
    0x2d1cd02: ret
    */
    xp2::unimplemented(0x2d1cce0);
}

// XP2 pending 0x2d1cd40
void DynamicHexGrid<xp2::Type<"Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0>">>::Resize(const xp2::Type<"FGXInt2"> & i2Dims) {
    /* XP2 assembly
    0x2d1cd40: push   rbp
    0x2d1cd41: push   r15
    0x2d1cd43: push   r14
    0x2d1cd45: push   r13
    0x2d1cd47: push   r12
    0x2d1cd49: push   rbx
    0x2d1cd4a: sub    rsp,0x18
    0x2d1cd4e: mov    r14,rsi
    0x2d1cd51: mov    rbx,rdi
    0x2d1cd54: mov    r15,QWORD PTR [rbx+0x10]
    0x2d1cd58: test   r15,r15
    0x2d1cd5b: je     2d1cd6a
    0x2d1cd5d: mov    eax,DWORD PTR [r14+0x4]
    0x2d1cd61: imul   eax,DWORD PTR [r14]
    0x2d1cd65: cmp    DWORD PTR [rbx+0x20],eax
    0x2d1cd68: jge    2d1cdc5
    0x2d1cd6a: lea    r15,[rbx+0x18]
    0x2d1cd6e: lea    r12,[rsp+0x10]
    0x2d1cd73: mov    rdi,r12
    0x2d1cd76: mov    rsi,r15
    0x2d1cd79: call   1f21750 <Platform::HeapAllocator<0, 0>::HeapAllocator(Platform::HeapAllocator<0, 0> const&)@plt>
    0x2d1cd7e: mov    rdi,rbx
    0x2d1cd81: mov    rsi,r12
    0x2d1cd84: call   1edfef0 <void Hex::ReleaseHexGridData<Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >, Platform::HeapAllocator<0, 0> >(Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >*, Platform::HeapAllocator<0, 0>)@plt>
    0x2d1cd89: mov    r12,QWORD PTR [r14]
    0x2d1cd8c: mov    r13,rsp
    0x2d1cd8f: mov    rdi,r13
    0x2d1cd92: call   1e81210 <GameCore::Map::Territory::OceanSplitter::MarkData::MarkData()@plt>
    0x2d1cd97: lea    rbp,[rsp+0x8]
    0x2d1cd9c: mov    rdi,rbp
    0x2d1cd9f: mov    rsi,r15
    0x2d1cda2: call   1f21750 <Platform::HeapAllocator<0, 0>::HeapAllocator(Platform::HeapAllocator<0, 0> const&)@plt>
    0x2d1cda7: mov    rdi,rbx
    0x2d1cdaa: mov    rsi,r12
    0x2d1cdad: mov    rdx,r13
    0x2d1cdb0: mov    rcx,rbp
    0x2d1cdb3: call   1f716a0 <void Hex::InitializeHexGridData<Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >, Platform::HeapAllocator<0, 0> >(Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >*, TFGXInt2<int>, Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T const&, Platform::HeapAllocator<0, 0>)@plt>
    0x2d1cdb8: mov    eax,DWORD PTR [r14+0x4]
    0x2d1cdbc: imul   eax,DWORD PTR [r14]
    0x2d1cdc0: mov    DWORD PTR [rbx+0x20],eax
    0x2d1cdc3: jmp    2d1cdec
    0x2d1cdc5: mov    rdi,rbx
    0x2d1cdc8: call   1ec0ed0 <void Hex::ReleaseHexGridData<Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > >(Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >*)@plt>
    0x2d1cdcd: mov    rbp,QWORD PTR [r14]
    0x2d1cdd0: mov    r14,rsp
    0x2d1cdd3: mov    rdi,r14
    0x2d1cdd6: call   1e81210 <GameCore::Map::Territory::OceanSplitter::MarkData::MarkData()@plt>
    0x2d1cddb: mov    rdi,rbx
    0x2d1cdde: mov    rsi,rbp
    0x2d1cde1: mov    rdx,r14
    0x2d1cde4: mov    rcx,r15
    0x2d1cde7: call   1f57f50 <void Hex::InitializeHexGridData<Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > >(Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >*, TFGXInt2<int>, Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T const&, Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T*)@plt>
    0x2d1cdec: add    rsp,0x18
    0x2d1cdf0: pop    rbx
    0x2d1cdf1: pop    r12
    0x2d1cdf3: pop    r13
    0x2d1cdf5: pop    r14
    0x2d1cdf7: pop    r15
    0x2d1cdf9: pop    rbp
    0x2d1cdfa: ret
    */
    xp2::unimplemented(0x2d1cd40);
}

// XP2 pending 0x2d1ce80
DynamicHexGrid<xp2::Type<"Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0>">>::~DynamicHexGrid() {
    /* XP2 assembly
    0x2d1ce80: push   r14
    0x2d1ce82: push   rbx
    0x2d1ce83: push   rax
    0x2d1ce84: mov    rbx,rdi
    0x2d1ce87: cmp    QWORD PTR [rbx+0x10],0x0
    0x2d1ce8c: je     2d1cea8
    0x2d1ce8e: lea    rsi,[rbx+0x18]
    0x2d1ce92: mov    r14,rsp
    0x2d1ce95: mov    rdi,r14
    0x2d1ce98: call   1f21750 <Platform::HeapAllocator<0, 0>::HeapAllocator(Platform::HeapAllocator<0, 0> const&)@plt>
    0x2d1ce9d: mov    rdi,rbx
    0x2d1cea0: mov    rsi,r14
    0x2d1cea3: call   1edfef0 <void Hex::ReleaseHexGridData<Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >, Platform::HeapAllocator<0, 0> >(Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >*, Platform::HeapAllocator<0, 0>)@plt>
    0x2d1cea8: add    rsp,0x8
    0x2d1ceac: pop    rbx
    0x2d1cead: pop    r14
    0x2d1ceaf: ret
    0x2d1ceb0: mov    rdi,rax
    0x2d1ceb3: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2d1ce80);
}

} // namespace xp2::Hex
