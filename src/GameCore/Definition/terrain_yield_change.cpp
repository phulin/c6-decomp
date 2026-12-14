#include "GameCore/Definition/terrain_yield_change.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219fe0
void Terrain_YieldChange::SetTerrainType(const char* terrainType) {
    m_TerrainType = terrainType ? terrainType : "";
    m_TerrainTypeHash = terrainType ? c6::initialization::MakeHash(terrainType) : 0;
}

// Linux XP2 RVA 0x221a020
void Terrain_YieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
    m_YieldTypeHash = yieldType ? c6::initialization::MakeHash(yieldType) : 0;
}

// XP2 pending 0x22727e0
void Terrain_YieldChange::Construct() {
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
    ::xp2::unimplemented(0x22727e0);
}

// XP2 pending 0x2280e80
// XP2 pending 0x2280eb0
void Terrain_YieldChange::Destruct() {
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
    ::xp2::unimplemented(0x2280e80);
}

// XP2 pending 0x231e9d0
void Terrain_YieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e9d0: ret
    */
    ::xp2::unimplemented(0x231e9d0);
}

} // namespace GameCore::Definition
