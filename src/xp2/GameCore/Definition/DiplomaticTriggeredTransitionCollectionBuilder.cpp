#include "xp2/GameCore/Definition/DiplomaticTriggeredTransitionCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f3d70
GameCore::Definition::DiplomaticTriggeredTransition * DiplomaticTriggeredTransitionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f3d70: push   r14
    0x21f3d72: push   rbx
    0x21f3d73: push   rax
    0x21f3d74: mov    r14,rdi
    0x21f3d77: mov    edi,0x58
    0x21f3d7c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f3d81: mov    rbx,rax
    0x21f3d84: xorps  xmm0,xmm0
    0x21f3d87: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x21f3d8b: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f3d8f: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f3d93: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f3d97: movaps XMMWORD PTR [rbx],xmm0
    0x21f3d9a: mov    QWORD PTR [rbx+0x50],0x0
    0x21f3da2: mov    rdi,rbx
    0x21f3da5: call   1ef6200 <GameCore::Definition::DiplomaticTriggeredTransition::DiplomaticTriggeredTransition()@plt>
    0x21f3daa: mov    rax,QWORD PTR [r14]
    0x21f3dad: xor    esi,esi
    0x21f3daf: mov    rdi,r14
    0x21f3db2: call   QWORD PTR [rax+0xf8]
    0x21f3db8: mov    rdi,rbx
    0x21f3dbb: mov    esi,eax
    0x21f3dbd: call   1e46a30 <GameCore::Definition::DiplomaticTriggeredTransition::SetDatabaseRowId(int)@plt>
    0x21f3dc2: mov    rax,QWORD PTR [r14]
    0x21f3dc5: mov    esi,0x1
    0x21f3dca: mov    rdi,r14
    0x21f3dcd: call   QWORD PTR [rax+0xe8]
    0x21f3dd3: mov    rdi,rbx
    0x21f3dd6: mov    rsi,rax
    0x21f3dd9: call   1f25a00 <GameCore::Definition::DiplomaticTriggeredTransition::SetCivilizationLevel(char const*)@plt>
    0x21f3dde: mov    rax,QWORD PTR [r14]
    0x21f3de1: mov    esi,0x2
    0x21f3de6: mov    rdi,r14
    0x21f3de9: call   QWORD PTR [rax+0xe8]
    0x21f3def: mov    rdi,rbx
    0x21f3df2: mov    rsi,rax
    0x21f3df5: call   1e1a4f0 <GameCore::Definition::DiplomaticTriggeredTransition::SetOpponentCivilizationLevel(char const*)@plt>
    0x21f3dfa: mov    rax,QWORD PTR [r14]
    0x21f3dfd: mov    esi,0x3
    0x21f3e02: mov    rdi,r14
    0x21f3e05: call   QWORD PTR [rax+0xe8]
    0x21f3e0b: mov    rdi,rbx
    0x21f3e0e: mov    rsi,rax
    0x21f3e11: call   1e09510 <GameCore::Definition::DiplomaticTriggeredTransition::SetTransitionState(char const*)@plt>
    0x21f3e16: mov    rax,QWORD PTR [r14]
    0x21f3e19: mov    esi,0x4
    0x21f3e1e: mov    rdi,r14
    0x21f3e21: call   QWORD PTR [rax+0xe8]
    0x21f3e27: mov    rdi,rbx
    0x21f3e2a: mov    rsi,rax
    0x21f3e2d: call   1ed5860 <GameCore::Definition::DiplomaticTriggeredTransition::SetTriggerType(char const*)@plt>
    0x21f3e32: mov    rax,rbx
    0x21f3e35: add    rsp,0x8
    0x21f3e39: pop    rbx
    0x21f3e3a: pop    r14
    0x21f3e3c: ret
    0x21f3e3d: mov    r14,rax
    0x21f3e40: mov    rdi,rbx
    0x21f3e43: call   1e79f60 <operator delete(void*)@plt>
    0x21f3e48: mov    rdi,r14
    0x21f3e4b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f3d70);
}

// XP2 pending 0x21f3e50
const char * DiplomaticTriggeredTransitionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f3e50: lea    rax,[rip+0xc456d4]        # 2e3952b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x390b>
    0x21f3e57: ret
    */
    xp2::unimplemented(0x21f3e50);
}

// XP2 pending 0x21f3e60
const char * DiplomaticTriggeredTransitionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f3e60: lea    rax,[rip+0xc456f8]        # 2e3955f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x393f>
    0x21f3e67: ret
    */
    xp2::unimplemented(0x21f3e60);
}

} // namespace xp2::GameCore::Definition
