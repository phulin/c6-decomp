#include "xp2/GameCore/Definition/RandomEvent_DamageCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2208d20
GameCore::Definition::RandomEvent_Damage * RandomEvent_DamageCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2208d20: push   r15
    0x2208d22: push   r14
    0x2208d24: push   rbx
    0x2208d25: sub    rsp,0x10
    0x2208d29: mov    rbx,rdi
    0x2208d2c: mov    edi,0x68
    0x2208d31: call   1e72570 <operator new(unsigned long)@plt>
    0x2208d36: mov    r14,rax
    0x2208d39: xorps  xmm0,xmm0
    0x2208d3c: movaps XMMWORD PTR [r14+0x50],xmm0
    0x2208d41: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2208d46: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2208d4b: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2208d50: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2208d55: movaps XMMWORD PTR [r14],xmm0
    0x2208d59: mov    QWORD PTR [r14+0x60],0x0
    0x2208d61: mov    rdi,r14
    0x2208d64: call   1e16d50 <GameCore::Definition::RandomEvent_Damage::RandomEvent_Damage()@plt>
    0x2208d69: mov    rax,QWORD PTR [rbx]
    0x2208d6c: xor    esi,esi
    0x2208d6e: mov    rdi,rbx
    0x2208d71: call   QWORD PTR [rax+0xf8]
    0x2208d77: mov    rdi,r14
    0x2208d7a: mov    esi,eax
    0x2208d7c: call   1e568b0 <GameCore::Definition::RandomEvent_Damage::SetDatabaseRowId(int)@plt>
    0x2208d81: mov    rax,QWORD PTR [rbx]
    0x2208d84: mov    esi,0x1
    0x2208d89: mov    rdi,rbx
    0x2208d8c: call   QWORD PTR [rax+0xd0]
    0x2208d92: cmp    eax,0x5
    0x2208d95: jne    2208db1
    0x2208d97: mov    QWORD PTR [rsp],0x0
    0x2208d9f: lea    r15,[rsp+0x8]
    0x2208da4: mov    rsi,rsp
    0x2208da7: mov    rdi,r15
    0x2208daa: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2208daf: jmp    2208dd5
    0x2208db1: mov    rax,QWORD PTR [rbx]
    0x2208db4: mov    esi,0x1
    0x2208db9: mov    rdi,rbx
    0x2208dbc: call   QWORD PTR [rax+0xf8]
    0x2208dc2: mov    DWORD PTR [rsp],eax
    0x2208dc5: lea    r15,[rsp+0x8]
    0x2208dca: mov    rsi,rsp
    0x2208dcd: mov    rdi,r15
    0x2208dd0: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x2208dd5: mov    rdi,r14
    0x2208dd8: mov    rsi,r15
    0x2208ddb: call   1fa1c50 <GameCore::Definition::RandomEvent_Damage::SetCoastalLowlandPercentage(GameCore::Optional<int> const&)@plt>
    0x2208de0: mov    rax,QWORD PTR [rbx]
    0x2208de3: mov    esi,0x2
    0x2208de8: mov    rdi,rbx
    0x2208deb: call   QWORD PTR [rax+0xe8]
    0x2208df1: mov    rdi,r14
    0x2208df4: mov    rsi,rax
    0x2208df7: call   1fad760 <GameCore::Definition::RandomEvent_Damage::SetDamageType(char const*)@plt>
    0x2208dfc: mov    rax,QWORD PTR [rbx]
    0x2208dff: mov    esi,0x3
    0x2208e04: mov    rdi,rbx
    0x2208e07: call   QWORD PTR [rax+0xf8]
    0x2208e0d: mov    rdi,r14
    0x2208e10: mov    esi,eax
    0x2208e12: call   1e42310 <GameCore::Definition::RandomEvent_Damage::SetExtraRangePercentage(int)@plt>
    0x2208e17: mov    rax,QWORD PTR [rbx]
    0x2208e1a: mov    esi,0x4
    0x2208e1f: mov    rdi,rbx
    0x2208e22: call   QWORD PTR [rax+0xf8]
    0x2208e28: mov    rdi,r14
    0x2208e2b: mov    esi,eax
    0x2208e2d: call   1f83e90 <GameCore::Definition::RandomEvent_Damage::SetFalloutDuration(int)@plt>
    0x2208e32: mov    rax,QWORD PTR [rbx]
    0x2208e35: mov    esi,0x5
    0x2208e3a: mov    rdi,rbx
    0x2208e3d: call   QWORD PTR [rax+0xf8]
    0x2208e43: mov    rdi,r14
    0x2208e46: mov    esi,eax
    0x2208e48: call   1f72e40 <GameCore::Definition::RandomEvent_Damage::SetMaxHP(int)@plt>
    0x2208e4d: mov    rax,QWORD PTR [rbx]
    0x2208e50: mov    esi,0x6
    0x2208e55: mov    rdi,rbx
    0x2208e58: call   QWORD PTR [rax+0xd0]
    0x2208e5e: cmp    eax,0x5
    0x2208e61: jne    2208e7d
    0x2208e63: mov    QWORD PTR [rsp],0x0
    0x2208e6b: lea    r15,[rsp+0x8]
    0x2208e70: mov    rsi,rsp
    0x2208e73: mov    rdi,r15
    0x2208e76: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2208e7b: jmp    2208ea1
    0x2208e7d: mov    rax,QWORD PTR [rbx]
    0x2208e80: mov    esi,0x6
    0x2208e85: mov    rdi,rbx
    0x2208e88: call   QWORD PTR [rax+0xf8]
    0x2208e8e: mov    DWORD PTR [rsp],eax
    0x2208e91: lea    r15,[rsp+0x8]
    0x2208e96: mov    rsi,rsp
    0x2208e99: mov    rdi,r15
    0x2208e9c: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x2208ea1: mov    rdi,r14
    0x2208ea4: mov    rsi,r15
    0x2208ea7: call   1eef870 <GameCore::Definition::RandomEvent_Damage::SetMaxTurn(GameCore::Optional<int> const&)@plt>
    0x2208eac: mov    rax,QWORD PTR [rbx]
    0x2208eaf: mov    esi,0x7
    0x2208eb4: mov    rdi,rbx
    0x2208eb7: call   QWORD PTR [rax+0xf8]
    0x2208ebd: mov    rdi,r14
    0x2208ec0: mov    esi,eax
    0x2208ec2: call   1eb4380 <GameCore::Definition::RandomEvent_Damage::SetMinHP(int)@plt>
    0x2208ec7: mov    rax,QWORD PTR [rbx]
    0x2208eca: mov    esi,0x8
    0x2208ecf: mov    rdi,rbx
    0x2208ed2: call   QWORD PTR [rax+0xd0]
    0x2208ed8: cmp    eax,0x5
    0x2208edb: jne    2208ef7
    0x2208edd: mov    QWORD PTR [rsp],0x0
    0x2208ee5: lea    r15,[rsp+0x8]
    0x2208eea: mov    rsi,rsp
    0x2208eed: mov    rdi,r15
    0x2208ef0: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2208ef5: jmp    2208f1b
    0x2208ef7: mov    rax,QWORD PTR [rbx]
    0x2208efa: mov    esi,0x8
    0x2208eff: mov    rdi,rbx
    0x2208f02: call   QWORD PTR [rax+0xf8]
    0x2208f08: mov    DWORD PTR [rsp],eax
    0x2208f0b: lea    r15,[rsp+0x8]
    0x2208f10: mov    rsi,rsp
    0x2208f13: mov    rdi,r15
    0x2208f16: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x2208f1b: mov    rdi,r14
    0x2208f1e: mov    rsi,r15
    0x2208f21: call   1eef860 <GameCore::Definition::RandomEvent_Damage::SetMinTurn(GameCore::Optional<int> const&)@plt>
    0x2208f26: mov    rax,QWORD PTR [rbx]
    0x2208f29: mov    esi,0x9
    0x2208f2e: mov    rdi,rbx
    0x2208f31: call   QWORD PTR [rax+0xf8]
    0x2208f37: mov    rdi,r14
    0x2208f3a: mov    esi,eax
    0x2208f3c: call   1ed1370 <GameCore::Definition::RandomEvent_Damage::SetPercentage(int)@plt>
    0x2208f41: mov    rax,QWORD PTR [rbx]
    0x2208f44: mov    esi,0xa
    0x2208f49: mov    rdi,rbx
    0x2208f4c: call   QWORD PTR [rax+0xe8]
    0x2208f52: mov    rdi,r14
    0x2208f55: mov    rsi,rax
    0x2208f58: call   1f7f8e0 <GameCore::Definition::RandomEvent_Damage::SetRandomEventType(char const*)@plt>
    0x2208f5d: mov    rax,r14
    0x2208f60: add    rsp,0x10
    0x2208f64: pop    rbx
    0x2208f65: pop    r14
    0x2208f67: pop    r15
    0x2208f69: ret
    0x2208f6a: mov    rbx,rax
    0x2208f6d: mov    rdi,r14
    0x2208f70: call   1e79f60 <operator delete(void*)@plt>
    0x2208f75: mov    rdi,rbx
    0x2208f78: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2208d20);
}

// XP2 pending 0x2208f80
const char * RandomEvent_DamageCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2208f80: lea    rax,[rip+0xc36ed5]        # 2e3fe5c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa23c>
    0x2208f87: ret
    */
    xp2::unimplemented(0x2208f80);
}

// XP2 pending 0x2208f90
const char * RandomEvent_DamageCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2208f90: lea    rax,[rip+0xc36eee]        # 2e3fe85 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa265>
    0x2208f97: ret
    */
    xp2::unimplemented(0x2208f90);
}

} // namespace xp2::GameCore::Definition
