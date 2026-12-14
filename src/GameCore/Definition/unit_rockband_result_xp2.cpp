#include "GameCore/Definition/unit_rockband_result_xp2.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e730
void Unit_RockbandResult_XP2::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x221e750
void Unit_RockbandResult_XP2::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221e770
void Unit_RockbandResult_XP2::SetResultType(const char* resultType) {
    m_ResultType = resultType ? resultType : "";
    m_ResultTypeHash = resultType ? c6::initialization::MakeHash(resultType) : 0;
}

// XP2 pending 0x2277320
void Unit_RockbandResult_XP2::Construct() {
    /* XP2 assembly
    0x2277320: push   r15
    0x2277322: push   r14
    0x2277324: push   r12
    0x2277326: push   rbx
    0x2277327: push   rax
    0x2277328: mov    rbx,rdi
    0x227732b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2277330: mov    rax,QWORD PTR [rip+0x1890b61]        # 3b07e98 <vtable for GameCore::Definition::Unit_RockbandResult_XP2+0xdfc30>
    0x2277337: add    rax,0x10
    0x227733b: mov    QWORD PTR [rbx],rax
    0x227733e: lea    r14,[rbx+0x30]
    0x2277342: mov    rdi,r14
    0x2277345: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x227734a: lea    r12,[rbx+0x38]
    0x227734e: mov    rdi,r12
    0x2277351: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277356: lea    rdi,[rbx+0x40]
    0x227735a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x227735f: add    rsp,0x8
    0x2277363: pop    rbx
    0x2277364: pop    r12
    0x2277366: pop    r14
    0x2277368: pop    r15
    0x227736a: ret
    0x227736b: mov    r15,rax
    0x227736e: mov    rdi,r12
    0x2277371: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2277376: jmp    227737b
    0x2277378: mov    r15,rax
    0x227737b: mov    rdi,r14
    0x227737e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2277383: jmp    2277388
    0x2277385: mov    r15,rax
    0x2277388: mov    rdi,rbx
    0x227738b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2277390: mov    rdi,r15
    0x2277393: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2277320);
}

// XP2 pending 0x2281b80
// XP2 pending 0x2281bc0
void Unit_RockbandResult_XP2::Destruct() {
    /* XP2 assembly
    0x2281b80: push   rbx
    0x2281b81: mov    rbx,rdi
    0x2281b84: mov    rax,QWORD PTR [rip+0x188630d]        # 3b07e98 <vtable for GameCore::Definition::Unit_RockbandResult_XP2+0xdfc30>
    0x2281b8b: add    rax,0x10
    0x2281b8f: mov    QWORD PTR [rbx],rax
    0x2281b92: lea    rdi,[rbx+0x40]
    0x2281b96: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281b9b: lea    rdi,[rbx+0x38]
    0x2281b9f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281ba4: lea    rdi,[rbx+0x30]
    0x2281ba8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281bad: mov    rdi,rbx
    0x2281bb0: pop    rbx
    0x2281bb1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281bc0: push   rbx
    0x2281bc1: mov    rbx,rdi
    0x2281bc4: call   1f5ed20 <GameCore::Definition::Unit_RockbandResult_XP2::~Unit_RockbandResult_XP2()@plt>
    0x2281bc9: mov    rdi,rbx
    0x2281bcc: pop    rbx
    0x2281bcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2281b80);
}

// XP2 pending 0x231edb0
void Unit_RockbandResult_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231edb0: push   r14
    0x231edb2: push   rbx
    0x231edb3: push   rax
    0x231edb4: mov    r14,rsi
    0x231edb7: mov    rbx,rdi
    0x231edba: call   1e0e360 <GameCore::Definition::Unit_RockbandResult_XP2::GetTypeName() const@plt>
    0x231edbf: mov    rdi,rbx
    0x231edc2: mov    rsi,r14
    0x231edc5: mov    rdx,rax
    0x231edc8: add    rsp,0x8
    0x231edcc: pop    rbx
    0x231edcd: pop    r14
    0x231edcf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231edb0);
}

// Linux XP2 RVA 0x231ede0
const char* Unit_RockbandResult_XP2::GetTypeName() const {
    return m_ResultType.c_str();
}

// Linux XP2 RVA 0x295e350
const char* Unit_RockbandResult_XP2::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
