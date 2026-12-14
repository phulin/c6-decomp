#include "GameCore/Definition/CongressAiChange.hpp"

namespace GameCore::Definition {

// XP2 pending 0x203bbd0
const GameCore::Definition::PseudoYield * CongressAiChange::GetPseudoYieldReference() const {
    /* XP2 assembly
    0x203bbd0: mov    rax,QWORD PTR [rdi+0x68]
    0x203bbd4: ret
    */
    xp2::unimplemented(0x203bbd0);
}

// XP2 pending 0x203bbe0
int32_t CongressAiChange::GetValue() const {
    /* XP2 assembly
    0x203bbe0: mov    eax,DWORD PTR [rdi+0x18]
    0x203bbe3: ret
    */
    xp2::unimplemented(0x203bbe0);
}

// XP2 pending 0x21f0b90
void CongressAiChange::SetDiscussionType(const char * discussionType) {
    /* XP2 assembly
    0x21f0b90: push   r14
    0x21f0b92: push   rbx
    0x21f0b93: push   rax
    0x21f0b94: mov    rbx,rdi
    0x21f0b97: test   rsi,rsi
    0x21f0b9a: je     21f0bc6
    0x21f0b9c: mov    r14,rsp
    0x21f0b9f: mov    rdi,r14
    0x21f0ba2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f0ba7: add    rbx,0x20
    0x21f0bab: mov    rdi,rbx
    0x21f0bae: mov    rsi,r14
    0x21f0bb1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f0bb6: mov    rdi,rsp
    0x21f0bb9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f0bbe: add    rsp,0x8
    0x21f0bc2: pop    rbx
    0x21f0bc3: pop    r14
    0x21f0bc5: ret
    0x21f0bc6: add    rbx,0x20
    0x21f0bca: mov    rdi,rbx
    0x21f0bcd: add    rsp,0x8
    0x21f0bd1: pop    rbx
    0x21f0bd2: pop    r14
    0x21f0bd4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f0bd9: mov    rbx,rax
    0x21f0bdc: mov    rdi,rsp
    0x21f0bdf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f0be4: mov    rdi,rbx
    0x21f0be7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f0b90);
}

// XP2 pending 0x21f0bf0
void CongressAiChange::SetPseudoYieldType(const char * pseudoYieldType) {
    /* XP2 assembly
    0x21f0bf0: push   r14
    0x21f0bf2: push   rbx
    0x21f0bf3: push   rax
    0x21f0bf4: mov    rbx,rdi
    0x21f0bf7: test   rsi,rsi
    0x21f0bfa: je     21f0c26
    0x21f0bfc: mov    r14,rsp
    0x21f0bff: mov    rdi,r14
    0x21f0c02: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f0c07: add    rbx,0x30
    0x21f0c0b: mov    rdi,rbx
    0x21f0c0e: mov    rsi,r14
    0x21f0c11: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f0c16: mov    rdi,rsp
    0x21f0c19: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f0c1e: add    rsp,0x8
    0x21f0c22: pop    rbx
    0x21f0c23: pop    r14
    0x21f0c25: ret
    0x21f0c26: add    rbx,0x30
    0x21f0c2a: mov    rdi,rbx
    0x21f0c2d: add    rsp,0x8
    0x21f0c31: pop    rbx
    0x21f0c32: pop    r14
    0x21f0c34: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f0c39: mov    rbx,rax
    0x21f0c3c: mov    rdi,rsp
    0x21f0c3f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f0c44: mov    rdi,rbx
    0x21f0c47: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f0bf0);
}

// XP2 pending 0x21f0c50
void CongressAiChange::SetResolutionType(const char * resolutionType) {
    /* XP2 assembly
    0x21f0c50: push   r14
    0x21f0c52: push   rbx
    0x21f0c53: push   rax
    0x21f0c54: mov    rbx,rdi
    0x21f0c57: test   rsi,rsi
    0x21f0c5a: je     21f0c86
    0x21f0c5c: mov    r14,rsp
    0x21f0c5f: mov    rdi,r14
    0x21f0c62: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f0c67: add    rbx,0x40
    0x21f0c6b: mov    rdi,rbx
    0x21f0c6e: mov    rsi,r14
    0x21f0c71: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f0c76: mov    rdi,rsp
    0x21f0c79: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f0c7e: add    rsp,0x8
    0x21f0c82: pop    rbx
    0x21f0c83: pop    r14
    0x21f0c85: ret
    0x21f0c86: add    rbx,0x40
    0x21f0c8a: mov    rdi,rbx
    0x21f0c8d: add    rsp,0x8
    0x21f0c91: pop    rbx
    0x21f0c92: pop    r14
    0x21f0c94: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f0c99: mov    rbx,rax
    0x21f0c9c: mov    rdi,rsp
    0x21f0c9f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f0ca4: mov    rdi,rbx
    0x21f0ca7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f0c50);
}

// XP2 pending 0x21f0cb0
void CongressAiChange::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x21f0cb0: push   r14
    0x21f0cb2: push   rbx
    0x21f0cb3: push   rax
    0x21f0cb4: mov    rbx,rdi
    0x21f0cb7: test   rsi,rsi
    0x21f0cba: je     21f0ce6
    0x21f0cbc: mov    r14,rsp
    0x21f0cbf: mov    rdi,r14
    0x21f0cc2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f0cc7: add    rbx,0x50
    0x21f0ccb: mov    rdi,rbx
    0x21f0cce: mov    rsi,r14
    0x21f0cd1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f0cd6: mov    rdi,rsp
    0x21f0cd9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f0cde: add    rsp,0x8
    0x21f0ce2: pop    rbx
    0x21f0ce3: pop    r14
    0x21f0ce5: ret
    0x21f0ce6: add    rbx,0x50
    0x21f0cea: mov    rdi,rbx
    0x21f0ced: add    rsp,0x8
    0x21f0cf1: pop    rbx
    0x21f0cf2: pop    r14
    0x21f0cf4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f0cf9: mov    rbx,rax
    0x21f0cfc: mov    rdi,rsp
    0x21f0cff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f0d04: mov    rdi,rbx
    0x21f0d07: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f0cb0);
}

// Linux XP2 RVA 0x222af80
CongressAiChange::CongressAiChange() = default;

// XP2 pending 0x222b010
void CongressAiChange::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222b010: mov    DWORD PTR [rdi+0x10],esi
    0x222b013: ret
    */
    xp2::unimplemented(0x222b010);
}

// XP2 pending 0x222b020
void CongressAiChange::SetValue(int32_t value) {
    /* XP2 assembly
    0x222b020: mov    DWORD PTR [rdi+0x18],esi
    0x222b023: ret
    */
    xp2::unimplemented(0x222b020);
}

// Linux XP2 RVA 0x227a370
// Linux XP2 RVA 0x227a3b0
CongressAiChange::~CongressAiChange() = default;

// XP2 pending 0x228bb10
int32_t CongressAiChange::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228bb10: mov    eax,DWORD PTR [rdi+0x10]
    0x228bb13: ret
    */
    xp2::unimplemented(0x228bb10);
}

