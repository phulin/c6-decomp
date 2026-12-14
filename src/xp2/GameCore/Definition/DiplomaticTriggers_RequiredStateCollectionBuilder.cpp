#include "xp2/GameCore/Definition/DiplomaticTriggers_RequiredStateCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f3ef0
GameCore::Definition::DiplomaticTriggers_RequiredState * DiplomaticTriggers_RequiredStateCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f3ef0: push   r14
    0x21f3ef2: push   rbx
    0x21f3ef3: push   rax
    0x21f3ef4: mov    r14,rdi
    0x21f3ef7: mov    edi,0x30
    0x21f3efc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f3f01: mov    rbx,rax
    0x21f3f04: xorps  xmm0,xmm0
    0x21f3f07: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f3f0b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f3f0f: movaps XMMWORD PTR [rbx],xmm0
    0x21f3f12: mov    rdi,rbx
    0x21f3f15: call   1e6ddf0 <GameCore::Definition::DiplomaticTriggers_RequiredState::DiplomaticTriggers_RequiredState()@plt>
    0x21f3f1a: mov    rax,QWORD PTR [r14]
    0x21f3f1d: xor    esi,esi
    0x21f3f1f: mov    rdi,r14
    0x21f3f22: call   QWORD PTR [rax+0xf8]
    0x21f3f28: mov    rdi,rbx
    0x21f3f2b: mov    esi,eax
    0x21f3f2d: call   1ea6c30 <GameCore::Definition::DiplomaticTriggers_RequiredState::SetDatabaseRowId(int)@plt>
    0x21f3f32: mov    rax,QWORD PTR [r14]
    0x21f3f35: mov    esi,0x1
    0x21f3f3a: mov    rdi,r14
    0x21f3f3d: call   QWORD PTR [rax+0xe8]
    0x21f3f43: mov    rdi,rbx
    0x21f3f46: mov    rsi,rax
    0x21f3f49: call   1e11910 <GameCore::Definition::DiplomaticTriggers_RequiredState::SetRequiredState(char const*)@plt>
    0x21f3f4e: mov    rax,QWORD PTR [r14]
    0x21f3f51: mov    esi,0x2
    0x21f3f56: mov    rdi,r14
    0x21f3f59: call   QWORD PTR [rax+0xe8]
    0x21f3f5f: mov    rdi,rbx
    0x21f3f62: mov    rsi,rax
    0x21f3f65: call   1e77850 <GameCore::Definition::DiplomaticTriggers_RequiredState::SetTriggerType(char const*)@plt>
    0x21f3f6a: mov    rax,rbx
    0x21f3f6d: add    rsp,0x8
    0x21f3f71: pop    rbx
    0x21f3f72: pop    r14
    0x21f3f74: ret
    0x21f3f75: mov    r14,rax
    0x21f3f78: mov    rdi,rbx
    0x21f3f7b: call   1e79f60 <operator delete(void*)@plt>
    0x21f3f80: mov    rdi,r14
    0x21f3f83: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f3ef0);
}

// XP2 pending 0x21f3f90
const char * DiplomaticTriggers_RequiredStateCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f3f90: lea    rax,[rip+0xc45654]        # 2e395eb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x39cb>
    0x21f3f97: ret
    */
    xp2::unimplemented(0x21f3f90);
}

// XP2 pending 0x21f3fa0
const char * DiplomaticTriggers_RequiredStateCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f3fa0: lea    rax,[rip+0xc4567b]        # 2e39622 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3a02>
    0x21f3fa7: ret
    */
    xp2::unimplemented(0x21f3fa0);
}

} // namespace xp2::GameCore::Definition
