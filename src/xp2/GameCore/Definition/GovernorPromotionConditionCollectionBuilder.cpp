#include "xp2/GameCore/Definition/GovernorPromotionConditionCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fbbc0
GameCore::Definition::GovernorPromotionCondition * GovernorPromotionConditionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fbbc0: push   r14
    0x21fbbc2: push   rbx
    0x21fbbc3: push   rax
    0x21fbbc4: mov    r14,rdi
    0x21fbbc7: mov    edi,0x48
    0x21fbbcc: call   1e72570 <operator new(unsigned long)@plt>
    0x21fbbd1: mov    rbx,rax
    0x21fbbd4: xorps  xmm0,xmm0
    0x21fbbd7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21fbbdb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fbbdf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fbbe3: movaps XMMWORD PTR [rbx],xmm0
    0x21fbbe6: mov    QWORD PTR [rbx+0x40],0x0
    0x21fbbee: mov    rdi,rbx
    0x21fbbf1: call   1fa43c0 <GameCore::Definition::GovernorPromotionCondition::GovernorPromotionCondition()@plt>
    0x21fbbf6: mov    rax,QWORD PTR [r14]
    0x21fbbf9: xor    esi,esi
    0x21fbbfb: mov    rdi,r14
    0x21fbbfe: call   QWORD PTR [rax+0xf8]
    0x21fbc04: mov    rdi,rbx
    0x21fbc07: mov    esi,eax
    0x21fbc09: call   1e6faa0 <GameCore::Definition::GovernorPromotionCondition::SetDatabaseRowId(int)@plt>
    0x21fbc0e: mov    rax,QWORD PTR [r14]
    0x21fbc11: mov    esi,0x1
    0x21fbc16: mov    rdi,r14
    0x21fbc19: call   QWORD PTR [rax+0xd0]
    0x21fbc1f: cmp    eax,0x5
    0x21fbc22: jne    21fbc2b
    0x21fbc24: xor    esi,esi
    0x21fbc26: mov    rdi,rbx
    0x21fbc29: jmp    21fbc42
    0x21fbc2b: mov    rax,QWORD PTR [r14]
    0x21fbc2e: mov    esi,0x1
    0x21fbc33: mov    rdi,r14
    0x21fbc36: call   QWORD PTR [rax+0xe8]
    0x21fbc3c: mov    rdi,rbx
    0x21fbc3f: mov    rsi,rax
    0x21fbc42: call   1e9f540 <GameCore::Definition::GovernorPromotionCondition::SetEarliestGameEra(char const*)@plt>
    0x21fbc47: mov    rax,QWORD PTR [r14]
    0x21fbc4a: mov    esi,0x2
    0x21fbc4f: mov    rdi,r14
    0x21fbc52: call   QWORD PTR [rax+0xe8]
    0x21fbc58: mov    rdi,rbx
    0x21fbc5b: mov    rsi,rax
    0x21fbc5e: call   1ece480 <GameCore::Definition::GovernorPromotionCondition::SetGovernorPromotionType(char const*)@plt>
    0x21fbc63: mov    rax,QWORD PTR [r14]
    0x21fbc66: mov    esi,0x3
    0x21fbc6b: mov    rdi,r14
    0x21fbc6e: call   QWORD PTR [rax+0xf0]
    0x21fbc74: movzx  esi,al
    0x21fbc77: mov    rdi,rbx
    0x21fbc7a: call   1fb3530 <GameCore::Definition::GovernorPromotionCondition::SetIsHiddenWithoutPrereqs(bool)@plt>
    0x21fbc7f: mov    rax,rbx
    0x21fbc82: add    rsp,0x8
    0x21fbc86: pop    rbx
    0x21fbc87: pop    r14
    0x21fbc89: ret
    0x21fbc8a: mov    r14,rax
    0x21fbc8d: mov    rdi,rbx
    0x21fbc90: call   1e79f60 <operator delete(void*)@plt>
    0x21fbc95: mov    rdi,r14
    0x21fbc98: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fbbc0);
}

// XP2 pending 0x21fbca0
const char * GovernorPromotionConditionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fbca0: lea    rax,[rip+0xc3ffdb]        # 2e3bc82 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6062>
    0x21fbca7: ret
    */
    xp2::unimplemented(0x21fbca0);
}

// XP2 pending 0x21fbcb0
const char * GovernorPromotionConditionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fbcb0: lea    rax,[rip+0xc3fffc]        # 2e3bcb3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6093>
    0x21fbcb7: ret
    */
    xp2::unimplemented(0x21fbcb0);
}

} // namespace xp2::GameCore::Definition