// XP2 pending 0x228bb30
void CongressAiChange::SetDiscussionReference(const GameCore::Definition::Discussion * discussionReference) {
    /* XP2 assembly
    0x228bb30: mov    QWORD PTR [rdi+0x60],rsi
    0x228bb34: ret
    */
    xp2::unimplemented(0x228bb30);
}

// XP2 pending 0x228bb60
void CongressAiChange::SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference) {
    /* XP2 assembly
    0x228bb60: mov    QWORD PTR [rdi+0x68],rsi
    0x228bb64: ret
    */
    xp2::unimplemented(0x228bb60);
}

// XP2 pending 0x228bb90
void CongressAiChange::SetResolutionReference(const GameCore::Definition::Resolution * resolutionReference) {
    /* XP2 assembly
    0x228bb90: mov    QWORD PTR [rdi+0x70],rsi
    0x228bb94: ret
    */
    xp2::unimplemented(0x228bb90);
}

// XP2 pending 0x228bbc0
void CongressAiChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x228bbc0: mov    QWORD PTR [rdi+0x78],rsi
    0x228bbc4: ret
    */
    xp2::unimplemented(0x228bbc0);
}

// XP2 pending 0x22ba470
void CongressAiChange::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ba470: mov    DWORD PTR [rdi+0x14],esi
    0x22ba473: ret
    */
    xp2::unimplemented(0x22ba470);
}

// XP2 pending 0x231b540
void CongressAiChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b540: ret
    */
    xp2::unimplemented(0x231b540);
}

} // namespace GameCore::Definition
