#include "xp2/GameCore/Definition/TraitModifierCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221a3e0
GameCore::Definition::TraitModifier * TraitModifierCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221a3e0: push   r14
    0x221a3e2: push   rbx
    0x221a3e3: push   rax
    0x221a3e4: mov    r14,rdi
    0x221a3e7: mov    edi,0x30
    0x221a3ec: call   1e72570 <operator new(unsigned long)@plt>
    0x221a3f1: mov    rbx,rax
    0x221a3f4: xorps  xmm0,xmm0
    0x221a3f7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221a3fb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221a3ff: movaps XMMWORD PTR [rbx],xmm0
    0x221a402: mov    rdi,rbx
    0x221a405: call   1e0be60 <GameCore::Definition::TraitModifier::TraitModifier()@plt>
    0x221a40a: mov    rax,QWORD PTR [r14]
    0x221a40d: xor    esi,esi
    0x221a40f: mov    rdi,r14
    0x221a412: call   QWORD PTR [rax+0xf8]
    0x221a418: mov    rdi,rbx
    0x221a41b: mov    esi,eax
    0x221a41d: call   1e8d980 <GameCore::Definition::TraitModifier::SetDatabaseRowId(int)@plt>
    0x221a422: mov    rax,QWORD PTR [r14]
    0x221a425: mov    esi,0x1
    0x221a42a: mov    rdi,r14
    0x221a42d: call   QWORD PTR [rax+0xe8]
    0x221a433: mov    rdi,rbx
    0x221a436: mov    rsi,rax
    0x221a439: call   1ed0580 <GameCore::Definition::TraitModifier::SetModifierId(char const*)@plt>
    0x221a43e: mov    rax,QWORD PTR [r14]
    0x221a441: mov    esi,0x2
    0x221a446: mov    rdi,r14
    0x221a449: call   QWORD PTR [rax+0xe8]
    0x221a44f: mov    rdi,rbx
    0x221a452: mov    rsi,rax
    0x221a455: call   1ea8ff0 <GameCore::Definition::TraitModifier::SetTraitType(char const*)@plt>
    0x221a45a: mov    rax,rbx
    0x221a45d: add    rsp,0x8
    0x221a461: pop    rbx
    0x221a462: pop    r14
    0x221a464: ret
    0x221a465: mov    r14,rax
    0x221a468: mov    rdi,rbx
    0x221a46b: call   1e79f60 <operator delete(void*)@plt>
    0x221a470: mov    rdi,r14
    0x221a473: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221a3e0);
}

// XP2 pending 0x221a480
const char * TraitModifierCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221a480: lea    rax,[rip+0xc2800a]        # 2e42491 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc871>
    0x221a487: ret
    */
    xp2::unimplemented(0x221a480);
}

// XP2 pending 0x221a490
const char * TraitModifierCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221a490: lea    rax,[rip+0xc2801e]        # 2e424b5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc895>
    0x221a497: ret
    */
    xp2::unimplemented(0x221a490);
}

} // namespace xp2::GameCore::Definition
