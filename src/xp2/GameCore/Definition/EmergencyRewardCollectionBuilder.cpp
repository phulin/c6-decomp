#include "xp2/GameCore/Definition/EmergencyRewardCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f6d20
GameCore::Definition::EmergencyReward * EmergencyRewardCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f6d20: push   r14
    0x21f6d22: push   rbx
    0x21f6d23: push   rax
    0x21f6d24: mov    rbx,rdi
    0x21f6d27: mov    edi,0x48
    0x21f6d2c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f6d31: mov    r14,rax
    0x21f6d34: xorps  xmm0,xmm0
    0x21f6d37: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f6d3c: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f6d41: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f6d46: movaps XMMWORD PTR [r14],xmm0
    0x21f6d4a: mov    QWORD PTR [r14+0x40],0x0
    0x21f6d52: mov    rdi,r14
    0x21f6d55: call   1e8ffb0 <GameCore::Definition::EmergencyReward::EmergencyReward()@plt>
    0x21f6d5a: mov    rax,QWORD PTR [rbx]
    0x21f6d5d: xor    esi,esi
    0x21f6d5f: mov    rdi,rbx
    0x21f6d62: call   QWORD PTR [rax+0xf8]
    0x21f6d68: mov    rdi,r14
    0x21f6d6b: mov    esi,eax
    0x21f6d6d: call   1eefea0 <GameCore::Definition::EmergencyReward::SetDatabaseRowId(int)@plt>
    0x21f6d72: mov    rax,QWORD PTR [rbx]
    0x21f6d75: mov    esi,0x1
    0x21f6d7a: mov    rdi,rbx
    0x21f6d7d: call   QWORD PTR [rax+0xf0]
    0x21f6d83: movzx  esi,al
    0x21f6d86: mov    rdi,r14
    0x21f6d89: call   1f79a50 <GameCore::Definition::EmergencyReward::SetIsBottomTier(bool)@plt>
    0x21f6d8e: mov    rax,QWORD PTR [rbx]
    0x21f6d91: mov    esi,0x2
    0x21f6d96: mov    rdi,rbx
    0x21f6d99: call   QWORD PTR [rax+0xd0]
    0x21f6d9f: cmp    eax,0x5
    0x21f6da2: jne    21f6dab
    0x21f6da4: xor    esi,esi
    0x21f6da6: mov    rdi,r14
    0x21f6da9: jmp    21f6dc2
    0x21f6dab: mov    rax,QWORD PTR [rbx]
    0x21f6dae: mov    esi,0x2
    0x21f6db3: mov    rdi,rbx
    0x21f6db6: call   QWORD PTR [rax+0xe8]
    0x21f6dbc: mov    rdi,r14
    0x21f6dbf: mov    rsi,rax
    0x21f6dc2: call   1ea2ea0 <GameCore::Definition::EmergencyReward::SetDescription(char const*)@plt>
    0x21f6dc7: mov    rax,QWORD PTR [rbx]
    0x21f6dca: mov    esi,0x3
    0x21f6dcf: mov    rdi,rbx
    0x21f6dd2: call   QWORD PTR [rax+0xe8]
    0x21f6dd8: mov    rdi,r14
    0x21f6ddb: mov    rsi,rax
    0x21f6dde: call   1e04650 <GameCore::Definition::EmergencyReward::SetEmergencyType(char const*)@plt>
    0x21f6de3: mov    rax,QWORD PTR [rbx]
    0x21f6de6: mov    esi,0x4
    0x21f6deb: mov    rdi,rbx
    0x21f6dee: call   QWORD PTR [rax+0xf0]
    0x21f6df4: movzx  esi,al
    0x21f6df7: mov    rdi,r14
    0x21f6dfa: call   1f063d0 <GameCore::Definition::EmergencyReward::SetIsFirstPlace(bool)@plt>
    0x21f6dff: mov    rax,QWORD PTR [rbx]
    0x21f6e02: mov    esi,0x5
    0x21f6e07: mov    rdi,rbx
    0x21f6e0a: call   QWORD PTR [rax+0xe8]
    0x21f6e10: mov    rdi,r14
    0x21f6e13: mov    rsi,rax
    0x21f6e16: call   1f890b0 <GameCore::Definition::EmergencyReward::SetModifierID(char const*)@plt>
    0x21f6e1b: mov    rax,QWORD PTR [rbx]
    0x21f6e1e: mov    esi,0x6
    0x21f6e23: mov    rdi,rbx
    0x21f6e26: call   QWORD PTR [rax+0xf0]
    0x21f6e2c: movzx  esi,al
    0x21f6e2f: mov    rdi,r14
    0x21f6e32: call   1e55bd0 <GameCore::Definition::EmergencyReward::SetIsOnSuccess(bool)@plt>
    0x21f6e37: mov    rax,QWORD PTR [rbx]
    0x21f6e3a: mov    esi,0x7
    0x21f6e3f: mov    rdi,rbx
    0x21f6e42: call   QWORD PTR [rax+0xf0]
    0x21f6e48: movzx  esi,al
    0x21f6e4b: mov    rdi,r14
    0x21f6e4e: call   1f7fee0 <GameCore::Definition::EmergencyReward::SetIsTopTier(bool)@plt>
    0x21f6e53: mov    rax,r14
    0x21f6e56: add    rsp,0x8
    0x21f6e5a: pop    rbx
    0x21f6e5b: pop    r14
    0x21f6e5d: ret
    0x21f6e5e: mov    rbx,rax
    0x21f6e61: mov    rdi,r14
    0x21f6e64: call   1e79f60 <operator delete(void*)@plt>
    0x21f6e69: mov    rdi,rbx
    0x21f6e6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f6d20);
}

// XP2 pending 0x21f6e80
const char * EmergencyRewardCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f6e80: lea    rax,[rip+0xc43500]        # 2e3a387 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4767>
    0x21f6e87: ret
    */
    xp2::unimplemented(0x21f6e80);
}

// XP2 pending 0x21f6e90
const char * EmergencyRewardCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f6e90: lea    rax,[rip+0xc43516]        # 2e3a3ad <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x478d>
    0x21f6e97: ret
    */
    xp2::unimplemented(0x21f6e90);
}

} // namespace xp2::GameCore::Definition
