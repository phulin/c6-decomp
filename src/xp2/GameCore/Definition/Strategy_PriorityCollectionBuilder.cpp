#include "xp2/GameCore/Definition/Strategy_PriorityCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22190a0
GameCore::Definition::Strategy_Priority * Strategy_PriorityCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22190a0: push   r14
    0x22190a2: push   rbx
    0x22190a3: push   rax
    0x22190a4: mov    r14,rdi
    0x22190a7: mov    edi,0x28
    0x22190ac: call   1e72570 <operator new(unsigned long)@plt>
    0x22190b1: mov    rbx,rax
    0x22190b4: xorps  xmm0,xmm0
    0x22190b7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22190bb: movaps XMMWORD PTR [rbx],xmm0
    0x22190be: mov    QWORD PTR [rbx+0x20],0x0
    0x22190c6: mov    rdi,rbx
    0x22190c9: call   1ee92a0 <GameCore::Definition::Strategy_Priority::Strategy_Priority()@plt>
    0x22190ce: mov    rax,QWORD PTR [r14]
    0x22190d1: xor    esi,esi
    0x22190d3: mov    rdi,r14
    0x22190d6: call   QWORD PTR [rax+0xf8]
    0x22190dc: mov    rdi,rbx
    0x22190df: mov    esi,eax
    0x22190e1: call   1f1aa40 <GameCore::Definition::Strategy_Priority::SetDatabaseRowId(int)@plt>
    0x22190e6: mov    rax,QWORD PTR [r14]
    0x22190e9: mov    esi,0x1
    0x22190ee: mov    rdi,r14
    0x22190f1: call   QWORD PTR [rax+0xe8]
    0x22190f7: mov    rdi,rbx
    0x22190fa: mov    rsi,rax
    0x22190fd: call   1e2f830 <GameCore::Definition::Strategy_Priority::SetListType(char const*)@plt>
    0x2219102: mov    rax,QWORD PTR [r14]
    0x2219105: mov    esi,0x2
    0x221910a: mov    rdi,r14
    0x221910d: call   QWORD PTR [rax+0xe8]
    0x2219113: mov    rdi,rbx
    0x2219116: mov    rsi,rax
    0x2219119: call   1f7fdb0 <GameCore::Definition::Strategy_Priority::SetStrategyType(char const*)@plt>
    0x221911e: mov    rax,rbx
    0x2219121: add    rsp,0x8
    0x2219125: pop    rbx
    0x2219126: pop    r14
    0x2219128: ret
    0x2219129: mov    r14,rax
    0x221912c: mov    rdi,rbx
    0x221912f: call   1e79f60 <operator delete(void*)@plt>
    0x2219134: mov    rdi,r14
    0x2219137: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22190a0);
}

// XP2 pending 0x2219140
const char * Strategy_PriorityCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2219140: lea    rax,[rip+0xc28d25]        # 2e41e6c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc24c>
    0x2219147: ret
    */
    xp2::unimplemented(0x2219140);
}

// XP2 pending 0x2219150
const char * Strategy_PriorityCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2219150: lea    rax,[rip+0xc28d3e]        # 2e41e95 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc275>
    0x2219157: ret
    */
    xp2::unimplemented(0x2219150);
}

} // namespace xp2::GameCore::Definition
