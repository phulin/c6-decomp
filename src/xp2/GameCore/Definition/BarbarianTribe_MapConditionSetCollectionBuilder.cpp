#include "xp2/GameCore/Definition/BarbarianTribe_MapConditionSetCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21eabc0
GameCore::Definition::BarbarianTribe_MapConditionSet * BarbarianTribe_MapConditionSetCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21eabc0: push   r14
    0x21eabc2: push   rbx
    0x21eabc3: push   rax
    0x21eabc4: mov    r14,rdi
    0x21eabc7: mov    edi,0x48
    0x21eabcc: call   1e72570 <operator new(unsigned long)@plt>
    0x21eabd1: mov    rbx,rax
    0x21eabd4: xorps  xmm0,xmm0
    0x21eabd7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21eabdb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21eabdf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21eabe3: movaps XMMWORD PTR [rbx],xmm0
    0x21eabe6: mov    QWORD PTR [rbx+0x40],0x0
    0x21eabee: mov    rdi,rbx
    0x21eabf1: call   1e8a370 <GameCore::Definition::BarbarianTribe_MapConditionSet::BarbarianTribe_MapConditionSet()@plt>
    0x21eabf6: mov    rax,QWORD PTR [r14]
    0x21eabf9: xor    esi,esi
    0x21eabfb: mov    rdi,r14
    0x21eabfe: call   QWORD PTR [rax+0xf8]
    0x21eac04: mov    rdi,rbx
    0x21eac07: mov    esi,eax
    0x21eac09: call   1e82740 <GameCore::Definition::BarbarianTribe_MapConditionSet::SetDatabaseRowId(int)@plt>
    0x21eac0e: mov    rax,QWORD PTR [r14]
    0x21eac11: mov    esi,0x1
    0x21eac16: mov    rdi,r14
    0x21eac19: call   QWORD PTR [rax+0xe8]
    0x21eac1f: mov    rdi,rbx
    0x21eac22: mov    rsi,rax
    0x21eac25: call   1ea3790 <GameCore::Definition::BarbarianTribe_MapConditionSet::SetMapConditionSetType(char const*)@plt>
    0x21eac2a: mov    rax,QWORD PTR [r14]
    0x21eac2d: mov    esi,0x2
    0x21eac32: mov    rdi,r14
    0x21eac35: call   QWORD PTR [rax+0xf8]
    0x21eac3b: mov    rdi,rbx
    0x21eac3e: mov    esi,eax
    0x21eac40: call   1f25820 <GameCore::Definition::BarbarianTribe_MapConditionSet::SetPriority(int)@plt>
    0x21eac45: mov    rax,QWORD PTR [r14]
    0x21eac48: mov    esi,0x3
    0x21eac4d: mov    rdi,r14
    0x21eac50: call   QWORD PTR [rax+0xe8]
    0x21eac56: mov    rdi,rbx
    0x21eac59: mov    rsi,rax
    0x21eac5c: call   1f0ca10 <GameCore::Definition::BarbarianTribe_MapConditionSet::SetTest(char const*)@plt>
    0x21eac61: mov    rax,QWORD PTR [r14]
    0x21eac64: mov    esi,0x4
    0x21eac69: mov    rdi,r14
    0x21eac6c: call   QWORD PTR [rax+0xe8]
    0x21eac72: mov    rdi,rbx
    0x21eac75: mov    rsi,rax
    0x21eac78: call   1ebae40 <GameCore::Definition::BarbarianTribe_MapConditionSet::SetTribeType(char const*)@plt>
    0x21eac7d: mov    rax,rbx
    0x21eac80: add    rsp,0x8
    0x21eac84: pop    rbx
    0x21eac85: pop    r14
    0x21eac87: ret
    0x21eac88: mov    r14,rax
    0x21eac8b: mov    rdi,rbx
    0x21eac8e: call   1e79f60 <operator delete(void*)@plt>
    0x21eac93: mov    rdi,r14
    0x21eac96: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eabc0);
}

// XP2 pending 0x21eaca0
const char * BarbarianTribe_MapConditionSetCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21eaca0: lea    rax,[rip+0xc4be1d]        # 2e36ac4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xea4>
    0x21eaca7: ret
    */
    xp2::unimplemented(0x21eaca0);
}

// XP2 pending 0x21eacb0
const char * BarbarianTribe_MapConditionSetCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21eacb0: lea    rax,[rip+0xc4be42]        # 2e36af9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xed9>
    0x21eacb7: ret
    */
    xp2::unimplemented(0x21eacb0);
}

} // namespace xp2::GameCore::Definition
