#include "xp2/GameCore/Definition/MinorCivBonusCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22027a0
GameCore::Definition::MinorCivBonus * MinorCivBonusCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22027a0: push   r14
    0x22027a2: push   rbx
    0x22027a3: push   rax
    0x22027a4: mov    r14,rdi
    0x22027a7: mov    edi,0x30
    0x22027ac: call   1e72570 <operator new(unsigned long)@plt>
    0x22027b1: mov    rbx,rax
    0x22027b4: xorps  xmm0,xmm0
    0x22027b7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22027bb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22027bf: movaps XMMWORD PTR [rbx],xmm0
    0x22027c2: mov    rdi,rbx
    0x22027c5: call   1eb66c0 <GameCore::Definition::MinorCivBonus::MinorCivBonus()@plt>
    0x22027ca: mov    rax,QWORD PTR [r14]
    0x22027cd: xor    esi,esi
    0x22027cf: mov    rdi,r14
    0x22027d2: call   QWORD PTR [rax+0xf8]
    0x22027d8: mov    rdi,rbx
    0x22027db: mov    esi,eax
    0x22027dd: call   1f152d0 <GameCore::Definition::MinorCivBonus::SetDatabaseRowId(int)@plt>
    0x22027e2: mov    rax,QWORD PTR [r14]
    0x22027e5: mov    esi,0x1
    0x22027ea: mov    rdi,r14
    0x22027ed: call   QWORD PTR [rax+0xe8]
    0x22027f3: mov    rdi,rbx
    0x22027f6: mov    rsi,rax
    0x22027f9: call   1f297b0 <GameCore::Definition::MinorCivBonus::SetMinorCivBonusType(char const*)@plt>
    0x22027fe: mov    rax,QWORD PTR [r14]
    0x2202801: mov    esi,0x2
    0x2202806: mov    rdi,r14
    0x2202809: call   QWORD PTR [rax+0xe8]
    0x220280f: mov    rdi,rbx
    0x2202812: mov    rsi,rax
    0x2202815: call   1f2d9d0 <GameCore::Definition::MinorCivBonus::SetName(char const*)@plt>
    0x220281a: mov    rax,rbx
    0x220281d: add    rsp,0x8
    0x2202821: pop    rbx
    0x2202822: pop    r14
    0x2202824: ret
    0x2202825: mov    r14,rax
    0x2202828: mov    rdi,rbx
    0x220282b: call   1e79f60 <operator delete(void*)@plt>
    0x2202830: mov    rdi,r14
    0x2202833: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22027a0);
}

// XP2 pending 0x2202840
const char * MinorCivBonusCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2202840: lea    rax,[rip+0xc3b7f8]        # 2e3e03f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x841f>
    0x2202847: ret
    */
    xp2::unimplemented(0x2202840);
}

// XP2 pending 0x2202850
const char * MinorCivBonusCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2202850: lea    rax,[rip+0xc3b80d]        # 2e3e064 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8444>
    0x2202857: ret
    */
    xp2::unimplemented(0x2202850);
}

} // namespace xp2::GameCore::Definition
