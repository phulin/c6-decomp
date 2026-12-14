#include "xp2/GameCore/Definition/MutuallyExclusiveBuildingCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2203540
GameCore::Definition::MutuallyExclusiveBuilding * MutuallyExclusiveBuildingCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2203540: push   r14
    0x2203542: push   rbx
    0x2203543: push   rax
    0x2203544: mov    r14,rdi
    0x2203547: mov    edi,0x38
    0x220354c: call   1e72570 <operator new(unsigned long)@plt>
    0x2203551: mov    rbx,rax
    0x2203554: xorps  xmm0,xmm0
    0x2203557: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220355b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220355f: movaps XMMWORD PTR [rbx],xmm0
    0x2203562: mov    QWORD PTR [rbx+0x30],0x0
    0x220356a: mov    rdi,rbx
    0x220356d: call   1e41b10 <GameCore::Definition::MutuallyExclusiveBuilding::MutuallyExclusiveBuilding()@plt>
    0x2203572: mov    rax,QWORD PTR [r14]
    0x2203575: xor    esi,esi
    0x2203577: mov    rdi,r14
    0x220357a: call   QWORD PTR [rax+0xf8]
    0x2203580: mov    rdi,rbx
    0x2203583: mov    esi,eax
    0x2203585: call   1e64960 <GameCore::Definition::MutuallyExclusiveBuilding::SetDatabaseRowId(int)@plt>
    0x220358a: mov    rax,QWORD PTR [r14]
    0x220358d: mov    esi,0x1
    0x2203592: mov    rdi,r14
    0x2203595: call   QWORD PTR [rax+0xe8]
    0x220359b: mov    rdi,rbx
    0x220359e: mov    rsi,rax
    0x22035a1: call   1e443e0 <GameCore::Definition::MutuallyExclusiveBuilding::SetBuilding(char const*)@plt>
    0x22035a6: mov    rax,QWORD PTR [r14]
    0x22035a9: mov    esi,0x2
    0x22035ae: mov    rdi,r14
    0x22035b1: call   QWORD PTR [rax+0xe8]
    0x22035b7: mov    rdi,rbx
    0x22035ba: mov    rsi,rax
    0x22035bd: call   1e1bce0 <GameCore::Definition::MutuallyExclusiveBuilding::SetMutuallyExclusiveBuilding(char const*)@plt>
    0x22035c2: mov    rax,rbx
    0x22035c5: add    rsp,0x8
    0x22035c9: pop    rbx
    0x22035ca: pop    r14
    0x22035cc: ret
    0x22035cd: mov    r14,rax
    0x22035d0: mov    rdi,rbx
    0x22035d3: call   1e79f60 <operator delete(void*)@plt>
    0x22035d8: mov    rdi,r14
    0x22035db: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2203540);
}

// XP2 pending 0x22035e0
const char * MutuallyExclusiveBuildingCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22035e0: lea    rax,[rip+0xc3adc9]        # 2e3e3b0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8790>
    0x22035e7: ret
    */
    xp2::unimplemented(0x22035e0);
}

// XP2 pending 0x22035f0
const char * MutuallyExclusiveBuildingCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22035f0: lea    rax,[rip+0xc3ade9]        # 2e3e3e0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x87c0>
    0x22035f7: ret
    */
    xp2::unimplemented(0x22035f0);
}

} // namespace xp2::GameCore::Definition
