#include "xp2/GameCore/Definition/StartBiasTerrain.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2217f80
void StartBiasTerrain::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x2217f80: push   r14
    0x2217f82: push   rbx
    0x2217f83: push   rax
    0x2217f84: mov    rbx,rsi
    0x2217f87: mov    r14,rdi
    0x2217f8a: lea    rdi,[r14+0x20]
    0x2217f8e: test   rbx,rbx
    0x2217f91: je     2217fa5
    0x2217f93: mov    rsi,rbx
    0x2217f96: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2217f9b: mov    rdi,rbx
    0x2217f9e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2217fa3: jmp    2217fac
    0x2217fa5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2217faa: xor    eax,eax
    0x2217fac: mov    DWORD PTR [r14+0x18],eax
    0x2217fb0: add    rsp,0x8
    0x2217fb4: pop    rbx
    0x2217fb5: pop    r14
    0x2217fb7: ret
    */
    xp2::unimplemented(0x2217f80);
}

// XP2 pending 0x2217fc0
void StartBiasTerrain::SetTerrainType(const char * terrainType) {
    /* XP2 assembly
    0x2217fc0: add    rdi,0x28
    0x2217fc4: test   rsi,rsi
    0x2217fc7: je     2217fce
    0x2217fc9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2217fce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2217fc0);
}

// XP2 pending 0x226eb70
StartBiasTerrain::StartBiasTerrain() {
    /* XP2 assembly
    0x226eb70: push   r15
    0x226eb72: push   r14
    0x226eb74: push   rbx
    0x226eb75: mov    rbx,rdi
    0x226eb78: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226eb7d: mov    rax,QWORD PTR [rip+0x18ae5bc]        # 3b1d140 <vtable for GameCore::Definition::StartBiasTerrain+0xf5a18>
    0x226eb84: add    rax,0x10
    0x226eb88: mov    QWORD PTR [rbx],rax
    0x226eb8b: lea    r14,[rbx+0x20]
    0x226eb8f: mov    rdi,r14
    0x226eb92: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226eb97: lea    rdi,[rbx+0x28]
    0x226eb9b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226eba0: pop    rbx
    0x226eba1: pop    r14
    0x226eba3: pop    r15
    0x226eba5: ret
    0x226eba6: mov    r15,rax
    0x226eba9: mov    rdi,r14
    0x226ebac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226ebb1: jmp    226ebb6
    0x226ebb3: mov    r15,rax
    0x226ebb6: mov    rdi,rbx
    0x226ebb9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226ebbe: mov    rdi,r15
    0x226ebc1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x226eb70);
}

// XP2 pending 0x226ebd0
void StartBiasTerrain::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226ebd0: mov    DWORD PTR [rdi+0x10],esi
    0x226ebd3: ret
    */
    xp2::unimplemented(0x226ebd0);
}

// XP2 pending 0x226ebe0
void StartBiasTerrain::SetTier(int32_t tier) {
    /* XP2 assembly
    0x226ebe0: mov    DWORD PTR [rdi+0x1c],esi
    0x226ebe3: ret
    */
    xp2::unimplemented(0x226ebe0);
}

// XP2 pending 0x2280540
// XP2 pending 0x2280570
StartBiasTerrain::~StartBiasTerrain() {
    /* XP2 assembly
    0x2280540: push   rbx
    0x2280541: mov    rbx,rdi
    0x2280544: mov    rax,QWORD PTR [rip+0x189cbf5]        # 3b1d140 <vtable for GameCore::Definition::StartBiasTerrain+0xf5a18>
    0x228054b: add    rax,0x10
    0x228054f: mov    QWORD PTR [rbx],rax
    0x2280552: lea    rdi,[rbx+0x28]
    0x2280556: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228055b: lea    rdi,[rbx+0x20]
    0x228055f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280564: mov    rdi,rbx
    0x2280567: pop    rbx
    0x2280568: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280570: push   rbx
    0x2280571: mov    rbx,rdi
    0x2280574: call   1fafe30 <GameCore::Definition::StartBiasTerrain::~StartBiasTerrain()@plt>
    0x2280579: mov    rdi,rbx
    0x228057c: pop    rbx
    0x228057d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2280540);
}

// XP2 pending 0x228aca0
int32_t StartBiasTerrain::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228aca0: mov    eax,DWORD PTR [rdi+0x10]
    0x228aca3: ret
    */
    xp2::unimplemented(0x228aca0);
}

// XP2 pending 0x23062d0
void StartBiasTerrain::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x23062d0: mov    DWORD PTR [rdi+0x14],esi
    0x23062d3: ret
    */
    xp2::unimplemented(0x23062d0);
}

// XP2 pending 0x231e510
void StartBiasTerrain::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e510: ret
    */
    xp2::unimplemented(0x231e510);
}

// XP2 pending 0x2321080
void StartBiasTerrain::SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference) {
    /* XP2 assembly
    0x2321080: mov    QWORD PTR [rdi+0x30],rsi
    0x2321084: ret
    */
    xp2::unimplemented(0x2321080);
}

// XP2 pending 0x23210b0
void StartBiasTerrain::SetTerrainReference(const GameCore::Definition::Terrain * terrainReference) {
    /* XP2 assembly
    0x23210b0: mov    QWORD PTR [rdi+0x38],rsi
    0x23210b4: ret
    */
    xp2::unimplemented(0x23210b0);
}

} // namespace xp2::GameCore::Definition
