#include "GameCore/Definition/building_yield_change.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee650
void Building_YieldChange::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? c6::initialization::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x21ee690
void Building_YieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// XP2 pending 0x2227ca0
void Building_YieldChange::Construct() {
    /* XP2 assembly
    0x2227ca0: push   r15
    0x2227ca2: push   r14
    0x2227ca4: push   rbx
    0x2227ca5: mov    rbx,rdi
    0x2227ca8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2227cad: mov    rax,QWORD PTR [rip+0x18e5bcc]        # 3b0d880 <vtable for GameCore::Definition::Building_YieldChange+0xe9a98>
    0x2227cb4: add    rax,0x10
    0x2227cb8: mov    QWORD PTR [rbx],rax
    0x2227cbb: lea    r14,[rbx+0x20]
    0x2227cbf: mov    rdi,r14
    0x2227cc2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2227cc7: lea    rdi,[rbx+0x28]
    0x2227ccb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2227cd0: pop    rbx
    0x2227cd1: pop    r14
    0x2227cd3: pop    r15
    0x2227cd5: ret
    0x2227cd6: mov    r15,rax
    0x2227cd9: mov    rdi,r14
    0x2227cdc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2227ce1: jmp    2227ce6
    0x2227ce3: mov    r15,rax
    0x2227ce6: mov    rdi,rbx
    0x2227ce9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2227cee: mov    rdi,r15
    0x2227cf1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2227ca0);
}

// XP2 pending 0x2279720
// XP2 pending 0x2279750
void Building_YieldChange::Destruct() {
    /* XP2 assembly
    0x2279720: push   rbx
    0x2279721: mov    rbx,rdi
    0x2279724: mov    rax,QWORD PTR [rip+0x1894155]        # 3b0d880 <vtable for GameCore::Definition::Building_YieldChange+0xe9a98>
    0x227972b: add    rax,0x10
    0x227972f: mov    QWORD PTR [rbx],rax
    0x2279732: lea    rdi,[rbx+0x28]
    0x2279736: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227973b: lea    rdi,[rbx+0x20]
    0x227973f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279744: mov    rdi,rbx
    0x2279747: pop    rbx
    0x2279748: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2279750: push   rbx
    0x2279751: mov    rbx,rdi
    0x2279754: call   1fb33d0 <GameCore::Definition::Building_YieldChange::~Building_YieldChange()@plt>
    0x2279759: mov    rdi,rbx
    0x227975c: pop    rbx
    0x227975d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2279720);
}

// XP2 pending 0x231b0c0
void Building_YieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b0c0: ret
    */
    ::xp2::unimplemented(0x231b0c0);
}

} // namespace GameCore::Definition
