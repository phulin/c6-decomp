#include "GameCore/Definition/random_event_terrain.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209b40
void RandomEvent_Terrain::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? c6::initialization::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2209b80
void RandomEvent_Terrain::SetTerrainType(const char* terrainType) {
    m_TerrainType = terrainType ? terrainType : "";
    m_TerrainTypeHash = terrainType ? c6::initialization::MakeHash(terrainType) : 0;
}

// XP2 pending 0x2246120
void RandomEvent_Terrain::Construct() {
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
    ::xp2::unimplemented(0x2246120);
}

// XP2 pending 0x227f870
// XP2 pending 0x227f8a0
void RandomEvent_Terrain::Destruct() {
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
    ::xp2::unimplemented(0x227f870);
}

// XP2 pending 0x231dbd0
void RandomEvent_Terrain::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231dbd0: ret
    */
    ::xp2::unimplemented(0x231dbd0);
}

} // namespace GameCore::Definition
