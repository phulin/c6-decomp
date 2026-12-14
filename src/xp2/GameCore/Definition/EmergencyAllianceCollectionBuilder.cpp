#include "xp2/GameCore/Definition/EmergencyAllianceCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f5f70
GameCore::Definition::EmergencyAlliance * EmergencyAllianceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f5f70: push   r14
    0x21f5f72: push   rbx
    0x21f5f73: push   rax
    0x21f5f74: mov    rbx,rdi
    0x21f5f77: mov    edi,0xd0
    0x21f5f7c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f5f81: mov    r14,rax
    0x21f5f84: xorps  xmm0,xmm0
    0x21f5f87: movaps XMMWORD PTR [r14+0xc0],xmm0
    0x21f5f8f: movaps XMMWORD PTR [r14+0xb0],xmm0
    0x21f5f97: movaps XMMWORD PTR [r14+0xa0],xmm0
    0x21f5f9f: movaps XMMWORD PTR [r14+0x90],xmm0
    0x21f5fa7: movaps XMMWORD PTR [r14+0x80],xmm0
    0x21f5faf: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21f5fb4: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21f5fb9: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21f5fbe: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21f5fc3: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f5fc8: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f5fcd: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f5fd2: movaps XMMWORD PTR [r14],xmm0
    0x21f5fd6: mov    rdi,r14
    0x21f5fd9: call   1f361c0 <GameCore::Definition::EmergencyAlliance::EmergencyAlliance()@plt>
    0x21f5fde: mov    rax,QWORD PTR [rbx]
    0x21f5fe1: xor    esi,esi
    0x21f5fe3: mov    rdi,rbx
    0x21f5fe6: call   QWORD PTR [rax+0xf8]
    0x21f5fec: mov    rdi,r14
    0x21f5fef: mov    esi,eax
    0x21f5ff1: call   1fb4840 <GameCore::Definition::EmergencyAlliance::SetDatabaseRowId(int)@plt>
    0x21f5ff6: mov    rax,QWORD PTR [rbx]
    0x21f5ff9: mov    esi,0x1
    0x21f5ffe: mov    rdi,rbx
    0x21f6001: call   QWORD PTR [rax+0xf8]
    0x21f6007: mov    rdi,r14
    0x21f600a: mov    esi,eax
    0x21f600c: call   1f598a0 <GameCore::Definition::EmergencyAlliance::SetDuration(int)@plt>
    0x21f6011: mov    rax,QWORD PTR [rbx]
    0x21f6014: mov    esi,0x2
    0x21f6019: mov    rdi,rbx
    0x21f601c: call   QWORD PTR [rax+0xe8]
    0x21f6022: mov    rdi,r14
    0x21f6025: mov    rsi,rax
    0x21f6028: call   1e95460 <GameCore::Definition::EmergencyAlliance::SetEmergencyText(char const*)@plt>
    0x21f602d: mov    rax,QWORD PTR [rbx]
    0x21f6030: mov    esi,0x3
    0x21f6035: mov    rdi,rbx
    0x21f6038: call   QWORD PTR [rax+0xe8]
    0x21f603e: mov    rdi,r14
    0x21f6041: mov    rsi,rax
    0x21f6044: call   1f602c0 <GameCore::Definition::EmergencyAlliance::SetEmergencyType(char const*)@plt>
    0x21f6049: mov    rax,QWORD PTR [rbx]
    0x21f604c: mov    esi,0x4
    0x21f6051: mov    rdi,rbx
    0x21f6054: call   QWORD PTR [rax+0xe8]
    0x21f605a: mov    rdi,r14
    0x21f605d: mov    rsi,rax
    0x21f6060: call   1f943e0 <GameCore::Definition::EmergencyAlliance::SetGoalText(char const*)@plt>
    0x21f6065: mov    rax,QWORD PTR [rbx]
    0x21f6068: mov    esi,0x5
    0x21f606d: mov    rdi,rbx
    0x21f6070: call   QWORD PTR [rax+0xe8]
    0x21f6076: mov    rdi,r14
    0x21f6079: mov    rsi,rax
    0x21f607c: call   1f8df70 <GameCore::Definition::EmergencyAlliance::SetGoalTrigger(char const*)@plt>
    0x21f6081: mov    rax,QWORD PTR [rbx]
    0x21f6084: mov    esi,0x6
    0x21f6089: mov    rdi,rbx
    0x21f608c: call   QWORD PTR [rax+0xf0]
    0x21f6092: movzx  esi,al
    0x21f6095: mov    rdi,r14
    0x21f6098: call   1fb40a0 <GameCore::Definition::EmergencyAlliance::SetIsInformTarget(bool)@plt>
    0x21f609d: mov    rax,QWORD PTR [rbx]
    0x21f60a0: mov    esi,0x7
    0x21f60a5: mov    rdi,rbx
    0x21f60a8: call   QWORD PTR [rax+0xf0]
    0x21f60ae: movzx  esi,al
    0x21f60b1: mov    rdi,r14
    0x21f60b4: call   1f00120 <GameCore::Definition::EmergencyAlliance::SetIsKillFriendship(bool)@plt>
    0x21f60b9: mov    rax,QWORD PTR [rbx]
    0x21f60bc: mov    esi,0x8
    0x21f60c1: mov    rdi,rbx
    0x21f60c4: call   QWORD PTR [rax+0xf8]
    0x21f60ca: mov    rdi,r14
    0x21f60cd: mov    esi,eax
    0x21f60cf: call   1e71c90 <GameCore::Definition::EmergencyAlliance::SetLockoutTime(int)@plt>
    0x21f60d4: mov    rax,QWORD PTR [rbx]
    0x21f60d7: mov    esi,0x9
    0x21f60dc: mov    rdi,rbx
    0x21f60df: call   QWORD PTR [rax+0xd0]
    0x21f60e5: cmp    eax,0x5
    0x21f60e8: jne    21f60f1
    0x21f60ea: xor    esi,esi
    0x21f60ec: mov    rdi,r14
    0x21f60ef: jmp    21f6108
    0x21f60f1: mov    rax,QWORD PTR [rbx]
    0x21f60f4: mov    esi,0x9
    0x21f60f9: mov    rdi,rbx
    0x21f60fc: call   QWORD PTR [rax+0xe8]
    0x21f6102: mov    rdi,r14
    0x21f6105: mov    rsi,rax
    0x21f6108: call   1eb72b0 <GameCore::Definition::EmergencyAlliance::SetMemberRequirementSet(char const*)@plt>
    0x21f610d: mov    rax,QWORD PTR [rbx]
    0x21f6110: mov    esi,0xa
    0x21f6115: mov    rdi,rbx
    0x21f6118: call   QWORD PTR [rax+0xe8]
    0x21f611e: mov    rdi,r14
    0x21f6121: mov    rsi,rax
    0x21f6124: call   1e4ee30 <GameCore::Definition::EmergencyAlliance::SetName(char const*)@plt>
    0x21f6129: mov    rax,QWORD PTR [rbx]
    0x21f612c: mov    esi,0xb
    0x21f6131: mov    rdi,rbx
    0x21f6134: call   QWORD PTR [rax+0xf0]
    0x21f613a: movzx  esi,al
    0x21f613d: mov    rdi,r14
    0x21f6140: call   1e8f670 <GameCore::Definition::EmergencyAlliance::SetIsOpenBorders(bool)@plt>
    0x21f6145: mov    rax,QWORD PTR [rbx]
    0x21f6148: mov    esi,0xc
    0x21f614d: mov    rdi,rbx
    0x21f6150: call   QWORD PTR [rax+0xf0]
    0x21f6156: movzx  esi,al
    0x21f6159: mov    rdi,r14
    0x21f615c: call   1e731b0 <GameCore::Definition::EmergencyAlliance::SetIsRemovesWarState(bool)@plt>
    0x21f6161: mov    rax,QWORD PTR [rbx]
    0x21f6164: mov    esi,0xd
    0x21f6169: mov    rdi,rbx
    0x21f616c: call   QWORD PTR [rax+0xf0]
    0x21f6172: movzx  esi,al
    0x21f6175: mov    rdi,r14
    0x21f6178: call   1ee3550 <GameCore::Definition::EmergencyAlliance::SetIsShareVis(bool)@plt>
    0x21f617d: mov    rax,QWORD PTR [rbx]
    0x21f6180: mov    esi,0xe
    0x21f6185: mov    rdi,rbx
    0x21f6188: call   QWORD PTR [rax+0xd0]
    0x21f618e: cmp    eax,0x5
    0x21f6191: jne    21f619a
    0x21f6193: xor    esi,esi
    0x21f6195: mov    rdi,r14
    0x21f6198: jmp    21f61b1
    0x21f619a: mov    rax,QWORD PTR [rbx]
    0x21f619d: mov    esi,0xe
    0x21f61a2: mov    rdi,rbx
    0x21f61a5: call   QWORD PTR [rax+0xe8]
    0x21f61ab: mov    rdi,r14
    0x21f61ae: mov    rsi,rax
    0x21f61b1: call   1e3be60 <GameCore::Definition::EmergencyAlliance::SetTargetRequirementSet(char const*)@plt>
    0x21f61b6: mov    rax,QWORD PTR [rbx]
    0x21f61b9: mov    esi,0xf
    0x21f61be: mov    rdi,rbx
    0x21f61c1: call   QWORD PTR [rax+0xe8]
    0x21f61c7: mov    rdi,r14
    0x21f61ca: mov    rsi,rax
    0x21f61cd: call   1f0f640 <GameCore::Definition::EmergencyAlliance::SetTrigger(char const*)@plt>
    0x21f61d2: mov    rax,QWORD PTR [rbx]
    0x21f61d5: mov    esi,0x10
    0x21f61da: mov    rdi,rbx
    0x21f61dd: call   QWORD PTR [rax+0xf0]
    0x21f61e3: movzx  esi,al
    0x21f61e6: mov    rdi,r14
    0x21f61e9: call   1e118d0 <GameCore::Definition::EmergencyAlliance::SetIsWarOnTarget(bool)@plt>
    0x21f61ee: mov    rax,r14
    0x21f61f1: add    rsp,0x8
    0x21f61f5: pop    rbx
    0x21f61f6: pop    r14
    0x21f61f8: ret
    0x21f61f9: mov    rbx,rax
    0x21f61fc: mov    rdi,r14
    0x21f61ff: call   1e79f60 <operator delete(void*)@plt>
    0x21f6204: mov    rdi,rbx
    0x21f6207: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f5f70);
}

// XP2 pending 0x21f6210
const char * EmergencyAllianceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f6210: lea    rax,[rip+0xc43e41]        # 2e3a058 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4438>
    0x21f6217: ret
    */
    xp2::unimplemented(0x21f6210);
}

// XP2 pending 0x21f6220
const char * EmergencyAllianceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f6220: lea    rax,[rip+0xc43e59]        # 2e3a080 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4460>
    0x21f6227: ret
    */
    xp2::unimplemented(0x21f6220);
}

} // namespace xp2::GameCore::Definition
