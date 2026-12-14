#include "GameCore/Definition/map_xp2.hpp"

namespace GameCore::Definition {

// XP2 pending 0x22025b0
void Map_XP2::SetMapSizeType(const char * mapSizeType) {
    /* XP2 assembly
    0x22025b0: push   r14
    0x22025b2: push   rbx
    0x22025b3: push   rax
    0x22025b4: mov    rbx,rsi
    0x22025b7: mov    r14,rdi
    0x22025ba: lea    rdi,[r14+0x38]
    0x22025be: test   rbx,rbx
    0x22025c1: je     22025d5
    0x22025c3: mov    rsi,rbx
    0x22025c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22025cb: mov    rdi,rbx
    0x22025ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22025d3: jmp    22025dc
    0x22025d5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22025da: xor    eax,eax
    0x22025dc: mov    DWORD PTR [r14+0x18],eax
    0x22025e0: add    rsp,0x8
    0x22025e4: pop    rbx
    0x22025e5: pop    r14
    0x22025e7: ret
    */
    ::xp2::unimplemented(0x22025b0);
}

// XP2 pending 0x223ec10
void Map_XP2::Construct() {
    /* XP2 assembly
    0x223ec10: push   r14
    0x223ec12: push   rbx
    0x223ec13: push   rax
    0x223ec14: mov    rbx,rdi
    0x223ec17: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223ec1c: mov    rax,QWORD PTR [rip+0x18cbc7d]        # 3b0a8a0 <vtable for GameCore::Definition::Map_XP2+0xe48b8>
    0x223ec23: add    rax,0x10
    0x223ec27: mov    QWORD PTR [rbx],rax
    0x223ec2a: lea    rdi,[rbx+0x38]
    0x223ec2e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223ec33: add    rsp,0x8
    0x223ec37: pop    rbx
    0x223ec38: pop    r14
    0x223ec3a: ret
    0x223ec3b: mov    r14,rax
    0x223ec3e: mov    rdi,rbx
    0x223ec41: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223ec46: mov    rdi,r14
    0x223ec49: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x223ec10);
}

// XP2 pending 0x223ec50
void Map_XP2::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223ec50: mov    DWORD PTR [rdi+0x10],esi
    0x223ec53: ret
    */
    ::xp2::unimplemented(0x223ec50);
}

// XP2 pending 0x223ec60
void Map_XP2::SetCO2For1DegreeTempRise(int32_t cO2For1DegreeTempRise) {
    /* XP2 assembly
    0x223ec60: mov    DWORD PTR [rdi+0x1c],esi
    0x223ec63: ret
    */
    ::xp2::unimplemented(0x223ec60);
}

// XP2 pending 0x223ec70
void Map_XP2::SetDesertPlotCountToLabel(int32_t desertPlotCountToLabel) {
    /* XP2 assembly
    0x223ec70: mov    DWORD PTR [rdi+0x20],esi
    0x223ec73: ret
    */
    ::xp2::unimplemented(0x223ec70);
}

// XP2 pending 0x223ec80
void Map_XP2::SetLakePlotCountToLabel(int32_t lakePlotCountToLabel) {
    /* XP2 assembly
    0x223ec80: mov    DWORD PTR [rdi+0x24],esi
    0x223ec83: ret
    */
    ::xp2::unimplemented(0x223ec80);
}

// XP2 pending 0x223ec90
void Map_XP2::SetMountainPlotCountToLabel(int32_t mountainPlotCountToLabel) {
    /* XP2 assembly
    0x223ec90: mov    DWORD PTR [rdi+0x28],esi
    0x223ec93: ret
    */
    ::xp2::unimplemented(0x223ec90);
}

// XP2 pending 0x223eca0
void Map_XP2::SetOceanPlotCountToLabel(int32_t oceanPlotCountToLabel) {
    /* XP2 assembly
    0x223eca0: mov    DWORD PTR [rdi+0x2c],esi
    0x223eca3: ret
    */
    ::xp2::unimplemented(0x223eca0);
}

// XP2 pending 0x223ecb0
void Map_XP2::SetSeaPlotCountToLabel(int32_t seaPlotCountToLabel) {
    /* XP2 assembly
    0x223ecb0: mov    DWORD PTR [rdi+0x30],esi
    0x223ecb3: ret
    */
    ::xp2::unimplemented(0x223ecb0);
}

// XP2 pending 0x227dee0
// XP2 pending 0x227df10
void Map_XP2::Destruct() {
    /* XP2 assembly
    0x227dee0: push   rbx
    0x227dee1: mov    rbx,rdi
    0x227dee4: mov    rax,QWORD PTR [rip+0x188c9b5]        # 3b0a8a0 <vtable for GameCore::Definition::Map_XP2+0xe48b8>
    0x227deeb: add    rax,0x10
    0x227deef: mov    QWORD PTR [rbx],rax
    0x227def2: lea    rdi,[rbx+0x38]
    0x227def6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227defb: mov    rdi,rbx
    0x227defe: pop    rbx
    0x227deff: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227df10: push   rbx
    0x227df11: mov    rbx,rdi
    0x227df14: call   1eacbf0 <GameCore::Definition::Map_XP2::~Map_XP2()@plt>
    0x227df19: mov    rdi,rbx
    0x227df1c: pop    rbx
    0x227df1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227dee0);
}

// XP2 pending 0x22e4c20
void Map_XP2::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e4c20: mov    DWORD PTR [rdi+0x14],esi
    0x22e4c23: ret
    */
    ::xp2::unimplemented(0x22e4c20);
}

// XP2 pending 0x231ce40
void Map_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ce40: push   r14
    0x231ce42: push   rbx
    0x231ce43: push   rax
    0x231ce44: mov    r14,rsi
    0x231ce47: mov    rbx,rdi
    0x231ce4a: call   1fb6f90 <GameCore::Definition::Map_XP2::GetTypeName() const@plt>
    0x231ce4f: mov    rdi,rbx
    0x231ce52: mov    rsi,r14
    0x231ce55: mov    rdx,rax
    0x231ce58: add    rsp,0x8
    0x231ce5c: pop    rbx
    0x231ce5d: pop    r14
    0x231ce5f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231ce40);
}

// XP2 pending 0x231ce70
const char * Map_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231ce70: add    rdi,0x38
    0x231ce74: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231ce70);
}

} // namespace GameCore::Definition
