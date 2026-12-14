#include "GameCore/Definition/happiness_xp1.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21fe680
void Happiness_XP1::SetHappinessType(const char * happinessType) {
    /* XP2 assembly
    0x21fe680: push   r14
    0x21fe682: push   rbx
    0x21fe683: push   rax
    0x21fe684: mov    rbx,rsi
    0x21fe687: mov    r14,rdi
    0x21fe68a: lea    rdi,[r14+0x20]
    0x21fe68e: test   rbx,rbx
    0x21fe691: je     21fe6a5
    0x21fe693: mov    rsi,rbx
    0x21fe696: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fe69b: mov    rdi,rbx
    0x21fe69e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fe6a3: jmp    21fe6ac
    0x21fe6a5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fe6aa: xor    eax,eax
    0x21fe6ac: mov    DWORD PTR [r14+0x18],eax
    0x21fe6b0: add    rsp,0x8
    0x21fe6b4: pop    rbx
    0x21fe6b5: pop    r14
    0x21fe6b7: ret
    */
    ::xp2::unimplemented(0x21fe680);
}

// XP2 pending 0x22398c0
void Happiness_XP1::Construct() {
    /* XP2 assembly
    0x22398c0: push   r14
    0x22398c2: push   rbx
    0x22398c3: push   rax
    0x22398c4: mov    rbx,rdi
    0x22398c7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22398cc: mov    rax,QWORD PTR [rip+0x18dde6d]        # 3b17740 <vtable for GameCore::Definition::Happiness_XP1+0xf1e58>
    0x22398d3: add    rax,0x10
    0x22398d7: mov    QWORD PTR [rbx],rax
    0x22398da: lea    rdi,[rbx+0x20]
    0x22398de: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22398e3: add    rsp,0x8
    0x22398e7: pop    rbx
    0x22398e8: pop    r14
    0x22398ea: ret
    0x22398eb: mov    r14,rax
    0x22398ee: mov    rdi,rbx
    0x22398f1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22398f6: mov    rdi,r14
    0x22398f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22398c0);
}

// XP2 pending 0x2239900
void Happiness_XP1::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2239900: mov    DWORD PTR [rdi+0x10],esi
    0x2239903: ret
    */
    ::xp2::unimplemented(0x2239900);
}

// XP2 pending 0x2239910
void Happiness_XP1::SetIdentityPerTurnChange(int32_t identityPerTurnChange) {
    /* XP2 assembly
    0x2239910: mov    DWORD PTR [rdi+0x1c],esi
    0x2239913: ret
    */
    ::xp2::unimplemented(0x2239910);
}

// XP2 pending 0x227d150
// XP2 pending 0x227d180
void Happiness_XP1::Destruct() {
    /* XP2 assembly
    0x227d150: push   rbx
    0x227d151: mov    rbx,rdi
    0x227d154: mov    rax,QWORD PTR [rip+0x189a5e5]        # 3b17740 <vtable for GameCore::Definition::Happiness_XP1+0xf1e58>
    0x227d15b: add    rax,0x10
    0x227d15f: mov    QWORD PTR [rbx],rax
    0x227d162: lea    rdi,[rbx+0x20]
    0x227d166: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d16b: mov    rdi,rbx
    0x227d16e: pop    rbx
    0x227d16f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d180: push   rbx
    0x227d181: mov    rbx,rdi
    0x227d184: call   1f040c0 <GameCore::Definition::Happiness_XP1::~Happiness_XP1()@plt>
    0x227d189: mov    rdi,rbx
    0x227d18c: pop    rbx
    0x227d18d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227d150);
}

// XP2 pending 0x22dc240
void Happiness_XP1::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22dc240: mov    DWORD PTR [rdi+0x14],esi
    0x22dc243: ret
    */
    ::xp2::unimplemented(0x22dc240);
}

// XP2 pending 0x231c9a0
void Happiness_XP1::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c9a0: push   r14
    0x231c9a2: push   rbx
    0x231c9a3: push   rax
    0x231c9a4: mov    r14,rsi
    0x231c9a7: mov    rbx,rdi
    0x231c9aa: call   1eef080 <GameCore::Definition::Happiness_XP1::GetTypeName() const@plt>
    0x231c9af: mov    rdi,rbx
    0x231c9b2: mov    rsi,r14
    0x231c9b5: mov    rdx,rax
    0x231c9b8: add    rsp,0x8
    0x231c9bc: pop    rbx
    0x231c9bd: pop    r14
    0x231c9bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c9a0);
}

// XP2 pending 0x231c9d0
const char * Happiness_XP1::GetTypeName() const {
    /* XP2 assembly
    0x231c9d0: add    rdi,0x20
    0x231c9d4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231c9d0);
}

} // namespace GameCore::Definition
