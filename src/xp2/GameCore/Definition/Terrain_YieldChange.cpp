#include "xp2/GameCore/Definition/Terrain_YieldChange.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2219fe0
void Terrain_YieldChange::SetTerrainType(const char * terrainType) {
    /* XP2 assembly
    0x2219fe0: push   r14
    0x2219fe2: push   rbx
    0x2219fe3: push   rax
    0x2219fe4: mov    rbx,rsi
    0x2219fe7: mov    r14,rdi
    0x2219fea: lea    rdi,[r14+0x28]
    0x2219fee: test   rbx,rbx
    0x2219ff1: je     221a005
    0x2219ff3: mov    rsi,rbx
    0x2219ff6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2219ffb: mov    rdi,rbx
    0x2219ffe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221a003: jmp    221a00c
    0x221a005: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221a00a: xor    eax,eax
    0x221a00c: mov    DWORD PTR [r14+0x18],eax
    0x221a010: add    rsp,0x8
    0x221a014: pop    rbx
    0x221a015: pop    r14
    0x221a017: ret
    */
    xp2::unimplemented(0x2219fe0);
}

// XP2 pending 0x221a020
void Terrain_YieldChange::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x221a020: push   r14
    0x221a022: push   rbx
    0x221a023: push   rax
    0x221a024: mov    rbx,rsi
    0x221a027: mov    r14,rdi
    0x221a02a: lea    rdi,[r14+0x30]
    0x221a02e: test   rbx,rbx
    0x221a031: je     221a045
    0x221a033: mov    rsi,rbx
    0x221a036: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221a03b: mov    rdi,rbx
    0x221a03e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221a043: jmp    221a04c
    0x221a045: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221a04a: xor    eax,eax
    0x221a04c: mov    DWORD PTR [r14+0x1c],eax
    0x221a050: add    rsp,0x8
    0x221a054: pop    rbx
    0x221a055: pop    r14
    0x221a057: ret
    */
    xp2::unimplemented(0x221a020);
}

// XP2 pending 0x22727e0
Terrain_YieldChange::Terrain_YieldChange() {
    /* XP2 assembly
    0x22727e0: push   r15
    0x22727e2: push   r14
    0x22727e4: push   rbx
    0x22727e5: mov    rbx,rdi
    0x22727e8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22727ed: mov    rax,QWORD PTR [rip+0x18a7bd4]        # 3b1a3c8 <vtable for GameCore::Definition::Terrain_YieldChange+0xf27e0>
    0x22727f4: add    rax,0x10
    0x22727f8: mov    QWORD PTR [rbx],rax
    0x22727fb: lea    r14,[rbx+0x28]
    0x22727ff: mov    rdi,r14
    0x2272802: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2272807: lea    rdi,[rbx+0x30]
    0x227280b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2272810: pop    rbx
    0x2272811: pop    r14
    0x2272813: pop    r15
    0x2272815: ret
    0x2272816: mov    r15,rax
    0x2272819: mov    rdi,r14
    0x227281c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2272821: jmp    2272826
    0x2272823: mov    r15,rax
    0x2272826: mov    rdi,rbx
    0x2272829: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x227282e: mov    rdi,r15
    0x2272831: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22727e0);
}

// XP2 pending 0x2272840
void Terrain_YieldChange::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2272840: mov    DWORD PTR [rdi+0x10],esi
    0x2272843: ret
    */
    xp2::unimplemented(0x2272840);
}

// XP2 pending 0x2272850
void Terrain_YieldChange::SetYieldChange(int32_t yieldChange) {
    /* XP2 assembly
    0x2272850: mov    DWORD PTR [rdi+0x20],esi
    0x2272853: ret
    */
    xp2::unimplemented(0x2272850);
}

// XP2 pending 0x2280e80
// XP2 pending 0x2280eb0
Terrain_YieldChange::~Terrain_YieldChange() {
    /* XP2 assembly
    0x2280e80: push   rbx
    0x2280e81: mov    rbx,rdi
    0x2280e84: mov    rax,QWORD PTR [rip+0x189953d]        # 3b1a3c8 <vtable for GameCore::Definition::Terrain_YieldChange+0xf27e0>
    0x2280e8b: add    rax,0x10
    0x2280e8f: mov    QWORD PTR [rbx],rax
    0x2280e92: lea    rdi,[rbx+0x30]
    0x2280e96: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280e9b: lea    rdi,[rbx+0x28]
    0x2280e9f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280ea4: mov    rdi,rbx
    0x2280ea7: pop    rbx
    0x2280ea8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280eb0: push   rbx
    0x2280eb1: mov    rbx,rdi
    0x2280eb4: call   1ed5d40 <GameCore::Definition::Terrain_YieldChange::~Terrain_YieldChange()@plt>
    0x2280eb9: mov    rdi,rbx
    0x2280ebc: pop    rbx
    0x2280ebd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2280e80);
}

// XP2 pending 0x230bca0
void Terrain_YieldChange::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x230bca0: mov    DWORD PTR [rdi+0x14],esi
    0x230bca3: ret
    */
    xp2::unimplemented(0x230bca0);
}

// XP2 pending 0x231e9d0
void Terrain_YieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e9d0: ret
    */
    xp2::unimplemented(0x231e9d0);
}

// XP2 pending 0x23232d0
int32_t Terrain_YieldChange::GetDatabaseRowId() const {
    /* XP2 assembly
    0x23232d0: mov    eax,DWORD PTR [rdi+0x10]
    0x23232d3: ret
    */
    xp2::unimplemented(0x23232d0);
}

// XP2 pending 0x23232f0
void Terrain_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x23232f0: mov    QWORD PTR [rdi+0x38],rsi
    0x23232f4: ret
    */
    xp2::unimplemented(0x23232f0);
}

} // namespace xp2::GameCore::Definition
