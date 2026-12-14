
#if 0 // XP2 scaffold
// Hex::DynamicHexGrid<Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >
// XP2 pending 0x2d1b190
Hex::DynamicHexGrid<Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DynamicHexGrid() {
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
    throw "TODO: reconstruct 0x2d1b190";
}
// XP2 pending 0x2d1b530
Hex::DynamicHexGrid<Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::~DynamicHexGrid() {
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
    throw "TODO: reconstruct 0x2d1b530";
}
// XP2 pending 0x2d1b1c0
void Hex::DynamicHexGrid<Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::Resize(const FGXInt2 & i2Dims) {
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
    throw "TODO: reconstruct 0x2d1b1c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >
// XP2 pending 0x2d07250
Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DynamicHexGrid() {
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
    throw "TODO: reconstruct 0x2d07250";
}
// XP2 pending 0x2d07450
Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::~DynamicHexGrid() {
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
    throw "TODO: reconstruct 0x2d07450";
}
// XP2 pending 0x2d07300
void Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::Resize(const FGXInt2 & i2Dims) {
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
    throw "TODO: reconstruct 0x2d07300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >
// XP2 pending 0x2d1cce0
Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DynamicHexGrid() {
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
    throw "TODO: reconstruct 0x2d1cce0";
}
// XP2 pending 0x2d1ce80
Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::~DynamicHexGrid() {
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
    throw "TODO: reconstruct 0x2d1ce80";
}
// XP2 pending 0x2d1cd40
void Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::Resize(const FGXInt2 & i2Dims) {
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
    throw "TODO: reconstruct 0x2d1cd40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// Hex::GridPolicy_Base
// XP2 pending 0x2d074f0
Hex::GridPolicy_Base::GridPolicy_Base() {
    /* XP2 assembly
    0x2d074f0: jmp    1f7ecd0 <TFGXInt2<int>::TFGXInt2()@plt>
    */
    throw "TODO: reconstruct 0x2d074f0";
}
// XP2 pending 0x2d08470
FGXInt2 Hex::GridPolicy_Base::GetDims() const {
    /* XP2 assembly
    0x2d08470: mov    rax,QWORD PTR [rdi]
    0x2d08473: ret
    */
    throw "TODO: reconstruct 0x2d08470";
}
// XP2 pending 0x2d08570
bool Hex::GridPolicy_Base::IsIndexValid(const FGXInt2 & i2Index) const {
    /* XP2 assembly
    0x2d08570: mov    eax,DWORD PTR [rsi]
    0x2d08572: test   eax,eax
    0x2d08574: js     2d08588
    0x2d08576: cmp    eax,DWORD PTR [rdi]
    0x2d08578: jge    2d08588
    0x2d0857a: mov    eax,DWORD PTR [rsi+0x4]
    0x2d0857d: test   eax,eax
    0x2d0857f: js     2d08588
    0x2d08581: cmp    eax,DWORD PTR [rdi+0x4]
    0x2d08584: setl   al
    0x2d08587: ret
    0x2d08588: xor    eax,eax
    0x2d0858a: ret
    */
    throw "TODO: reconstruct 0x2d08570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>
// XP2 pending 0x2d1b570
Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>::HexGridData() {
    /* XP2 assembly
    0x2d1b570: push   rbx
    0x2d1b571: mov    rbx,rdi
    0x2d1b574: call   1e12f20 <Hex::SquareGridPolicyX_OptionalWrapX::SquareGridPolicyX_OptionalWrapX()@plt>
    0x2d1b579: mov    QWORD PTR [rbx+0x10],0x0
    0x2d1b581: xor    esi,esi
    0x2d1b583: xor    edx,edx
    0x2d1b585: mov    rdi,rbx
    0x2d1b588: pop    rbx
    0x2d1b589: jmp    1e07180 <TFGXInt2<int>::set(int, int)@plt>
    */
    throw "TODO: reconstruct 0x2d1b570";
}
// XP2 pending 0x2d1b2e0
CachedPlotData & Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>::GetValueFromIndex(int i, int j) const {
    /* XP2 assembly
    0x2d1b2e0: imul   edx,DWORD PTR [rdi]
    0x2d1b2e3: add    edx,esi
    0x2d1b2e5: movsxd rax,edx
    0x2d1b2e8: shl    rax,0x2
    0x2d1b2ec: add    rax,QWORD PTR [rdi+0x10]
    0x2d1b2f0: ret
    */
    throw "TODO: reconstruct 0x2d1b2e0";
}
// XP2 pending 0x2d1b280
CachedPlotData & Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>::GetValue(FGXInt2 i2Pos) const {
    /* XP2 assembly
    0x2d1b280: push   rbx
    0x2d1b281: mov    rbx,rdi
    0x2d1b284: call   1f13e30 <Hex::SquareGridPolicyX_OptionalWrapX::ToIndexFromGrid(TFGXInt2<int>) const@plt>
    0x2d1b289: mov    rdx,rax
    0x2d1b28c: shr    rdx,0x20
    0x2d1b290: mov    rdi,rbx
    0x2d1b293: mov    esi,eax
    0x2d1b295: call   2d1b2e0 <Hex::HexGridData<GameCore::Map::Territory::Builder::BuildBodiesOfWater()::CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>::GetValueFromIndex(int, int) const>
    0x2d1b29a: pop    rbx
    0x2d1b29b: ret
    */
    throw "TODO: reconstruct 0x2d1b280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>
// XP2 pending 0x2d07490
Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::HexGridData() {
    /* XP2 assembly
    0x2d07490: push   rbx
    0x2d07491: mov    rbx,rdi
    0x2d07494: call   1e12f20 <Hex::SquareGridPolicyX_OptionalWrapX::SquareGridPolicyX_OptionalWrapX()@plt>
    0x2d07499: mov    QWORD PTR [rbx+0x10],0x0
    0x2d074a1: xor    esi,esi
    0x2d074a3: xor    edx,edx
    0x2d074a5: mov    rdi,rbx
    0x2d074a8: pop    rbx
    0x2d074a9: jmp    1e07180 <TFGXInt2<int>::set(int, int)@plt>
    */
    throw "TODO: reconstruct 0x2d07490";
}
// XP2 pending 0x2d085b0
GameCore::Map::Region::RegionSplitter::MarkData & Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::GetValueFromIndex(int i, int j) const {
    /* XP2 assembly
    0x2d085b0: imul   edx,DWORD PTR [rdi]
    0x2d085b3: add    edx,esi
    0x2d085b5: movsxd rax,edx
    0x2d085b8: add    rax,QWORD PTR [rdi+0x10]
    0x2d085bc: ret
    */
    throw "TODO: reconstruct 0x2d085b0";
}
// XP2 pending 0x2d08590
GameCore::Map::Region::RegionSplitter::MarkData & Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::GetValue(FGXInt2 i2Pos) const {
    /* XP2 assembly
    0x2d08590: push   rbx
    0x2d08591: mov    rbx,rdi
    0x2d08594: call   1f13e30 <Hex::SquareGridPolicyX_OptionalWrapX::ToIndexFromGrid(TFGXInt2<int>) const@plt>
    0x2d08599: mov    rdx,rax
    0x2d0859c: shr    rdx,0x20
    0x2d085a0: mov    esi,eax
    0x2d085a2: mov    rdi,rbx
    0x2d085a5: pop    rbx
    0x2d085a6: jmp    1edba50 <Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::GetValueFromIndex(int, int) const@plt>
    */
    throw "TODO: reconstruct 0x2d08590";
}
// XP2 pending 0x2d085c0
GameCore::Map::Region::RegionSplitter::MarkData & Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::GetValue(const HEXVec_i & hiPos) const {
    /* XP2 assembly
    0x2d085c0: push   r14
    0x2d085c2: push   rbx
    0x2d085c3: sub    rsp,0x18
    0x2d085c7: mov    rbx,rdi
    0x2d085ca: lea    r14,[rsp+0x8]
    0x2d085cf: mov    rdi,r14
    0x2d085d2: call   1e6fd40 <HEXVec_i::HEXVec_i(HEXVec_i const&)@plt>
    0x2d085d7: mov    rdi,rbx
    0x2d085da: mov    rsi,r14
    0x2d085dd: call   1e7c680 <Hex::SquareGridPolicyX_OptionalWrapX::ToGridFromHex(HEXVec_i) const@plt>
    0x2d085e2: mov    rdi,rbx
    0x2d085e5: mov    rsi,rax
    0x2d085e8: call   1e17a10 <Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::GetValue(TFGXInt2<int>) const@plt>
    0x2d085ed: add    rsp,0x18
    0x2d085f1: pop    rbx
    0x2d085f2: pop    r14
    0x2d085f4: ret
    */
    throw "TODO: reconstruct 0x2d085c0";
}
// XP2 pending 0x2d08450
void Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::SetValueFromIndex(const int i, const int j, const GameCore::Map::Region::RegionSplitter::MarkData & kVal) {
    /* XP2 assembly
    0x2d08450: mov    rax,QWORD PTR [rdi+0x10]
    0x2d08454: imul   edx,DWORD PTR [rdi]
    0x2d08457: add    edx,esi
    0x2d08459: movsxd rdx,edx
    0x2d0845c: mov    cl,BYTE PTR [rcx]
    0x2d0845e: mov    BYTE PTR [rax+rdx*1],cl
    0x2d08461: ret
    */
    throw "TODO: reconstruct 0x2d08450";
}
// XP2 pending 0x2d083e0
void Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::SetValue(FGXInt2 i2Pos, const GameCore::Map::Region::RegionSplitter::MarkData & kVal) {
    /* XP2 assembly
    0x2d083e0: push   r14
    0x2d083e2: push   rbx
    0x2d083e3: push   rax
    0x2d083e4: mov    r14,rdx
    0x2d083e7: mov    rbx,rdi
    0x2d083ea: call   1f13e30 <Hex::SquareGridPolicyX_OptionalWrapX::ToIndexFromGrid(TFGXInt2<int>) const@plt>
    0x2d083ef: mov    rdx,rax
    0x2d083f2: shr    rdx,0x20
    0x2d083f6: mov    esi,eax
    0x2d083f8: mov    rdi,rbx
    0x2d083fb: mov    rcx,r14
    0x2d083fe: add    rsp,0x8
    0x2d08402: pop    rbx
    0x2d08403: pop    r14
    0x2d08405: jmp    1e4b310 <Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::SetValueFromIndex(int, int, GameCore::Map::Region::RegionSplitter::MarkData const&)@plt>
    */
    throw "TODO: reconstruct 0x2d083e0";
}
// XP2 pending 0x2d07770
void Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::SetAll(const GameCore::Map::Region::RegionSplitter::MarkData & kVal) {
    /* XP2 assembly
    0x2d07770: movsxd rcx,DWORD PTR [rdi+0x4]
    0x2d07774: movsxd rax,DWORD PTR [rdi]
    0x2d07777: imul   rax,rcx
    0x2d0777b: test   eax,eax
    0x2d0777d: je     2d0779f
    0x2d0777f: mov    rcx,QWORD PTR [rdi+0x10]
    0x2d07783: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d07790: movzx  edx,BYTE PTR [rsi]
    0x2d07793: mov    BYTE PTR [rcx],dl
    0x2d07795: add    rcx,0x1
    0x2d07799: add    rax,0xffffffffffffffff
    0x2d0779d: jne    2d07790
    0x2d0779f: ret
    */
    throw "TODO: reconstruct 0x2d07770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>
// XP2 pending 0x2d1cec0
Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::HexGridData() {
    /* XP2 assembly
    0x2d1cec0: push   rbx
    0x2d1cec1: mov    rbx,rdi
    0x2d1cec4: call   1e12f20 <Hex::SquareGridPolicyX_OptionalWrapX::SquareGridPolicyX_OptionalWrapX()@plt>
    0x2d1cec9: mov    QWORD PTR [rbx+0x10],0x0
    0x2d1ced1: xor    esi,esi
    0x2d1ced3: xor    edx,edx
    0x2d1ced5: mov    rdi,rbx
    0x2d1ced8: pop    rbx
    0x2d1ced9: jmp    1e07180 <TFGXInt2<int>::set(int, int)@plt>
    */
    throw "TODO: reconstruct 0x2d1cec0";
}
// XP2 pending 0x2d1de80
GameCore::Map::Territory::OceanSplitter::MarkData & Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::GetValueFromIndex(int i, int j) const {
    /* XP2 assembly
    0x2d1de80: imul   edx,DWORD PTR [rdi]
    0x2d1de83: add    edx,esi
    0x2d1de85: movsxd rax,edx
    0x2d1de88: add    rax,QWORD PTR [rdi+0x10]
    0x2d1de8c: ret
    */
    throw "TODO: reconstruct 0x2d1de80";
}
// XP2 pending 0x2d1ddd0
GameCore::Map::Territory::OceanSplitter::MarkData & Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::GetValue(FGXInt2 i2Pos) const {
    /* XP2 assembly
    0x2d1ddd0: push   rbx
    0x2d1ddd1: mov    rbx,rdi
    0x2d1ddd4: call   1f13e30 <Hex::SquareGridPolicyX_OptionalWrapX::ToIndexFromGrid(TFGXInt2<int>) const@plt>
    0x2d1ddd9: mov    rdx,rax
    0x2d1dddc: shr    rdx,0x20
    0x2d1dde0: mov    esi,eax
    0x2d1dde2: mov    rdi,rbx
    0x2d1dde5: pop    rbx
    0x2d1dde6: jmp    1e76d10 <Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::GetValueFromIndex(int, int) const@plt>
    */
    throw "TODO: reconstruct 0x2d1ddd0";
}
// XP2 pending 0x2d1ddf0
GameCore::Map::Territory::OceanSplitter::MarkData & Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::GetValue(const HEXVec_i & hiPos) const {
    /* XP2 assembly
    0x2d1ddf0: push   r14
    0x2d1ddf2: push   rbx
    0x2d1ddf3: sub    rsp,0x18
    0x2d1ddf7: mov    rbx,rdi
    0x2d1ddfa: lea    r14,[rsp+0x8]
    0x2d1ddff: mov    rdi,r14
    0x2d1de02: call   1e6fd40 <HEXVec_i::HEXVec_i(HEXVec_i const&)@plt>
    0x2d1de07: mov    rdi,rbx
    0x2d1de0a: mov    rsi,r14
    0x2d1de0d: call   1e7c680 <Hex::SquareGridPolicyX_OptionalWrapX::ToGridFromHex(HEXVec_i) const@plt>
    0x2d1de12: mov    rdi,rbx
    0x2d1de15: mov    rsi,rax
    0x2d1de18: call   1f29fd0 <Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::GetValue(TFGXInt2<int>) const@plt>
    0x2d1de1d: add    rsp,0x18
    0x2d1de21: pop    rbx
    0x2d1de22: pop    r14
    0x2d1de24: ret
    */
    throw "TODO: reconstruct 0x2d1ddf0";
}
// XP2 pending 0x2d1de60
void Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::SetValueFromIndex(const int i, const int j, const GameCore::Map::Territory::OceanSplitter::MarkData & kVal) {
    /* XP2 assembly
    0x2d1de60: mov    rax,QWORD PTR [rdi+0x10]
    0x2d1de64: imul   edx,DWORD PTR [rdi]
    0x2d1de67: add    edx,esi
    0x2d1de69: movsxd rdx,edx
    0x2d1de6c: mov    cl,BYTE PTR [rcx]
    0x2d1de6e: mov    BYTE PTR [rax+rdx*1],cl
    0x2d1de71: ret
    */
    throw "TODO: reconstruct 0x2d1de60";
}
// XP2 pending 0x2d1dee0
void Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::SetValue(FGXInt2 i2Pos, const GameCore::Map::Territory::OceanSplitter::MarkData & kVal) {
    /* XP2 assembly
    0x2d1dee0: push   r14
    0x2d1dee2: push   rbx
    0x2d1dee3: push   rax
    0x2d1dee4: mov    r14,rdx
    0x2d1dee7: mov    rbx,rdi
    0x2d1deea: call   1f13e30 <Hex::SquareGridPolicyX_OptionalWrapX::ToIndexFromGrid(TFGXInt2<int>) const@plt>
    0x2d1deef: mov    rdx,rax
    0x2d1def2: shr    rdx,0x20
    0x2d1def6: mov    esi,eax
    0x2d1def8: mov    rdi,rbx
    0x2d1defb: mov    rcx,r14
    0x2d1defe: add    rsp,0x8
    0x2d1df02: pop    rbx
    0x2d1df03: pop    r14
    0x2d1df05: jmp    1e5ff40 <Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::SetValueFromIndex(int, int, GameCore::Map::Territory::OceanSplitter::MarkData const&)@plt>
    */
    throw "TODO: reconstruct 0x2d1dee0";
}
// XP2 pending 0x2d1dd90
void Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::SetValue(const HEXVec_i & hiPos, const GameCore::Map::Territory::OceanSplitter::MarkData & kVal) {
    /* XP2 assembly
    0x2d1dd90: push   r15
    0x2d1dd92: push   r14
    0x2d1dd94: push   rbx
    0x2d1dd95: sub    rsp,0x10
    0x2d1dd99: mov    r14,rdx
    0x2d1dd9c: mov    rbx,rdi
    0x2d1dd9f: mov    r15,rsp
    0x2d1dda2: mov    rdi,r15
    0x2d1dda5: call   1e6fd40 <HEXVec_i::HEXVec_i(HEXVec_i const&)@plt>
    0x2d1ddaa: mov    rdi,rbx
    0x2d1ddad: mov    rsi,r15
    0x2d1ddb0: call   1e7c680 <Hex::SquareGridPolicyX_OptionalWrapX::ToGridFromHex(HEXVec_i) const@plt>
    0x2d1ddb5: mov    rdi,rbx
    0x2d1ddb8: mov    rsi,rax
    0x2d1ddbb: mov    rdx,r14
    0x2d1ddbe: call   1f829d0 <Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::SetValue(TFGXInt2<int>, GameCore::Map::Territory::OceanSplitter::MarkData const&)@plt>
    0x2d1ddc3: add    rsp,0x10
    0x2d1ddc7: pop    rbx
    0x2d1ddc8: pop    r14
    0x2d1ddca: pop    r15
    0x2d1ddcc: ret
    */
    throw "TODO: reconstruct 0x2d1dd90";
}
// XP2 pending 0x2d1d060
void Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>::SetAll(const GameCore::Map::Territory::OceanSplitter::MarkData & kVal) {
    /* XP2 assembly
    0x2d1d060: movsxd rcx,DWORD PTR [rdi+0x4]
    0x2d1d064: movsxd rax,DWORD PTR [rdi]
    0x2d1d067: imul   rax,rcx
    0x2d1d06b: test   eax,eax
    0x2d1d06d: je     2d1d08f
    0x2d1d06f: mov    rcx,QWORD PTR [rdi+0x10]
    0x2d1d073: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d1d080: movzx  edx,BYTE PTR [rsi]
    0x2d1d083: mov    BYTE PTR [rcx],dl
    0x2d1d085: add    rcx,0x1
    0x2d1d089: add    rax,0xffffffffffffffff
    0x2d1d08d: jne    2d1d080
    0x2d1d08f: ret
    */
    throw "TODO: reconstruct 0x2d1d060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// Hex::SquareGridPolicyX_OptionalWrapX
// XP2 pending 0x2d074d0
Hex::SquareGridPolicyX_OptionalWrapX::SquareGridPolicyX_OptionalWrapX() {
    /* XP2 assembly
    0x2d074d0: push   rbx
    0x2d074d1: mov    rbx,rdi
    0x2d074d4: call   1f475c0 <Hex::GridPolicy_Base::GridPolicy_Base()@plt>
    0x2d074d9: mov    BYTE PTR [rbx+0x8],0x0
    0x2d074dd: pop    rbx
    0x2d074de: ret
    */
    throw "TODO: reconstruct 0x2d074d0";
}
// XP2 pending 0x2d083a0
HEXVec_i Hex::SquareGridPolicyX_OptionalWrapX::ToHexFromGrid(FGXInt2 i2Pos) const {
    /* XP2 assembly
    0x2d083a0: push   rbx
    0x2d083a1: sub    rsp,0x10
    0x2d083a5: mov    rbx,rdi
    0x2d083a8: mov    rax,rdx
    0x2d083ab: shr    rax,0x20
    0x2d083af: mov    rcx,rdx
    0x2d083b2: sar    rcx,0x21
    0x2d083b6: sub    edx,ecx
    0x2d083b8: mov    rdi,rsp
    0x2d083bb: mov    esi,edx
    0x2d083bd: mov    edx,eax
    0x2d083bf: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x2d083c4: mov    esi,DWORD PTR [rsp]
    0x2d083c7: mov    edx,DWORD PTR [rsp+0x4]
    0x2d083cb: mov    rdi,rbx
    0x2d083ce: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x2d083d3: mov    rax,rbx
    0x2d083d6: add    rsp,0x10
    0x2d083da: pop    rbx
    0x2d083db: ret
    */
    throw "TODO: reconstruct 0x2d083a0";
}
// XP2 pending 0x2d08540
FGXInt2 Hex::SquareGridPolicyX_OptionalWrapX::ToGridFromHex(const HEXVec_i hiPos) const {
    /* XP2 assembly
    0x2d08540: sub    rsp,0x18
    0x2d08544: mov    rdi,rsp
    0x2d08547: call   1e6fd40 <HEXVec_i::HEXVec_i(HEXVec_i const&)@plt>
    0x2d0854c: mov    edx,DWORD PTR [rsp+0x4]
    0x2d08550: mov    esi,edx
    0x2d08552: sar    esi,1
    0x2d08554: add    esi,DWORD PTR [rsp]
    0x2d08557: mov    DWORD PTR [rsp],esi
    0x2d0855a: lea    rdi,[rsp+0x10]
    0x2d0855f: call   1e39df0 <TFGXInt2<int>::TFGXInt2(int, int)@plt>
    0x2d08564: mov    rax,QWORD PTR [rsp+0x10]
    0x2d08569: add    rsp,0x18
    0x2d0856d: ret
    */
    throw "TODO: reconstruct 0x2d08540";
}
// XP2 pending 0x2d08480
FGXInt2 Hex::SquareGridPolicyX_OptionalWrapX::ToIndexFromHex(const HEXVec_i hiPos) const {
    /* XP2 assembly
    0x2d08480: push   r14
    0x2d08482: push   rbx
    0x2d08483: sub    rsp,0x18
    0x2d08487: mov    rbx,rdi
    0x2d0848a: lea    r14,[rsp+0x8]
    0x2d0848f: mov    rdi,r14
    0x2d08492: call   1e6fd40 <HEXVec_i::HEXVec_i(HEXVec_i const&)@plt>
    0x2d08497: mov    rdi,rbx
    0x2d0849a: mov    rsi,r14
    0x2d0849d: call   1e7c680 <Hex::SquareGridPolicyX_OptionalWrapX::ToGridFromHex(HEXVec_i) const@plt>
    0x2d084a2: mov    rdi,rbx
    0x2d084a5: mov    rsi,rax
    0x2d084a8: call   1f13e30 <Hex::SquareGridPolicyX_OptionalWrapX::ToIndexFromGrid(TFGXInt2<int>) const@plt>
    0x2d084ad: add    rsp,0x18
    0x2d084b1: pop    rbx
    0x2d084b2: pop    r14
    0x2d084b4: ret
    */
    throw "TODO: reconstruct 0x2d08480";
}
// XP2 pending 0x2d08410
FGXInt2 Hex::SquareGridPolicyX_OptionalWrapX::ToIndexFromGrid(FGXInt2 i2Grid) const {
    /* XP2 assembly
    0x2d08410: movabs r8,0xffffffff00000000
    0x2d0841a: and    r8,rsi
    0x2d0841d: cmp    BYTE PTR [rdi+0x8],0x0
    0x2d08421: je     2d08442
    0x2d08423: mov    ecx,DWORD PTR [rdi]
    0x2d08425: test   esi,esi
    0x2d08427: jns    2d0843b
    0x2d08429: mov    eax,DWORD PTR [rdi]
    0x2d0842b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d08430: shl    ecx,0x4
    0x2d08433: add    esi,ecx
    0x2d08435: mov    ecx,eax
    0x2d08437: js     2d08430
    0x2d08439: mov    ecx,eax
    0x2d0843b: mov    eax,esi
    0x2d0843d: cdq
    0x2d0843e: idiv   ecx
    0x2d08440: mov    esi,edx
    0x2d08442: mov    eax,esi
    0x2d08444: or     r8,rax
    0x2d08447: mov    rax,r8
    0x2d0844a: ret
    */
    throw "TODO: reconstruct 0x2d08410";
}
// XP2 pending 0x2d09260
bool Hex::SquareGridPolicyX_OptionalWrapX::IsPositionValid(const HEXVec_i & hiPos) const {
    /* XP2 assembly
    0x2d09260: push   r14
    0x2d09262: push   rbx
    0x2d09263: sub    rsp,0x18
    0x2d09267: mov    rbx,rdi
    0x2d0926a: lea    r14,[rsp+0x8]
    0x2d0926f: mov    rdi,r14
    0x2d09272: call   1e6fd40 <HEXVec_i::HEXVec_i(HEXVec_i const&)@plt>
    0x2d09277: mov    rdi,rbx
    0x2d0927a: mov    rsi,r14
    0x2d0927d: call   1eb5ad0 <Hex::SquareGridPolicyX_OptionalWrapX::ToIndexFromHex(HEXVec_i) const@plt>
    0x2d09282: mov    QWORD PTR [rsp],rax
    0x2d09286: mov    rsi,rsp
    0x2d09289: mov    rdi,rbx
    0x2d0928c: call   1e71210 <Hex::GridPolicy_Base::IsIndexValid(TFGXInt2<int> const&) const@plt>
    0x2d09291: add    rsp,0x18
    0x2d09295: pop    rbx
    0x2d09296: pop    r14
    0x2d09298: ret
    */
    throw "TODO: reconstruct 0x2d09260";
}
// XP2 pending 0x2d084c0
bool Hex::SquareGridPolicyX_OptionalWrapX::IsPositionValid(const FGXInt2 & i2Pos) const {
    /* XP2 assembly
    0x2d084c0: push   rbx
    0x2d084c1: sub    rsp,0x10
    0x2d084c5: mov    rbx,rdi
    0x2d084c8: mov    rsi,QWORD PTR [rsi]
    0x2d084cb: call   1f13e30 <Hex::SquareGridPolicyX_OptionalWrapX::ToIndexFromGrid(TFGXInt2<int>) const@plt>
    0x2d084d0: mov    QWORD PTR [rsp+0x8],rax
    0x2d084d5: lea    rsi,[rsp+0x8]
    0x2d084da: mov    rdi,rbx
    0x2d084dd: call   1e71210 <Hex::GridPolicy_Base::IsIndexValid(TFGXInt2<int> const&) const@plt>
    0x2d084e2: add    rsp,0x10
    0x2d084e6: pop    rbx
    0x2d084e7: ret
    */
    throw "TODO: reconstruct 0x2d084c0";
}
// XP2 pending 0x2d073c0
void Hex::SquareGridPolicyX_OptionalWrapX::SetWrapX(bool bWrapX) {
    /* XP2 assembly
    0x2d073c0: mov    BYTE PTR [rdi+0x8],sil
    0x2d073c4: ret
    */
    throw "TODO: reconstruct 0x2d073c0";
}
#endif // XP2 scaffold
