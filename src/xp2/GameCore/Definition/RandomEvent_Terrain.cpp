#include "xp2/GameCore/Definition/RandomEvent_Terrain.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2209b40
void RandomEvent_Terrain::SetRandomEventType(const char * randomEventType) {
    /* XP2 assembly
    0x2209b40: push   r14
    0x2209b42: push   rbx
    0x2209b43: push   rax
    0x2209b44: mov    rbx,rsi
    0x2209b47: mov    r14,rdi
    0x2209b4a: lea    rdi,[r14+0x20]
    0x2209b4e: test   rbx,rbx
    0x2209b51: je     2209b65
    0x2209b53: mov    rsi,rbx
    0x2209b56: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2209b5b: mov    rdi,rbx
    0x2209b5e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2209b63: jmp    2209b6c
    0x2209b65: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2209b6a: xor    eax,eax
    0x2209b6c: mov    DWORD PTR [r14+0x18],eax
    0x2209b70: add    rsp,0x8
    0x2209b74: pop    rbx
    0x2209b75: pop    r14
    0x2209b77: ret
    */
    xp2::unimplemented(0x2209b40);
}

// XP2 pending 0x2209b80
void RandomEvent_Terrain::SetTerrainType(const char * terrainType) {
    /* XP2 assembly
    0x2209b80: push   r14
    0x2209b82: push   rbx
    0x2209b83: push   rax
    0x2209b84: mov    rbx,rsi
    0x2209b87: mov    r14,rdi
    0x2209b8a: lea    rdi,[r14+0x28]
    0x2209b8e: test   rbx,rbx
    0x2209b91: je     2209ba5
    0x2209b93: mov    rsi,rbx
    0x2209b96: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2209b9b: mov    rdi,rbx
    0x2209b9e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2209ba3: jmp    2209bac
    0x2209ba5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2209baa: xor    eax,eax
    0x2209bac: mov    DWORD PTR [r14+0x1c],eax
    0x2209bb0: add    rsp,0x8
    0x2209bb4: pop    rbx
    0x2209bb5: pop    r14
    0x2209bb7: ret
    */
    xp2::unimplemented(0x2209b80);
}

// XP2 pending 0x2246120
RandomEvent_Terrain::RandomEvent_Terrain() {
    /* XP2 assembly
    0x2246120: push   r15
    0x2246122: push   r14
    0x2246124: push   rbx
    0x2246125: mov    rbx,rdi
    0x2246128: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224612d: mov    rax,QWORD PTR [rip+0x18d8324]        # 3b1e458 <vtable for GameCore::Definition::RandomEvent_Terrain+0xf7530>
    0x2246134: add    rax,0x10
    0x2246138: mov    QWORD PTR [rbx],rax
    0x224613b: lea    r14,[rbx+0x20]
    0x224613f: mov    rdi,r14
    0x2246142: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2246147: lea    rdi,[rbx+0x28]
    0x224614b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2246150: pop    rbx
    0x2246151: pop    r14
    0x2246153: pop    r15
    0x2246155: ret
    0x2246156: mov    r15,rax
    0x2246159: mov    rdi,r14
    0x224615c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2246161: jmp    2246166
    0x2246163: mov    r15,rax
    0x2246166: mov    rdi,rbx
    0x2246169: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x224616e: mov    rdi,r15
    0x2246171: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2246120);
}

// XP2 pending 0x2246180
void RandomEvent_Terrain::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2246180: mov    DWORD PTR [rdi+0x10],esi
    0x2246183: ret
    */
    xp2::unimplemented(0x2246180);
}

// XP2 pending 0x227f870
// XP2 pending 0x227f8a0
RandomEvent_Terrain::~RandomEvent_Terrain() {
    /* XP2 assembly
    0x227f870: push   rbx
    0x227f871: mov    rbx,rdi
    0x227f874: mov    rax,QWORD PTR [rip+0x189ebdd]        # 3b1e458 <vtable for GameCore::Definition::RandomEvent_Terrain+0xf7530>
    0x227f87b: add    rax,0x10
    0x227f87f: mov    QWORD PTR [rbx],rax
    0x227f882: lea    rdi,[rbx+0x28]
    0x227f886: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f88b: lea    rdi,[rbx+0x20]
    0x227f88f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f894: mov    rdi,rbx
    0x227f897: pop    rbx
    0x227f898: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f8a0: push   rbx
    0x227f8a1: mov    rbx,rdi
    0x227f8a4: call   1f70ae0 <GameCore::Definition::RandomEvent_Terrain::~RandomEvent_Terrain()@plt>
    0x227f8a9: mov    rdi,rbx
    0x227f8ac: pop    rbx
    0x227f8ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227f870);
}

// XP2 pending 0x229d340
int32_t RandomEvent_Terrain::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229d340: mov    eax,DWORD PTR [rdi+0x10]
    0x229d343: ret
    */
    xp2::unimplemented(0x229d340);
}

// XP2 pending 0x22fab40
void RandomEvent_Terrain::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22fab40: mov    DWORD PTR [rdi+0x14],esi
    0x22fab43: ret
    */
    xp2::unimplemented(0x22fab40);
}

// XP2 pending 0x231dbd0
void RandomEvent_Terrain::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231dbd0: ret
    */
    xp2::unimplemented(0x231dbd0);
}

} // namespace xp2::GameCore::Definition
