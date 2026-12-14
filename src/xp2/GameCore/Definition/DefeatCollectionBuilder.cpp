#include "xp2/GameCore/Definition/DefeatCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f1d70
GameCore::Definition::Defeat * DefeatCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f1d70: push   r15
    0x21f1d72: push   r14
    0x21f1d74: push   rbx
    0x21f1d75: sub    rsp,0x20
    0x21f1d79: mov    rbx,rdi
    0x21f1d7c: mov    edi,0x48
    0x21f1d81: call   1e72570 <operator new(unsigned long)@plt>
    0x21f1d86: mov    r14,rax
    0x21f1d89: xorps  xmm0,xmm0
    0x21f1d8c: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f1d91: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f1d96: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f1d9b: movaps XMMWORD PTR [r14],xmm0
    0x21f1d9f: mov    QWORD PTR [r14+0x40],0x0
    0x21f1da7: mov    rdi,r14
    0x21f1daa: call   1f2fee0 <GameCore::Definition::Defeat::Defeat()@plt>
    0x21f1daf: mov    rax,QWORD PTR [rbx]
    0x21f1db2: xor    esi,esi
    0x21f1db4: mov    rdi,rbx
    0x21f1db7: call   QWORD PTR [rax+0xf8]
    0x21f1dbd: mov    rdi,r14
    0x21f1dc0: mov    esi,eax
    0x21f1dc2: call   1fb7880 <GameCore::Definition::Defeat::SetDatabaseRowId(int)@plt>
    0x21f1dc7: mov    rax,QWORD PTR [rbx]
    0x21f1dca: mov    esi,0x1
    0x21f1dcf: mov    rdi,rbx
    0x21f1dd2: call   QWORD PTR [rax+0xe8]
    0x21f1dd8: mov    rdi,r14
    0x21f1ddb: mov    rsi,rax
    0x21f1dde: call   1e8c490 <GameCore::Definition::Defeat::SetBlurb(char const*)@plt>
    0x21f1de3: mov    rax,QWORD PTR [rbx]
    0x21f1de6: mov    esi,0x2
    0x21f1deb: mov    rdi,rbx
    0x21f1dee: call   QWORD PTR [rax+0xe8]
    0x21f1df4: mov    rdi,r14
    0x21f1df7: mov    rsi,rax
    0x21f1dfa: call   1f07b40 <GameCore::Definition::Defeat::SetDefeatType(char const*)@plt>
    0x21f1dff: mov    rax,QWORD PTR [rbx]
    0x21f1e02: mov    esi,0x3
    0x21f1e07: mov    rdi,rbx
    0x21f1e0a: call   QWORD PTR [rax+0xf0]
    0x21f1e10: movzx  esi,al
    0x21f1e13: mov    rdi,r14
    0x21f1e16: call   1ed2b80 <GameCore::Definition::Defeat::SetIsEnabledByDefault(bool)@plt>
    0x21f1e1b: mov    rax,QWORD PTR [rbx]
    0x21f1e1e: mov    esi,0x4
    0x21f1e23: mov    rdi,rbx
    0x21f1e26: call   QWORD PTR [rax+0xf0]
    0x21f1e2c: movzx  esi,al
    0x21f1e2f: mov    rdi,r14
    0x21f1e32: call   1e1a450 <GameCore::Definition::Defeat::SetIsGlobal(bool)@plt>
    0x21f1e37: mov    rax,QWORD PTR [rbx]
    0x21f1e3a: mov    esi,0x5
    0x21f1e3f: mov    rdi,rbx
    0x21f1e42: call   QWORD PTR [rax+0xe8]
    0x21f1e48: mov    rdi,r14
    0x21f1e4b: mov    rsi,rax
    0x21f1e4e: call   1e36e20 <GameCore::Definition::Defeat::SetName(char const*)@plt>
    0x21f1e53: mov    rax,QWORD PTR [rbx]
    0x21f1e56: mov    esi,0x6
    0x21f1e5b: mov    rdi,rbx
    0x21f1e5e: call   QWORD PTR [rax+0xd0]
    0x21f1e64: cmp    eax,0x5
    0x21f1e67: jne    21f1e86
    0x21f1e69: mov    QWORD PTR [rsp+0x18],0x0
    0x21f1e72: lea    r15,[rsp+0x10]
    0x21f1e77: lea    rsi,[rsp+0x18]
    0x21f1e7c: mov    rdi,r15
    0x21f1e7f: call   1e68e40 <GameCore::Optional<bool>::Optional(decltype(nullptr) const&)@plt>
    0x21f1e84: jmp    21f1ead
    0x21f1e86: mov    rax,QWORD PTR [rbx]
    0x21f1e89: mov    esi,0x6
    0x21f1e8e: mov    rdi,rbx
    0x21f1e91: call   QWORD PTR [rax+0xf0]
    0x21f1e97: mov    BYTE PTR [rsp+0x7],al
    0x21f1e9b: lea    r15,[rsp+0x8]
    0x21f1ea0: lea    rsi,[rsp+0x7]
    0x21f1ea5: mov    rdi,r15
    0x21f1ea8: call   1ec1840 <GameCore::Optional<bool>::Optional(bool const&)@plt>
    0x21f1ead: mov    rdi,r14
    0x21f1eb0: mov    rsi,r15
    0x21f1eb3: call   1f43840 <GameCore::Definition::Defeat::SetIsOneMoreTurn(GameCore::Optional<bool> const&)@plt>
    0x21f1eb8: mov    rax,QWORD PTR [rbx]
    0x21f1ebb: mov    esi,0x7
    0x21f1ec0: mov    rdi,rbx
    0x21f1ec3: call   QWORD PTR [rax+0xe8]
    0x21f1ec9: mov    rdi,r14
    0x21f1ecc: mov    rsi,rax
    0x21f1ecf: call   1e4fc20 <GameCore::Definition::Defeat::SetRequirementSetId(char const*)@plt>
    0x21f1ed4: mov    rax,r14
    0x21f1ed7: add    rsp,0x20
    0x21f1edb: pop    rbx
    0x21f1edc: pop    r14
    0x21f1ede: pop    r15
    0x21f1ee0: ret
    0x21f1ee1: mov    rbx,rax
    0x21f1ee4: mov    rdi,r14
    0x21f1ee7: call   1e79f60 <operator delete(void*)@plt>
    0x21f1eec: mov    rdi,rbx
    0x21f1eef: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f1d70);
}

// XP2 pending 0x21f1f00
const char * DefeatCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f1f00: lea    rax,[rip+0xc46b64]        # 2e38a6b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2e4b>
    0x21f1f07: ret
    */
    xp2::unimplemented(0x21f1f00);
}

// XP2 pending 0x21f1f10
const char * DefeatCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f1f10: lea    rax,[rip+0xc46b71]        # 2e38a88 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2e68>
    0x21f1f17: ret
    */
    xp2::unimplemented(0x21f1f10);
}

} // namespace xp2::GameCore::Definition
