#include "GameCore/Definition/policy_xp1.hpp"

namespace GameCore::Definition {

// XP2 pending 0x22059f0
void Policy_XP1::SetMaximumGameEra(const char * maximumGameEra) {
    /* XP2 assembly
    0x22059f0: push   r14
    0x22059f2: push   rbx
    0x22059f3: push   rax
    0x22059f4: mov    rbx,rdi
    0x22059f7: test   rsi,rsi
    0x22059fa: je     2205a26
    0x22059fc: mov    r14,rsp
    0x22059ff: mov    rdi,r14
    0x2205a02: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205a07: add    rbx,0x28
    0x2205a0b: mov    rdi,rbx
    0x2205a0e: mov    rsi,r14
    0x2205a11: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2205a16: mov    rdi,rsp
    0x2205a19: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205a1e: add    rsp,0x8
    0x2205a22: pop    rbx
    0x2205a23: pop    r14
    0x2205a25: ret
    0x2205a26: add    rbx,0x28
    0x2205a2a: mov    rdi,rbx
    0x2205a2d: add    rsp,0x8
    0x2205a31: pop    rbx
    0x2205a32: pop    r14
    0x2205a34: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2205a39: mov    rbx,rax
    0x2205a3c: mov    rdi,rsp
    0x2205a3f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205a44: mov    rdi,rbx
    0x2205a47: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22059f0);
}

// XP2 pending 0x2205a50
void Policy_XP1::SetMinimumGameEra(const char * minimumGameEra) {
    /* XP2 assembly
    0x2205a50: push   r14
    0x2205a52: push   rbx
    0x2205a53: push   rax
    0x2205a54: mov    rbx,rdi
    0x2205a57: test   rsi,rsi
    0x2205a5a: je     2205a86
    0x2205a5c: mov    r14,rsp
    0x2205a5f: mov    rdi,r14
    0x2205a62: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205a67: add    rbx,0x38
    0x2205a6b: mov    rdi,rbx
    0x2205a6e: mov    rsi,r14
    0x2205a71: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2205a76: mov    rdi,rsp
    0x2205a79: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205a7e: add    rsp,0x8
    0x2205a82: pop    rbx
    0x2205a83: pop    r14
    0x2205a85: ret
    0x2205a86: add    rbx,0x38
    0x2205a8a: mov    rdi,rbx
    0x2205a8d: add    rsp,0x8
    0x2205a91: pop    rbx
    0x2205a92: pop    r14
    0x2205a94: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2205a99: mov    rbx,rax
    0x2205a9c: mov    rdi,rsp
    0x2205a9f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205aa4: mov    rdi,rbx
    0x2205aa7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2205a50);
}

// XP2 pending 0x2205ab0
void Policy_XP1::SetPolicyType(const char * policyType) {
    /* XP2 assembly
    0x2205ab0: push   r14
    0x2205ab2: push   rbx
    0x2205ab3: push   rax
    0x2205ab4: mov    rbx,rsi
    0x2205ab7: mov    r14,rdi
    0x2205aba: lea    rdi,[r14+0x20]
    0x2205abe: test   rbx,rbx
    0x2205ac1: je     2205ad5
    0x2205ac3: mov    rsi,rbx
    0x2205ac6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2205acb: mov    rdi,rbx
    0x2205ace: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2205ad3: jmp    2205adc
    0x2205ad5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2205ada: xor    eax,eax
    0x2205adc: mov    DWORD PTR [r14+0x18],eax
    0x2205ae0: add    rsp,0x8
    0x2205ae4: pop    rbx
    0x2205ae5: pop    r14
    0x2205ae7: ret
    */
    ::xp2::unimplemented(0x2205ab0);
}

// XP2 pending 0x2241c90
void Policy_XP1::Construct() {
    /* XP2 assembly
    0x2241c90: push   r15
    0x2241c92: push   r14
    0x2241c94: push   r12
    0x2241c96: push   rbx
    0x2241c97: push   rax
    0x2241c98: mov    rbx,rdi
    0x2241c9b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2241ca0: mov    rax,QWORD PTR [rip+0x18d2441]        # 3b140e8 <vtable for GameCore::Definition::Policy_XP1+0xed980>
    0x2241ca7: add    rax,0x10
    0x2241cab: mov    QWORD PTR [rbx],rax
    0x2241cae: lea    r14,[rbx+0x20]
    0x2241cb2: mov    rdi,r14
    0x2241cb5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2241cba: lea    r12,[rbx+0x28]
    0x2241cbe: mov    rdi,r12
    0x2241cc1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2241cc6: lea    rdi,[rbx+0x38]
    0x2241cca: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2241ccf: add    rsp,0x8
    0x2241cd3: pop    rbx
    0x2241cd4: pop    r12
    0x2241cd6: pop    r14
    0x2241cd8: pop    r15
    0x2241cda: ret
    0x2241cdb: mov    r15,rax
    0x2241cde: mov    rdi,r12
    0x2241ce1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2241ce6: jmp    2241ceb
    0x2241ce8: mov    r15,rax
    0x2241ceb: mov    rdi,r14
    0x2241cee: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2241cf3: jmp    2241cf8
    0x2241cf5: mov    r15,rax
    0x2241cf8: mov    rdi,rbx
    0x2241cfb: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2241d00: mov    rdi,r15
    0x2241d03: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2241c90);
}

// XP2 pending 0x2241d10
void Policy_XP1::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2241d10: mov    DWORD PTR [rdi+0x10],esi
    0x2241d13: ret
    */
    ::xp2::unimplemented(0x2241d10);
}

// XP2 pending 0x2241d20
void Policy_XP1::SetIsRequiresDarkAge(bool requiresDarkAge) {
    /* XP2 assembly
    0x2241d20: mov    al,BYTE PTR [rdi+0x48]
    0x2241d23: and    al,0xfe
    0x2241d25: or     al,sil
    0x2241d28: mov    BYTE PTR [rdi+0x48],al
    0x2241d2b: ret
    */
    ::xp2::unimplemented(0x2241d20);
}

// XP2 pending 0x2241d30
void Policy_XP1::SetIsRequiresGoldenAge(bool requiresGoldenAge) {
    /* XP2 assembly
    0x2241d30: mov    al,BYTE PTR [rdi+0x48]
    0x2241d33: add    sil,sil
    0x2241d36: and    al,0xfd
    0x2241d38: or     al,sil
    0x2241d3b: mov    BYTE PTR [rdi+0x48],al
    0x2241d3e: ret
    */
    ::xp2::unimplemented(0x2241d30);
}

// XP2 pending 0x227e9e0
// XP2 pending 0x227ea20
void Policy_XP1::Destruct() {
    /* XP2 assembly
    0x227e9e0: push   rbx
    0x227e9e1: mov    rbx,rdi
    0x227e9e4: mov    rax,QWORD PTR [rip+0x18956fd]        # 3b140e8 <vtable for GameCore::Definition::Policy_XP1+0xed980>
    0x227e9eb: add    rax,0x10
    0x227e9ef: mov    QWORD PTR [rbx],rax
    0x227e9f2: lea    rdi,[rbx+0x38]
    0x227e9f6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e9fb: lea    rdi,[rbx+0x28]
    0x227e9ff: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ea04: lea    rdi,[rbx+0x20]
    0x227ea08: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ea0d: mov    rdi,rbx
    0x227ea10: pop    rbx
    0x227ea11: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ea20: push   rbx
    0x227ea21: mov    rbx,rdi
    0x227ea24: call   1f1fe70 <GameCore::Definition::Policy_XP1::~Policy_XP1()@plt>
    0x227ea29: mov    rdi,rbx
    0x227ea2c: pop    rbx
    0x227ea2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227e9e0);
}

// XP2 pending 0x229ab80
int32_t Policy_XP1::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229ab80: mov    eax,DWORD PTR [rdi+0x10]
    0x229ab83: ret
    */
    ::xp2::unimplemented(0x229ab80);
}

// XP2 pending 0x229aba0
void Policy_XP1::SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference) {
    /* XP2 assembly
    0x229aba0: mov    QWORD PTR [rdi+0x50],rsi
    0x229aba4: ret
    */
    ::xp2::unimplemented(0x229aba0);
}

