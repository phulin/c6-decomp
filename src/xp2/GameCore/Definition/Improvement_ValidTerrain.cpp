#include "xp2/GameCore/Definition/Improvement_ValidTerrain.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2194d00
const GameCore::Definition::Improvement * Improvement_ValidTerrain::GetImprovementReference() const {
    /* XP2 assembly
    0x2194d00: mov    rax,QWORD PTR [rdi+0x48]
    0x2194d04: ret
    */
    xp2::unimplemented(0x2194d00);
}

// XP2 pending 0x2200c80
void Improvement_ValidTerrain::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x2200c80: add    rdi,0x18
    0x2200c84: test   rsi,rsi
    0x2200c87: je     2200c8e
    0x2200c89: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2200c8e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2200c80);
}

// XP2 pending 0x2200ca0
void Improvement_ValidTerrain::SetPrereqCivic(const char * prereqCivic) {
    /* XP2 assembly
    0x2200ca0: push   r14
    0x2200ca2: push   rbx
    0x2200ca3: push   rax
    0x2200ca4: mov    rbx,rdi
    0x2200ca7: test   rsi,rsi
    0x2200caa: je     2200cd6
    0x2200cac: mov    r14,rsp
    0x2200caf: mov    rdi,r14
    0x2200cb2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2200cb7: add    rbx,0x28
    0x2200cbb: mov    rdi,rbx
    0x2200cbe: mov    rsi,r14
    0x2200cc1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2200cc6: mov    rdi,rsp
    0x2200cc9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2200cce: add    rsp,0x8
    0x2200cd2: pop    rbx
    0x2200cd3: pop    r14
    0x2200cd5: ret
    0x2200cd6: add    rbx,0x28
    0x2200cda: mov    rdi,rbx
    0x2200cdd: add    rsp,0x8
    0x2200ce1: pop    rbx
    0x2200ce2: pop    r14
    0x2200ce4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2200ce9: mov    rbx,rax
    0x2200cec: mov    rdi,rsp
    0x2200cef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2200cf4: mov    rdi,rbx
    0x2200cf7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2200ca0);
}

// XP2 pending 0x2200d00
void Improvement_ValidTerrain::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x2200d00: push   r14
    0x2200d02: push   rbx
    0x2200d03: push   rax
    0x2200d04: mov    rbx,rdi
    0x2200d07: test   rsi,rsi
    0x2200d0a: je     2200d36
    0x2200d0c: mov    r14,rsp
    0x2200d0f: mov    rdi,r14
    0x2200d12: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2200d17: add    rbx,0x38
    0x2200d1b: mov    rdi,rbx
    0x2200d1e: mov    rsi,r14
    0x2200d21: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2200d26: mov    rdi,rsp
    0x2200d29: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2200d2e: add    rsp,0x8
    0x2200d32: pop    rbx
    0x2200d33: pop    r14
    0x2200d35: ret
    0x2200d36: add    rbx,0x38
    0x2200d3a: mov    rdi,rbx
    0x2200d3d: add    rsp,0x8
    0x2200d41: pop    rbx
    0x2200d42: pop    r14
    0x2200d44: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2200d49: mov    rbx,rax
    0x2200d4c: mov    rdi,rsp
    0x2200d4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2200d54: mov    rdi,rbx
    0x2200d57: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2200d00);
}

// XP2 pending 0x2200d60
void Improvement_ValidTerrain::SetTerrainType(const char * terrainType) {
    /* XP2 assembly
    0x2200d60: add    rdi,0x20
    0x2200d64: test   rsi,rsi
    0x2200d67: je     2200d6e
    0x2200d69: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2200d6e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2200d60);
}

// XP2 pending 0x223d100
Improvement_ValidTerrain::Improvement_ValidTerrain() {
    /* XP2 assembly
    0x223d100: push   r15
    0x223d102: push   r14
    0x223d104: push   r13
    0x223d106: push   r12
    0x223d108: push   rbx
    0x223d109: mov    rbx,rdi
    0x223d10c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223d111: mov    rax,QWORD PTR [rip+0x18db108]        # 3b18220 <vtable for GameCore::Definition::Improvement_ValidTerrain+0xf2578>
    0x223d118: add    rax,0x10
    0x223d11c: mov    QWORD PTR [rbx],rax
    0x223d11f: lea    r14,[rbx+0x18]
    0x223d123: mov    rdi,r14
    0x223d126: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223d12b: lea    r15,[rbx+0x20]
    0x223d12f: mov    rdi,r15
    0x223d132: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223d137: lea    r13,[rbx+0x28]
    0x223d13b: mov    rdi,r13
    0x223d13e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223d143: lea    rdi,[rbx+0x38]
    0x223d147: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223d14c: pop    rbx
    0x223d14d: pop    r12
    0x223d14f: pop    r13
    0x223d151: pop    r14
    0x223d153: pop    r15
    0x223d155: ret
    0x223d156: mov    r12,rax
    0x223d159: mov    rdi,r13
    0x223d15c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223d161: jmp    223d166
    0x223d163: mov    r12,rax
    0x223d166: mov    rdi,r15
    0x223d169: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223d16e: jmp    223d173
    0x223d170: mov    r12,rax
    0x223d173: mov    rdi,r14
    0x223d176: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223d17b: jmp    223d180
    0x223d17d: mov    r12,rax
    0x223d180: mov    rdi,rbx
    0x223d183: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223d188: mov    rdi,r12
    0x223d18b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x223d100);
}

// XP2 pending 0x223d190
void Improvement_ValidTerrain::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223d190: mov    DWORD PTR [rdi+0x10],esi
    0x223d193: ret
    */
    xp2::unimplemented(0x223d190);
}

