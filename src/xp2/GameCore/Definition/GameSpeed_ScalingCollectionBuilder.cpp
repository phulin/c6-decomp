#include "xp2/GameCore/Definition/GameSpeed_ScalingCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f9ec0
GameCore::Definition::GameSpeed_Scaling * GameSpeed_ScalingCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f9ec0: push   r14
    0x21f9ec2: push   rbx
    0x21f9ec3: push   rax
    0x21f9ec4: mov    r14,rdi
    0x21f9ec7: mov    edi,0x58
    0x21f9ecc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f9ed1: mov    rbx,rax
    0x21f9ed4: xorps  xmm0,xmm0
    0x21f9ed7: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x21f9edb: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f9edf: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f9ee3: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f9ee7: movaps XMMWORD PTR [rbx],xmm0
    0x21f9eea: mov    QWORD PTR [rbx+0x50],0x0
    0x21f9ef2: mov    rdi,rbx
    0x21f9ef5: call   1f65aa0 <GameCore::Definition::GameSpeed_Scaling::GameSpeed_Scaling()@plt>
    0x21f9efa: mov    rax,QWORD PTR [r14]
    0x21f9efd: xor    esi,esi
    0x21f9eff: mov    rdi,r14
    0x21f9f02: call   QWORD PTR [rax+0xf8]
    0x21f9f08: mov    rdi,rbx
    0x21f9f0b: mov    esi,eax
    0x21f9f0d: call   1e3ce40 <GameCore::Definition::GameSpeed_Scaling::SetDatabaseRowId(int)@plt>
    0x21f9f12: mov    rax,QWORD PTR [r14]
    0x21f9f15: mov    esi,0x1
    0x21f9f1a: mov    rdi,r14
    0x21f9f1d: call   QWORD PTR [rax+0xf8]
    0x21f9f23: mov    rdi,rbx
    0x21f9f26: mov    esi,eax
    0x21f9f28: call   1eace40 <GameCore::Definition::GameSpeed_Scaling::SetDefaultCostMultiplier(int)@plt>
    0x21f9f2d: mov    rax,QWORD PTR [r14]
    0x21f9f30: mov    esi,0x2
    0x21f9f35: mov    rdi,r14
    0x21f9f38: call   QWORD PTR [rax+0xe8]
    0x21f9f3e: mov    rdi,rbx
    0x21f9f41: mov    rsi,rax
    0x21f9f44: call   1e92b70 <GameCore::Definition::GameSpeed_Scaling::SetGameSpeedScalingType(char const*)@plt>
    0x21f9f49: mov    rax,QWORD PTR [r14]
    0x21f9f4c: mov    esi,0x3
    0x21f9f51: mov    rdi,r14
    0x21f9f54: call   QWORD PTR [rax+0xe8]
    0x21f9f5a: mov    rdi,rbx
    0x21f9f5d: mov    rsi,rax
    0x21f9f60: call   1f8a020 <GameCore::Definition::GameSpeed_Scaling::SetGameSpeedType(char const*)@plt>
    0x21f9f65: mov    rax,QWORD PTR [r14]
    0x21f9f68: mov    esi,0x4
    0x21f9f6d: mov    rdi,r14
    0x21f9f70: call   QWORD PTR [rax+0xe8]
    0x21f9f76: mov    rdi,rbx
    0x21f9f79: mov    rsi,rax
    0x21f9f7c: call   1e2e390 <GameCore::Definition::GameSpeed_Scaling::SetScalingType(char const*)@plt>
    0x21f9f81: mov    rax,rbx
    0x21f9f84: add    rsp,0x8
    0x21f9f88: pop    rbx
    0x21f9f89: pop    r14
    0x21f9f8b: ret
    0x21f9f8c: mov    r14,rax
    0x21f9f8f: mov    rdi,rbx
    0x21f9f92: call   1e79f60 <operator delete(void*)@plt>
    0x21f9f97: mov    rdi,r14
    0x21f9f9a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f9ec0);
}

// XP2 pending 0x21f9fa0
const char * GameSpeed_ScalingCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f9fa0: lea    rax,[rip+0xc41319]        # 2e3b2c0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x56a0>
    0x21f9fa7: ret
    */
    xp2::unimplemented(0x21f9fa0);
}

// XP2 pending 0x21f9fb0
const char * GameSpeed_ScalingCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f9fb0: lea    rax,[rip+0xc41331]        # 2e3b2e8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x56c8>
    0x21f9fb7: ret
    */
    xp2::unimplemented(0x21f9fb0);
}

} // namespace xp2::GameCore::Definition
