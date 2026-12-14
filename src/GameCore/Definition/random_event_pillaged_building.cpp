#include "GameCore/Definition/random_event_pillaged_building.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22097c0
void RandomEvent_PillagedBuilding::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? c6::initialization::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x2209800
void RandomEvent_PillagedBuilding::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? c6::initialization::MakeHash(randomEventType) : 0;
}

// XP2 pending 0x2245fd0
void RandomEvent_PillagedBuilding::Construct() {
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
    ::xp2::unimplemented(0x2245fd0);
}

// XP2 pending 0x227f780
// XP2 pending 0x227f7b0
void RandomEvent_PillagedBuilding::Destruct() {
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
    ::xp2::unimplemented(0x227f780);
}

// XP2 pending 0x231db40
void RandomEvent_PillagedBuilding::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231db40: ret
    */
    ::xp2::unimplemented(0x231db40);
}

} // namespace GameCore::Definition
