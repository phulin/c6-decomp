#include "xp2/GameCore/Definition/CommemorationModifiersCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f04d0
GameCore::Definition::CommemorationModifiers * CommemorationModifiersCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f04d0: push   r14
    0x21f04d2: push   rbx
    0x21f04d3: push   rax
    0x21f04d4: mov    r14,rdi
    0x21f04d7: mov    edi,0x28
    0x21f04dc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f04e1: mov    rbx,rax
    0x21f04e4: xorps  xmm0,xmm0
    0x21f04e7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f04eb: movaps XMMWORD PTR [rbx],xmm0
    0x21f04ee: mov    QWORD PTR [rbx+0x20],0x0
    0x21f04f6: mov    rdi,rbx
    0x21f04f9: call   1e69180 <GameCore::Definition::CommemorationModifiers::CommemorationModifiers()@plt>
    0x21f04fe: mov    rax,QWORD PTR [r14]
    0x21f0501: xor    esi,esi
    0x21f0503: mov    rdi,r14
    0x21f0506: call   QWORD PTR [rax+0xf8]
    0x21f050c: mov    rdi,rbx
    0x21f050f: mov    esi,eax
    0x21f0511: call   1fad450 <GameCore::Definition::CommemorationModifiers::SetDatabaseRowId(int)@plt>
    0x21f0516: mov    rax,QWORD PTR [r14]
    0x21f0519: mov    esi,0x1
    0x21f051e: mov    rdi,r14
    0x21f0521: call   QWORD PTR [rax+0xe8]
    0x21f0527: mov    rdi,rbx
    0x21f052a: mov    rsi,rax
    0x21f052d: call   1ec73a0 <GameCore::Definition::CommemorationModifiers::SetCommemorationType(char const*)@plt>
    0x21f0532: mov    rax,QWORD PTR [r14]
    0x21f0535: mov    esi,0x2
    0x21f053a: mov    rdi,r14
    0x21f053d: call   QWORD PTR [rax+0xe8]
    0x21f0543: mov    rdi,rbx
    0x21f0546: mov    rsi,rax
    0x21f0549: call   1eebe00 <GameCore::Definition::CommemorationModifiers::SetModifierId(char const*)@plt>
    0x21f054e: mov    rax,rbx
    0x21f0551: add    rsp,0x8
    0x21f0555: pop    rbx
    0x21f0556: pop    r14
    0x21f0558: ret
    0x21f0559: mov    r14,rax
    0x21f055c: mov    rdi,rbx
    0x21f055f: call   1e79f60 <operator delete(void*)@plt>
    0x21f0564: mov    rdi,r14
    0x21f0567: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f04d0);
}

// XP2 pending 0x21f0570
const char * CommemorationModifiersCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f0570: lea    rax,[rip+0xc47f70]        # 2e384e7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x28c7>
    0x21f0577: ret
    */
    xp2::unimplemented(0x21f0570);
}

// XP2 pending 0x21f0580
const char * CommemorationModifiersCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f0580: lea    rax,[rip+0xc47f8c]        # 2e38513 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x28f3>
    0x21f0587: ret
    */
    xp2::unimplemented(0x21f0580);
}

} // namespace xp2::GameCore::Definition
