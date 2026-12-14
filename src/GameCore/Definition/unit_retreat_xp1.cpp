#include "GameCore/Definition/unit_retreat_xp1.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221df90
void UnitRetreat_XP1::SetBuildingType(const char* buildingType) {
    if (buildingType) m_BuildingType = buildingType;
    else m_BuildingType.reset();
    m_BuildingTypeHash = buildingType ? c6::initialization::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x221e010
void UnitRetreat_XP1::SetImprovementType(const char* improvementType) {
    if (improvementType) m_ImprovementType = improvementType;
    else m_ImprovementType.reset();
    m_ImprovementTypeHash = improvementType ? c6::initialization::MakeHash(improvementType) : 0;
}

// Linux XP2 RVA 0x221e090
void UnitRetreat_XP1::SetUnitRetreatType(const char* unitRetreatType) {
    m_UnitRetreatType = unitRetreatType ? unitRetreatType : "";
    m_UnitRetreatTypeHash = unitRetreatType ? c6::initialization::MakeHash(unitRetreatType) : 0;
}

// Linux XP2 RVA 0x221e0d0
void UnitRetreat_XP1::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? c6::initialization::MakeHash(unitType) : 0;
}

// XP2 pending 0x2276ca0
void UnitRetreat_XP1::Construct() {
    /* XP2 assembly
    0x2276ca0: push   r15
    0x2276ca2: push   r14
    0x2276ca4: push   r13
    0x2276ca6: push   r12
    0x2276ca8: push   rbx
    0x2276ca9: mov    rbx,rdi
    0x2276cac: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2276cb1: mov    rax,QWORD PTR [rip+0x18a26b0]        # 3b19368 <vtable for GameCore::Definition::UnitRetreat_XP1+0xf1240>
    0x2276cb8: add    rax,0x10
    0x2276cbc: mov    QWORD PTR [rbx],rax
    0x2276cbf: lea    r14,[rbx+0x28]
    0x2276cc3: mov    rdi,r14
    0x2276cc6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276ccb: lea    r15,[rbx+0x30]
    0x2276ccf: mov    rdi,r15
    0x2276cd2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276cd7: lea    r13,[rbx+0x38]
    0x2276cdb: mov    rdi,r13
    0x2276cde: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2276ce3: lea    rdi,[rbx+0x48]
    0x2276ce7: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2276cec: pop    rbx
    0x2276ced: pop    r12
    0x2276cef: pop    r13
    0x2276cf1: pop    r14
    0x2276cf3: pop    r15
    0x2276cf5: ret
    0x2276cf6: mov    r12,rax
    0x2276cf9: mov    rdi,r13
    0x2276cfc: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2276d01: jmp    2276d06
    0x2276d03: mov    r12,rax
    0x2276d06: mov    rdi,r15
    0x2276d09: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2276d0e: jmp    2276d13
    0x2276d10: mov    r12,rax
    0x2276d13: mov    rdi,r14
    0x2276d16: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2276d1b: jmp    2276d20
    0x2276d1d: mov    r12,rax
    0x2276d20: mov    rdi,rbx
    0x2276d23: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2276d28: mov    rdi,r12
    0x2276d2b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2276ca0);
}

// XP2 pending 0x22819e0
// XP2 pending 0x2281a20
void UnitRetreat_XP1::Destruct() {
    /* XP2 assembly
    0x22819e0: push   rbx
    0x22819e1: mov    rbx,rdi
    0x22819e4: mov    rax,QWORD PTR [rip+0x189797d]        # 3b19368 <vtable for GameCore::Definition::UnitRetreat_XP1+0xf1240>
    0x22819eb: add    rax,0x10
    0x22819ef: mov    QWORD PTR [rbx],rax
    0x22819f2: lea    rdi,[rbx+0x48]
    0x22819f6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22819fb: lea    rdi,[rbx+0x38]
    0x22819ff: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281a04: lea    rdi,[rbx+0x30]
    0x2281a08: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281a0d: lea    rdi,[rbx+0x28]
    0x2281a11: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281a16: mov    rdi,rbx
    0x2281a19: pop    rbx
    0x2281a1a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281a20: push   rbx
    0x2281a21: mov    rbx,rdi
    0x2281a24: call   1f90950 <GameCore::Definition::UnitRetreat_XP1::~UnitRetreat_XP1()@plt>
    0x2281a29: mov    rdi,rbx
    0x2281a2c: pop    rbx
    0x2281a2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x22819e0);
}

// XP2 pending 0x231f200
void UnitRetreat_XP1::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231f200: ret
    */
    ::xp2::unimplemented(0x231f200);
}

} // namespace GameCore::Definition
