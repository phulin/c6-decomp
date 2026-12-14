#include "xp2/GameCore/Definition/Strategy_YieldPriorityCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2219280
GameCore::Definition::Strategy_YieldPriority * Strategy_YieldPriorityCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2219280: push   r14
    0x2219282: push   rbx
    0x2219283: push   rax
    0x2219284: mov    rbx,rdi
    0x2219287: mov    edi,0x60
    0x221928c: call   1e72570 <operator new(unsigned long)@plt>
    0x2219291: mov    r14,rax
    0x2219294: xorps  xmm0,xmm0
    0x2219297: movaps XMMWORD PTR [r14+0x50],xmm0
    0x221929c: movaps XMMWORD PTR [r14+0x40],xmm0
    0x22192a1: movaps XMMWORD PTR [r14+0x30],xmm0
    0x22192a6: movaps XMMWORD PTR [r14+0x20],xmm0
    0x22192ab: movaps XMMWORD PTR [r14+0x10],xmm0
    0x22192b0: movaps XMMWORD PTR [r14],xmm0
    0x22192b4: mov    rdi,r14
    0x22192b7: call   1f6a160 <GameCore::Definition::Strategy_YieldPriority::Strategy_YieldPriority()@plt>
    0x22192bc: mov    rax,QWORD PTR [rbx]
    0x22192bf: xor    esi,esi
    0x22192c1: mov    rdi,rbx
    0x22192c4: call   QWORD PTR [rax+0xf8]
    0x22192ca: mov    rdi,r14
    0x22192cd: mov    esi,eax
    0x22192cf: call   1f75e30 <GameCore::Definition::Strategy_YieldPriority::SetDatabaseRowId(int)@plt>
    0x22192d4: mov    rax,QWORD PTR [rbx]
    0x22192d7: mov    esi,0x1
    0x22192dc: mov    rdi,rbx
    0x22192df: call   QWORD PTR [rax+0xf8]
    0x22192e5: mov    rdi,r14
    0x22192e8: mov    esi,eax
    0x22192ea: call   1f9fcb0 <GameCore::Definition::Strategy_YieldPriority::SetPercentageDelta(int)@plt>
    0x22192ef: mov    rax,QWORD PTR [rbx]
    0x22192f2: mov    esi,0x2
    0x22192f7: mov    rdi,rbx
    0x22192fa: call   QWORD PTR [rax+0xd0]
    0x2219300: cmp    eax,0x5
    0x2219303: jne    221930c
    0x2219305: xor    esi,esi
    0x2219307: mov    rdi,r14
    0x221930a: jmp    2219323
    0x221930c: mov    rax,QWORD PTR [rbx]
    0x221930f: mov    esi,0x2
    0x2219314: mov    rdi,rbx
    0x2219317: call   QWORD PTR [rax+0xe8]
    0x221931d: mov    rdi,r14
    0x2219320: mov    rsi,rax
    0x2219323: call   1f9e780 <GameCore::Definition::Strategy_YieldPriority::SetPseudoYieldType(char const*)@plt>
    0x2219328: mov    rax,QWORD PTR [rbx]
    0x221932b: mov    esi,0x3
    0x2219330: mov    rdi,rbx
    0x2219333: call   QWORD PTR [rax+0xd0]
    0x2219339: cmp    eax,0x5
    0x221933c: jne    2219345
    0x221933e: xor    esi,esi
    0x2219340: mov    rdi,r14
    0x2219343: jmp    221935c
    0x2219345: mov    rax,QWORD PTR [rbx]
    0x2219348: mov    esi,0x3
    0x221934d: mov    rdi,rbx
    0x2219350: call   QWORD PTR [rax+0xe8]
    0x2219356: mov    rdi,r14
    0x2219359: mov    rsi,rax
    0x221935c: call   1f1ae00 <GameCore::Definition::Strategy_YieldPriority::SetStrategyType(char const*)@plt>
    0x2219361: mov    rax,QWORD PTR [rbx]
    0x2219364: mov    esi,0x4
    0x2219369: mov    rdi,rbx
    0x221936c: call   QWORD PTR [rax+0xd0]
    0x2219372: cmp    eax,0x5
    0x2219375: jne    221937e
    0x2219377: xor    esi,esi
    0x2219379: mov    rdi,r14
    0x221937c: jmp    2219395
    0x221937e: mov    rax,QWORD PTR [rbx]
    0x2219381: mov    esi,0x4
    0x2219386: mov    rdi,rbx
    0x2219389: call   QWORD PTR [rax+0xe8]
    0x221938f: mov    rdi,r14
    0x2219392: mov    rsi,rax
    0x2219395: call   1e2ce20 <GameCore::Definition::Strategy_YieldPriority::SetYieldType(char const*)@plt>
    0x221939a: mov    rax,r14
    0x221939d: add    rsp,0x8
    0x22193a1: pop    rbx
    0x22193a2: pop    r14
    0x22193a4: ret
    0x22193a5: mov    rbx,rax
    0x22193a8: mov    rdi,r14
    0x22193ab: call   1e79f60 <operator delete(void*)@plt>
    0x22193b0: mov    rdi,rbx
    0x22193b3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2219280);
}

// XP2 pending 0x22193c0
const char * Strategy_YieldPriorityCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22193c0: lea    rax,[rip+0xc28b1b]        # 2e41ee2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc2c2>
    0x22193c7: ret
    */
    xp2::unimplemented(0x22193c0);
}

// XP2 pending 0x22193d0
const char * Strategy_YieldPriorityCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22193d0: lea    rax,[rip+0xc28b39]        # 2e41f10 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc2f0>
    0x22193d7: ret
    */
    xp2::unimplemented(0x22193d0);
}

} // namespace xp2::GameCore::Definition
