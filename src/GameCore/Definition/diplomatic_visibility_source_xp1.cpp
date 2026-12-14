#include "GameCore/Definition/diplomatic_visibility_source_xp1.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f4420
void DiplomaticVisibilitySource_XP1::SetTradePostTrait(const char* tradePostTrait) {
    if (tradePostTrait) m_TradePostTrait = tradePostTrait;
    else m_TradePostTrait.reset();
}

// Linux XP2 RVA 0x21f4480
void DiplomaticVisibilitySource_XP1::SetVisibilitySourceType(const char* visibilitySourceType) {
    m_VisibilitySourceType = visibilitySourceType ? visibilitySourceType : "";
    m_VisibilitySourceTypeHash = visibilitySourceType ? c6::initialization::MakeHash(visibilitySourceType) : 0;
}

// XP2 pending 0x222e000
void DiplomaticVisibilitySource_XP1::Construct() {
    /* XP2 assembly
    0x222e000: push   r15
    0x222e002: push   r14
    0x222e004: push   rbx
    0x222e005: mov    rbx,rdi
    0x222e008: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222e00d: mov    rax,QWORD PTR [rip+0x18e38a4]        # 3b118b8 <vtable for GameCore::Definition::DiplomaticVisibilitySource_XP1+0xed110>
    0x222e014: add    rax,0x10
    0x222e018: mov    QWORD PTR [rbx],rax
    0x222e01b: lea    r14,[rbx+0x20]
    0x222e01f: mov    rdi,r14
    0x222e022: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e027: lea    rdi,[rbx+0x28]
    0x222e02b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222e030: pop    rbx
    0x222e031: pop    r14
    0x222e033: pop    r15
    0x222e035: ret
    0x222e036: mov    r15,rax
    0x222e039: mov    rdi,r14
    0x222e03c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e041: jmp    222e046
    0x222e043: mov    r15,rax
    0x222e046: mov    rdi,rbx
    0x222e049: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222e04e: mov    rdi,r15
    0x222e051: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x222e000);
}

// XP2 pending 0x227ab60
// XP2 pending 0x227ab90
void DiplomaticVisibilitySource_XP1::Destruct() {
    /* XP2 assembly
    0x227ab60: push   rbx
    0x227ab61: mov    rbx,rdi
    0x227ab64: mov    rax,QWORD PTR [rip+0x1896d4d]        # 3b118b8 <vtable for GameCore::Definition::DiplomaticVisibilitySource_XP1+0xed110>
    0x227ab6b: add    rax,0x10
    0x227ab6f: mov    QWORD PTR [rbx],rax
    0x227ab72: lea    rdi,[rbx+0x28]
    0x227ab76: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ab7b: lea    rdi,[rbx+0x20]
    0x227ab7f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ab84: mov    rdi,rbx
    0x227ab87: pop    rbx
    0x227ab88: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ab90: push   rbx
    0x227ab91: mov    rbx,rdi
    0x227ab94: call   1e7db50 <GameCore::Definition::DiplomaticVisibilitySource_XP1::~DiplomaticVisibilitySource_XP1()@plt>
    0x227ab99: mov    rdi,rbx
    0x227ab9c: pop    rbx
    0x227ab9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227ab60);
}

// XP2 pending 0x231b9b0
void DiplomaticVisibilitySource_XP1::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b9b0: push   r14
    0x231b9b2: push   rbx
    0x231b9b3: push   rax
    0x231b9b4: mov    r14,rsi
    0x231b9b7: mov    rbx,rdi
    0x231b9ba: call   1fa8430 <GameCore::Definition::DiplomaticVisibilitySource_XP1::GetTypeName() const@plt>
    0x231b9bf: mov    rdi,rbx
    0x231b9c2: mov    rsi,r14
    0x231b9c5: mov    rdx,rax
    0x231b9c8: add    rsp,0x8
    0x231b9cc: pop    rbx
    0x231b9cd: pop    r14
    0x231b9cf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b9b0);
}

// Linux XP2 RVA 0x231b9e0
const char* DiplomaticVisibilitySource_XP1::GetTypeName() const {
    return m_VisibilitySourceType.c_str();
}

} // namespace GameCore::Definition
