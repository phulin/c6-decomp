#include "xp2/GameCore/Definition/CivilizationLeaderCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21efe30
GameCore::Definition::CivilizationLeader * CivilizationLeaderCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21efe30: push   r14
    0x21efe32: push   rbx
    0x21efe33: push   rax
    0x21efe34: mov    r14,rdi
    0x21efe37: mov    edi,0x30
    0x21efe3c: call   1e72570 <operator new(unsigned long)@plt>
    0x21efe41: mov    rbx,rax
    0x21efe44: xorps  xmm0,xmm0
    0x21efe47: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21efe4b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21efe4f: movaps XMMWORD PTR [rbx],xmm0
    0x21efe52: mov    rdi,rbx
    0x21efe55: call   1f9c820 <GameCore::Definition::CivilizationLeader::CivilizationLeader()@plt>
    0x21efe5a: mov    rax,QWORD PTR [r14]
    0x21efe5d: xor    esi,esi
    0x21efe5f: mov    rdi,r14
    0x21efe62: call   QWORD PTR [rax+0xf8]
    0x21efe68: mov    rdi,rbx
    0x21efe6b: mov    esi,eax
    0x21efe6d: call   1f53f50 <GameCore::Definition::CivilizationLeader::SetDatabaseRowId(int)@plt>
    0x21efe72: mov    rax,QWORD PTR [r14]
    0x21efe75: mov    esi,0x1
    0x21efe7a: mov    rdi,r14
    0x21efe7d: call   QWORD PTR [rax+0xe8]
    0x21efe83: mov    rdi,rbx
    0x21efe86: mov    rsi,rax
    0x21efe89: call   1e91890 <GameCore::Definition::CivilizationLeader::SetCapitalName(char const*)@plt>
    0x21efe8e: mov    rax,QWORD PTR [r14]
    0x21efe91: mov    esi,0x2
    0x21efe96: mov    rdi,r14
    0x21efe99: call   QWORD PTR [rax+0xe8]
    0x21efe9f: mov    rdi,rbx
    0x21efea2: mov    rsi,rax
    0x21efea5: call   1f3f030 <GameCore::Definition::CivilizationLeader::SetCivilizationType(char const*)@plt>
    0x21efeaa: mov    rax,QWORD PTR [r14]
    0x21efead: mov    esi,0x3
    0x21efeb2: mov    rdi,r14
    0x21efeb5: call   QWORD PTR [rax+0xe8]
    0x21efebb: mov    rdi,rbx
    0x21efebe: mov    rsi,rax
    0x21efec1: call   1e364b0 <GameCore::Definition::CivilizationLeader::SetLeaderType(char const*)@plt>
    0x21efec6: mov    rax,rbx
    0x21efec9: add    rsp,0x8
    0x21efecd: pop    rbx
    0x21efece: pop    r14
    0x21efed0: ret
    0x21efed1: mov    r14,rax
    0x21efed4: mov    rdi,rbx
    0x21efed7: call   1e79f60 <operator delete(void*)@plt>
    0x21efedc: mov    rdi,r14
    0x21efedf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21efe30);
}

// XP2 pending 0x21efef0
const char * CivilizationLeaderCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21efef0: lea    rax,[rip+0xc482ef]        # 2e381e6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x25c6>
    0x21efef7: ret
    */
    xp2::unimplemented(0x21efef0);
}

// XP2 pending 0x21eff00
const char * CivilizationLeaderCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21eff00: lea    rax,[rip+0xc48308]        # 2e3820f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x25ef>
    0x21eff07: ret
    */
    xp2::unimplemented(0x21eff00);
}

} // namespace xp2::GameCore::Definition
