#include "xp2/GameCore/Definition/Building_YieldChangeBonusWithPowerCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ee800
GameCore::Definition::Building_YieldChangeBonusWithPower * Building_YieldChangeBonusWithPowerCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ee800: push   r14
    0x21ee802: push   rbx
    0x21ee803: push   rax
    0x21ee804: mov    r14,rdi
    0x21ee807: mov    edi,0x38
    0x21ee80c: call   1e72570 <operator new(unsigned long)@plt>
    0x21ee811: mov    rbx,rax
    0x21ee814: xorps  xmm0,xmm0
    0x21ee817: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21ee81b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21ee81f: movaps XMMWORD PTR [rbx],xmm0
    0x21ee822: mov    QWORD PTR [rbx+0x30],0x0
    0x21ee82a: mov    rdi,rbx
    0x21ee82d: call   1e14350 <GameCore::Definition::Building_YieldChangeBonusWithPower::Building_YieldChangeBonusWithPower()@plt>
    0x21ee832: mov    rax,QWORD PTR [r14]
    0x21ee835: xor    esi,esi
    0x21ee837: mov    rdi,r14
    0x21ee83a: call   QWORD PTR [rax+0xf8]
    0x21ee840: mov    rdi,rbx
    0x21ee843: mov    esi,eax
    0x21ee845: call   1e22e90 <GameCore::Definition::Building_YieldChangeBonusWithPower::SetDatabaseRowId(int)@plt>
    0x21ee84a: mov    rax,QWORD PTR [r14]
    0x21ee84d: mov    esi,0x1
    0x21ee852: mov    rdi,r14
    0x21ee855: call   QWORD PTR [rax+0xe8]
    0x21ee85b: mov    rdi,rbx
    0x21ee85e: mov    rsi,rax
    0x21ee861: call   1e85c50 <GameCore::Definition::Building_YieldChangeBonusWithPower::SetBuildingType(char const*)@plt>
    0x21ee866: mov    rax,QWORD PTR [r14]
    0x21ee869: mov    esi,0x2
    0x21ee86e: mov    rdi,r14
    0x21ee871: call   QWORD PTR [rax+0xf8]
    0x21ee877: mov    rdi,rbx
    0x21ee87a: mov    esi,eax
    0x21ee87c: call   1e0c3a0 <GameCore::Definition::Building_YieldChangeBonusWithPower::SetYieldChange(int)@plt>
    0x21ee881: mov    rax,QWORD PTR [r14]
    0x21ee884: mov    esi,0x3
    0x21ee889: mov    rdi,r14
    0x21ee88c: call   QWORD PTR [rax+0xe8]
    0x21ee892: mov    rdi,rbx
    0x21ee895: mov    rsi,rax
    0x21ee898: call   1f8cf60 <GameCore::Definition::Building_YieldChangeBonusWithPower::SetYieldType(char const*)@plt>
    0x21ee89d: mov    rax,rbx
    0x21ee8a0: add    rsp,0x8
    0x21ee8a4: pop    rbx
    0x21ee8a5: pop    r14
    0x21ee8a7: ret
    0x21ee8a8: mov    r14,rax
    0x21ee8ab: mov    rdi,rbx
    0x21ee8ae: call   1e79f60 <operator delete(void*)@plt>
    0x21ee8b3: mov    rdi,r14
    0x21ee8b6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ee800);
}

// XP2 pending 0x21ee8c0
const char * Building_YieldChangeBonusWithPowerCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ee8c0: lea    rax,[rip+0xc492a8]        # 2e37b6f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f4f>
    0x21ee8c7: ret
    */
    xp2::unimplemented(0x21ee8c0);
}

// XP2 pending 0x21ee8d0
const char * Building_YieldChangeBonusWithPowerCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ee8d0: lea    rax,[rip+0xc492d1]        # 2e37ba8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f88>
    0x21ee8d7: ret
    */
    xp2::unimplemented(0x21ee8d0);
}

} // namespace xp2::GameCore::Definition
