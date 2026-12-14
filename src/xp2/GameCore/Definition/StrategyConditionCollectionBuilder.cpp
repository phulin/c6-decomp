#include "xp2/GameCore/Definition/StrategyConditionCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2218eb0
GameCore::Definition::StrategyCondition * StrategyConditionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2218eb0: push   r14
    0x2218eb2: push   rbx
    0x2218eb3: push   rax
    0x2218eb4: mov    rbx,rdi
    0x2218eb7: mov    edi,0x60
    0x2218ebc: call   1e72570 <operator new(unsigned long)@plt>
    0x2218ec1: mov    r14,rax
    0x2218ec4: xorps  xmm0,xmm0
    0x2218ec7: movaps XMMWORD PTR [r14+0x50],xmm0
    0x2218ecc: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2218ed1: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2218ed6: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2218edb: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2218ee0: movaps XMMWORD PTR [r14],xmm0
    0x2218ee4: mov    rdi,r14
    0x2218ee7: call   1f5c8b0 <GameCore::Definition::StrategyCondition::StrategyCondition()@plt>
    0x2218eec: mov    rax,QWORD PTR [rbx]
    0x2218eef: xor    esi,esi
    0x2218ef1: mov    rdi,rbx
    0x2218ef4: call   QWORD PTR [rax+0xf8]
    0x2218efa: mov    rdi,r14
    0x2218efd: mov    esi,eax
    0x2218eff: call   1f345f0 <GameCore::Definition::StrategyCondition::SetDatabaseRowId(int)@plt>
    0x2218f04: mov    rax,QWORD PTR [rbx]
    0x2218f07: mov    esi,0x1
    0x2218f0c: mov    rdi,rbx
    0x2218f0f: call   QWORD PTR [rax+0xd0]
    0x2218f15: cmp    eax,0x5
    0x2218f18: jne    2218f21
    0x2218f1a: xor    esi,esi
    0x2218f1c: mov    rdi,r14
    0x2218f1f: jmp    2218f38
    0x2218f21: mov    rax,QWORD PTR [rbx]
    0x2218f24: mov    esi,0x1
    0x2218f29: mov    rdi,rbx
    0x2218f2c: call   QWORD PTR [rax+0xe8]
    0x2218f32: mov    rdi,r14
    0x2218f35: mov    rsi,rax
    0x2218f38: call   1e0b960 <GameCore::Definition::StrategyCondition::SetConditionFunction(char const*)@plt>
    0x2218f3d: mov    rax,QWORD PTR [rbx]
    0x2218f40: mov    esi,0x2
    0x2218f45: mov    rdi,rbx
    0x2218f48: call   QWORD PTR [rax+0xf0]
    0x2218f4e: movzx  esi,al
    0x2218f51: mov    rdi,r14
    0x2218f54: call   1ec7890 <GameCore::Definition::StrategyCondition::SetIsDisqualifier(bool)@plt>
    0x2218f59: mov    rax,QWORD PTR [rbx]
    0x2218f5c: mov    esi,0x3
    0x2218f61: mov    rdi,rbx
    0x2218f64: call   QWORD PTR [rax+0xf0]
    0x2218f6a: movzx  esi,al
    0x2218f6d: mov    rdi,r14
    0x2218f70: call   1e9b3a0 <GameCore::Definition::StrategyCondition::SetIsExclusive(bool)@plt>
    0x2218f75: mov    rax,QWORD PTR [rbx]
    0x2218f78: mov    esi,0x4
    0x2218f7d: mov    rdi,rbx
    0x2218f80: call   QWORD PTR [rax+0xf0]
    0x2218f86: movzx  esi,al
    0x2218f89: mov    rdi,r14
    0x2218f8c: call   1e1de90 <GameCore::Definition::StrategyCondition::SetIsForbidden(bool)@plt>
    0x2218f91: mov    rax,QWORD PTR [rbx]
    0x2218f94: mov    esi,0x5
    0x2218f99: mov    rdi,rbx
    0x2218f9c: call   QWORD PTR [rax+0xd0]
    0x2218fa2: cmp    eax,0x5
    0x2218fa5: jne    2218fae
    0x2218fa7: xor    esi,esi
    0x2218fa9: mov    rdi,r14
    0x2218fac: jmp    2218fc5
    0x2218fae: mov    rax,QWORD PTR [rbx]
    0x2218fb1: mov    esi,0x5
    0x2218fb6: mov    rdi,rbx
    0x2218fb9: call   QWORD PTR [rax+0xe8]
    0x2218fbf: mov    rdi,r14
    0x2218fc2: mov    rsi,rax
    0x2218fc5: call   1f29580 <GameCore::Definition::StrategyCondition::SetStrategyType(char const*)@plt>
    0x2218fca: mov    rax,QWORD PTR [rbx]
    0x2218fcd: mov    esi,0x6
    0x2218fd2: mov    rdi,rbx
    0x2218fd5: call   QWORD PTR [rax+0xd0]
    0x2218fdb: cmp    eax,0x5
    0x2218fde: jne    2218fe7
    0x2218fe0: xor    esi,esi
    0x2218fe2: mov    rdi,r14
    0x2218fe5: jmp    2218ffe
    0x2218fe7: mov    rax,QWORD PTR [rbx]
    0x2218fea: mov    esi,0x6
    0x2218fef: mov    rdi,rbx
    0x2218ff2: call   QWORD PTR [rax+0xe8]
    0x2218ff8: mov    rdi,r14
    0x2218ffb: mov    rsi,rax
    0x2218ffe: call   1e94f40 <GameCore::Definition::StrategyCondition::SetStringValue(char const*)@plt>
    0x2219003: mov    rax,QWORD PTR [rbx]
    0x2219006: mov    esi,0x7
    0x221900b: mov    rdi,rbx
    0x221900e: call   QWORD PTR [rax+0xf8]
    0x2219014: mov    rdi,r14
    0x2219017: mov    esi,eax
    0x2219019: call   1f98a50 <GameCore::Definition::StrategyCondition::SetThresholdValue(int)@plt>
    0x221901e: mov    rax,r14
    0x2219021: add    rsp,0x8
    0x2219025: pop    rbx
    0x2219026: pop    r14
    0x2219028: ret
    0x2219029: mov    rbx,rax
    0x221902c: mov    rdi,r14
    0x221902f: call   1e79f60 <operator delete(void*)@plt>
    0x2219034: mov    rdi,rbx
    0x2219037: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2218eb0);
}

// XP2 pending 0x2219040
const char * StrategyConditionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2219040: lea    rax,[rip+0xc28d67]        # 2e41dae <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc18e>
    0x2219047: ret
    */
    xp2::unimplemented(0x2219040);
}

// XP2 pending 0x2219050
const char * StrategyConditionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2219050: lea    rax,[rip+0xc28d7f]        # 2e41dd6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc1b6>
    0x2219057: ret
    */
    xp2::unimplemented(0x2219050);
}

} // namespace xp2::GameCore::Definition
