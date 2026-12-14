#include "xp2/GameCore/Definition/StrategyCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2218c60
GameCore::Definition::Strategy * StrategyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2218c60: push   r14
    0x2218c62: push   rbx
    0x2218c63: push   rax
    0x2218c64: mov    r14,rdi
    0x2218c67: mov    edi,0x88
    0x2218c6c: call   1e72570 <operator new(unsigned long)@plt>
    0x2218c71: mov    rbx,rax
    0x2218c74: xorps  xmm0,xmm0
    0x2218c77: movaps XMMWORD PTR [rbx+0x70],xmm0
    0x2218c7b: movaps XMMWORD PTR [rbx+0x60],xmm0
    0x2218c7f: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x2218c83: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x2218c87: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2218c8b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2218c8f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2218c93: movaps XMMWORD PTR [rbx],xmm0
    0x2218c96: mov    QWORD PTR [rbx+0x80],0x0
    0x2218ca1: mov    rdi,rbx
    0x2218ca4: call   1e05af0 <GameCore::Definition::Strategy::Strategy()@plt>
    0x2218ca9: mov    rax,QWORD PTR [r14]
    0x2218cac: xor    esi,esi
    0x2218cae: mov    rdi,r14
    0x2218cb1: call   QWORD PTR [rax+0xf8]
    0x2218cb7: mov    rdi,rbx
    0x2218cba: mov    esi,eax
    0x2218cbc: call   1ec71a0 <GameCore::Definition::Strategy::SetDatabaseRowId(int)@plt>
    0x2218cc1: mov    rax,QWORD PTR [r14]
    0x2218cc4: mov    esi,0x1
    0x2218cc9: mov    rdi,r14
    0x2218ccc: call   QWORD PTR [rax+0xf8]
    0x2218cd2: mov    rdi,rbx
    0x2218cd5: mov    esi,eax
    0x2218cd7: call   1f1e430 <GameCore::Definition::Strategy::SetNumConditionsNeeded(int)@plt>
    0x2218cdc: mov    rax,QWORD PTR [r14]
    0x2218cdf: mov    esi,0x2
    0x2218ce4: mov    rdi,r14
    0x2218ce7: call   QWORD PTR [rax+0xe8]
    0x2218ced: mov    rdi,rbx
    0x2218cf0: mov    rsi,rax
    0x2218cf3: call   1e538f0 <GameCore::Definition::Strategy::SetStrategyType(char const*)@plt>
    0x2218cf8: mov    rax,QWORD PTR [r14]
    0x2218cfb: mov    esi,0x3
    0x2218d00: mov    rdi,r14
    0x2218d03: call   QWORD PTR [rax+0xd0]
    0x2218d09: cmp    eax,0x5
    0x2218d0c: jne    2218d15
    0x2218d0e: xor    esi,esi
    0x2218d10: mov    rdi,rbx
    0x2218d13: jmp    2218d2c
    0x2218d15: mov    rax,QWORD PTR [r14]
    0x2218d18: mov    esi,0x3
    0x2218d1d: mov    rdi,r14
    0x2218d20: call   QWORD PTR [rax+0xe8]
    0x2218d26: mov    rdi,rbx
    0x2218d29: mov    rsi,rax
    0x2218d2c: call   1e667b0 <GameCore::Definition::Strategy::SetVictoryType(char const*)@plt>
    0x2218d31: mov    rax,rbx
    0x2218d34: add    rsp,0x8
    0x2218d38: pop    rbx
    0x2218d39: pop    r14
    0x2218d3b: ret
    0x2218d3c: mov    r14,rax
    0x2218d3f: mov    rdi,rbx
    0x2218d42: call   1e79f60 <operator delete(void*)@plt>
    0x2218d47: mov    rdi,r14
    0x2218d4a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2218c60);
}

// XP2 pending 0x2218d50
const char * StrategyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2218d50: lea    rax,[rip+0xc28fdb]        # 2e41d32 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc112>
    0x2218d57: ret
    */
    xp2::unimplemented(0x2218d50);
}

// XP2 pending 0x2218d60
const char * StrategyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2218d60: lea    rax,[rip+0xc28feb]        # 2e41d52 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc132>
    0x2218d67: ret
    */
    xp2::unimplemented(0x2218d60);
}

} // namespace xp2::GameCore::Definition