// XP2 pending 0x229abd0
void Policy_XP1::SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference) {
    /* XP2 assembly
    0x229abd0: mov    QWORD PTR [rdi+0x58],rsi
    0x229abd4: ret
    */
    ::xp2::unimplemented(0x229abd0);
}

// XP2 pending 0x22f0330
void Policy_XP1::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f0330: mov    DWORD PTR [rdi+0x14],esi
    0x22f0333: ret
    */
    ::xp2::unimplemented(0x22f0330);
}

// XP2 pending 0x231d4c0
void Policy_XP1::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d4c0: push   r14
    0x231d4c2: push   rbx
    0x231d4c3: push   rax
    0x231d4c4: mov    r14,rsi
    0x231d4c7: mov    rbx,rdi
    0x231d4ca: call   1f6a460 <GameCore::Definition::Policy_XP1::GetTypeName() const@plt>
    0x231d4cf: mov    rdi,rbx
    0x231d4d2: mov    rsi,r14
    0x231d4d5: mov    rdx,rax
    0x231d4d8: add    rsp,0x8
    0x231d4dc: pop    rbx
    0x231d4dd: pop    r14
    0x231d4df: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d4c0);
}

// XP2 pending 0x231d4f0
const char * Policy_XP1::GetTypeName() const {
    /* XP2 assembly
    0x231d4f0: add    rdi,0x20
    0x231d4f4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231d4f0);
}

} // namespace GameCore::Definition
