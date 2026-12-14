#include "xp2/GameCore/Definition/GreatWorkModifierCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fd9a0
GameCore::Definition::GreatWorkModifier * GreatWorkModifierCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fd9a0: push   r14
    0x21fd9a2: push   rbx
    0x21fd9a3: push   rax
    0x21fd9a4: mov    r14,rdi
    0x21fd9a7: mov    edi,0x28
    0x21fd9ac: call   1e72570 <operator new(unsigned long)@plt>
    0x21fd9b1: mov    rbx,rax
    0x21fd9b4: xorps  xmm0,xmm0
    0x21fd9b7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fd9bb: movaps XMMWORD PTR [rbx],xmm0
    0x21fd9be: mov    QWORD PTR [rbx+0x20],0x0
    0x21fd9c6: mov    rdi,rbx
    0x21fd9c9: call   1e3f330 <GameCore::Definition::GreatWorkModifier::GreatWorkModifier()@plt>
    0x21fd9ce: mov    rax,QWORD PTR [r14]
    0x21fd9d1: xor    esi,esi
    0x21fd9d3: mov    rdi,r14
    0x21fd9d6: call   QWORD PTR [rax+0xf8]
    0x21fd9dc: mov    rdi,rbx
    0x21fd9df: mov    esi,eax
    0x21fd9e1: call   1f15ed0 <GameCore::Definition::GreatWorkModifier::SetDatabaseRowId(int)@plt>
    0x21fd9e6: mov    rax,QWORD PTR [r14]
    0x21fd9e9: mov    esi,0x1
    0x21fd9ee: mov    rdi,r14
    0x21fd9f1: call   QWORD PTR [rax+0xe8]
    0x21fd9f7: mov    rdi,rbx
    0x21fd9fa: mov    rsi,rax
    0x21fd9fd: call   1e5a770 <GameCore::Definition::GreatWorkModifier::SetGreatWorkType(char const*)@plt>
    0x21fda02: mov    rax,QWORD PTR [r14]
    0x21fda05: mov    esi,0x2
    0x21fda0a: mov    rdi,r14
    0x21fda0d: call   QWORD PTR [rax+0xe8]
    0x21fda13: mov    rdi,rbx
    0x21fda16: mov    rsi,rax
    0x21fda19: call   1f82d50 <GameCore::Definition::GreatWorkModifier::SetModifierID(char const*)@plt>
    0x21fda1e: mov    rax,rbx
    0x21fda21: add    rsp,0x8
    0x21fda25: pop    rbx
    0x21fda26: pop    r14
    0x21fda28: ret
    0x21fda29: mov    r14,rax
    0x21fda2c: mov    rdi,rbx
    0x21fda2f: call   1e79f60 <operator delete(void*)@plt>
    0x21fda34: mov    rdi,r14
    0x21fda37: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fd9a0);
}

// XP2 pending 0x21fda40
const char * GreatWorkModifierCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fda40: lea    rax,[rip+0xc3ec2c]        # 2e3c673 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6a53>
    0x21fda47: ret
    */
    xp2::unimplemented(0x21fda40);
}

// XP2 pending 0x21fda50
const char * GreatWorkModifierCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fda50: lea    rax,[rip+0xc3ec44]        # 2e3c69b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6a7b>
    0x21fda57: ret
    */
    xp2::unimplemented(0x21fda50);
}

} // namespace xp2::GameCore::Definition
