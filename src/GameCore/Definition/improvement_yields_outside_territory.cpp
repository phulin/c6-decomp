#include "GameCore/Definition/improvement_yields_outside_territory.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201190
void Improvement_YieldsOutsideTerritory::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
    m_ImprovementTypeHash = improvementType ? c6::initialization::MakeHash(improvementType) : 0;
}

// XP2 pending 0x223d8b0
void Improvement_YieldsOutsideTerritory::Construct() {
    /* XP2 assembly
    0x223d8b0: push   r14
    0x223d8b2: push   rbx
    0x223d8b3: push   rax
    0x223d8b4: mov    rbx,rdi
    0x223d8b7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223d8bc: mov    rax,QWORD PTR [rip+0x18de24d]        # 3b1bb10 <vtable for GameCore::Definition::Improvement_YieldsOutsideTerritory+0xf5da8>
    0x223d8c3: add    rax,0x10
    0x223d8c7: mov    QWORD PTR [rbx],rax
    0x223d8ca: lea    rdi,[rbx+0x20]
    0x223d8ce: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223d8d3: add    rsp,0x8
    0x223d8d7: pop    rbx
    0x223d8d8: pop    r14
    0x223d8da: ret
    0x223d8db: mov    r14,rax
    0x223d8de: mov    rdi,rbx
    0x223d8e1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223d8e6: mov    rdi,r14
    0x223d8e9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x223d8b0);
}

// XP2 pending 0x227da70
// XP2 pending 0x227daa0
void Improvement_YieldsOutsideTerritory::Destruct() {
    /* XP2 assembly
    0x227da70: push   rbx
    0x227da71: mov    rbx,rdi
    0x227da74: mov    rax,QWORD PTR [rip+0x189e095]        # 3b1bb10 <vtable for GameCore::Definition::Improvement_YieldsOutsideTerritory+0xf5da8>
    0x227da7b: add    rax,0x10
    0x227da7f: mov    QWORD PTR [rbx],rax
    0x227da82: lea    rdi,[rbx+0x20]
    0x227da86: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227da8b: mov    rdi,rbx
    0x227da8e: pop    rbx
    0x227da8f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227daa0: push   rbx
    0x227daa1: mov    rbx,rdi
    0x227daa4: call   1e469e0 <GameCore::Definition::Improvement_YieldsOutsideTerritory::~Improvement_YieldsOutsideTerritory()@plt>
    0x227daa9: mov    rdi,rbx
    0x227daac: pop    rbx
    0x227daad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227da70);
}

// XP2 pending 0x231cc20
void Improvement_YieldsOutsideTerritory::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231cc20: push   r14
    0x231cc22: push   rbx
    0x231cc23: push   rax
    0x231cc24: mov    r14,rsi
    0x231cc27: mov    rbx,rdi
    0x231cc2a: call   1f0a1e0 <GameCore::Definition::Improvement_YieldsOutsideTerritory::GetTypeName() const@plt>
    0x231cc2f: mov    rdi,rbx
    0x231cc32: mov    rsi,r14
    0x231cc35: mov    rdx,rax
    0x231cc38: add    rsp,0x8
    0x231cc3c: pop    rbx
    0x231cc3d: pop    r14
    0x231cc3f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231cc20);
}

// Linux XP2 RVA 0x231cc50
const char* Improvement_YieldsOutsideTerritory::GetTypeName() const {
    return m_ImprovementType.c_str();
}

} // namespace GameCore::Definition
