#include "xp2/GameCore/Definition/Improvement_ValidAdjacentTerrain.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2200660
void Improvement_ValidAdjacentTerrain::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x2200660: add    rdi,0x18
    0x2200664: test   rsi,rsi
    0x2200667: je     220066e
    0x2200669: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220066e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2200660);
}

// XP2 pending 0x2200680
void Improvement_ValidAdjacentTerrain::SetTerrainType(const char * terrainType) {
    /* XP2 assembly
    0x2200680: add    rdi,0x20
    0x2200684: test   rsi,rsi
    0x2200687: je     220068e
    0x2200689: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220068e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2200680);
}

// XP2 pending 0x223c6e0
Improvement_ValidAdjacentTerrain::Improvement_ValidAdjacentTerrain() {
    /* XP2 assembly
    0x223c6e0: push   r15
    0x223c6e2: push   r14
    0x223c6e4: push   rbx
    0x223c6e5: mov    rbx,rdi
    0x223c6e8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223c6ed: mov    rax,QWORD PTR [rip+0x18d136c]        # 3b0da60 <vtable for GameCore::Definition::Improvement_ValidAdjacentTerrain+0xe7eb8>
    0x223c6f4: add    rax,0x10
    0x223c6f8: mov    QWORD PTR [rbx],rax
    0x223c6fb: lea    r14,[rbx+0x18]
    0x223c6ff: mov    rdi,r14
    0x223c702: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223c707: lea    rdi,[rbx+0x20]
    0x223c70b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223c710: pop    rbx
    0x223c711: pop    r14
    0x223c713: pop    r15
    0x223c715: ret
    0x223c716: mov    r15,rax
    0x223c719: mov    rdi,r14
    0x223c71c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223c721: jmp    223c726
    0x223c723: mov    r15,rax
    0x223c726: mov    rdi,rbx
    0x223c729: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223c72e: mov    rdi,r15
    0x223c731: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x223c6e0);
}

// XP2 pending 0x223c740
void Improvement_ValidAdjacentTerrain::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223c740: mov    DWORD PTR [rdi+0x10],esi
    0x223c743: ret
    */
    xp2::unimplemented(0x223c740);
}

// XP2 pending 0x227d820
// XP2 pending 0x227d850
Improvement_ValidAdjacentTerrain::~Improvement_ValidAdjacentTerrain() {
    /* XP2 assembly
    0x227d820: push   rbx
    0x227d821: mov    rbx,rdi
    0x227d824: mov    rax,QWORD PTR [rip+0x1890235]        # 3b0da60 <vtable for GameCore::Definition::Improvement_ValidAdjacentTerrain+0xe7eb8>
    0x227d82b: add    rax,0x10
    0x227d82f: mov    QWORD PTR [rbx],rax
    0x227d832: lea    rdi,[rbx+0x20]
    0x227d836: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d83b: lea    rdi,[rbx+0x18]
    0x227d83f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d844: mov    rdi,rbx
    0x227d847: pop    rbx
    0x227d848: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d850: push   rbx
    0x227d851: mov    rbx,rdi
    0x227d854: call   1f13530 <GameCore::Definition::Improvement_ValidAdjacentTerrain::~Improvement_ValidAdjacentTerrain()@plt>
    0x227d859: mov    rdi,rbx
    0x227d85c: pop    rbx
    0x227d85d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227d820);
}

// XP2 pending 0x2297bf0
int32_t Improvement_ValidAdjacentTerrain::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2297bf0: mov    eax,DWORD PTR [rdi+0x10]
    0x2297bf3: ret
    */
    xp2::unimplemented(0x2297bf0);
}

// XP2 pending 0x2298d00
void Improvement_ValidAdjacentTerrain::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2298d00: mov    QWORD PTR [rdi+0x28],rsi
    0x2298d04: ret
    */
    xp2::unimplemented(0x2298d00);
}

// XP2 pending 0x2298d30
void Improvement_ValidAdjacentTerrain::SetTerrainReference(const GameCore::Definition::Terrain * terrainReference) {
    /* XP2 assembly
    0x2298d30: mov    QWORD PTR [rdi+0x30],rsi
    0x2298d34: ret
    */
    xp2::unimplemented(0x2298d30);
}

// XP2 pending 0x22dfcf0
void Improvement_ValidAdjacentTerrain::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22dfcf0: mov    DWORD PTR [rdi+0x14],esi
    0x22dfcf3: ret
    */
    xp2::unimplemented(0x22dfcf0);
}

// XP2 pending 0x231cb40
void Improvement_ValidAdjacentTerrain::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cb40: ret
    */
    xp2::unimplemented(0x231cb40);
}

} // namespace xp2::GameCore::Definition
