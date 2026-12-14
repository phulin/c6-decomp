#include "xp2/GameCore/Definition/Building_YieldChangeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ee6b0
GameCore::Definition::Building_YieldChange * Building_YieldChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ee6b0: push   r14
    0x21ee6b2: push   rbx
    0x21ee6b3: push   rax
    0x21ee6b4: mov    r14,rdi
    0x21ee6b7: mov    edi,0x38
    0x21ee6bc: call   1e72570 <operator new(unsigned long)@plt>
    0x21ee6c1: mov    rbx,rax
    0x21ee6c4: xorps  xmm0,xmm0
    0x21ee6c7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21ee6cb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21ee6cf: movaps XMMWORD PTR [rbx],xmm0
    0x21ee6d2: mov    QWORD PTR [rbx+0x30],0x0
    0x21ee6da: mov    rdi,rbx
    0x21ee6dd: call   1f30310 <GameCore::Definition::Building_YieldChange::Building_YieldChange()@plt>
    0x21ee6e2: mov    rax,QWORD PTR [r14]
    0x21ee6e5: xor    esi,esi
    0x21ee6e7: mov    rdi,r14
    0x21ee6ea: call   QWORD PTR [rax+0xf8]
    0x21ee6f0: mov    rdi,rbx
    0x21ee6f3: mov    esi,eax
    0x21ee6f5: call   1f1f060 <GameCore::Definition::Building_YieldChange::SetDatabaseRowId(int)@plt>
    0x21ee6fa: mov    rax,QWORD PTR [r14]
    0x21ee6fd: mov    esi,0x1
    0x21ee702: mov    rdi,r14
    0x21ee705: call   QWORD PTR [rax+0xe8]
    0x21ee70b: mov    rdi,rbx
    0x21ee70e: mov    rsi,rax
    0x21ee711: call   1fa8490 <GameCore::Definition::Building_YieldChange::SetBuildingType(char const*)@plt>
    0x21ee716: mov    rax,QWORD PTR [r14]
    0x21ee719: mov    esi,0x2
    0x21ee71e: mov    rdi,r14
    0x21ee721: call   QWORD PTR [rax+0xf8]
    0x21ee727: mov    rdi,rbx
    0x21ee72a: mov    esi,eax
    0x21ee72c: call   1e6e840 <GameCore::Definition::Building_YieldChange::SetYieldChange(int)@plt>
    0x21ee731: mov    rax,QWORD PTR [r14]
    0x21ee734: mov    esi,0x3
    0x21ee739: mov    rdi,r14
    0x21ee73c: call   QWORD PTR [rax+0xe8]
    0x21ee742: mov    rdi,rbx
    0x21ee745: mov    rsi,rax
    0x21ee748: call   1e19b70 <GameCore::Definition::Building_YieldChange::SetYieldType(char const*)@plt>
    0x21ee74d: mov    rax,rbx
    0x21ee750: add    rsp,0x8
    0x21ee754: pop    rbx
    0x21ee755: pop    r14
    0x21ee757: ret
    0x21ee758: mov    r14,rax
    0x21ee75b: mov    rdi,rbx
    0x21ee75e: call   1e79f60 <operator delete(void*)@plt>
    0x21ee763: mov    rdi,r14
    0x21ee766: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ee6b0);
}

// XP2 pending 0x21ee770
const char * Building_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ee770: lea    rax,[rip+0xc49370]        # 2e37ae7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ec7>
    0x21ee777: ret
    */
    xp2::unimplemented(0x21ee770);
}

// XP2 pending 0x21ee780
const char * Building_YieldChangeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ee780: lea    rax,[rip+0xc4938b]        # 2e37b12 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ef2>
    0x21ee787: ret
    */
    xp2::unimplemented(0x21ee780);
}

} // namespace xp2::GameCore::Definition
