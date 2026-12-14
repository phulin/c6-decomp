#include "xp2/GameCore/Definition/RandomAgendaCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2207dc0
GameCore::Definition::RandomAgenda * RandomAgendaCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2207dc0: push   r14
    0x2207dc2: push   rbx
    0x2207dc3: push   rax
    0x2207dc4: mov    r14,rdi
    0x2207dc7: mov    edi,0x48
    0x2207dcc: call   1e72570 <operator new(unsigned long)@plt>
    0x2207dd1: mov    rbx,rax
    0x2207dd4: xorps  xmm0,xmm0
    0x2207dd7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2207ddb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2207ddf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2207de3: movaps XMMWORD PTR [rbx],xmm0
    0x2207de6: mov    QWORD PTR [rbx+0x40],0x0
    0x2207dee: mov    rdi,rbx
    0x2207df1: call   1f45440 <GameCore::Definition::RandomAgenda::RandomAgenda()@plt>
    0x2207df6: mov    rax,QWORD PTR [r14]
    0x2207df9: xor    esi,esi
    0x2207dfb: mov    rdi,r14
    0x2207dfe: call   QWORD PTR [rax+0xf8]
    0x2207e04: mov    rdi,rbx
    0x2207e07: mov    esi,eax
    0x2207e09: call   1e90c30 <GameCore::Definition::RandomAgenda::SetDatabaseRowId(int)@plt>
    0x2207e0e: mov    rax,QWORD PTR [r14]
    0x2207e11: mov    esi,0x1
    0x2207e16: mov    rdi,r14
    0x2207e19: call   QWORD PTR [rax+0xe8]
    0x2207e1f: mov    rdi,rbx
    0x2207e22: mov    rsi,rax
    0x2207e25: call   1fa6120 <GameCore::Definition::RandomAgenda::SetAgendaType(char const*)@plt>
    0x2207e2a: mov    rax,QWORD PTR [r14]
    0x2207e2d: mov    esi,0x2
    0x2207e32: mov    rdi,r14
    0x2207e35: call   QWORD PTR [rax+0xf8]
    0x2207e3b: mov    rdi,rbx
    0x2207e3e: mov    esi,eax
    0x2207e40: call   1e029e0 <GameCore::Definition::RandomAgenda::SetGameLimit(int)@plt>
    0x2207e45: mov    rax,rbx
    0x2207e48: add    rsp,0x8
    0x2207e4c: pop    rbx
    0x2207e4d: pop    r14
    0x2207e4f: ret
    0x2207e50: mov    r14,rax
    0x2207e53: mov    rdi,rbx
    0x2207e56: call   1e79f60 <operator delete(void*)@plt>
    0x2207e5b: mov    rdi,r14
    0x2207e5e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2207dc0);
}

// XP2 pending 0x2207e70
const char * RandomAgendaCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2207e70: lea    rax,[rip+0xc37b35]        # 2e3f9ac <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9d8c>
    0x2207e77: ret
    */
    xp2::unimplemented(0x2207e70);
}

// XP2 pending 0x2207e80
const char * RandomAgendaCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2207e80: lea    rax,[rip+0xc37b48]        # 2e3f9cf <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9daf>
    0x2207e87: ret
    */
    xp2::unimplemented(0x2207e80);
}

} // namespace xp2::GameCore::Definition
