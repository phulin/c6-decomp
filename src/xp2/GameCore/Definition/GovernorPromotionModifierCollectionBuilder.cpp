#include "xp2/GameCore/Definition/GovernorPromotionModifierCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fbd10
GameCore::Definition::GovernorPromotionModifier * GovernorPromotionModifierCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fbd10: push   r14
    0x21fbd12: push   rbx
    0x21fbd13: push   rax
    0x21fbd14: mov    r14,rdi
    0x21fbd17: mov    edi,0x30
    0x21fbd1c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fbd21: mov    rbx,rax
    0x21fbd24: xorps  xmm0,xmm0
    0x21fbd27: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fbd2b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fbd2f: movaps XMMWORD PTR [rbx],xmm0
    0x21fbd32: mov    rdi,rbx
    0x21fbd35: call   1f37c20 <GameCore::Definition::GovernorPromotionModifier::GovernorPromotionModifier()@plt>
    0x21fbd3a: mov    rax,QWORD PTR [r14]
    0x21fbd3d: xor    esi,esi
    0x21fbd3f: mov    rdi,r14
    0x21fbd42: call   QWORD PTR [rax+0xf8]
    0x21fbd48: mov    rdi,rbx
    0x21fbd4b: mov    esi,eax
    0x21fbd4d: call   1f69cc0 <GameCore::Definition::GovernorPromotionModifier::SetDatabaseRowId(int)@plt>
    0x21fbd52: mov    rax,QWORD PTR [r14]
    0x21fbd55: mov    esi,0x1
    0x21fbd5a: mov    rdi,r14
    0x21fbd5d: call   QWORD PTR [rax+0xe8]
    0x21fbd63: mov    rdi,rbx
    0x21fbd66: mov    rsi,rax
    0x21fbd69: call   1e89c10 <GameCore::Definition::GovernorPromotionModifier::SetGovernorPromotionType(char const*)@plt>
    0x21fbd6e: mov    rax,QWORD PTR [r14]
    0x21fbd71: mov    esi,0x2
    0x21fbd76: mov    rdi,r14
    0x21fbd79: call   QWORD PTR [rax+0xe8]
    0x21fbd7f: mov    rdi,rbx
    0x21fbd82: mov    rsi,rax
    0x21fbd85: call   1f847a0 <GameCore::Definition::GovernorPromotionModifier::SetModifierId(char const*)@plt>
    0x21fbd8a: mov    rax,rbx
    0x21fbd8d: add    rsp,0x8
    0x21fbd91: pop    rbx
    0x21fbd92: pop    r14
    0x21fbd94: ret
    0x21fbd95: mov    r14,rax
    0x21fbd98: mov    rdi,rbx
    0x21fbd9b: call   1e79f60 <operator delete(void*)@plt>
    0x21fbda0: mov    rdi,r14
    0x21fbda3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fbd10);
}

// XP2 pending 0x21fbdb0
const char * GovernorPromotionModifierCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fbdb0: lea    rax,[rip+0xc3ff77]        # 2e3bd2e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x610e>
    0x21fbdb7: ret
    */
    xp2::unimplemented(0x21fbdb0);
}

// XP2 pending 0x21fbdc0
const char * GovernorPromotionModifierCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fbdc0: lea    rax,[rip+0xc3ff97]        # 2e3bd5e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x613e>
    0x21fbdc7: ret
    */
    xp2::unimplemented(0x21fbdc0);
}

} // namespace xp2::GameCore::Definition
