#include "GameCore/Definition/target_type.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x213d7a0
const char* TargetType::GetTargetType() const {
    return m_TargetType.c_str();
}

// Linux XP2 RVA 0x22193e0
void TargetType::SetTargetType(const char* targetType) {
    m_TargetType = targetType ? targetType : "";
    m_TargetTypeHash = targetType ? c6::initialization::MakeHash(targetType) : 0;
}

// XP2 pending 0x2270970
void TargetType::Construct() {
    /* XP2 assembly
    0x2270970: push   r14
    0x2270972: push   rbx
    0x2270973: push   rax
    0x2270974: mov    rbx,rdi
    0x2270977: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x227097c: mov    rax,QWORD PTR [rip+0x189951d]        # 3b09ea0 <vtable for GameCore::Definition::TargetType+0xe2478>
    0x2270983: add    rax,0x10
    0x2270987: mov    QWORD PTR [rbx],rax
    0x227098a: lea    rdi,[rbx+0x20]
    0x227098e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2270993: add    rsp,0x8
    0x2270997: pop    rbx
    0x2270998: pop    r14
    0x227099a: ret
    0x227099b: mov    r14,rax
    0x227099e: mov    rdi,rbx
    0x22709a1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22709a6: mov    rdi,r14
    0x22709a9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2270970);
}

// XP2 pending 0x2280a10
// XP2 pending 0x2280a40
void TargetType::Destruct() {
    /* XP2 assembly
    0x2280a10: push   rbx
    0x2280a11: mov    rbx,rdi
    0x2280a14: mov    rax,QWORD PTR [rip+0x1889485]        # 3b09ea0 <vtable for GameCore::Definition::TargetType+0xe2478>
    0x2280a1b: add    rax,0x10
    0x2280a1f: mov    QWORD PTR [rbx],rax
    0x2280a22: lea    rdi,[rbx+0x20]
    0x2280a26: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280a2b: mov    rdi,rbx
    0x2280a2e: pop    rbx
    0x2280a2f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280a40: push   rbx
    0x2280a41: mov    rbx,rdi
    0x2280a44: call   1e64760 <GameCore::Definition::TargetType::~TargetType()@plt>
    0x2280a49: mov    rdi,rbx
    0x2280a4c: pop    rbx
    0x2280a4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2280a10);
}

// XP2 pending 0x231e800
void TargetType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e800: push   r14
    0x231e802: push   rbx
    0x231e803: push   rax
    0x231e804: mov    r14,rsi
    0x231e807: mov    rbx,rdi
    0x231e80a: call   1e0cc80 <GameCore::Definition::TargetType::GetTypeName() const@plt>
    0x231e80f: mov    rdi,rbx
    0x231e812: mov    rsi,r14
    0x231e815: mov    rdx,rax
    0x231e818: add    rsp,0x8
    0x231e81c: pop    rbx
    0x231e81d: pop    r14
    0x231e81f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231e800);
}

// Linux XP2 RVA 0x231e830
const char* TargetType::GetTypeName() const {
    return m_TargetType.c_str();
}

} // namespace GameCore::Definition
