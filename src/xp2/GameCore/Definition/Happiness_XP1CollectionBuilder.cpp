#include "xp2/GameCore/Definition/Happiness_XP1CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fe6c0
GameCore::Definition::Happiness_XP1 * Happiness_XP1CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fe6c0: push   r14
    0x21fe6c2: push   rbx
    0x21fe6c3: push   rax
    0x21fe6c4: mov    r14,rdi
    0x21fe6c7: mov    edi,0x28
    0x21fe6cc: call   1e72570 <operator new(unsigned long)@plt>
    0x21fe6d1: mov    rbx,rax
    0x21fe6d4: xorps  xmm0,xmm0
    0x21fe6d7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fe6db: movaps XMMWORD PTR [rbx],xmm0
    0x21fe6de: mov    QWORD PTR [rbx+0x20],0x0
    0x21fe6e6: mov    rdi,rbx
    0x21fe6e9: call   1f92760 <GameCore::Definition::Happiness_XP1::Happiness_XP1()@plt>
    0x21fe6ee: mov    rax,QWORD PTR [r14]
    0x21fe6f1: xor    esi,esi
    0x21fe6f3: mov    rdi,r14
    0x21fe6f6: call   QWORD PTR [rax+0xf8]
    0x21fe6fc: mov    rdi,rbx
    0x21fe6ff: mov    esi,eax
    0x21fe701: call   1e1a6b0 <GameCore::Definition::Happiness_XP1::SetDatabaseRowId(int)@plt>
    0x21fe706: mov    rax,QWORD PTR [r14]
    0x21fe709: mov    esi,0x1
    0x21fe70e: mov    rdi,r14
    0x21fe711: call   QWORD PTR [rax+0xe8]
    0x21fe717: mov    rdi,rbx
    0x21fe71a: mov    rsi,rax
    0x21fe71d: call   1e45550 <GameCore::Definition::Happiness_XP1::SetHappinessType(char const*)@plt>
    0x21fe722: mov    rax,QWORD PTR [r14]
    0x21fe725: mov    esi,0x2
    0x21fe72a: mov    rdi,r14
    0x21fe72d: call   QWORD PTR [rax+0xf8]
    0x21fe733: mov    rdi,rbx
    0x21fe736: mov    esi,eax
    0x21fe738: call   1ea4450 <GameCore::Definition::Happiness_XP1::SetIdentityPerTurnChange(int)@plt>
    0x21fe73d: mov    rax,rbx
    0x21fe740: add    rsp,0x8
    0x21fe744: pop    rbx
    0x21fe745: pop    r14
    0x21fe747: ret
    0x21fe748: mov    r14,rax
    0x21fe74b: mov    rdi,rbx
    0x21fe74e: call   1e79f60 <operator delete(void*)@plt>
    0x21fe753: mov    rdi,r14
    0x21fe756: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fe6c0);
}

// XP2 pending 0x21fe760
const char * Happiness_XP1CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fe760: lea    rax,[rip+0xc3e37f]        # 2e3cae6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6ec6>
    0x21fe767: ret
    */
    xp2::unimplemented(0x21fe760);
}

// XP2 pending 0x21fe770
const char * Happiness_XP1CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fe770: lea    rax,[rip+0xc3e394]        # 2e3cb0b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6eeb>
    0x21fe777: ret
    */
    xp2::unimplemented(0x21fe770);
}

} // namespace xp2::GameCore::Definition
