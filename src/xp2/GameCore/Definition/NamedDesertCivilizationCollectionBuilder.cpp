#include "xp2/GameCore/Definition/NamedDesertCivilizationCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22038c0
GameCore::Definition::NamedDesertCivilization * NamedDesertCivilizationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22038c0: push   r14
    0x22038c2: push   rbx
    0x22038c3: push   rax
    0x22038c4: mov    r14,rdi
    0x22038c7: mov    edi,0x30
    0x22038cc: call   1e72570 <operator new(unsigned long)@plt>
    0x22038d1: mov    rbx,rax
    0x22038d4: xorps  xmm0,xmm0
    0x22038d7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22038db: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22038df: movaps XMMWORD PTR [rbx],xmm0
    0x22038e2: mov    rdi,rbx
    0x22038e5: call   1e63050 <GameCore::Definition::NamedDesertCivilization::NamedDesertCivilization()@plt>
    0x22038ea: mov    rax,QWORD PTR [r14]
    0x22038ed: xor    esi,esi
    0x22038ef: mov    rdi,r14
    0x22038f2: call   QWORD PTR [rax+0xf8]
    0x22038f8: mov    rdi,rbx
    0x22038fb: mov    esi,eax
    0x22038fd: call   1f8b5a0 <GameCore::Definition::NamedDesertCivilization::SetDatabaseRowId(int)@plt>
    0x2203902: mov    rax,QWORD PTR [r14]
    0x2203905: mov    esi,0x1
    0x220390a: mov    rdi,r14
    0x220390d: call   QWORD PTR [rax+0xe8]
    0x2203913: mov    rdi,rbx
    0x2203916: mov    rsi,rax
    0x2203919: call   1f1f310 <GameCore::Definition::NamedDesertCivilization::SetCivilizationType(char const*)@plt>
    0x220391e: mov    rax,QWORD PTR [r14]
    0x2203921: mov    esi,0x2
    0x2203926: mov    rdi,r14
    0x2203929: call   QWORD PTR [rax+0xe8]
    0x220392f: mov    rdi,rbx
    0x2203932: mov    rsi,rax
    0x2203935: call   1f36cb0 <GameCore::Definition::NamedDesertCivilization::SetNamedDesertType(char const*)@plt>
    0x220393a: mov    rax,rbx
    0x220393d: add    rsp,0x8
    0x2203941: pop    rbx
    0x2203942: pop    r14
    0x2203944: ret
    0x2203945: mov    r14,rax
    0x2203948: mov    rdi,rbx
    0x220394b: call   1e79f60 <operator delete(void*)@plt>
    0x2203950: mov    rdi,r14
    0x2203953: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22038c0);
}

// XP2 pending 0x2203960
const char * NamedDesertCivilizationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2203960: lea    rax,[rip+0xc3abd2]        # 2e3e539 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8919>
    0x2203967: ret
    */
    xp2::unimplemented(0x2203960);
}

// XP2 pending 0x2203970
const char * NamedDesertCivilizationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2203970: lea    rax,[rip+0xc3abf0]        # 2e3e567 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8947>
    0x2203977: ret
    */
    xp2::unimplemented(0x2203970);
}

} // namespace xp2::GameCore::Definition
