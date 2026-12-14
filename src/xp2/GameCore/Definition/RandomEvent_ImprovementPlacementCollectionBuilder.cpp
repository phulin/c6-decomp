#include "xp2/GameCore/Definition/RandomEvent_ImprovementPlacementCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2209410
GameCore::Definition::RandomEvent_ImprovementPlacement * RandomEvent_ImprovementPlacementCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2209410: push   r14
    0x2209412: push   rbx
    0x2209413: push   rax
    0x2209414: mov    r14,rdi
    0x2209417: mov    edi,0x30
    0x220941c: call   1e72570 <operator new(unsigned long)@plt>
    0x2209421: mov    rbx,rax
    0x2209424: xorps  xmm0,xmm0
    0x2209427: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220942b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220942f: movaps XMMWORD PTR [rbx],xmm0
    0x2209432: mov    rdi,rbx
    0x2209435: call   1eba210 <GameCore::Definition::RandomEvent_ImprovementPlacement::RandomEvent_ImprovementPlacement()@plt>
    0x220943a: mov    rax,QWORD PTR [r14]
    0x220943d: xor    esi,esi
    0x220943f: mov    rdi,r14
    0x2209442: call   QWORD PTR [rax+0xf8]
    0x2209448: mov    rdi,rbx
    0x220944b: mov    esi,eax
    0x220944d: call   1f00310 <GameCore::Definition::RandomEvent_ImprovementPlacement::SetDatabaseRowId(int)@plt>
    0x2209452: mov    rax,QWORD PTR [r14]
    0x2209455: mov    esi,0x1
    0x220945a: mov    rdi,r14
    0x220945d: call   QWORD PTR [rax+0xe8]
    0x2209463: mov    rdi,rbx
    0x2209466: mov    rsi,rax
    0x2209469: call   1ea8870 <GameCore::Definition::RandomEvent_ImprovementPlacement::SetImprovementType(char const*)@plt>
    0x220946e: mov    rax,QWORD PTR [r14]
    0x2209471: mov    esi,0x2
    0x2209476: mov    rdi,r14
    0x2209479: call   QWORD PTR [rax+0xe8]
    0x220947f: mov    rdi,rbx
    0x2209482: mov    rsi,rax
    0x2209485: call   1f97ad0 <GameCore::Definition::RandomEvent_ImprovementPlacement::SetRandomEventType(char const*)@plt>
    0x220948a: mov    rax,rbx
    0x220948d: add    rsp,0x8
    0x2209491: pop    rbx
    0x2209492: pop    r14
    0x2209494: ret
    0x2209495: mov    r14,rax
    0x2209498: mov    rdi,rbx
    0x220949b: call   1e79f60 <operator delete(void*)@plt>
    0x22094a0: mov    rdi,r14
    0x22094a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2209410);
}

// XP2 pending 0x22094b0
const char * RandomEvent_ImprovementPlacementCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22094b0: lea    rax,[rip+0xc36c2d]        # 2e400e4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa4c4>
    0x22094b7: ret
    */
    xp2::unimplemented(0x22094b0);
}

// XP2 pending 0x22094c0
const char * RandomEvent_ImprovementPlacementCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22094c0: lea    rax,[rip+0xc36c55]        # 2e4011c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa4fc>
    0x22094c7: ret
    */
    xp2::unimplemented(0x22094c0);
}

} // namespace xp2::GameCore::Definition