// XP2 pending 0x227d970
// XP2 pending 0x227d9b0
Improvement_ValidTerrain::~Improvement_ValidTerrain() {
    /* XP2 assembly
    0x227d970: push   rbx
    0x227d971: mov    rbx,rdi
    0x227d974: mov    rax,QWORD PTR [rip+0x189a8a5]        # 3b18220 <vtable for GameCore::Definition::Improvement_ValidTerrain+0xf2578>
    0x227d97b: add    rax,0x10
    0x227d97f: mov    QWORD PTR [rbx],rax
    0x227d982: lea    rdi,[rbx+0x38]
    0x227d986: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d98b: lea    rdi,[rbx+0x28]
    0x227d98f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d994: lea    rdi,[rbx+0x20]
    0x227d998: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d99d: lea    rdi,[rbx+0x18]
    0x227d9a1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d9a6: mov    rdi,rbx
    0x227d9a9: pop    rbx
    0x227d9aa: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d9b0: push   rbx
    0x227d9b1: mov    rbx,rdi
    0x227d9b4: call   1f48310 <GameCore::Definition::Improvement_ValidTerrain::~Improvement_ValidTerrain()@plt>
    0x227d9b9: mov    rdi,rbx
    0x227d9bc: pop    rbx
    0x227d9bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227d970);
}

// XP2 pending 0x2298f00
int32_t Improvement_ValidTerrain::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2298f00: mov    eax,DWORD PTR [rdi+0x10]
    0x2298f03: ret
    */
    xp2::unimplemented(0x2298f00);
}

// XP2 pending 0x2298f20
void Improvement_ValidTerrain::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2298f20: mov    QWORD PTR [rdi+0x48],rsi
    0x2298f24: ret
    */
    xp2::unimplemented(0x2298f20);
}

// XP2 pending 0x2298f50
void Improvement_ValidTerrain::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2298f50: mov    QWORD PTR [rdi+0x50],rsi
    0x2298f54: ret
    */
    xp2::unimplemented(0x2298f50);
}

// XP2 pending 0x2298f80
void Improvement_ValidTerrain::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2298f80: mov    QWORD PTR [rdi+0x58],rsi
    0x2298f84: ret
    */
    xp2::unimplemented(0x2298f80);
}

// XP2 pending 0x2298fb0
void Improvement_ValidTerrain::SetTerrainReference(const GameCore::Definition::Terrain * terrainReference) {
    /* XP2 assembly
    0x2298fb0: mov    QWORD PTR [rdi+0x60],rsi
    0x2298fb4: ret
    */
    xp2::unimplemented(0x2298fb0);
}

// XP2 pending 0x22e08f0
void Improvement_ValidTerrain::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e08f0: mov    DWORD PTR [rdi+0x14],esi
    0x22e08f3: ret
    */
    xp2::unimplemented(0x22e08f0);
}

// XP2 pending 0x231cb80
void Improvement_ValidTerrain::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cb80: ret
    */
    xp2::unimplemented(0x231cb80);
}

} // namespace xp2::GameCore::Definition
