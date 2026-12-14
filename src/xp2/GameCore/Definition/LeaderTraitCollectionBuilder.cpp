#include "xp2/GameCore/Definition/LeaderTraitCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22016f0
GameCore::Definition::LeaderTrait * LeaderTraitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22016f0: push   r14
    0x22016f2: push   rbx
    0x22016f3: push   rax
    0x22016f4: mov    r14,rdi
    0x22016f7: mov    edi,0x28
    0x22016fc: call   1e72570 <operator new(unsigned long)@plt>
    0x2201701: mov    rbx,rax
    0x2201704: xorps  xmm0,xmm0
    0x2201707: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220170b: movaps XMMWORD PTR [rbx],xmm0
    0x220170e: mov    QWORD PTR [rbx+0x20],0x0
    0x2201716: mov    rdi,rbx
    0x2201719: call   1f8e910 <GameCore::Definition::LeaderTrait::LeaderTrait()@plt>
    0x220171e: mov    rax,QWORD PTR [r14]
    0x2201721: xor    esi,esi
    0x2201723: mov    rdi,r14
    0x2201726: call   QWORD PTR [rax+0xf8]
    0x220172c: mov    rdi,rbx
    0x220172f: mov    esi,eax
    0x2201731: call   1f56210 <GameCore::Definition::LeaderTrait::SetDatabaseRowId(int)@plt>
    0x2201736: mov    rax,QWORD PTR [r14]
    0x2201739: mov    esi,0x1
    0x220173e: mov    rdi,r14
    0x2201741: call   QWORD PTR [rax+0xe8]
    0x2201747: mov    rdi,rbx
    0x220174a: mov    rsi,rax
    0x220174d: call   1f17080 <GameCore::Definition::LeaderTrait::SetLeaderType(char const*)@plt>
    0x2201752: mov    rax,QWORD PTR [r14]
    0x2201755: mov    esi,0x2
    0x220175a: mov    rdi,r14
    0x220175d: call   QWORD PTR [rax+0xe8]
    0x2201763: mov    rdi,rbx
    0x2201766: mov    rsi,rax
    0x2201769: call   1eefab0 <GameCore::Definition::LeaderTrait::SetTraitType(char const*)@plt>
    0x220176e: mov    rax,rbx
    0x2201771: add    rsp,0x8
    0x2201775: pop    rbx
    0x2201776: pop    r14
    0x2201778: ret
    0x2201779: mov    r14,rax
    0x220177c: mov    rdi,rbx
    0x220177f: call   1e79f60 <operator delete(void*)@plt>
    0x2201784: mov    rdi,r14
    0x2201787: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22016f0);
}

// XP2 pending 0x2201790
const char * LeaderTraitCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2201790: lea    rax,[rip+0xc3c2ac]        # 2e3da43 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7e23>
    0x2201797: ret
    */
    xp2::unimplemented(0x2201790);
}

// XP2 pending 0x22017a0
const char * LeaderTraitCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22017a0: lea    rax,[rip+0xc3c2be]        # 2e3da65 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7e45>
    0x22017a7: ret
    */
    xp2::unimplemented(0x22017a0);
}

} // namespace xp2::GameCore::Definition
