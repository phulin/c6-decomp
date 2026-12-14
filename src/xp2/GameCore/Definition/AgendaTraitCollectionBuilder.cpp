#include "xp2/GameCore/Definition/AgendaTraitCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e8450
GameCore::Definition::AgendaTrait * AgendaTraitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e8450: push   r14
    0x21e8452: push   rbx
    0x21e8453: push   rax
    0x21e8454: mov    r14,rdi
    0x21e8457: mov    edi,0x28
    0x21e845c: call   1e72570 <operator new(unsigned long)@plt>
    0x21e8461: mov    rbx,rax
    0x21e8464: xorps  xmm0,xmm0
    0x21e8467: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21e846b: movaps XMMWORD PTR [rbx],xmm0
    0x21e846e: mov    QWORD PTR [rbx+0x20],0x0
    0x21e8476: mov    rdi,rbx
    0x21e8479: call   1e534c0 <GameCore::Definition::AgendaTrait::AgendaTrait()@plt>
    0x21e847e: mov    rax,QWORD PTR [r14]
    0x21e8481: xor    esi,esi
    0x21e8483: mov    rdi,r14
    0x21e8486: call   QWORD PTR [rax+0xf8]
    0x21e848c: mov    rdi,rbx
    0x21e848f: mov    esi,eax
    0x21e8491: call   1f46dc0 <GameCore::Definition::AgendaTrait::SetDatabaseRowId(int)@plt>
    0x21e8496: mov    rax,QWORD PTR [r14]
    0x21e8499: mov    esi,0x1
    0x21e849e: mov    rdi,r14
    0x21e84a1: call   QWORD PTR [rax+0xe8]
    0x21e84a7: mov    rdi,rbx
    0x21e84aa: mov    rsi,rax
    0x21e84ad: call   1e22850 <GameCore::Definition::AgendaTrait::SetAgendaType(char const*)@plt>
    0x21e84b2: mov    rax,QWORD PTR [r14]
    0x21e84b5: mov    esi,0x2
    0x21e84ba: mov    rdi,r14
    0x21e84bd: call   QWORD PTR [rax+0xe8]
    0x21e84c3: mov    rdi,rbx
    0x21e84c6: mov    rsi,rax
    0x21e84c9: call   1f05a80 <GameCore::Definition::AgendaTrait::SetTraitType(char const*)@plt>
    0x21e84ce: mov    rax,rbx
    0x21e84d1: add    rsp,0x8
    0x21e84d5: pop    rbx
    0x21e84d6: pop    r14
    0x21e84d8: ret
    0x21e84d9: mov    r14,rax
    0x21e84dc: mov    rdi,rbx
    0x21e84df: call   1e79f60 <operator delete(void*)@plt>
    0x21e84e4: mov    rdi,r14
    0x21e84e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e8450);
}

// XP2 pending 0x21e84f0
const char * AgendaTraitCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e84f0: lea    rax,[rip+0xc4db65]        # 2e3605c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x43c>
    0x21e84f7: ret
    */
    xp2::unimplemented(0x21e84f0);
}

// XP2 pending 0x21e8500
const char * AgendaTraitCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e8500: lea    rax,[rip+0xc4db77]        # 2e3607e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x45e>
    0x21e8507: ret
    */
    xp2::unimplemented(0x21e8500);
}

} // namespace xp2::GameCore::Definition
