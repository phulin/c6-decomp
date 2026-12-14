#include "xp2/GameCore/Definition/UnitAbilityModifierCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221c460
GameCore::Definition::UnitAbilityModifier * UnitAbilityModifierCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221c460: push   r14
    0x221c462: push   rbx
    0x221c463: push   rax
    0x221c464: mov    r14,rdi
    0x221c467: mov    edi,0x28
    0x221c46c: call   1e72570 <operator new(unsigned long)@plt>
    0x221c471: mov    rbx,rax
    0x221c474: xorps  xmm0,xmm0
    0x221c477: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221c47b: movaps XMMWORD PTR [rbx],xmm0
    0x221c47e: mov    QWORD PTR [rbx+0x20],0x0
    0x221c486: mov    rdi,rbx
    0x221c489: call   1f85fb0 <GameCore::Definition::UnitAbilityModifier::UnitAbilityModifier()@plt>
    0x221c48e: mov    rax,QWORD PTR [r14]
    0x221c491: xor    esi,esi
    0x221c493: mov    rdi,r14
    0x221c496: call   QWORD PTR [rax+0xf8]
    0x221c49c: mov    rdi,rbx
    0x221c49f: mov    esi,eax
    0x221c4a1: call   1e097b0 <GameCore::Definition::UnitAbilityModifier::SetDatabaseRowId(int)@plt>
    0x221c4a6: mov    rax,QWORD PTR [r14]
    0x221c4a9: mov    esi,0x1
    0x221c4ae: mov    rdi,r14
    0x221c4b1: call   QWORD PTR [rax+0xe8]
    0x221c4b7: mov    rdi,rbx
    0x221c4ba: mov    rsi,rax
    0x221c4bd: call   1e42d80 <GameCore::Definition::UnitAbilityModifier::SetModifierId(char const*)@plt>
    0x221c4c2: mov    rax,QWORD PTR [r14]
    0x221c4c5: mov    esi,0x2
    0x221c4ca: mov    rdi,r14
    0x221c4cd: call   QWORD PTR [rax+0xe8]
    0x221c4d3: mov    rdi,rbx
    0x221c4d6: mov    rsi,rax
    0x221c4d9: call   1f73bd0 <GameCore::Definition::UnitAbilityModifier::SetUnitAbilityType(char const*)@plt>
    0x221c4de: mov    rax,rbx
    0x221c4e1: add    rsp,0x8
    0x221c4e5: pop    rbx
    0x221c4e6: pop    r14
    0x221c4e8: ret
    0x221c4e9: mov    r14,rax
    0x221c4ec: mov    rdi,rbx
    0x221c4ef: call   1e79f60 <operator delete(void*)@plt>
    0x221c4f4: mov    rdi,r14
    0x221c4f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221c460);
}

// XP2 pending 0x221c500
const char * UnitAbilityModifierCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221c500: lea    rax,[rip+0xc267a7]        # 2e42cae <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd08e>
    0x221c507: ret
    */
    xp2::unimplemented(0x221c500);
}

// XP2 pending 0x221c510
const char * UnitAbilityModifierCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221c510: lea    rax,[rip+0xc267c1]        # 2e42cd8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd0b8>
    0x221c517: ret
    */
    xp2::unimplemented(0x221c510);
}

} // namespace xp2::GameCore::Definition
