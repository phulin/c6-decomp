#include "GameCore/Definition/loyalty_level.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201950
void LoyaltyLevel::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x22019b0
void LoyaltyLevel::SetLoyaltyLevelType(const char* loyaltyLevelType) {
    m_LoyaltyLevelType = loyaltyLevelType ? loyaltyLevelType : "";
    m_LoyaltyLevelTypeHash = loyaltyLevelType ? c6::initialization::MakeHash(loyaltyLevelType) : 0;
}

// Linux XP2 RVA 0x22019f0
void LoyaltyLevel::SetName(const char* name) {
    m_Name = name ? name : "";
}

// XP2 pending 0x223e130
void LoyaltyLevel::Construct() {
    /* XP2 assembly
    0x223e130: push   r15
    0x223e132: push   r14
    0x223e134: push   r12
    0x223e136: push   rbx
    0x223e137: push   rax
    0x223e138: mov    rbx,rdi
    0x223e13b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223e140: mov    rax,QWORD PTR [rip+0x18d0101]        # 3b0e248 <vtable for GameCore::Definition::LoyaltyLevel+0xe83a0>
    0x223e147: add    rax,0x10
    0x223e14b: mov    QWORD PTR [rbx],rax
    0x223e14e: lea    r14,[rbx+0x30]
    0x223e152: mov    rdi,r14
    0x223e155: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e15a: lea    r12,[rbx+0x38]
    0x223e15e: mov    rdi,r12
    0x223e161: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e166: lea    rdi,[rbx+0x40]
    0x223e16a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223e16f: add    rsp,0x8
    0x223e173: pop    rbx
    0x223e174: pop    r12
    0x223e176: pop    r14
    0x223e178: pop    r15
    0x223e17a: ret
    0x223e17b: mov    r15,rax
    0x223e17e: mov    rdi,r12
    0x223e181: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e186: jmp    223e18b
    0x223e188: mov    r15,rax
    0x223e18b: mov    rdi,r14
    0x223e18e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e193: jmp    223e198
    0x223e195: mov    r15,rax
    0x223e198: mov    rdi,rbx
    0x223e19b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223e1a0: mov    rdi,r15
    0x223e1a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x223e130);
}

// XP2 pending 0x227dcd0
// XP2 pending 0x227dd10
void LoyaltyLevel::Destruct() {
    /* XP2 assembly
    0x227dcd0: push   rbx
    0x227dcd1: mov    rbx,rdi
    0x227dcd4: mov    rax,QWORD PTR [rip+0x189056d]        # 3b0e248 <vtable for GameCore::Definition::LoyaltyLevel+0xe83a0>
    0x227dcdb: add    rax,0x10
    0x227dcdf: mov    QWORD PTR [rbx],rax
    0x227dce2: lea    rdi,[rbx+0x40]
    0x227dce6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dceb: lea    rdi,[rbx+0x38]
    0x227dcef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dcf4: lea    rdi,[rbx+0x30]
    0x227dcf8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dcfd: mov    rdi,rbx
    0x227dd00: pop    rbx
    0x227dd01: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227dd10: push   rbx
    0x227dd11: mov    rbx,rdi
    0x227dd14: call   1eed700 <GameCore::Definition::LoyaltyLevel::~LoyaltyLevel()@plt>
    0x227dd19: mov    rdi,rbx
    0x227dd1c: pop    rbx
    0x227dd1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227dcd0);
}

// XP2 pending 0x231cd80
void LoyaltyLevel::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231cd80: push   r14
    0x231cd82: push   rbx
    0x231cd83: push   rax
    0x231cd84: mov    r14,rsi
    0x231cd87: mov    rbx,rdi
    0x231cd8a: call   1e30490 <GameCore::Definition::LoyaltyLevel::GetTypeName() const@plt>
    0x231cd8f: mov    rdi,rbx
    0x231cd92: mov    rsi,r14
    0x231cd95: mov    rdx,rax
    0x231cd98: add    rsp,0x8
    0x231cd9c: pop    rbx
    0x231cd9d: pop    r14
    0x231cd9f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231cd80);
}

// Linux XP2 RVA 0x231cdb0
const char* LoyaltyLevel::GetTypeName() const {
    return m_LoyaltyLevelType.c_str();
}

} // namespace GameCore::Definition
