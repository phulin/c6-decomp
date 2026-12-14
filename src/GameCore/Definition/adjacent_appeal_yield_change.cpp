#include "GameCore/Definition/adjacent_appeal_yield_change.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e7d50
void Adjacent_AppealYieldChange::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? c6::initialization::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x21e7d90
void Adjacent_AppealYieldChange::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21e7db0
void Adjacent_AppealYieldChange::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
}

// Linux XP2 RVA 0x21e7dd0
void Adjacent_AppealYieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// XP2 pending 0x22205b0
void Adjacent_AppealYieldChange::Construct() {
    /* XP2 assembly
    0x22205b0: push   r15
    0x22205b2: push   r14
    0x22205b4: push   r13
    0x22205b6: push   r12
    0x22205b8: push   rbx
    0x22205b9: mov    rbx,rdi
    0x22205bc: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22205c1: mov    rax,QWORD PTR [rip+0x18f0598]        # 3b10b60 <vtable for GameCore::Definition::Adjacent_AppealYieldChange+0xed778>
    0x22205c8: add    rax,0x10
    0x22205cc: mov    QWORD PTR [rbx],rax
    0x22205cf: lea    r14,[rbx+0x28]
    0x22205d3: mov    rdi,r14
    0x22205d6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22205db: lea    r15,[rbx+0x30]
    0x22205df: mov    rdi,r15
    0x22205e2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22205e7: lea    r13,[rbx+0x38]
    0x22205eb: mov    rdi,r13
    0x22205ee: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22205f3: lea    rdi,[rbx+0x40]
    0x22205f7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22205fc: pop    rbx
    0x22205fd: pop    r12
    0x22205ff: pop    r13
    0x2220601: pop    r14
    0x2220603: pop    r15
    0x2220605: ret
    0x2220606: mov    r12,rax
    0x2220609: mov    rdi,r13
    0x222060c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2220611: jmp    2220616
    0x2220613: mov    r12,rax
    0x2220616: mov    rdi,r15
    0x2220619: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222061e: jmp    2220623
    0x2220620: mov    r12,rax
    0x2220623: mov    rdi,r14
    0x2220626: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222062b: jmp    2220630
    0x222062d: mov    r12,rax
    0x2220630: mov    rdi,rbx
    0x2220633: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2220638: mov    rdi,r12
    0x222063b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22205b0);
}

// XP2 pending 0x22780f0
// XP2 pending 0x2278130
void Adjacent_AppealYieldChange::Destruct() {
    /* XP2 assembly
    0x22780f0: push   rbx
    0x22780f1: mov    rbx,rdi
    0x22780f4: mov    rax,QWORD PTR [rip+0x1898a65]        # 3b10b60 <vtable for GameCore::Definition::Adjacent_AppealYieldChange+0xed778>
    0x22780fb: add    rax,0x10
    0x22780ff: mov    QWORD PTR [rbx],rax
    0x2278102: lea    rdi,[rbx+0x40]
    0x2278106: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227810b: lea    rdi,[rbx+0x38]
    0x227810f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278114: lea    rdi,[rbx+0x30]
    0x2278118: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227811d: lea    rdi,[rbx+0x28]
    0x2278121: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278126: mov    rdi,rbx
    0x2278129: pop    rbx
    0x227812a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2278130: push   rbx
    0x2278131: mov    rbx,rdi
    0x2278134: call   1f84fd0 <GameCore::Definition::Adjacent_AppealYieldChange::~Adjacent_AppealYieldChange()@plt>
    0x2278139: mov    rdi,rbx
    0x227813c: pop    rbx
    0x227813d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x22780f0);
}

// XP2 pending 0x231a980
void Adjacent_AppealYieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231a980: ret
    */
    ::xp2::unimplemented(0x231a980);
}

} // namespace GameCore::Definition
