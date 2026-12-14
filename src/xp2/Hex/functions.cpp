#include "xp2/Hex/functions.hpp"

namespace xp2::Hex {

// XP2 pending 0x2166be0
xp2::Type<"HEXVec_i"> RoundToInt(const xp2::Type<"HEXVec"> & pIn) {
    /* XP2 assembly
    0x2166be0: push   r15
    0x2166be2: push   r14
    0x2166be4: push   rbx
    0x2166be5: sub    rsp,0x10
    0x2166be9: mov    rbx,rsi
    0x2166bec: mov    r14,rdi
    0x2166bef: mov    r15,rsp
    0x2166bf2: mov    rdi,r15
    0x2166bf5: call   1e2cbd0 <HEXVec::HEXVec()@plt>
    0x2166bfa: mov    edx,0x1
    0x2166bff: mov    rdi,r15
    0x2166c02: mov    rsi,rbx
    0x2166c05: call   1fb4ff0 <Hex::RoundArray(HEXVec*, HEXVec const*, unsigned int)@plt>
    0x2166c0a: movss  xmm0,DWORD PTR [rsp]
    0x2166c0f: call   1e147c0 <Math::float_to_int(float)@plt>
    0x2166c14: mov    ebx,eax
    0x2166c16: movss  xmm0,DWORD PTR [rsp+0x4]
    0x2166c1c: call   1e147c0 <Math::float_to_int(float)@plt>
    0x2166c21: mov    rdi,r14
    0x2166c24: mov    esi,ebx
    0x2166c26: mov    edx,eax
    0x2166c28: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x2166c2d: mov    rax,r14
    0x2166c30: add    rsp,0x10
    0x2166c34: pop    rbx
    0x2166c35: pop    r14
    0x2166c37: pop    r15
    0x2166c39: ret
    */
    xp2::unimplemented(0x2166be0);
}

// XP2 pending 0x2d074b0
void InitializeHexGridData(xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >"> * pHexGrid, xp2::Specialization<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > ">) {
    /* XP2 assembly
    0x2d074b0: mov    QWORD PTR [rdi+0x10],0x0
    0x2d074b8: xor    esi,esi
    0x2d074ba: xor    edx,edx
    0x2d074bc: jmp    1e07180 <TFGXInt2<int>::set(int, int)@plt>
    */
    xp2::unimplemented(0x2d074b0);
}

// XP2 pending 0x2d07550
void ReleaseHexGridData(xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >"> * pHexGrid, xp2::Type<"Platform::HeapAllocator<0, 0>"> kMemHook, xp2::Specialization<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >, Platform::HeapAllocator<0, 0> ">) {
    /* XP2 assembly
    0x2d07550: push   rbx
    0x2d07551: mov    rbx,rdi
    0x2d07554: mov    rax,QWORD PTR [rbx+0x10]
    0x2d07558: mov    rdi,rsi
    0x2d0755b: mov    rsi,rax
    0x2d0755e: call   1e4b220 <Platform::Allocator::LocalFree(void*)@plt>
    0x2d07563: mov    QWORD PTR [rbx+0x10],0x0
    0x2d0756b: xor    esi,esi
    0x2d0756d: xor    edx,edx
    0x2d0756f: mov    rdi,rbx
    0x2d07572: pop    rbx
    0x2d07573: jmp    1e07180 <TFGXInt2<int>::set(int, int)@plt>
    */
    xp2::unimplemented(0x2d07550);
}

// XP2 pending 0x2d075a0
void InitializeHexGridData(xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >"> * pHexGrid, xp2::Type<"FGXInt2"> i2Dims, const xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T"> & kDefault, xp2::Type<"Platform::HeapAllocator<0, 0>"> kMemHook, xp2::Specialization<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >, Platform::HeapAllocator<0, 0> ">) {
    /* XP2 assembly
    0x2d075a0: push   r15
    0x2d075a2: push   r14
    0x2d075a4: push   rbx
    0x2d075a5: mov    r14,rdx
    0x2d075a8: mov    rbx,rsi
    0x2d075ab: mov    r15,rdi
    0x2d075ae: movsxd rax,ebx
    0x2d075b1: sar    rsi,0x20
    0x2d075b5: imul   rsi,rax
    0x2d075b9: mov    edx,0x1
    0x2d075be: mov    rdi,rcx
    0x2d075c1: call   1f8e650 <Platform::Allocator::LocalAlloc(unsigned long, unsigned long)@plt>
    0x2d075c6: mov    rdi,r15
    0x2d075c9: mov    rsi,rbx
    0x2d075cc: mov    rdx,r14
    0x2d075cf: mov    rcx,rax
    0x2d075d2: pop    rbx
    0x2d075d3: pop    r14
    0x2d075d5: pop    r15
    0x2d075d7: jmp    1e10210 <void Hex::InitializeHexGridData<Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > >(Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >*, TFGXInt2<int>, Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T const&, Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T*)@plt>
    */
    xp2::unimplemented(0x2d075a0);
}

// XP2 pending 0x2d075f0
void ReleaseHexGridData(xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >"> * pHexGrid, xp2::Specialization<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > ">) {
    /* XP2 assembly
    0x2d075f0: mov    QWORD PTR [rdi+0x10],0x0
    0x2d075f8: xor    esi,esi
    0x2d075fa: xor    edx,edx
    0x2d075fc: jmp    1e07180 <TFGXInt2<int>::set(int, int)@plt>
    */
    xp2::unimplemented(0x2d075f0);
}

// XP2 pending 0x2d07610
void InitializeHexGridData(xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >"> * pHexGrid, xp2::Type<"FGXInt2"> i2Dims, const xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T"> & kDefault, xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T"> * pData, xp2::Specialization<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > ">) {
    /* XP2 assembly
    0x2d07610: mov    rax,rsi
    0x2d07613: shr    rax,0x20
    0x2d07617: mov    DWORD PTR [rdi],esi
    0x2d07619: mov    DWORD PTR [rdi+0x4],eax
    0x2d0761c: mov    QWORD PTR [rdi+0x10],rcx
    0x2d07620: imul   eax,esi
    0x2d07623: test   eax,eax
    0x2d07625: jle    2d07643
    0x2d07627: mov    r8d,eax
    0x2d0762a: xor    ecx,ecx
    0x2d0762c: nop    DWORD PTR [rax+0x0]
    0x2d07630: mov    rsi,QWORD PTR [rdi+0x10]
    0x2d07634: movzx  eax,BYTE PTR [rdx]
    0x2d07637: mov    BYTE PTR [rsi+rcx*1],al
    0x2d0763a: add    rcx,0x1
    0x2d0763e: cmp    r8,rcx
    0x2d07641: jne    2d07630
    0x2d07643: ret
    */
    xp2::unimplemented(0x2d07610);
}

// XP2 pending 0x2d1b590
void InitializeHexGridData(xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >"> * pHexGrid, xp2::Specialization<"Hex::DynamicHexGrid<Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > ">) {
    /* XP2 assembly
    0x2d1b590: mov    QWORD PTR [rdi+0x10],0x0
    0x2d1b598: xor    esi,esi
    0x2d1b59a: xor    edx,edx
    0x2d1b59c: jmp    1e07180 <TFGXInt2<int>::set(int, int)@plt>
    */
    xp2::unimplemented(0x2d1b590);
}

// XP2 pending 0x2d1b5b0
void ReleaseHexGridData(xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >"> * pHexGrid, xp2::Type<"Platform::HeapAllocator<0, 0>"> kMemHook, xp2::Specialization<"Hex::DynamicHexGrid<Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >, Platform::HeapAllocator<0, 0> ">) {
    /* XP2 assembly
    0x2d1b5b0: push   rbx
    0x2d1b5b1: mov    rbx,rdi
    0x2d1b5b4: mov    rax,QWORD PTR [rbx+0x10]
    0x2d1b5b8: mov    rdi,rsi
    0x2d1b5bb: mov    rsi,rax
    0x2d1b5be: call   1e4b220 <Platform::Allocator::LocalFree(void*)@plt>
    0x2d1b5c3: mov    QWORD PTR [rbx+0x10],0x0
    0x2d1b5cb: xor    esi,esi
    0x2d1b5cd: xor    edx,edx
    0x2d1b5cf: mov    rdi,rbx
    0x2d1b5d2: pop    rbx
    0x2d1b5d3: jmp    1e07180 <TFGXInt2<int>::set(int, int)@plt>
    */
    xp2::unimplemented(0x2d1b5b0);
}

// XP2 pending 0x2d1b5e0
void InitializeHexGridData(xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >"> * pHexGrid, xp2::Type<"FGXInt2"> i2Dims, const xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T"> & kDefault, xp2::Type<"Platform::HeapAllocator<0, 0>"> kMemHook, xp2::Specialization<"Hex::DynamicHexGrid<Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >, Platform::HeapAllocator<0, 0> ">) {
    /* XP2 assembly
    0x2d1b5e0: push   r15
    0x2d1b5e2: push   r14
    0x2d1b5e4: push   rbx
    0x2d1b5e5: mov    r14,rdx
    0x2d1b5e8: mov    rbx,rsi
    0x2d1b5eb: mov    r15,rdi
    0x2d1b5ee: movsxd rax,ebx
    0x2d1b5f1: sar    rsi,0x20
    0x2d1b5f5: imul   rsi,rax
    0x2d1b5f9: shl    rsi,0x2
    0x2d1b5fd: mov    edx,0x4
    0x2d1b602: mov    rdi,rcx
    0x2d1b605: call   1f8e650 <Platform::Allocator::LocalAlloc(unsigned long, unsigned long)@plt>
    0x2d1b60a: mov    rdi,r15
    0x2d1b60d: mov    rsi,rbx
    0x2d1b610: mov    rdx,r14
    0x2d1b613: mov    rcx,rax
    0x2d1b616: pop    rbx
    0x2d1b617: pop    r14
    0x2d1b619: pop    r15
    0x2d1b61b: jmp    2d1b640 <void Hex::InitializeHexGridData<Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::Builder::BuildBodiesOfWater()::CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > >(Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::Builder::BuildBodiesOfWater()::CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >*, TFGXInt2<int>, Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::Builder::BuildBodiesOfWater()::CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T const&, Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::Builder::BuildBodiesOfWater()::CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T*)>
    */
    xp2::unimplemented(0x2d1b5e0);
}

// XP2 pending 0x2d1b620
void ReleaseHexGridData(xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >"> * pHexGrid, xp2::Specialization<"Hex::DynamicHexGrid<Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > ">) {
    /* XP2 assembly
    0x2d1b620: mov    QWORD PTR [rdi+0x10],0x0
    0x2d1b628: xor    esi,esi
    0x2d1b62a: xor    edx,edx
    0x2d1b62c: jmp    1e07180 <TFGXInt2<int>::set(int, int)@plt>
    */
    xp2::unimplemented(0x2d1b620);
}

// XP2 pending 0x2d1b640
void InitializeHexGridData(xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >"> * pHexGrid, xp2::Type<"FGXInt2"> i2Dims, const xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T"> & kDefault, xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T"> * pData, xp2::Specialization<"Hex::DynamicHexGrid<Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > ">) {
    /* XP2 assembly
    0x2d1b640: mov    rax,rsi
    0x2d1b643: shr    rax,0x20
    0x2d1b647: mov    DWORD PTR [rdi],esi
    0x2d1b649: mov    DWORD PTR [rdi+0x4],eax
    0x2d1b64c: mov    QWORD PTR [rdi+0x10],rcx
    0x2d1b650: imul   eax,esi
    0x2d1b653: test   eax,eax
    0x2d1b655: jle    2d1b672
    0x2d1b657: mov    r8d,eax
    0x2d1b65a: xor    ecx,ecx
    0x2d1b65c: nop    DWORD PTR [rax+0x0]
    0x2d1b660: mov    rsi,QWORD PTR [rdi+0x10]
    0x2d1b664: mov    eax,DWORD PTR [rdx]
    0x2d1b666: mov    DWORD PTR [rsi+rcx*4],eax
    0x2d1b669: add    rcx,0x1
    0x2d1b66d: cmp    r8,rcx
    0x2d1b670: jne    2d1b660
    0x2d1b672: ret
    */
    xp2::unimplemented(0x2d1b640);
}

// XP2 pending 0x2d1cee0
void InitializeHexGridData(xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >"> * pHexGrid, xp2::Specialization<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > ">) {
    /* XP2 assembly
    0x2d1cee0: mov    QWORD PTR [rdi+0x10],0x0
    0x2d1cee8: xor    esi,esi
    0x2d1ceea: xor    edx,edx
    0x2d1ceec: jmp    1e07180 <TFGXInt2<int>::set(int, int)@plt>
    */
    xp2::unimplemented(0x2d1cee0);
}

// XP2 pending 0x2d1cf00
void ReleaseHexGridData(xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >"> * pHexGrid, xp2::Type<"Platform::HeapAllocator<0, 0>"> kMemHook, xp2::Specialization<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >, Platform::HeapAllocator<0, 0> ">) {
    /* XP2 assembly
    0x2d1cf00: push   rbx
    0x2d1cf01: mov    rbx,rdi
    0x2d1cf04: mov    rax,QWORD PTR [rbx+0x10]
    0x2d1cf08: mov    rdi,rsi
    0x2d1cf0b: mov    rsi,rax
    0x2d1cf0e: call   1e4b220 <Platform::Allocator::LocalFree(void*)@plt>
    0x2d1cf13: mov    QWORD PTR [rbx+0x10],0x0
    0x2d1cf1b: xor    esi,esi
    0x2d1cf1d: xor    edx,edx
    0x2d1cf1f: mov    rdi,rbx
    0x2d1cf22: pop    rbx
    0x2d1cf23: jmp    1e07180 <TFGXInt2<int>::set(int, int)@plt>
    */
    xp2::unimplemented(0x2d1cf00);
}

// XP2 pending 0x2d1cf30
void InitializeHexGridData(xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >"> * pHexGrid, xp2::Type<"FGXInt2"> i2Dims, const xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T"> & kDefault, xp2::Type<"Platform::HeapAllocator<0, 0>"> kMemHook, xp2::Specialization<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >, Platform::HeapAllocator<0, 0> ">) {
    /* XP2 assembly
    0x2d1cf30: push   r15
    0x2d1cf32: push   r14
    0x2d1cf34: push   rbx
    0x2d1cf35: mov    r14,rdx
    0x2d1cf38: mov    rbx,rsi
    0x2d1cf3b: mov    r15,rdi
    0x2d1cf3e: movsxd rax,ebx
    0x2d1cf41: sar    rsi,0x20
    0x2d1cf45: imul   rsi,rax
    0x2d1cf49: mov    edx,0x1
    0x2d1cf4e: mov    rdi,rcx
    0x2d1cf51: call   1f8e650 <Platform::Allocator::LocalAlloc(unsigned long, unsigned long)@plt>
    0x2d1cf56: mov    rdi,r15
    0x2d1cf59: mov    rsi,rbx
    0x2d1cf5c: mov    rdx,r14
    0x2d1cf5f: mov    rcx,rax
    0x2d1cf62: pop    rbx
    0x2d1cf63: pop    r14
    0x2d1cf65: pop    r15
    0x2d1cf67: jmp    1f57f50 <void Hex::InitializeHexGridData<Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > >(Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >*, TFGXInt2<int>, Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T const&, Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T*)@plt>
    */
    xp2::unimplemented(0x2d1cf30);
}

// XP2 pending 0x2d1cf80
void ReleaseHexGridData(xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >"> * pHexGrid, xp2::Specialization<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > ">) {
    /* XP2 assembly
    0x2d1cf80: mov    QWORD PTR [rdi+0x10],0x0
    0x2d1cf88: xor    esi,esi
    0x2d1cf8a: xor    edx,edx
    0x2d1cf8c: jmp    1e07180 <TFGXInt2<int>::set(int, int)@plt>
    */
    xp2::unimplemented(0x2d1cf80);
}

// XP2 pending 0x2d1cfa0
void InitializeHexGridData(xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >"> * pHexGrid, xp2::Type<"FGXInt2"> i2Dims, const xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T"> & kDefault, xp2::Type<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> >::DATA_T"> * pData, xp2::Specialization<"Hex::DynamicHexGrid<Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0> > ">) {
    /* XP2 assembly
    0x2d1cfa0: mov    rax,rsi
    0x2d1cfa3: shr    rax,0x20
    0x2d1cfa7: mov    DWORD PTR [rdi],esi
    0x2d1cfa9: mov    DWORD PTR [rdi+0x4],eax
    0x2d1cfac: mov    QWORD PTR [rdi+0x10],rcx
    0x2d1cfb0: imul   eax,esi
    0x2d1cfb3: test   eax,eax
    0x2d1cfb5: jle    2d1cfd3
    0x2d1cfb7: mov    r8d,eax
    0x2d1cfba: xor    ecx,ecx
    0x2d1cfbc: nop    DWORD PTR [rax+0x0]
    0x2d1cfc0: mov    rsi,QWORD PTR [rdi+0x10]
    0x2d1cfc4: movzx  eax,BYTE PTR [rdx]
    0x2d1cfc7: mov    BYTE PTR [rsi+rcx*1],al
    0x2d1cfca: add    rcx,0x1
    0x2d1cfce: cmp    r8,rcx
    0x2d1cfd1: jne    2d1cfc0
    0x2d1cfd3: ret
    */
    xp2::unimplemented(0x2d1cfa0);
}

} // namespace xp2::Hex
