#include "xp2/GameCore/Definition/Governor_XP2CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fc140
GameCore::Definition::Governor_XP2 * Governor_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fc140: push   r14
    0x21fc142: push   rbx
    0x21fc143: push   rax
    0x21fc144: mov    r14,rdi
    0x21fc147: mov    edi,0x30
    0x21fc14c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fc151: mov    rbx,rax
    0x21fc154: xorps  xmm0,xmm0
    0x21fc157: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fc15b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fc15f: movaps XMMWORD PTR [rbx],xmm0
    0x21fc162: mov    rdi,rbx
    0x21fc165: call   1e53dc0 <GameCore::Definition::Governor_XP2::Governor_XP2()@plt>
    0x21fc16a: mov    rax,QWORD PTR [r14]
    0x21fc16d: xor    esi,esi
    0x21fc16f: mov    rdi,r14
    0x21fc172: call   QWORD PTR [rax+0xf8]
    0x21fc178: mov    rdi,rbx
    0x21fc17b: mov    esi,eax
    0x21fc17d: call   1f1dc20 <GameCore::Definition::Governor_XP2::SetDatabaseRowId(int)@plt>
    0x21fc182: mov    rax,QWORD PTR [r14]
    0x21fc185: mov    esi,0x1
    0x21fc18a: mov    rdi,r14
    0x21fc18d: call   QWORD PTR [rax+0xf0]
    0x21fc193: movzx  esi,al
    0x21fc196: mov    rdi,rbx
    0x21fc199: call   1e8dcc0 <GameCore::Definition::Governor_XP2::SetIsAssignToMajor(bool)@plt>
    0x21fc19e: mov    rax,QWORD PTR [r14]
    0x21fc1a1: mov    esi,0x2
    0x21fc1a6: mov    rdi,r14
    0x21fc1a9: call   QWORD PTR [rax+0xe8]
    0x21fc1af: mov    rdi,rbx
    0x21fc1b2: mov    rsi,rax
    0x21fc1b5: call   1eb8dd0 <GameCore::Definition::Governor_XP2::SetGovernorType(char const*)@plt>
    0x21fc1ba: mov    rax,rbx
    0x21fc1bd: add    rsp,0x8
    0x21fc1c1: pop    rbx
    0x21fc1c2: pop    r14
    0x21fc1c4: ret
    0x21fc1c5: mov    r14,rax
    0x21fc1c8: mov    rdi,rbx
    0x21fc1cb: call   1e79f60 <operator delete(void*)@plt>
    0x21fc1d0: mov    rdi,r14
    0x21fc1d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fc140);
}

// XP2 pending 0x21fc1e0
const char * Governor_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fc1e0: lea    rax,[rip+0xc3fd73]        # 2e3bf5a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x633a>
    0x21fc1e7: ret
    */
    xp2::unimplemented(0x21fc1e0);
}

// XP2 pending 0x21fc1f0
const char * Governor_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fc1f0: lea    rax,[rip+0xc3fd86]        # 2e3bf7d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x635d>
    0x21fc1f7: ret
    */
    xp2::unimplemented(0x21fc1f0);
}

} // namespace xp2::GameCore::Definition
