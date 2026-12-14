#include "xp2/GameCore/Definition/AgendaCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e8060
GameCore::Definition::Agenda * AgendaCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e8060: push   r14
    0x21e8062: push   rbx
    0x21e8063: push   rax
    0x21e8064: mov    r14,rdi
    0x21e8067: mov    edi,0xa8
    0x21e806c: call   1e72570 <operator new(unsigned long)@plt>
    0x21e8071: mov    rbx,rax
    0x21e8074: xorps  xmm0,xmm0
    0x21e8077: movaps XMMWORD PTR [rbx+0x90],xmm0
    0x21e807e: movaps XMMWORD PTR [rbx+0x80],xmm0
    0x21e8085: movaps XMMWORD PTR [rbx+0x70],xmm0
    0x21e8089: movaps XMMWORD PTR [rbx+0x60],xmm0
    0x21e808d: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x21e8091: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x21e8095: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21e8099: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21e809d: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21e80a1: movaps XMMWORD PTR [rbx],xmm0
    0x21e80a4: mov    QWORD PTR [rbx+0xa0],0x0
    0x21e80af: mov    rdi,rbx
    0x21e80b2: call   1dff850 <GameCore::Definition::Agenda::Agenda()@plt>
    0x21e80b7: mov    rax,QWORD PTR [r14]
    0x21e80ba: xor    esi,esi
    0x21e80bc: mov    rdi,r14
    0x21e80bf: call   QWORD PTR [rax+0xf8]
    0x21e80c5: mov    rdi,rbx
    0x21e80c8: mov    esi,eax
    0x21e80ca: call   1ecf3a0 <GameCore::Definition::Agenda::SetDatabaseRowId(int)@plt>
    0x21e80cf: mov    rax,QWORD PTR [r14]
    0x21e80d2: mov    esi,0x1
    0x21e80d7: mov    rdi,r14
    0x21e80da: call   QWORD PTR [rax+0xe8]
    0x21e80e0: mov    rdi,rbx
    0x21e80e3: mov    rsi,rax
    0x21e80e6: call   1e66e80 <GameCore::Definition::Agenda::SetAgendaType(char const*)@plt>
    0x21e80eb: mov    rax,QWORD PTR [r14]
    0x21e80ee: mov    esi,0x2
    0x21e80f3: mov    rdi,r14
    0x21e80f6: call   QWORD PTR [rax+0xe8]
    0x21e80fc: mov    rdi,rbx
    0x21e80ff: mov    rsi,rax
    0x21e8102: call   1e99740 <GameCore::Definition::Agenda::SetDescription(char const*)@plt>
    0x21e8107: mov    rax,QWORD PTR [r14]
    0x21e810a: mov    esi,0x3
    0x21e810f: mov    rdi,r14
    0x21e8112: call   QWORD PTR [rax+0xe8]
    0x21e8118: mov    rdi,rbx
    0x21e811b: mov    rsi,rax
    0x21e811e: call   1e45630 <GameCore::Definition::Agenda::SetName(char const*)@plt>
    0x21e8123: mov    rax,QWORD PTR [r14]
    0x21e8126: mov    esi,0x4
    0x21e812b: mov    rdi,r14
    0x21e812e: call   QWORD PTR [rax+0xd0]
    0x21e8134: cmp    eax,0x5
    0x21e8137: jne    21e8140
    0x21e8139: xor    esi,esi
    0x21e813b: mov    rdi,rbx
    0x21e813e: jmp    21e8157
    0x21e8140: mov    rax,QWORD PTR [r14]
    0x21e8143: mov    esi,0x4
    0x21e8148: mov    rdi,r14
    0x21e814b: call   QWORD PTR [rax+0xe8]
    0x21e8151: mov    rdi,rbx
    0x21e8154: mov    rsi,rax
    0x21e8157: call   1f598f0 <GameCore::Definition::Agenda::SetOperationList(char const*)@plt>
    0x21e815c: mov    rax,rbx
    0x21e815f: add    rsp,0x8
    0x21e8163: pop    rbx
    0x21e8164: pop    r14
    0x21e8166: ret
    0x21e8167: mov    r14,rax
    0x21e816a: mov    rdi,rbx
    0x21e816d: call   1e79f60 <operator delete(void*)@plt>
    0x21e8172: mov    rdi,r14
    0x21e8175: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e8060);
}

// XP2 pending 0x21e8180
const char * AgendaCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e8180: lea    rax,[rip+0xc4dd78]        # 2e35eff <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2df>
    0x21e8187: ret
    */
    xp2::unimplemented(0x21e8180);
}

// XP2 pending 0x21e8190
const char * AgendaCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e8190: lea    rax,[rip+0xc4dd85]        # 2e35f1c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2fc>
    0x21e8197: ret
    */
    xp2::unimplemented(0x21e8190);
}

} // namespace xp2::GameCore::Definition
