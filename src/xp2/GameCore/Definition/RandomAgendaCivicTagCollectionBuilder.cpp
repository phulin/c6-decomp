#include "xp2/GameCore/Definition/RandomAgendaCivicTagCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2207ef0
GameCore::Definition::RandomAgendaCivicTag * RandomAgendaCivicTagCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2207ef0: push   r14
    0x2207ef2: push   rbx
    0x2207ef3: push   rax
    0x2207ef4: mov    r14,rdi
    0x2207ef7: mov    edi,0x28
    0x2207efc: call   1e72570 <operator new(unsigned long)@plt>
    0x2207f01: mov    rbx,rax
    0x2207f04: xorps  xmm0,xmm0
    0x2207f07: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2207f0b: movaps XMMWORD PTR [rbx],xmm0
    0x2207f0e: mov    QWORD PTR [rbx+0x20],0x0
    0x2207f16: mov    rdi,rbx
    0x2207f19: call   1f09750 <GameCore::Definition::RandomAgendaCivicTag::RandomAgendaCivicTag()@plt>
    0x2207f1e: mov    rax,QWORD PTR [r14]
    0x2207f21: xor    esi,esi
    0x2207f23: mov    rdi,r14
    0x2207f26: call   QWORD PTR [rax+0xf8]
    0x2207f2c: mov    rdi,rbx
    0x2207f2f: mov    esi,eax
    0x2207f31: call   1e4c130 <GameCore::Definition::RandomAgendaCivicTag::SetDatabaseRowId(int)@plt>
    0x2207f36: mov    rax,QWORD PTR [r14]
    0x2207f39: mov    esi,0x1
    0x2207f3e: mov    rdi,r14
    0x2207f41: call   QWORD PTR [rax+0xe8]
    0x2207f47: mov    rdi,rbx
    0x2207f4a: mov    rsi,rax
    0x2207f4d: call   1ea4d10 <GameCore::Definition::RandomAgendaCivicTag::SetAgendaTag(char const*)@plt>
    0x2207f52: mov    rax,QWORD PTR [r14]
    0x2207f55: mov    esi,0x2
    0x2207f5a: mov    rdi,r14
    0x2207f5d: call   QWORD PTR [rax+0xe8]
    0x2207f63: mov    rdi,rbx
    0x2207f66: mov    rsi,rax
    0x2207f69: call   1f87560 <GameCore::Definition::RandomAgendaCivicTag::SetCivicType(char const*)@plt>
    0x2207f6e: mov    rax,rbx
    0x2207f71: add    rsp,0x8
    0x2207f75: pop    rbx
    0x2207f76: pop    r14
    0x2207f78: ret
    0x2207f79: mov    r14,rax
    0x2207f7c: mov    rdi,rbx
    0x2207f7f: call   1e79f60 <operator delete(void*)@plt>
    0x2207f84: mov    rdi,r14
    0x2207f87: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2207ef0);
}

// XP2 pending 0x2207f90
const char * RandomAgendaCivicTagCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2207f90: lea    rax,[rip+0xc37a7e]        # 2e3fa15 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9df5>
    0x2207f97: ret
    */
    xp2::unimplemented(0x2207f90);
}

// XP2 pending 0x2207fa0
const char * RandomAgendaCivicTagCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2207fa0: lea    rax,[rip+0xc37a99]        # 2e3fa40 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9e20>
    0x2207fa7: ret
    */
    xp2::unimplemented(0x2207fa0);
}

} // namespace xp2::GameCore::Definition
