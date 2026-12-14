#include "xp2/GameCore/Definition/GreatWork_YieldChange.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fe280
void GreatWork_YieldChange::SetGreatWorkType(const char * greatWorkType) {
    /* XP2 assembly
    0x21fe280: add    rdi,0x20
    0x21fe284: test   rsi,rsi
    0x21fe287: je     21fe28e
    0x21fe289: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fe28e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fe280);
}

// XP2 pending 0x21fe2a0
void GreatWork_YieldChange::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x21fe2a0: add    rdi,0x28
    0x21fe2a4: test   rsi,rsi
    0x21fe2a7: je     21fe2ae
    0x21fe2a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fe2ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fe2a0);
}

// XP2 pending 0x2239640
GreatWork_YieldChange::GreatWork_YieldChange() {
    /* XP2 assembly
    0x2239640: push   r15
    0x2239642: push   r14
    0x2239644: push   rbx
    0x2239645: mov    rbx,rdi
    0x2239648: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223964d: mov    rax,QWORD PTR [rip+0x18de28c]        # 3b178e0 <vtable for GameCore::Definition::GreatWork_YieldChange+0xf2078>
    0x2239654: add    rax,0x10
    0x2239658: mov    QWORD PTR [rbx],rax
    0x223965b: lea    r14,[rbx+0x20]
    0x223965f: mov    rdi,r14
    0x2239662: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2239667: lea    rdi,[rbx+0x28]
    0x223966b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2239670: pop    rbx
    0x2239671: pop    r14
    0x2239673: pop    r15
    0x2239675: ret
    0x2239676: mov    r15,rax
    0x2239679: mov    rdi,r14
    0x223967c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2239681: jmp    2239686
    0x2239683: mov    r15,rax
    0x2239686: mov    rdi,rbx
    0x2239689: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223968e: mov    rdi,r15
    0x2239691: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2239640);
}

// XP2 pending 0x22396a0
void GreatWork_YieldChange::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22396a0: mov    DWORD PTR [rdi+0x10],esi
    0x22396a3: ret
    */
    xp2::unimplemented(0x22396a0);
}

// XP2 pending 0x22396b0
void GreatWork_YieldChange::SetYieldChange(int32_t yieldChange) {
    /* XP2 assembly
    0x22396b0: mov    DWORD PTR [rdi+0x18],esi
    0x22396b3: ret
    */
    xp2::unimplemented(0x22396b0);
}

// XP2 pending 0x227d090
// XP2 pending 0x227d0c0
GreatWork_YieldChange::~GreatWork_YieldChange() {
    /* XP2 assembly
    0x227d090: push   rbx
    0x227d091: mov    rbx,rdi
    0x227d094: mov    rax,QWORD PTR [rip+0x189a845]        # 3b178e0 <vtable for GameCore::Definition::GreatWork_YieldChange+0xf2078>
    0x227d09b: add    rax,0x10
    0x227d09f: mov    QWORD PTR [rbx],rax
    0x227d0a2: lea    rdi,[rbx+0x28]
    0x227d0a6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d0ab: lea    rdi,[rbx+0x20]
    0x227d0af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d0b4: mov    rdi,rbx
    0x227d0b7: pop    rbx
    0x227d0b8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d0c0: push   rbx
    0x227d0c1: mov    rbx,rdi
    0x227d0c4: call   1e174b0 <GameCore::Definition::GreatWork_YieldChange::~GreatWork_YieldChange()@plt>
    0x227d0c9: mov    rdi,rbx
    0x227d0cc: pop    rbx
    0x227d0cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227d090);
}

// XP2 pending 0x22965a0
int32_t GreatWork_YieldChange::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22965a0: mov    eax,DWORD PTR [rdi+0x10]
    0x22965a3: ret
    */
    xp2::unimplemented(0x22965a0);
}

// XP2 pending 0x2296a30
void GreatWork_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2296a30: mov    QWORD PTR [rdi+0x30],rsi
    0x2296a34: ret
    */
    xp2::unimplemented(0x2296a30);
}

// XP2 pending 0x22da3b0
void GreatWork_YieldChange::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22da3b0: mov    DWORD PTR [rdi+0x14],esi
    0x22da3b3: ret
    */
    xp2::unimplemented(0x22da3b0);
}

// XP2 pending 0x231c850
void GreatWork_YieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c850: ret
    */
    xp2::unimplemented(0x231c850);
}

} // namespace xp2::GameCore::Definition
