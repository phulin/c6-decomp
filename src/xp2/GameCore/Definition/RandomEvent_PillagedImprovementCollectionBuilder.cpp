#include "xp2/GameCore/Definition/RandomEvent_PillagedImprovementCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2209a80
GameCore::Definition::RandomEvent_PillagedImprovement * RandomEvent_PillagedImprovementCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2209a80: push   r14
    0x2209a82: push   rbx
    0x2209a83: push   rax
    0x2209a84: mov    r14,rdi
    0x2209a87: mov    edi,0x28
    0x2209a8c: call   1e72570 <operator new(unsigned long)@plt>
    0x2209a91: mov    rbx,rax
    0x2209a94: xorps  xmm0,xmm0
    0x2209a97: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2209a9b: movaps XMMWORD PTR [rbx],xmm0
    0x2209a9e: mov    QWORD PTR [rbx+0x20],0x0
    0x2209aa6: mov    rdi,rbx
    0x2209aa9: call   1f21820 <GameCore::Definition::RandomEvent_PillagedImprovement::RandomEvent_PillagedImprovement()@plt>
    0x2209aae: mov    rax,QWORD PTR [r14]
    0x2209ab1: xor    esi,esi
    0x2209ab3: mov    rdi,r14
    0x2209ab6: call   QWORD PTR [rax+0xf8]
    0x2209abc: mov    rdi,rbx
    0x2209abf: mov    esi,eax
    0x2209ac1: call   1e79e10 <GameCore::Definition::RandomEvent_PillagedImprovement::SetDatabaseRowId(int)@plt>
    0x2209ac6: mov    rax,QWORD PTR [r14]
    0x2209ac9: mov    esi,0x1
    0x2209ace: mov    rdi,r14
    0x2209ad1: call   QWORD PTR [rax+0xe8]
    0x2209ad7: mov    rdi,rbx
    0x2209ada: mov    rsi,rax
    0x2209add: call   1e2a7f0 <GameCore::Definition::RandomEvent_PillagedImprovement::SetImprovementType(char const*)@plt>
    0x2209ae2: mov    rax,QWORD PTR [r14]
    0x2209ae5: mov    esi,0x2
    0x2209aea: mov    rdi,r14
    0x2209aed: call   QWORD PTR [rax+0xe8]
    0x2209af3: mov    rdi,rbx
    0x2209af6: mov    rsi,rax
    0x2209af9: call   1f0f2e0 <GameCore::Definition::RandomEvent_PillagedImprovement::SetRandomEventType(char const*)@plt>
    0x2209afe: mov    rax,rbx
    0x2209b01: add    rsp,0x8
    0x2209b05: pop    rbx
    0x2209b06: pop    r14
    0x2209b08: ret
    0x2209b09: mov    r14,rax
    0x2209b0c: mov    rdi,rbx
    0x2209b0f: call   1e79f60 <operator delete(void*)@plt>
    0x2209b14: mov    rdi,r14
    0x2209b17: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2209a80);
}

// XP2 pending 0x2209b20
const char * RandomEvent_PillagedImprovementCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2209b20: lea    rax,[rip+0xc3683f]        # 2e40366 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa746>
    0x2209b27: ret
    */
    xp2::unimplemented(0x2209b20);
}

// XP2 pending 0x2209b30
const char * RandomEvent_PillagedImprovementCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2209b30: lea    rax,[rip+0xc36865]        # 2e4039c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa77c>
    0x2209b37: ret
    */
    xp2::unimplemented(0x2209b30);
}

} // namespace xp2::GameCore::Definition
