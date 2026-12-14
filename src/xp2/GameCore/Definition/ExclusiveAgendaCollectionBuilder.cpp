#include "xp2/GameCore/Definition/ExclusiveAgendaCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f8660
GameCore::Definition::ExclusiveAgenda * ExclusiveAgendaCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f8660: push   r14
    0x21f8662: push   rbx
    0x21f8663: push   rax
    0x21f8664: mov    r14,rdi
    0x21f8667: mov    edi,0x38
    0x21f866c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f8671: mov    rbx,rax
    0x21f8674: xorps  xmm0,xmm0
    0x21f8677: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f867b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f867f: movaps XMMWORD PTR [rbx],xmm0
    0x21f8682: mov    QWORD PTR [rbx+0x30],0x0
    0x21f868a: mov    rdi,rbx
    0x21f868d: call   1e084a0 <GameCore::Definition::ExclusiveAgenda::ExclusiveAgenda()@plt>
    0x21f8692: mov    rax,QWORD PTR [r14]
    0x21f8695: xor    esi,esi
    0x21f8697: mov    rdi,r14
    0x21f869a: call   QWORD PTR [rax+0xf8]
    0x21f86a0: mov    rdi,rbx
    0x21f86a3: mov    esi,eax
    0x21f86a5: call   1ec7cd0 <GameCore::Definition::ExclusiveAgenda::SetDatabaseRowId(int)@plt>
    0x21f86aa: mov    rax,QWORD PTR [r14]
    0x21f86ad: mov    esi,0x1
    0x21f86b2: mov    rdi,r14
    0x21f86b5: call   QWORD PTR [rax+0xe8]
    0x21f86bb: mov    rdi,rbx
    0x21f86be: mov    rsi,rax
    0x21f86c1: call   1e41010 <GameCore::Definition::ExclusiveAgenda::SetAgendaOne(char const*)@plt>
    0x21f86c6: mov    rax,QWORD PTR [r14]
    0x21f86c9: mov    esi,0x2
    0x21f86ce: mov    rdi,r14
    0x21f86d1: call   QWORD PTR [rax+0xe8]
    0x21f86d7: mov    rdi,rbx
    0x21f86da: mov    rsi,rax
    0x21f86dd: call   1e7cb50 <GameCore::Definition::ExclusiveAgenda::SetAgendaTwo(char const*)@plt>
    0x21f86e2: mov    rax,rbx
    0x21f86e5: add    rsp,0x8
    0x21f86e9: pop    rbx
    0x21f86ea: pop    r14
    0x21f86ec: ret
    0x21f86ed: mov    r14,rax
    0x21f86f0: mov    rdi,rbx
    0x21f86f3: call   1e79f60 <operator delete(void*)@plt>
    0x21f86f8: mov    rdi,r14
    0x21f86fb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f8660);
}

// XP2 pending 0x21f8700
const char * ExclusiveAgendaCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f8700: lea    rax,[rip+0xc423be]        # 2e3aac5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4ea5>
    0x21f8707: ret
    */
    xp2::unimplemented(0x21f8700);
}

// XP2 pending 0x21f8710
const char * ExclusiveAgendaCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f8710: lea    rax,[rip+0xc423d4]        # 2e3aaeb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4ecb>
    0x21f8717: ret
    */
    xp2::unimplemented(0x21f8710);
}

} // namespace xp2::GameCore::Definition
