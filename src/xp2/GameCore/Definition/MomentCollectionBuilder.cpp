#include "xp2/GameCore/Definition/MomentCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2202c10
GameCore::Definition::Moment * MomentCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2202c10: push   r15
    0x2202c12: push   r14
    0x2202c14: push   rbx
    0x2202c15: sub    rsp,0x10
    0x2202c19: mov    rbx,rdi
    0x2202c1c: mov    edi,0xe8
    0x2202c21: call   1e72570 <operator new(unsigned long)@plt>
    0x2202c26: mov    r14,rax
    0x2202c29: xorps  xmm0,xmm0
    0x2202c2c: movaps XMMWORD PTR [r14+0xd0],xmm0
    0x2202c34: movaps XMMWORD PTR [r14+0xc0],xmm0
    0x2202c3c: movaps XMMWORD PTR [r14+0xb0],xmm0
    0x2202c44: movaps XMMWORD PTR [r14+0xa0],xmm0
    0x2202c4c: movaps XMMWORD PTR [r14+0x90],xmm0
    0x2202c54: movaps XMMWORD PTR [r14+0x80],xmm0
    0x2202c5c: movaps XMMWORD PTR [r14+0x70],xmm0
    0x2202c61: movaps XMMWORD PTR [r14+0x60],xmm0
    0x2202c66: movaps XMMWORD PTR [r14+0x50],xmm0
    0x2202c6b: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2202c70: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2202c75: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2202c7a: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2202c7f: movaps XMMWORD PTR [r14],xmm0
    0x2202c83: mov    QWORD PTR [r14+0xe0],0x0
    0x2202c8e: mov    rdi,r14
    0x2202c91: call   1f6df80 <GameCore::Definition::Moment::Moment()@plt>
    0x2202c96: mov    rax,QWORD PTR [rbx]
    0x2202c99: xor    esi,esi
    0x2202c9b: mov    rdi,rbx
    0x2202c9e: call   QWORD PTR [rax+0xf8]
    0x2202ca4: mov    rdi,r14
    0x2202ca7: mov    esi,eax
    0x2202ca9: call   1e78eb0 <GameCore::Definition::Moment::SetDatabaseRowId(int)@plt>
    0x2202cae: mov    rax,QWORD PTR [rbx]
    0x2202cb1: mov    esi,0x1
    0x2202cb6: mov    rdi,rbx
    0x2202cb9: call   QWORD PTR [rax+0xd0]
    0x2202cbf: cmp    eax,0x5
    0x2202cc2: jne    2202ccb
    0x2202cc4: xor    esi,esi
    0x2202cc6: mov    rdi,r14
    0x2202cc9: jmp    2202ce2
    0x2202ccb: mov    rax,QWORD PTR [rbx]
    0x2202cce: mov    esi,0x1
    0x2202cd3: mov    rdi,rbx
    0x2202cd6: call   QWORD PTR [rax+0xe8]
    0x2202cdc: mov    rdi,r14
    0x2202cdf: mov    rsi,rax
    0x2202ce2: call   1e34960 <GameCore::Definition::Moment::SetBackgroundTexture(char const*)@plt>
    0x2202ce7: mov    rax,QWORD PTR [rbx]
    0x2202cea: mov    esi,0x2
    0x2202cef: mov    rdi,rbx
    0x2202cf2: call   QWORD PTR [rax+0xd0]
    0x2202cf8: cmp    eax,0x5
    0x2202cfb: jne    2202d04
    0x2202cfd: xor    esi,esi
    0x2202cff: mov    rdi,r14
    0x2202d02: jmp    2202d1b
    0x2202d04: mov    rax,QWORD PTR [rbx]
    0x2202d07: mov    esi,0x2
    0x2202d0c: mov    rdi,rbx
    0x2202d0f: call   QWORD PTR [rax+0xe8]
    0x2202d15: mov    rdi,r14
    0x2202d18: mov    rsi,rax
    0x2202d1b: call   1f72e00 <GameCore::Definition::Moment::SetCommemorationType(char const*)@plt>
    0x2202d20: mov    rax,QWORD PTR [rbx]
    0x2202d23: mov    esi,0x3
    0x2202d28: mov    rdi,rbx
    0x2202d2b: call   QWORD PTR [rax+0xe8]
    0x2202d31: mov    rdi,r14
    0x2202d34: mov    rsi,rax
    0x2202d37: call   1f5e6b0 <GameCore::Definition::Moment::SetDescription(char const*)@plt>
    0x2202d3c: mov    rax,QWORD PTR [rbx]
    0x2202d3f: mov    esi,0x4
    0x2202d44: mov    rdi,rbx
    0x2202d47: call   QWORD PTR [rax+0xd0]
    0x2202d4d: cmp    eax,0x5
    0x2202d50: jne    2202d6c
    0x2202d52: mov    QWORD PTR [rsp],0x0
    0x2202d5a: lea    r15,[rsp+0x8]
    0x2202d5f: mov    rsi,rsp
    0x2202d62: mov    rdi,r15
    0x2202d65: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2202d6a: jmp    2202d90
    0x2202d6c: mov    rax,QWORD PTR [rbx]
    0x2202d6f: mov    esi,0x4
    0x2202d74: mov    rdi,rbx
    0x2202d77: call   QWORD PTR [rax+0xf8]
    0x2202d7d: mov    DWORD PTR [rsp],eax
    0x2202d80: lea    r15,[rsp+0x8]
    0x2202d85: mov    rsi,rsp
    0x2202d88: mov    rdi,r15
    0x2202d8b: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x2202d90: mov    rdi,r14
    0x2202d93: mov    rsi,r15
    0x2202d96: call   1f4bd60 <GameCore::Definition::Moment::SetEraScore(GameCore::Optional<int> const&)@plt>
    0x2202d9b: mov    rax,QWORD PTR [rbx]
    0x2202d9e: mov    esi,0x5
    0x2202da3: mov    rdi,rbx
    0x2202da6: call   QWORD PTR [rax+0xd0]
    0x2202dac: cmp    eax,0x5
    0x2202daf: jne    2202db8
    0x2202db1: xor    esi,esi
    0x2202db3: mov    rdi,r14
    0x2202db6: jmp    2202dcf
    0x2202db8: mov    rax,QWORD PTR [rbx]
    0x2202dbb: mov    esi,0x5
    0x2202dc0: mov    rdi,rbx
    0x2202dc3: call   QWORD PTR [rax+0xe8]
    0x2202dc9: mov    rdi,r14
    0x2202dcc: mov    rsi,rax
    0x2202dcf: call   1f26830 <GameCore::Definition::Moment::SetIconTexture(char const*)@plt>
    0x2202dd4: mov    rax,QWORD PTR [rbx]
    0x2202dd7: mov    esi,0x6
    0x2202ddc: mov    rdi,rbx
    0x2202ddf: call   QWORD PTR [rax+0xd0]
    0x2202de5: cmp    eax,0x5
    0x2202de8: jne    2202df1
    0x2202dea: xor    esi,esi
    0x2202dec: mov    rdi,r14
    0x2202def: jmp    2202e08
    0x2202df1: mov    rax,QWORD PTR [rbx]
    0x2202df4: mov    esi,0x6
    0x2202df9: mov    rdi,rbx
    0x2202dfc: call   QWORD PTR [rax+0xe8]
    0x2202e02: mov    rdi,r14
    0x2202e05: mov    rsi,rax
    0x2202e08: call   1e90c80 <GameCore::Definition::Moment::SetInstanceDescription(char const*)@plt>
    0x2202e0d: mov    rax,QWORD PTR [rbx]
    0x2202e10: mov    esi,0x7
    0x2202e15: mov    rdi,rbx
    0x2202e18: call   QWORD PTR [rax+0xf8]
    0x2202e1e: mov    rdi,r14
    0x2202e21: mov    esi,eax
    0x2202e23: call   1fb32a0 <GameCore::Definition::Moment::SetInterestLevel(int)@plt>
    0x2202e28: mov    rax,QWORD PTR [rbx]
    0x2202e2b: mov    esi,0x8
    0x2202e30: mov    rdi,rbx
    0x2202e33: call   QWORD PTR [rax+0xd0]
    0x2202e39: cmp    eax,0x5
    0x2202e3c: jne    2202e45
    0x2202e3e: xor    esi,esi
    0x2202e40: mov    rdi,r14
    0x2202e43: jmp    2202e5c
    0x2202e45: mov    rax,QWORD PTR [rbx]
    0x2202e48: mov    esi,0x8
    0x2202e4d: mov    rdi,rbx
    0x2202e50: call   QWORD PTR [rax+0xe8]
    0x2202e56: mov    rdi,r14
    0x2202e59: mov    rsi,rax
    0x2202e5c: call   1e0cda0 <GameCore::Definition::Moment::SetMaximumGameEra(char const*)@plt>
    0x2202e61: mov    rax,QWORD PTR [rbx]
    0x2202e64: mov    esi,0x9
    0x2202e69: mov    rdi,rbx
    0x2202e6c: call   QWORD PTR [rax+0xd0]
    0x2202e72: cmp    eax,0x5
    0x2202e75: jne    2202e7e
    0x2202e77: xor    esi,esi
    0x2202e79: mov    rdi,r14
    0x2202e7c: jmp    2202e95
    0x2202e7e: mov    rax,QWORD PTR [rbx]
    0x2202e81: mov    esi,0x9
    0x2202e86: mov    rdi,rbx
    0x2202e89: call   QWORD PTR [rax+0xe8]
    0x2202e8f: mov    rdi,r14
    0x2202e92: mov    rsi,rax
    0x2202e95: call   1f86ff0 <GameCore::Definition::Moment::SetMinimumGameEra(char const*)@plt>
    0x2202e9a: mov    rax,QWORD PTR [rbx]
    0x2202e9d: mov    esi,0xa
    0x2202ea2: mov    rdi,rbx
    0x2202ea5: call   QWORD PTR [rax+0xd0]
    0x2202eab: cmp    eax,0x5
    0x2202eae: jne    2202eb7
    0x2202eb0: xor    esi,esi
    0x2202eb2: mov    rdi,r14
    0x2202eb5: jmp    2202ece
    0x2202eb7: mov    rax,QWORD PTR [rbx]
    0x2202eba: mov    esi,0xa
    0x2202ebf: mov    rdi,rbx
    0x2202ec2: call   QWORD PTR [rax+0xe8]
    0x2202ec8: mov    rdi,r14
    0x2202ecb: mov    rsi,rax
    0x2202ece: call   1faee00 <GameCore::Definition::Moment::SetMomentIllustrationType(char const*)@plt>
    0x2202ed3: mov    rax,QWORD PTR [rbx]
    0x2202ed6: mov    esi,0xb
    0x2202edb: mov    rdi,rbx
    0x2202ede: call   QWORD PTR [rax+0xe8]
    0x2202ee4: mov    rdi,r14
    0x2202ee7: mov    rsi,rax
    0x2202eea: call   1ecd5d0 <GameCore::Definition::Moment::SetMomentType(char const*)@plt>
    0x2202eef: mov    rax,QWORD PTR [rbx]
    0x2202ef2: mov    esi,0xc
    0x2202ef7: mov    rdi,rbx
    0x2202efa: call   QWORD PTR [rax+0xe8]
    0x2202f00: mov    rdi,r14
    0x2202f03: mov    rsi,rax
    0x2202f06: call   1f533c0 <GameCore::Definition::Moment::SetName(char const*)@plt>
    0x2202f0b: mov    rax,QWORD PTR [rbx]
    0x2202f0e: mov    esi,0xd
    0x2202f13: mov    rdi,rbx
    0x2202f16: call   QWORD PTR [rax+0xd0]
    0x2202f1c: cmp    eax,0x5
    0x2202f1f: jne    2202f28
    0x2202f21: xor    esi,esi
    0x2202f23: mov    rdi,r14
    0x2202f26: jmp    2202f3f
    0x2202f28: mov    rax,QWORD PTR [rbx]
    0x2202f2b: mov    esi,0xd
    0x2202f30: mov    rdi,rbx
    0x2202f33: call   QWORD PTR [rax+0xe8]
    0x2202f39: mov    rdi,r14
    0x2202f3c: mov    rsi,rax
    0x2202f3f: call   1e2cd60 <GameCore::Definition::Moment::SetObsoleteEra(char const*)@plt>
    0x2202f44: mov    rax,QWORD PTR [rbx]
    0x2202f47: mov    esi,0xe
    0x2202f4c: mov    rdi,rbx
    0x2202f4f: call   QWORD PTR [rax+0xd0]
    0x2202f55: cmp    eax,0x5
    0x2202f58: jne    2202f74
    0x2202f5a: mov    QWORD PTR [rsp],0x0
    0x2202f62: lea    rbx,[rsp+0x8]
    0x2202f67: mov    rsi,rsp
    0x2202f6a: mov    rdi,rbx
    0x2202f6d: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2202f72: jmp    2202f98
    0x2202f74: mov    rax,QWORD PTR [rbx]
    0x2202f77: mov    esi,0xe
    0x2202f7c: mov    rdi,rbx
    0x2202f7f: call   QWORD PTR [rax+0xf8]
    0x2202f85: mov    DWORD PTR [rsp],eax
    0x2202f88: lea    rbx,[rsp+0x8]
    0x2202f8d: mov    rsi,rsp
    0x2202f90: mov    rdi,rbx
    0x2202f93: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x2202f98: mov    rdi,r14
    0x2202f9b: mov    rsi,rbx
    0x2202f9e: call   1fa8f80 <GameCore::Definition::Moment::SetRepeatTurnCooldown(GameCore::Optional<int> const&)@plt>
    0x2202fa3: mov    rax,r14
    0x2202fa6: add    rsp,0x10
    0x2202faa: pop    rbx
    0x2202fab: pop    r14
    0x2202fad: pop    r15
    0x2202faf: ret
    0x2202fb0: mov    rbx,rax
    0x2202fb3: mov    rdi,r14
    0x2202fb6: call   1e79f60 <operator delete(void*)@plt>
    0x2202fbb: mov    rdi,rbx
    0x2202fbe: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2202c10);
}

// XP2 pending 0x2202fd0
const char * MomentCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2202fd0: lea    rax,[rip+0xc3b0d7]        # 2e3e0ae <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x848e>
    0x2202fd7: ret
    */
    xp2::unimplemented(0x2202fd0);
}

// XP2 pending 0x2202fe0
const char * MomentCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2202fe0: lea    rax,[rip+0xc3b0e4]        # 2e3e0cb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x84ab>
    0x2202fe7: ret
    */
    xp2::unimplemented(0x2202fe0);
}

} // namespace xp2::GameCore::Definition
