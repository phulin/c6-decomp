#include "xp2/GameCore/Definition/NamedOceanCivilizationCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2203fb0
GameCore::Definition::NamedOceanCivilization * NamedOceanCivilizationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2203fb0: push   r14
    0x2203fb2: push   rbx
    0x2203fb3: push   rax
    0x2203fb4: mov    r14,rdi
    0x2203fb7: mov    edi,0x30
    0x2203fbc: call   1e72570 <operator new(unsigned long)@plt>
    0x2203fc1: mov    rbx,rax
    0x2203fc4: xorps  xmm0,xmm0
    0x2203fc7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2203fcb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2203fcf: movaps XMMWORD PTR [rbx],xmm0
    0x2203fd2: mov    rdi,rbx
    0x2203fd5: call   1ecb040 <GameCore::Definition::NamedOceanCivilization::NamedOceanCivilization()@plt>
    0x2203fda: mov    rax,QWORD PTR [r14]
    0x2203fdd: xor    esi,esi
    0x2203fdf: mov    rdi,r14
    0x2203fe2: call   QWORD PTR [rax+0xf8]
    0x2203fe8: mov    rdi,rbx
    0x2203feb: mov    esi,eax
    0x2203fed: call   1f3bd60 <GameCore::Definition::NamedOceanCivilization::SetDatabaseRowId(int)@plt>
    0x2203ff2: mov    rax,QWORD PTR [r14]
    0x2203ff5: mov    esi,0x1
    0x2203ffa: mov    rdi,r14
    0x2203ffd: call   QWORD PTR [rax+0xe8]
    0x2204003: mov    rdi,rbx
    0x2204006: mov    rsi,rax
    0x2204009: call   1eacc50 <GameCore::Definition::NamedOceanCivilization::SetCivilizationType(char const*)@plt>
    0x220400e: mov    rax,QWORD PTR [r14]
    0x2204011: mov    esi,0x2
    0x2204016: mov    rdi,r14
    0x2204019: call   QWORD PTR [rax+0xe8]
    0x220401f: mov    rdi,rbx
    0x2204022: mov    rsi,rax
    0x2204025: call   1ec8b30 <GameCore::Definition::NamedOceanCivilization::SetNamedOceanType(char const*)@plt>
    0x220402a: mov    rax,rbx
    0x220402d: add    rsp,0x8
    0x2204031: pop    rbx
    0x2204032: pop    r14
    0x2204034: ret
    0x2204035: mov    r14,rax
    0x2204038: mov    rdi,rbx
    0x220403b: call   1e79f60 <operator delete(void*)@plt>
    0x2204040: mov    rdi,r14
    0x2204043: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2203fb0);
}

// XP2 pending 0x2204050
const char * NamedOceanCivilizationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2204050: lea    rax,[rip+0xc3a7b5]        # 2e3e80c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8bec>
    0x2204057: ret
    */
    xp2::unimplemented(0x2204050);
}

// XP2 pending 0x2204060
const char * NamedOceanCivilizationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2204060: lea    rax,[rip+0xc3a7d2]        # 2e3e839 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8c19>
    0x2204067: ret
    */
    xp2::unimplemented(0x2204060);
}

} // namespace xp2::GameCore::Definition
