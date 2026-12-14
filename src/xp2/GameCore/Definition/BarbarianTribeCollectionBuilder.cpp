#include "xp2/GameCore/Definition/BarbarianTribeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e9c10
GameCore::Definition::BarbarianTribe * BarbarianTribeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e9c10: push   r14
    0x21e9c12: push   rbx
    0x21e9c13: push   rax
    0x21e9c14: mov    rbx,rdi
    0x21e9c17: mov    edi,0xe8
    0x21e9c1c: call   1e72570 <operator new(unsigned long)@plt>
    0x21e9c21: mov    r14,rax
    0x21e9c24: xorps  xmm0,xmm0
    0x21e9c27: movaps XMMWORD PTR [r14+0xd0],xmm0
    0x21e9c2f: movaps XMMWORD PTR [r14+0xc0],xmm0
    0x21e9c37: movaps XMMWORD PTR [r14+0xb0],xmm0
    0x21e9c3f: movaps XMMWORD PTR [r14+0xa0],xmm0
    0x21e9c47: movaps XMMWORD PTR [r14+0x90],xmm0
    0x21e9c4f: movaps XMMWORD PTR [r14+0x80],xmm0
    0x21e9c57: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21e9c5c: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21e9c61: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21e9c66: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21e9c6b: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21e9c70: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21e9c75: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21e9c7a: movaps XMMWORD PTR [r14],xmm0
    0x21e9c7e: mov    QWORD PTR [r14+0xe0],0x0
    0x21e9c89: mov    rdi,r14
    0x21e9c8c: call   1e88040 <GameCore::Definition::BarbarianTribe::BarbarianTribe()@plt>
    0x21e9c91: mov    rax,QWORD PTR [rbx]
    0x21e9c94: xor    esi,esi
    0x21e9c96: mov    rdi,rbx
    0x21e9c99: call   QWORD PTR [rax+0xf8]
    0x21e9c9f: mov    rdi,r14
    0x21e9ca2: mov    esi,eax
    0x21e9ca4: call   1f6cf20 <GameCore::Definition::BarbarianTribe::SetDatabaseRowId(int)@plt>
    0x21e9ca9: mov    rax,QWORD PTR [rbx]
    0x21e9cac: mov    esi,0x1
    0x21e9cb1: mov    rdi,rbx
    0x21e9cb4: call   QWORD PTR [rax+0xf8]
    0x21e9cba: mov    rdi,r14
    0x21e9cbd: mov    esi,eax
    0x21e9cbf: call   1e4e1c0 <GameCore::Definition::BarbarianTribe::SetCityAttackBoldness(int)@plt>
    0x21e9cc4: mov    rax,QWORD PTR [rbx]
    0x21e9cc7: mov    esi,0x2
    0x21e9ccc: mov    rdi,rbx
    0x21e9ccf: call   QWORD PTR [rax+0xe8]
    0x21e9cd5: mov    rdi,r14
    0x21e9cd8: mov    rsi,rax
    0x21e9cdb: call   1f55600 <GameCore::Definition::BarbarianTribe::SetCityAttackOperation(char const*)@plt>
    0x21e9ce0: mov    rax,QWORD PTR [rbx]
    0x21e9ce3: mov    esi,0x3
    0x21e9ce8: mov    rdi,rbx
    0x21e9ceb: call   QWORD PTR [rax+0xe8]
    0x21e9cf1: mov    rdi,r14
    0x21e9cf4: mov    rsi,rax
    0x21e9cf7: call   1ecf790 <GameCore::Definition::BarbarianTribe::SetDefenderTag(char const*)@plt>
    0x21e9cfc: mov    rax,QWORD PTR [rbx]
    0x21e9cff: mov    esi,0x4
    0x21e9d04: mov    rdi,rbx
    0x21e9d07: call   QWORD PTR [rax+0xf0]
    0x21e9d0d: movzx  esi,al
    0x21e9d10: mov    rdi,r14
    0x21e9d13: call   1e6cb60 <GameCore::Definition::BarbarianTribe::SetIsIsCoastal(bool)@plt>
    0x21e9d18: mov    rax,QWORD PTR [rbx]
    0x21e9d1b: mov    esi,0x5
    0x21e9d20: mov    rdi,rbx
    0x21e9d23: call   QWORD PTR [rax+0xe8]
    0x21e9d29: mov    rdi,r14
    0x21e9d2c: mov    rsi,rax
    0x21e9d2f: call   1dff210 <GameCore::Definition::BarbarianTribe::SetMeleeTag(char const*)@plt>
    0x21e9d34: mov    rax,QWORD PTR [rbx]
    0x21e9d37: mov    esi,0x6
    0x21e9d3c: mov    rdi,rbx
    0x21e9d3f: call   QWORD PTR [rax+0xd0]
    0x21e9d45: cmp    eax,0x5
    0x21e9d48: jne    21e9d51
    0x21e9d4a: xor    esi,esi
    0x21e9d4c: mov    rdi,r14
    0x21e9d4f: jmp    21e9d68
    0x21e9d51: mov    rax,QWORD PTR [rbx]
    0x21e9d54: mov    esi,0x6
    0x21e9d59: mov    rdi,rbx
    0x21e9d5c: call   QWORD PTR [rax+0xe8]
    0x21e9d62: mov    rdi,r14
    0x21e9d65: mov    rsi,rax
    0x21e9d68: call   1f89d60 <GameCore::Definition::BarbarianTribe::SetName(char const*)@plt>
    0x21e9d6d: mov    rax,QWORD PTR [rbx]
    0x21e9d70: mov    esi,0x7
    0x21e9d75: mov    rdi,rbx
    0x21e9d78: call   QWORD PTR [rax+0xf8]
    0x21e9d7e: mov    rdi,r14
    0x21e9d81: mov    esi,eax
    0x21e9d83: call   1e29c20 <GameCore::Definition::BarbarianTribe::SetPercentRangedUnits(int)@plt>
    0x21e9d88: mov    rax,QWORD PTR [rbx]
    0x21e9d8b: mov    esi,0x8
    0x21e9d90: mov    rdi,rbx
    0x21e9d93: call   QWORD PTR [rax+0xe8]
    0x21e9d99: mov    rdi,r14
    0x21e9d9c: mov    rsi,rax
    0x21e9d9f: call   1f61d90 <GameCore::Definition::BarbarianTribe::SetRaidingBehaviorTree(char const*)@plt>
    0x21e9da4: mov    rax,QWORD PTR [rbx]
    0x21e9da7: mov    esi,0x9
    0x21e9dac: mov    rdi,rbx
    0x21e9daf: call   QWORD PTR [rax+0xf8]
    0x21e9db5: mov    rdi,r14
    0x21e9db8: mov    esi,eax
    0x21e9dba: call   1e2f940 <GameCore::Definition::BarbarianTribe::SetRaidingBoldness(int)@plt>
    0x21e9dbf: mov    rax,QWORD PTR [rbx]
    0x21e9dc2: mov    esi,0xa
    0x21e9dc7: mov    rdi,rbx
    0x21e9dca: call   QWORD PTR [rax+0xe8]
    0x21e9dd0: mov    rdi,r14
    0x21e9dd3: mov    rsi,rax
    0x21e9dd6: call   1eb9c90 <GameCore::Definition::BarbarianTribe::SetRangedTag(char const*)@plt>
    0x21e9ddb: mov    rax,QWORD PTR [rbx]
    0x21e9dde: mov    esi,0xb
    0x21e9de3: mov    rdi,rbx
    0x21e9de6: call   QWORD PTR [rax+0xd0]
    0x21e9dec: cmp    eax,0x5
    0x21e9def: jne    21e9df8
    0x21e9df1: xor    esi,esi
    0x21e9df3: mov    rdi,r14
    0x21e9df6: jmp    21e9e0f
    0x21e9df8: mov    rax,QWORD PTR [rbx]
    0x21e9dfb: mov    esi,0xb
    0x21e9e00: mov    rdi,rbx
    0x21e9e03: call   QWORD PTR [rax+0xe8]
    0x21e9e09: mov    rdi,r14
    0x21e9e0c: mov    rsi,rax
    0x21e9e0f: call   1f57420 <GameCore::Definition::BarbarianTribe::SetRequiredResource(char const*)@plt>
    0x21e9e14: mov    rax,QWORD PTR [rbx]
    0x21e9e17: mov    esi,0xc
    0x21e9e1c: mov    rdi,rbx
    0x21e9e1f: call   QWORD PTR [rax+0xf8]
    0x21e9e25: mov    rdi,r14
    0x21e9e28: mov    esi,eax
    0x21e9e2a: call   1efc780 <GameCore::Definition::BarbarianTribe::SetResourceRange(int)@plt>
    0x21e9e2f: mov    rax,QWORD PTR [rbx]
    0x21e9e32: mov    esi,0xd
    0x21e9e37: mov    rdi,rbx
    0x21e9e3a: call   QWORD PTR [rax+0xe8]
    0x21e9e40: mov    rdi,r14
    0x21e9e43: mov    rsi,rax
    0x21e9e46: call   1f3c1f0 <GameCore::Definition::BarbarianTribe::SetScoutingBehaviorTree(char const*)@plt>
    0x21e9e4b: mov    rax,QWORD PTR [rbx]
    0x21e9e4e: mov    esi,0xe
    0x21e9e53: mov    rdi,rbx
    0x21e9e56: call   QWORD PTR [rax+0xe8]
    0x21e9e5c: mov    rdi,r14
    0x21e9e5f: mov    rsi,rax
    0x21e9e62: call   1f46960 <GameCore::Definition::BarbarianTribe::SetScoutTag(char const*)@plt>
    0x21e9e67: mov    rax,QWORD PTR [rbx]
    0x21e9e6a: mov    esi,0xf
    0x21e9e6f: mov    rdi,rbx
    0x21e9e72: call   QWORD PTR [rax+0xe8]
    0x21e9e78: mov    rdi,r14
    0x21e9e7b: mov    rsi,rax
    0x21e9e7e: call   1f9f8e0 <GameCore::Definition::BarbarianTribe::SetSiegeTag(char const*)@plt>
    0x21e9e83: mov    rax,QWORD PTR [rbx]
    0x21e9e86: mov    esi,0x10
    0x21e9e8b: mov    rdi,rbx
    0x21e9e8e: call   QWORD PTR [rax+0xd0]
    0x21e9e94: cmp    eax,0x5
    0x21e9e97: jne    21e9ea0
    0x21e9e99: xor    esi,esi
    0x21e9e9b: mov    rdi,r14
    0x21e9e9e: jmp    21e9eb7
    0x21e9ea0: mov    rax,QWORD PTR [rbx]
    0x21e9ea3: mov    esi,0x10
    0x21e9ea8: mov    rdi,rbx
    0x21e9eab: call   QWORD PTR [rax+0xe8]
    0x21e9eb1: mov    rdi,r14
    0x21e9eb4: mov    rsi,rax
    0x21e9eb7: call   1f773d0 <GameCore::Definition::BarbarianTribe::SetSupportTag(char const*)@plt>
    0x21e9ebc: mov    rax,QWORD PTR [rbx]
    0x21e9ebf: mov    esi,0x11
    0x21e9ec4: mov    rdi,rbx
    0x21e9ec7: call   QWORD PTR [rax+0xe8]
    0x21e9ecd: mov    rdi,r14
    0x21e9ed0: mov    rsi,rax
    0x21e9ed3: call   1e98880 <GameCore::Definition::BarbarianTribe::SetTribeType(char const*)@plt>
    0x21e9ed8: mov    rax,QWORD PTR [rbx]
    0x21e9edb: mov    esi,0x12
    0x21e9ee0: mov    rdi,rbx
    0x21e9ee3: call   QWORD PTR [rax+0xf8]
    0x21e9ee9: mov    rdi,r14
    0x21e9eec: mov    esi,eax
    0x21e9eee: call   1f72cb0 <GameCore::Definition::BarbarianTribe::SetTurnsToWarriorSpawn(int)@plt>
    0x21e9ef3: mov    rax,r14
    0x21e9ef6: add    rsp,0x8
    0x21e9efa: pop    rbx
    0x21e9efb: pop    r14
    0x21e9efd: ret
    0x21e9efe: mov    rbx,rax
    0x21e9f01: mov    rdi,r14
    0x21e9f04: call   1e79f60 <operator delete(void*)@plt>
    0x21e9f09: mov    rdi,rbx
    0x21e9f0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e9c10);
}

// XP2 pending 0x21e9f20
const char * BarbarianTribeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e9f20: lea    rax,[rip+0xc4c761]        # 2e36688 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa68>
    0x21e9f27: ret
    */
    xp2::unimplemented(0x21e9f20);
}

// XP2 pending 0x21e9f30
const char * BarbarianTribeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e9f30: lea    rax,[rip+0xc4c776]        # 2e366ad <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa8d>
    0x21e9f37: ret
    */
    xp2::unimplemented(0x21e9f30);
}

} // namespace xp2::GameCore::Definition
