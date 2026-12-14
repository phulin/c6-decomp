#include "xp2/GameCore/Definition/Building_ResourceCost.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ee100
void Building_ResourceCost::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21ee100: add    rdi,0x20
    0x21ee104: test   rsi,rsi
    0x21ee107: je     21ee10e
    0x21ee109: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ee10e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21ee100);
}

// XP2 pending 0x21ee120
void Building_ResourceCost::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x21ee120: add    rdi,0x28
    0x21ee124: test   rsi,rsi
    0x21ee127: je     21ee12e
    0x21ee129: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ee12e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21ee120);
}

// XP2 pending 0x2227590
Building_ResourceCost::Building_ResourceCost() {
    /* XP2 assembly
    0x2227590: push   r15
    0x2227592: push   r14
    0x2227594: push   rbx
    0x2227595: mov    rbx,rdi
    0x2227598: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222759d: mov    rax,QWORD PTR [rip+0x18f8bc4]        # 3b20168 <vtable for GameCore::Definition::Building_ResourceCost+0xfc440>
    0x22275a4: add    rax,0x10
    0x22275a8: mov    QWORD PTR [rbx],rax
    0x22275ab: lea    r14,[rbx+0x20]
    0x22275af: mov    rdi,r14
    0x22275b2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22275b7: lea    rdi,[rbx+0x28]
    0x22275bb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22275c0: pop    rbx
    0x22275c1: pop    r14
    0x22275c3: pop    r15
    0x22275c5: ret
    0x22275c6: mov    r15,rax
    0x22275c9: mov    rdi,r14
    0x22275cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22275d1: jmp    22275d6
    0x22275d3: mov    r15,rax
    0x22275d6: mov    rdi,rbx
    0x22275d9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22275de: mov    rdi,r15
    0x22275e1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2227590);
}

// XP2 pending 0x22275f0
void Building_ResourceCost::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22275f0: mov    DWORD PTR [rdi+0x10],esi
    0x22275f3: ret
    */
    xp2::unimplemented(0x22275f0);
}

// XP2 pending 0x2227600
void Building_ResourceCost::SetPerTurnMaintenanceCost(int32_t perTurnMaintenanceCost) {
    /* XP2 assembly
    0x2227600: mov    DWORD PTR [rdi+0x18],esi
    0x2227603: ret
    */
    xp2::unimplemented(0x2227600);
}

// XP2 pending 0x2227610
void Building_ResourceCost::SetStartProductionCost(int32_t startProductionCost) {
    /* XP2 assembly
    0x2227610: mov    DWORD PTR [rdi+0x1c],esi
    0x2227613: ret
    */
    xp2::unimplemented(0x2227610);
}

// XP2 pending 0x2279630
// XP2 pending 0x2279660
Building_ResourceCost::~Building_ResourceCost() {
    /* XP2 assembly
    0x2279630: push   rbx
    0x2279631: mov    rbx,rdi
    0x2279634: mov    rax,QWORD PTR [rip+0x18a6b2d]        # 3b20168 <vtable for GameCore::Definition::Building_ResourceCost+0xfc440>
    0x227963b: add    rax,0x10
    0x227963f: mov    QWORD PTR [rbx],rax
    0x2279642: lea    rdi,[rbx+0x28]
    0x2279646: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227964b: lea    rdi,[rbx+0x20]
    0x227964f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279654: mov    rdi,rbx
    0x2279657: pop    rbx
    0x2279658: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2279660: push   rbx
    0x2279661: mov    rbx,rdi
    0x2279664: call   1f645c0 <GameCore::Definition::Building_ResourceCost::~Building_ResourceCost()@plt>
    0x2279669: mov    rdi,rbx
    0x227966c: pop    rbx
    0x227966d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2279630);
}

// XP2 pending 0x2287a80
int32_t Building_ResourceCost::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2287a80: mov    eax,DWORD PTR [rdi+0x10]
    0x2287a83: ret
    */
    xp2::unimplemented(0x2287a80);
}

// XP2 pending 0x2287aa0
void Building_ResourceCost::SetBuildingReference(const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2287aa0: mov    QWORD PTR [rdi+0x30],rsi
    0x2287aa4: ret
    */
    xp2::unimplemented(0x2287aa0);
}

// XP2 pending 0x2287ad0
void Building_ResourceCost::SetResourceReference(const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x2287ad0: mov    QWORD PTR [rdi+0x38],rsi
    0x2287ad4: ret
    */
    xp2::unimplemented(0x2287ad0);
}

// XP2 pending 0x22b1dd0
void Building_ResourceCost::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b1dd0: mov    DWORD PTR [rdi+0x14],esi
    0x22b1dd3: ret
    */
    xp2::unimplemented(0x22b1dd0);
}

// XP2 pending 0x231b030
void Building_ResourceCost::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b030: ret
    */
    xp2::unimplemented(0x231b030);
}

} // namespace xp2::GameCore::Definition
