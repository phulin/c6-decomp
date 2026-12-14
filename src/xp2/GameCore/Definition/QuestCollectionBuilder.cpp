#include "xp2/GameCore/Definition/QuestCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2207ba0
GameCore::Definition::Quest * QuestCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2207ba0: push   r14
    0x2207ba2: push   rbx
    0x2207ba3: push   rax
    0x2207ba4: mov    rbx,rdi
    0x2207ba7: mov    edi,0x78
    0x2207bac: call   1e72570 <operator new(unsigned long)@plt>
    0x2207bb1: mov    r14,rax
    0x2207bb4: xorps  xmm0,xmm0
    0x2207bb7: movaps XMMWORD PTR [r14+0x60],xmm0
    0x2207bbc: movaps XMMWORD PTR [r14+0x50],xmm0
    0x2207bc1: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2207bc6: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2207bcb: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2207bd0: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2207bd5: movaps XMMWORD PTR [r14],xmm0
    0x2207bd9: mov    QWORD PTR [r14+0x70],0x0
    0x2207be1: mov    rdi,r14
    0x2207be4: call   1e89940 <GameCore::Definition::Quest::Quest()@plt>
    0x2207be9: mov    rax,QWORD PTR [rbx]
    0x2207bec: xor    esi,esi
    0x2207bee: mov    rdi,rbx
    0x2207bf1: call   QWORD PTR [rax+0xf8]
    0x2207bf7: mov    rdi,r14
    0x2207bfa: mov    esi,eax
    0x2207bfc: call   1f60a10 <GameCore::Definition::Quest::SetDatabaseRowId(int)@plt>
    0x2207c01: mov    rax,QWORD PTR [rbx]
    0x2207c04: mov    esi,0x1
    0x2207c09: mov    rdi,rbx
    0x2207c0c: call   QWORD PTR [rax+0xe8]
    0x2207c12: mov    rdi,r14
    0x2207c15: mov    rsi,rax
    0x2207c18: call   1e93910 <GameCore::Definition::Quest::SetDescription(char const*)@plt>
    0x2207c1d: mov    rax,QWORD PTR [rbx]
    0x2207c20: mov    esi,0x2
    0x2207c25: mov    rdi,rbx
    0x2207c28: call   QWORD PTR [rax+0xe8]
    0x2207c2e: mov    rdi,r14
    0x2207c31: mov    rsi,rax
    0x2207c34: call   1e06980 <GameCore::Definition::Quest::SetIconString(char const*)@plt>
    0x2207c39: mov    rax,QWORD PTR [rbx]
    0x2207c3c: mov    esi,0x3
    0x2207c41: mov    rdi,rbx
    0x2207c44: call   QWORD PTR [rax+0xd0]
    0x2207c4a: cmp    eax,0x5
    0x2207c4d: jne    2207c56
    0x2207c4f: xor    esi,esi
    0x2207c51: mov    rdi,r14
    0x2207c54: jmp    2207c6d
    0x2207c56: mov    rax,QWORD PTR [rbx]
    0x2207c59: mov    esi,0x3
    0x2207c5e: mov    rdi,rbx
    0x2207c61: call   QWORD PTR [rax+0xe8]
    0x2207c67: mov    rdi,r14
    0x2207c6a: mov    rsi,rax
    0x2207c6d: call   1e783a0 <GameCore::Definition::Quest::SetInstanceDescription(char const*)@plt>
    0x2207c72: mov    rax,QWORD PTR [rbx]
    0x2207c75: mov    esi,0x4
    0x2207c7a: mov    rdi,rbx
    0x2207c7d: call   QWORD PTR [rax+0xd0]
    0x2207c83: cmp    eax,0x5
    0x2207c86: jne    2207c8f
    0x2207c88: xor    esi,esi
    0x2207c8a: mov    rdi,r14
    0x2207c8d: jmp    2207ca6
    0x2207c8f: mov    rax,QWORD PTR [rbx]
    0x2207c92: mov    esi,0x4
    0x2207c97: mov    rdi,rbx
    0x2207c9a: call   QWORD PTR [rax+0xe8]
    0x2207ca0: mov    rdi,r14
    0x2207ca3: mov    rsi,rax
    0x2207ca6: call   1f4fde0 <GameCore::Definition::Quest::SetInstanceName(char const*)@plt>
    0x2207cab: mov    rax,QWORD PTR [rbx]
    0x2207cae: mov    esi,0x5
    0x2207cb3: mov    rdi,rbx
    0x2207cb6: call   QWORD PTR [rax+0xd0]
    0x2207cbc: cmp    eax,0x5
    0x2207cbf: jne    2207cc8
    0x2207cc1: xor    esi,esi
    0x2207cc3: mov    rdi,r14
    0x2207cc6: jmp    2207cdf
    0x2207cc8: mov    rax,QWORD PTR [rbx]
    0x2207ccb: mov    esi,0x5
    0x2207cd0: mov    rdi,rbx
    0x2207cd3: call   QWORD PTR [rax+0xe8]
    0x2207cd9: mov    rdi,r14
    0x2207cdc: mov    rsi,rax
    0x2207cdf: call   1f01c00 <GameCore::Definition::Quest::SetInstanceReward(char const*)@plt>
    0x2207ce4: mov    rax,QWORD PTR [rbx]
    0x2207ce7: mov    esi,0x6
    0x2207cec: mov    rdi,rbx
    0x2207cef: call   QWORD PTR [rax+0xe8]
    0x2207cf5: mov    rdi,r14
    0x2207cf8: mov    rsi,rax
    0x2207cfb: call   1ee1380 <GameCore::Definition::Quest::SetName(char const*)@plt>
    0x2207d00: mov    rax,QWORD PTR [rbx]
    0x2207d03: mov    esi,0x7
    0x2207d08: mov    rdi,rbx
    0x2207d0b: call   QWORD PTR [rax+0xe8]
    0x2207d11: mov    rdi,r14
    0x2207d14: mov    rsi,rax
    0x2207d17: call   1ef6cf0 <GameCore::Definition::Quest::SetQuestType(char const*)@plt>
    0x2207d1c: mov    rax,QWORD PTR [rbx]
    0x2207d1f: mov    esi,0x8
    0x2207d24: mov    rdi,rbx
    0x2207d27: call   QWORD PTR [rax+0xe8]
    0x2207d2d: mov    rdi,r14
    0x2207d30: mov    rsi,rax
    0x2207d33: call   1e55660 <GameCore::Definition::Quest::SetReward(char const*)@plt>
    0x2207d38: mov    rax,r14
    0x2207d3b: add    rsp,0x8
    0x2207d3f: pop    rbx
    0x2207d40: pop    r14
    0x2207d42: ret
    0x2207d43: mov    rbx,rax
    0x2207d46: mov    rdi,r14
    0x2207d49: call   1e79f60 <operator delete(void*)@plt>
    0x2207d4e: mov    rdi,rbx
    0x2207d51: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2207ba0);
}

// XP2 pending 0x2207d60
const char * QuestCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2207d60: lea    rax,[rip+0xc37b9c]        # 2e3f903 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9ce3>
    0x2207d67: ret
    */
    xp2::unimplemented(0x2207d60);
}

// XP2 pending 0x2207d70
const char * QuestCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2207d70: lea    rax,[rip+0xc37ba8]        # 2e3f91f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9cff>
    0x2207d77: ret
    */
    xp2::unimplemented(0x2207d70);
}

} // namespace xp2::GameCore::Definition
