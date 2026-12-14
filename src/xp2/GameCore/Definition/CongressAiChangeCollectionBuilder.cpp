#include "xp2/GameCore/Definition/CongressAiChangeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f0d10
GameCore::Definition::CongressAiChange * CongressAiChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f0d10: push   r14
    0x21f0d12: push   rbx
    0x21f0d13: push   rax
    0x21f0d14: mov    rbx,rdi
    0x21f0d17: mov    edi,0x80
    0x21f0d1c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f0d21: mov    r14,rax
    0x21f0d24: xorps  xmm0,xmm0
    0x21f0d27: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21f0d2c: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21f0d31: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21f0d36: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21f0d3b: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f0d40: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f0d45: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f0d4a: movaps XMMWORD PTR [r14],xmm0
    0x21f0d4e: mov    rdi,r14
    0x21f0d51: call   1ea9530 <GameCore::Definition::CongressAiChange::CongressAiChange()@plt>
    0x21f0d56: mov    rax,QWORD PTR [rbx]
    0x21f0d59: xor    esi,esi
    0x21f0d5b: mov    rdi,rbx
    0x21f0d5e: call   QWORD PTR [rax+0xf8]
    0x21f0d64: mov    rdi,r14
    0x21f0d67: mov    esi,eax
    0x21f0d69: call   1f8c7a0 <GameCore::Definition::CongressAiChange::SetDatabaseRowId(int)@plt>
    0x21f0d6e: mov    rax,QWORD PTR [rbx]
    0x21f0d71: mov    esi,0x1
    0x21f0d76: mov    rdi,rbx
    0x21f0d79: call   QWORD PTR [rax+0xd0]
    0x21f0d7f: cmp    eax,0x5
    0x21f0d82: jne    21f0d8b
    0x21f0d84: xor    esi,esi
    0x21f0d86: mov    rdi,r14
    0x21f0d89: jmp    21f0da2
    0x21f0d8b: mov    rax,QWORD PTR [rbx]
    0x21f0d8e: mov    esi,0x1
    0x21f0d93: mov    rdi,rbx
    0x21f0d96: call   QWORD PTR [rax+0xe8]
    0x21f0d9c: mov    rdi,r14
    0x21f0d9f: mov    rsi,rax
    0x21f0da2: call   1e89ae0 <GameCore::Definition::CongressAiChange::SetDiscussionType(char const*)@plt>
    0x21f0da7: mov    rax,QWORD PTR [rbx]
    0x21f0daa: mov    esi,0x2
    0x21f0daf: mov    rdi,rbx
    0x21f0db2: call   QWORD PTR [rax+0xd0]
    0x21f0db8: cmp    eax,0x5
    0x21f0dbb: jne    21f0dc4
    0x21f0dbd: xor    esi,esi
    0x21f0dbf: mov    rdi,r14
    0x21f0dc2: jmp    21f0ddb
    0x21f0dc4: mov    rax,QWORD PTR [rbx]
    0x21f0dc7: mov    esi,0x2
    0x21f0dcc: mov    rdi,rbx
    0x21f0dcf: call   QWORD PTR [rax+0xe8]
    0x21f0dd5: mov    rdi,r14
    0x21f0dd8: mov    rsi,rax
    0x21f0ddb: call   1ed4af0 <GameCore::Definition::CongressAiChange::SetPseudoYieldType(char const*)@plt>
    0x21f0de0: mov    rax,QWORD PTR [rbx]
    0x21f0de3: mov    esi,0x3
    0x21f0de8: mov    rdi,rbx
    0x21f0deb: call   QWORD PTR [rax+0xd0]
    0x21f0df1: cmp    eax,0x5
    0x21f0df4: jne    21f0dfd
    0x21f0df6: xor    esi,esi
    0x21f0df8: mov    rdi,r14
    0x21f0dfb: jmp    21f0e14
    0x21f0dfd: mov    rax,QWORD PTR [rbx]
    0x21f0e00: mov    esi,0x3
    0x21f0e05: mov    rdi,rbx
    0x21f0e08: call   QWORD PTR [rax+0xe8]
    0x21f0e0e: mov    rdi,r14
    0x21f0e11: mov    rsi,rax
    0x21f0e14: call   1eaf3b0 <GameCore::Definition::CongressAiChange::SetResolutionType(char const*)@plt>
    0x21f0e19: mov    rax,QWORD PTR [rbx]
    0x21f0e1c: mov    esi,0x4
    0x21f0e21: mov    rdi,rbx
    0x21f0e24: call   QWORD PTR [rax+0xf8]
    0x21f0e2a: mov    rdi,r14
    0x21f0e2d: mov    esi,eax
    0x21f0e2f: call   1f47150 <GameCore::Definition::CongressAiChange::SetValue(int)@plt>
    0x21f0e34: mov    rax,QWORD PTR [rbx]
    0x21f0e37: mov    esi,0x5
    0x21f0e3c: mov    rdi,rbx
    0x21f0e3f: call   QWORD PTR [rax+0xd0]
    0x21f0e45: cmp    eax,0x5
    0x21f0e48: jne    21f0e51
    0x21f0e4a: xor    esi,esi
    0x21f0e4c: mov    rdi,r14
    0x21f0e4f: jmp    21f0e68
    0x21f0e51: mov    rax,QWORD PTR [rbx]
    0x21f0e54: mov    esi,0x5
    0x21f0e59: mov    rdi,rbx
    0x21f0e5c: call   QWORD PTR [rax+0xe8]
    0x21f0e62: mov    rdi,r14
    0x21f0e65: mov    rsi,rax
    0x21f0e68: call   1f377a0 <GameCore::Definition::CongressAiChange::SetYieldType(char const*)@plt>
    0x21f0e6d: mov    rax,r14
    0x21f0e70: add    rsp,0x8
    0x21f0e74: pop    rbx
    0x21f0e75: pop    r14
    0x21f0e77: ret
    0x21f0e78: mov    rbx,rax
    0x21f0e7b: mov    rdi,r14
    0x21f0e7e: call   1e79f60 <operator delete(void*)@plt>
    0x21f0e83: mov    rdi,rbx
    0x21f0e86: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f0d10);
}

// XP2 pending 0x21f0e90
const char * CongressAiChangeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f0e90: lea    rax,[rip+0xc47843]        # 2e386da <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2aba>
    0x21f0e97: ret
    */
    xp2::unimplemented(0x21f0e90);
}

// XP2 pending 0x21f0ea0
const char * CongressAiChangeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f0ea0: lea    rax,[rip+0xc4785a]        # 2e38701 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2ae1>
    0x21f0ea7: ret
    */
    xp2::unimplemented(0x21f0ea0);
}

} // namespace xp2::GameCore::Definition
