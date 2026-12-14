#include "xp2/GameCore/Definition/GameSpeed_DurationCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f9d40
GameCore::Definition::GameSpeed_Duration * GameSpeed_DurationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f9d40: push   r14
    0x21f9d42: push   rbx
    0x21f9d43: push   rax
    0x21f9d44: mov    r14,rdi
    0x21f9d47: mov    edi,0x28
    0x21f9d4c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f9d51: mov    rbx,rax
    0x21f9d54: xorps  xmm0,xmm0
    0x21f9d57: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f9d5b: movaps XMMWORD PTR [rbx],xmm0
    0x21f9d5e: mov    QWORD PTR [rbx+0x20],0x0
    0x21f9d66: mov    rdi,rbx
    0x21f9d69: call   1e87e30 <GameCore::Definition::GameSpeed_Duration::GameSpeed_Duration()@plt>
    0x21f9d6e: mov    rax,QWORD PTR [r14]
    0x21f9d71: xor    esi,esi
    0x21f9d73: mov    rdi,r14
    0x21f9d76: call   QWORD PTR [rax+0xf8]
    0x21f9d7c: mov    rdi,rbx
    0x21f9d7f: mov    esi,eax
    0x21f9d81: call   1f7b5b0 <GameCore::Definition::GameSpeed_Duration::SetDatabaseRowId(int)@plt>
    0x21f9d86: mov    rax,QWORD PTR [r14]
    0x21f9d89: mov    esi,0x1
    0x21f9d8e: mov    rdi,r14
    0x21f9d91: call   QWORD PTR [rax+0xe8]
    0x21f9d97: mov    rdi,rbx
    0x21f9d9a: mov    rsi,rax
    0x21f9d9d: call   1e98df0 <GameCore::Definition::GameSpeed_Duration::SetGameSpeedScalingType(char const*)@plt>
    0x21f9da2: mov    rax,QWORD PTR [r14]
    0x21f9da5: mov    esi,0x2
    0x21f9daa: mov    rdi,r14
    0x21f9dad: call   QWORD PTR [rax+0xf8]
    0x21f9db3: mov    rdi,rbx
    0x21f9db6: mov    esi,eax
    0x21f9db8: call   1e91ba0 <GameCore::Definition::GameSpeed_Duration::SetNumberOfTurnsOnStandard(int)@plt>
    0x21f9dbd: mov    rax,QWORD PTR [r14]
    0x21f9dc0: mov    esi,0x3
    0x21f9dc5: mov    rdi,r14
    0x21f9dc8: call   QWORD PTR [rax+0xf8]
    0x21f9dce: mov    rdi,rbx
    0x21f9dd1: mov    esi,eax
    0x21f9dd3: call   1e3a100 <GameCore::Definition::GameSpeed_Duration::SetNumberOfTurnsScaled(int)@plt>
    0x21f9dd8: mov    rax,rbx
    0x21f9ddb: add    rsp,0x8
    0x21f9ddf: pop    rbx
    0x21f9de0: pop    r14
    0x21f9de2: ret
    0x21f9de3: mov    r14,rax
    0x21f9de6: mov    rdi,rbx
    0x21f9de9: call   1e79f60 <operator delete(void*)@plt>
    0x21f9dee: mov    rdi,r14
    0x21f9df1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f9d40);
}

// XP2 pending 0x21f9e00
const char * GameSpeed_DurationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f9e00: lea    rax,[rip+0xc41417]        # 2e3b21e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x55fe>
    0x21f9e07: ret
    */
    xp2::unimplemented(0x21f9e00);
}

// XP2 pending 0x21f9e10
const char * GameSpeed_DurationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f9e10: lea    rax,[rip+0xc41430]        # 2e3b247 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5627>
    0x21f9e17: ret
    */
    xp2::unimplemented(0x21f9e10);
}

} // namespace xp2::GameCore::Definition
