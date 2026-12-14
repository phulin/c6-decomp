#include "xp2/GameCore/Definition/GovernorPromotionCondition.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fbb20
void GovernorPromotionCondition::SetEarliestGameEra(const char * earliestGameEra) {
    /* XP2 assembly
    0x21fbb20: push   r14
    0x21fbb22: push   rbx
    0x21fbb23: push   rax
    0x21fbb24: mov    rbx,rdi
    0x21fbb27: test   rsi,rsi
    0x21fbb2a: je     21fbb56
    0x21fbb2c: mov    r14,rsp
    0x21fbb2f: mov    rdi,r14
    0x21fbb32: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fbb37: add    rbx,0x28
    0x21fbb3b: mov    rdi,rbx
    0x21fbb3e: mov    rsi,r14
    0x21fbb41: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fbb46: mov    rdi,rsp
    0x21fbb49: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fbb4e: add    rsp,0x8
    0x21fbb52: pop    rbx
    0x21fbb53: pop    r14
    0x21fbb55: ret
    0x21fbb56: add    rbx,0x28
    0x21fbb5a: mov    rdi,rbx
    0x21fbb5d: add    rsp,0x8
    0x21fbb61: pop    rbx
    0x21fbb62: pop    r14
    0x21fbb64: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fbb69: mov    rbx,rax
    0x21fbb6c: mov    rdi,rsp
    0x21fbb6f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fbb74: mov    rdi,rbx
    0x21fbb77: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fbb20);
}

// XP2 pending 0x21fbb80
void GovernorPromotionCondition::SetGovernorPromotionType(const char * governorPromotionType) {
    /* XP2 assembly
    0x21fbb80: push   r14
    0x21fbb82: push   rbx
    0x21fbb83: push   rax
    0x21fbb84: mov    rbx,rsi
    0x21fbb87: mov    r14,rdi
    0x21fbb8a: lea    rdi,[r14+0x20]
    0x21fbb8e: test   rbx,rbx
    0x21fbb91: je     21fbba5
    0x21fbb93: mov    rsi,rbx
    0x21fbb96: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fbb9b: mov    rdi,rbx
    0x21fbb9e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fbba3: jmp    21fbbac
    0x21fbba5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fbbaa: xor    eax,eax
    0x21fbbac: mov    DWORD PTR [r14+0x18],eax
    0x21fbbb0: add    rsp,0x8
    0x21fbbb4: pop    rbx
    0x21fbbb5: pop    r14
    0x21fbbb7: ret
    */
    xp2::unimplemented(0x21fbb80);
}

// XP2 pending 0x2237000
GovernorPromotionCondition::GovernorPromotionCondition() {
    /* XP2 assembly
    0x2237000: push   r15
    0x2237002: push   r14
    0x2237004: push   rbx
    0x2237005: mov    rbx,rdi
    0x2237008: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223700d: mov    rax,QWORD PTR [rip+0x18de46c]        # 3b15480 <vtable for GameCore::Definition::GovernorPromotionCondition+0xeffd8>
    0x2237014: add    rax,0x10
    0x2237018: mov    QWORD PTR [rbx],rax
    0x223701b: lea    r14,[rbx+0x20]
    0x223701f: mov    rdi,r14
    0x2237022: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237027: lea    rdi,[rbx+0x28]
    0x223702b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237030: pop    rbx
    0x2237031: pop    r14
    0x2237033: pop    r15
    0x2237035: ret
    0x2237036: mov    r15,rax
    0x2237039: mov    rdi,r14
    0x223703c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237041: jmp    2237046
    0x2237043: mov    r15,rax
    0x2237046: mov    rdi,rbx
    0x2237049: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223704e: mov    rdi,r15
    0x2237051: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2237000);
}

// XP2 pending 0x2237060
void GovernorPromotionCondition::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2237060: mov    DWORD PTR [rdi+0x10],esi
    0x2237063: ret
    */
    xp2::unimplemented(0x2237060);
}

// XP2 pending 0x2237070
void GovernorPromotionCondition::SetIsHiddenWithoutPrereqs(bool hiddenWithoutPrereqs) {
    /* XP2 assembly
    0x2237070: mov    al,BYTE PTR [rdi+0x38]
    0x2237073: and    al,0xfe
    0x2237075: or     al,sil
    0x2237078: mov    BYTE PTR [rdi+0x38],al
    0x223707b: ret
    */
    xp2::unimplemented(0x2237070);
}

// XP2 pending 0x227c9a0
// XP2 pending 0x227c9d0
GovernorPromotionCondition::~GovernorPromotionCondition() {
    /* XP2 assembly
    0x227c9a0: push   rbx
    0x227c9a1: mov    rbx,rdi
    0x227c9a4: mov    rax,QWORD PTR [rip+0x1898ad5]        # 3b15480 <vtable for GameCore::Definition::GovernorPromotionCondition+0xeffd8>
    0x227c9ab: add    rax,0x10
    0x227c9af: mov    QWORD PTR [rbx],rax
    0x227c9b2: lea    rdi,[rbx+0x28]
    0x227c9b6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227c9bb: lea    rdi,[rbx+0x20]
    0x227c9bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c9c4: mov    rdi,rbx
    0x227c9c7: pop    rbx
    0x227c9c8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c9d0: push   rbx
    0x227c9d1: mov    rbx,rdi
    0x227c9d4: call   1f82aa0 <GameCore::Definition::GovernorPromotionCondition::~GovernorPromotionCondition()@plt>
    0x227c9d9: mov    rdi,rbx
    0x227c9dc: pop    rbx
    0x227c9dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227c9a0);
}

// XP2 pending 0x2295a20
int32_t GovernorPromotionCondition::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2295a20: mov    eax,DWORD PTR [rdi+0x10]
    0x2295a23: ret
    */
    xp2::unimplemented(0x2295a20);
}

// XP2 pending 0x2295a40
void GovernorPromotionCondition::SetEarliestGameEraReference(const GameCore::Definition::Era * earliestGameEraReference) {
    /* XP2 assembly
    0x2295a40: mov    QWORD PTR [rdi+0x40],rsi
    0x2295a44: ret
    */
    xp2::unimplemented(0x2295a40);
}

// XP2 pending 0x22d63e0
void GovernorPromotionCondition::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d63e0: mov    DWORD PTR [rdi+0x14],esi
    0x22d63e3: ret
    */
    xp2::unimplemented(0x22d63e0);
}

// XP2 pending 0x22d6910
uint32_t GovernorPromotionCondition::GetTypeHash() const {
    /* XP2 assembly
    0x22d6910: mov    eax,DWORD PTR [rdi+0x18]
    0x22d6913: ret
    */
    xp2::unimplemented(0x22d6910);
}

// XP2 pending 0x231c610
void GovernorPromotionCondition::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c610: push   r14
    0x231c612: push   rbx
    0x231c613: push   rax
    0x231c614: mov    r14,rsi
    0x231c617: mov    rbx,rdi
    0x231c61a: call   1ed65d0 <GameCore::Definition::GovernorPromotionCondition::GetTypeName() const@plt>
    0x231c61f: mov    rdi,rbx
    0x231c622: mov    rsi,r14
    0x231c625: mov    rdx,rax
    0x231c628: add    rsp,0x8
    0x231c62c: pop    rbx
    0x231c62d: pop    r14
    0x231c62f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231c610);
}

// XP2 pending 0x231c640
const char * GovernorPromotionCondition::GetTypeName() const {
    /* XP2 assembly
    0x231c640: add    rdi,0x20
    0x231c644: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231c640);
}

} // namespace xp2::GameCore::Definition
