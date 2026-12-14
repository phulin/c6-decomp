#include "xp2/GameCore/Definition/NamedVolcanoCivilizationCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22046a0
GameCore::Definition::NamedVolcanoCivilization * NamedVolcanoCivilizationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22046a0: push   r14
    0x22046a2: push   rbx
    0x22046a3: push   rax
    0x22046a4: mov    r14,rdi
    0x22046a7: mov    edi,0x30
    0x22046ac: call   1e72570 <operator new(unsigned long)@plt>
    0x22046b1: mov    rbx,rax
    0x22046b4: xorps  xmm0,xmm0
    0x22046b7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22046bb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22046bf: movaps XMMWORD PTR [rbx],xmm0
    0x22046c2: mov    rdi,rbx
    0x22046c5: call   1eb9a40 <GameCore::Definition::NamedVolcanoCivilization::NamedVolcanoCivilization()@plt>
    0x22046ca: mov    rax,QWORD PTR [r14]
    0x22046cd: xor    esi,esi
    0x22046cf: mov    rdi,r14
    0x22046d2: call   QWORD PTR [rax+0xf8]
    0x22046d8: mov    rdi,rbx
    0x22046db: mov    esi,eax
    0x22046dd: call   1e22e20 <GameCore::Definition::NamedVolcanoCivilization::SetDatabaseRowId(int)@plt>
    0x22046e2: mov    rax,QWORD PTR [r14]
    0x22046e5: mov    esi,0x1
    0x22046ea: mov    rdi,r14
    0x22046ed: call   QWORD PTR [rax+0xe8]
    0x22046f3: mov    rdi,rbx
    0x22046f6: mov    rsi,rax
    0x22046f9: call   1e52a20 <GameCore::Definition::NamedVolcanoCivilization::SetCivilizationType(char const*)@plt>
    0x22046fe: mov    rax,QWORD PTR [r14]
    0x2204701: mov    esi,0x2
    0x2204706: mov    rdi,r14
    0x2204709: call   QWORD PTR [rax+0xe8]
    0x220470f: mov    rdi,rbx
    0x2204712: mov    rsi,rax
    0x2204715: call   1e03ac0 <GameCore::Definition::NamedVolcanoCivilization::SetNamedVolcanoType(char const*)@plt>
    0x220471a: mov    rax,rbx
    0x220471d: add    rsp,0x8
    0x2204721: pop    rbx
    0x2204722: pop    r14
    0x2204724: ret
    0x2204725: mov    r14,rax
    0x2204728: mov    rdi,rbx
    0x220472b: call   1e79f60 <operator delete(void*)@plt>
    0x2204730: mov    rdi,r14
    0x2204733: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22046a0);
}

// XP2 pending 0x2204740
const char * NamedVolcanoCivilizationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2204740: lea    rax,[rip+0xc3a385]        # 2e3eacc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8eac>
    0x2204747: ret
    */
    xp2::unimplemented(0x2204740);
}

// XP2 pending 0x2204750
const char * NamedVolcanoCivilizationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2204750: lea    rax,[rip+0xc3a3a4]        # 2e3eafb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8edb>
    0x2204757: ret
    */
    xp2::unimplemented(0x2204750);
}

} // namespace xp2::GameCore::Definition
