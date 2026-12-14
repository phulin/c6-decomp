#include "xp2/GameCore/Definition/Building_BuildChargeProductionCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21edaa0
GameCore::Definition::Building_BuildChargeProduction * Building_BuildChargeProductionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21edaa0: push   r14
    0x21edaa2: push   rbx
    0x21edaa3: push   rax
    0x21edaa4: mov    r14,rdi
    0x21edaa7: mov    edi,0x30
    0x21edaac: call   1e72570 <operator new(unsigned long)@plt>
    0x21edab1: mov    rbx,rax
    0x21edab4: xorps  xmm0,xmm0
    0x21edab7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21edabb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21edabf: movaps XMMWORD PTR [rbx],xmm0
    0x21edac2: mov    rdi,rbx
    0x21edac5: call   1e3d7a0 <GameCore::Definition::Building_BuildChargeProduction::Building_BuildChargeProduction()@plt>
    0x21edaca: mov    rax,QWORD PTR [r14]
    0x21edacd: xor    esi,esi
    0x21edacf: mov    rdi,r14
    0x21edad2: call   QWORD PTR [rax+0xf8]
    0x21edad8: mov    rdi,rbx
    0x21edadb: mov    esi,eax
    0x21edadd: call   1e00f20 <GameCore::Definition::Building_BuildChargeProduction::SetDatabaseRowId(int)@plt>
    0x21edae2: mov    rax,QWORD PTR [r14]
    0x21edae5: mov    esi,0x1
    0x21edaea: mov    rdi,r14
    0x21edaed: call   QWORD PTR [rax+0xe8]
    0x21edaf3: mov    rdi,rbx
    0x21edaf6: mov    rsi,rax
    0x21edaf9: call   1e1ca40 <GameCore::Definition::Building_BuildChargeProduction::SetBuildingType(char const*)@plt>
    0x21edafe: mov    rax,QWORD PTR [r14]
    0x21edb01: mov    esi,0x2
    0x21edb06: mov    rdi,r14
    0x21edb09: call   QWORD PTR [rax+0xf8]
    0x21edb0f: mov    rdi,rbx
    0x21edb12: mov    esi,eax
    0x21edb14: call   1e6b480 <GameCore::Definition::Building_BuildChargeProduction::SetPercentProductionPerCharge(int)@plt>
    0x21edb19: mov    rax,QWORD PTR [r14]
    0x21edb1c: mov    esi,0x3
    0x21edb21: mov    rdi,r14
    0x21edb24: call   QWORD PTR [rax+0xe8]
    0x21edb2a: mov    rdi,rbx
    0x21edb2d: mov    rsi,rax
    0x21edb30: call   1fb0e00 <GameCore::Definition::Building_BuildChargeProduction::SetUnitType(char const*)@plt>
    0x21edb35: mov    rax,rbx
    0x21edb38: add    rsp,0x8
    0x21edb3c: pop    rbx
    0x21edb3d: pop    r14
    0x21edb3f: ret
    0x21edb40: mov    r14,rax
    0x21edb43: mov    rdi,rbx
    0x21edb46: call   1e79f60 <operator delete(void*)@plt>
    0x21edb4b: mov    rdi,r14
    0x21edb4e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21edaa0);
}

// XP2 pending 0x21edb60
const char * Building_BuildChargeProductionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21edb60: lea    rax,[rip+0xc499d6]        # 2e3753d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x191d>
    0x21edb67: ret
    */
    xp2::unimplemented(0x21edb60);
}

// XP2 pending 0x21edb70
const char * Building_BuildChargeProductionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21edb70: lea    rax,[rip+0xc499fb]        # 2e37572 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1952>
    0x21edb77: ret
    */
    xp2::unimplemented(0x21edb70);
}

} // namespace xp2::GameCore::Definition
