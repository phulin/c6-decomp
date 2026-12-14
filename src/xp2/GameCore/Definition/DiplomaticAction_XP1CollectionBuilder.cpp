#include "xp2/GameCore/Definition/DiplomaticAction_XP1CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f2e40
GameCore::Definition::DiplomaticAction_XP1 * DiplomaticAction_XP1CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f2e40: push   r14
    0x21f2e42: push   rbx
    0x21f2e43: push   rax
    0x21f2e44: mov    rbx,rdi
    0x21f2e47: mov    edi,0x60
    0x21f2e4c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f2e51: mov    r14,rax
    0x21f2e54: xorps  xmm0,xmm0
    0x21f2e57: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21f2e5c: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21f2e61: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f2e66: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f2e6b: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f2e70: movaps XMMWORD PTR [r14],xmm0
    0x21f2e74: mov    rdi,r14
    0x21f2e77: call   1f52b70 <GameCore::Definition::DiplomaticAction_XP1::DiplomaticAction_XP1()@plt>
    0x21f2e7c: mov    rax,QWORD PTR [rbx]
    0x21f2e7f: xor    esi,esi
    0x21f2e81: mov    rdi,rbx
    0x21f2e84: call   QWORD PTR [rax+0xf8]
    0x21f2e8a: mov    rdi,r14
    0x21f2e8d: mov    esi,eax
    0x21f2e8f: call   1e20890 <GameCore::Definition::DiplomaticAction_XP1::SetDatabaseRowId(int)@plt>
    0x21f2e94: mov    rax,QWORD PTR [rbx]
    0x21f2e97: mov    esi,0x1
    0x21f2e9c: mov    rdi,rbx
    0x21f2e9f: call   QWORD PTR [rax+0xd0]
    0x21f2ea5: cmp    eax,0x5
    0x21f2ea8: jne    21f2eb1
    0x21f2eaa: xor    esi,esi
    0x21f2eac: mov    rdi,r14
    0x21f2eaf: jmp    21f2ec8
    0x21f2eb1: mov    rax,QWORD PTR [rbx]
    0x21f2eb4: mov    esi,0x1
    0x21f2eb9: mov    rdi,rbx
    0x21f2ebc: call   QWORD PTR [rax+0xe8]
    0x21f2ec2: mov    rdi,r14
    0x21f2ec5: mov    rsi,rax
    0x21f2ec8: call   1f41130 <GameCore::Definition::DiplomaticAction_XP1::SetAllianceType(char const*)@plt>
    0x21f2ecd: mov    rax,QWORD PTR [rbx]
    0x21f2ed0: mov    esi,0x2
    0x21f2ed5: mov    rdi,rbx
    0x21f2ed8: call   QWORD PTR [rax+0xe8]
    0x21f2ede: mov    rdi,r14
    0x21f2ee1: mov    rsi,rax
    0x21f2ee4: call   1f08850 <GameCore::Definition::DiplomaticAction_XP1::SetDiplomaticActionType(char const*)@plt>
    0x21f2ee9: mov    rax,QWORD PTR [rbx]
    0x21f2eec: mov    esi,0x3
    0x21f2ef1: mov    rdi,rbx
    0x21f2ef4: call   QWORD PTR [rax+0xf0]
    0x21f2efa: movzx  esi,al
    0x21f2efd: mov    rdi,r14
    0x21f2f00: call   1ec3020 <GameCore::Definition::DiplomaticAction_XP1::SetIsRequiresAllianceSoonToEnd(bool)@plt>
    0x21f2f05: mov    rax,QWORD PTR [rbx]
    0x21f2f08: mov    esi,0x4
    0x21f2f0d: mov    rdi,rbx
    0x21f2f10: call   QWORD PTR [rax+0xf0]
    0x21f2f16: movzx  esi,al
    0x21f2f19: mov    rdi,r14
    0x21f2f1c: call   1e5bf50 <GameCore::Definition::DiplomaticAction_XP1::SetIsRequiresBrokenPromise(bool)@plt>
    0x21f2f21: mov    rax,QWORD PTR [rbx]
    0x21f2f24: mov    esi,0x5
    0x21f2f29: mov    rdi,rbx
    0x21f2f2c: call   QWORD PTR [rax+0xf0]
    0x21f2f32: movzx  esi,al
    0x21f2f35: mov    rdi,r14
    0x21f2f38: call   1f6e700 <GameCore::Definition::DiplomaticAction_XP1::SetIsRequiresDifferentLateGovernment(bool)@plt>
    0x21f2f3d: mov    rax,QWORD PTR [rbx]
    0x21f2f40: mov    esi,0x6
    0x21f2f45: mov    rdi,rbx
    0x21f2f48: call   QWORD PTR [rax+0xd0]
    0x21f2f4e: cmp    eax,0x5
    0x21f2f51: jne    21f2f5a
    0x21f2f53: xor    esi,esi
    0x21f2f55: mov    rdi,r14
    0x21f2f58: jmp    21f2f71
    0x21f2f5a: mov    rax,QWORD PTR [rbx]
    0x21f2f5d: mov    esi,0x6
    0x21f2f62: mov    rdi,rbx
    0x21f2f65: call   QWORD PTR [rax+0xe8]
    0x21f2f6b: mov    rdi,r14
    0x21f2f6e: mov    rsi,rax
    0x21f2f71: call   1e4e150 <GameCore::Definition::DiplomaticAction_XP1::SetRequiresGoldenAgeCommemorationType(char const*)@plt>
    0x21f2f76: mov    rax,r14
    0x21f2f79: add    rsp,0x8
    0x21f2f7d: pop    rbx
    0x21f2f7e: pop    r14
    0x21f2f80: ret
    0x21f2f81: mov    rbx,rax
    0x21f2f84: mov    rdi,r14
    0x21f2f87: call   1e79f60 <operator delete(void*)@plt>
    0x21f2f8c: mov    rdi,rbx
    0x21f2f8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f2e40);
}

// XP2 pending 0x21f2fa0
const char * DiplomaticAction_XP1CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f2fa0: lea    rax,[rip+0xc46046]        # 2e38fed <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x33cd>
    0x21f2fa7: ret
    */
    xp2::unimplemented(0x21f2fa0);
}

// XP2 pending 0x21f2fb0
const char * DiplomaticAction_XP1CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f2fb0: lea    rax,[rip+0xc46061]        # 2e39018 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x33f8>
    0x21f2fb7: ret
    */
    xp2::unimplemented(0x21f2fb0);
}

} // namespace xp2::GameCore::Definition
