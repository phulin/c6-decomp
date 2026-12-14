#include "xp2/GameCore/Definition/RandomEvent_PillagedBuilding.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22097c0
void RandomEvent_PillagedBuilding::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x22097c0: push   r14
    0x22097c2: push   rbx
    0x22097c3: push   rax
    0x22097c4: mov    rbx,rsi
    0x22097c7: mov    r14,rdi
    0x22097ca: lea    rdi,[r14+0x20]
    0x22097ce: test   rbx,rbx
    0x22097d1: je     22097e5
    0x22097d3: mov    rsi,rbx
    0x22097d6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22097db: mov    rdi,rbx
    0x22097de: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22097e3: jmp    22097ec
    0x22097e5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22097ea: xor    eax,eax
    0x22097ec: mov    DWORD PTR [r14+0x18],eax
    0x22097f0: add    rsp,0x8
    0x22097f4: pop    rbx
    0x22097f5: pop    r14
    0x22097f7: ret
    */
    xp2::unimplemented(0x22097c0);
}

// XP2 pending 0x2209800
void RandomEvent_PillagedBuilding::SetRandomEventType(const char * randomEventType) {
    /* XP2 assembly
    0x2209800: push   r14
    0x2209802: push   rbx
    0x2209803: push   rax
    0x2209804: mov    rbx,rsi
    0x2209807: mov    r14,rdi
    0x220980a: lea    rdi,[r14+0x28]
    0x220980e: test   rbx,rbx
    0x2209811: je     2209825
    0x2209813: mov    rsi,rbx
    0x2209816: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220981b: mov    rdi,rbx
    0x220981e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2209823: jmp    220982c
    0x2209825: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220982a: xor    eax,eax
    0x220982c: mov    DWORD PTR [r14+0x1c],eax
    0x2209830: add    rsp,0x8
    0x2209834: pop    rbx
    0x2209835: pop    r14
    0x2209837: ret
    */
    xp2::unimplemented(0x2209800);
}

// XP2 pending 0x2245fd0
RandomEvent_PillagedBuilding::RandomEvent_PillagedBuilding() {
    /* XP2 assembly
    0x2245fd0: push   r15
    0x2245fd2: push   r14
    0x2245fd4: push   rbx
    0x2245fd5: mov    rbx,rdi
    0x2245fd8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2245fdd: mov    rax,QWORD PTR [rip+0x18c7734]        # 3b0d718 <vtable for GameCore::Definition::RandomEvent_PillagedBuilding+0xe68b0>
    0x2245fe4: add    rax,0x10
    0x2245fe8: mov    QWORD PTR [rbx],rax
    0x2245feb: lea    r14,[rbx+0x20]
    0x2245fef: mov    rdi,r14
    0x2245ff2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245ff7: lea    rdi,[rbx+0x28]
    0x2245ffb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2246000: pop    rbx
    0x2246001: pop    r14
    0x2246003: pop    r15
    0x2246005: ret
    0x2246006: mov    r15,rax
    0x2246009: mov    rdi,r14
    0x224600c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2246011: jmp    2246016
    0x2246013: mov    r15,rax
    0x2246016: mov    rdi,rbx
    0x2246019: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x224601e: mov    rdi,r15
    0x2246021: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2245fd0);
}

// XP2 pending 0x2246030
void RandomEvent_PillagedBuilding::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2246030: mov    DWORD PTR [rdi+0x10],esi
    0x2246033: ret
    */
    xp2::unimplemented(0x2246030);
}

// XP2 pending 0x227f780
// XP2 pending 0x227f7b0
RandomEvent_PillagedBuilding::~RandomEvent_PillagedBuilding() {
    /* XP2 assembly
    0x227f780: push   rbx
    0x227f781: mov    rbx,rdi
    0x227f784: mov    rax,QWORD PTR [rip+0x188df8d]        # 3b0d718 <vtable for GameCore::Definition::RandomEvent_PillagedBuilding+0xe68b0>
    0x227f78b: add    rax,0x10
    0x227f78f: mov    QWORD PTR [rbx],rax
    0x227f792: lea    rdi,[rbx+0x28]
    0x227f796: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f79b: lea    rdi,[rbx+0x20]
    0x227f79f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f7a4: mov    rdi,rbx
    0x227f7a7: pop    rbx
    0x227f7a8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f7b0: push   rbx
    0x227f7b1: mov    rbx,rdi
    0x227f7b4: call   1f06370 <GameCore::Definition::RandomEvent_PillagedBuilding::~RandomEvent_PillagedBuilding()@plt>
    0x227f7b9: mov    rdi,rbx
    0x227f7bc: pop    rbx
    0x227f7bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227f780);
}

// XP2 pending 0x22fa240
void RandomEvent_PillagedBuilding::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22fa240: mov    DWORD PTR [rdi+0x14],esi
    0x22fa243: ret
    */
    xp2::unimplemented(0x22fa240);
}

// XP2 pending 0x231db40
void RandomEvent_PillagedBuilding::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231db40: ret
    */
    xp2::unimplemented(0x231db40);
}

} // namespace xp2::GameCore::Definition
