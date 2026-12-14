#include "xp2/GameCore/Definition/Building_ResourceCostCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ee140
GameCore::Definition::Building_ResourceCost * Building_ResourceCostCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ee140: push   r14
    0x21ee142: push   rbx
    0x21ee143: push   rax
    0x21ee144: mov    r14,rdi
    0x21ee147: mov    edi,0x40
    0x21ee14c: call   1e72570 <operator new(unsigned long)@plt>
    0x21ee151: mov    rbx,rax
    0x21ee154: xorps  xmm0,xmm0
    0x21ee157: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21ee15b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21ee15f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21ee163: movaps XMMWORD PTR [rbx],xmm0
    0x21ee166: mov    rdi,rbx
    0x21ee169: call   1e78710 <GameCore::Definition::Building_ResourceCost::Building_ResourceCost()@plt>
    0x21ee16e: mov    rax,QWORD PTR [r14]
    0x21ee171: xor    esi,esi
    0x21ee173: mov    rdi,r14
    0x21ee176: call   QWORD PTR [rax+0xf8]
    0x21ee17c: mov    rdi,rbx
    0x21ee17f: mov    esi,eax
    0x21ee181: call   1f31d60 <GameCore::Definition::Building_ResourceCost::SetDatabaseRowId(int)@plt>
    0x21ee186: mov    rax,QWORD PTR [r14]
    0x21ee189: mov    esi,0x1
    0x21ee18e: mov    rdi,r14
    0x21ee191: call   QWORD PTR [rax+0xe8]
    0x21ee197: mov    rdi,rbx
    0x21ee19a: mov    rsi,rax
    0x21ee19d: call   1e4c7d0 <GameCore::Definition::Building_ResourceCost::SetBuildingType(char const*)@plt>
    0x21ee1a2: mov    rax,QWORD PTR [r14]
    0x21ee1a5: mov    esi,0x2
    0x21ee1aa: mov    rdi,r14
    0x21ee1ad: call   QWORD PTR [rax+0xf8]
    0x21ee1b3: mov    rdi,rbx
    0x21ee1b6: mov    esi,eax
    0x21ee1b8: call   1ea1860 <GameCore::Definition::Building_ResourceCost::SetPerTurnMaintenanceCost(int)@plt>
    0x21ee1bd: mov    rax,QWORD PTR [r14]
    0x21ee1c0: mov    esi,0x3
    0x21ee1c5: mov    rdi,r14
    0x21ee1c8: call   QWORD PTR [rax+0xe8]
    0x21ee1ce: mov    rdi,rbx
    0x21ee1d1: mov    rsi,rax
    0x21ee1d4: call   1e2a8b0 <GameCore::Definition::Building_ResourceCost::SetResourceType(char const*)@plt>
    0x21ee1d9: mov    rax,QWORD PTR [r14]
    0x21ee1dc: mov    esi,0x4
    0x21ee1e1: mov    rdi,r14
    0x21ee1e4: call   QWORD PTR [rax+0xf8]
    0x21ee1ea: mov    rdi,rbx
    0x21ee1ed: mov    esi,eax
    0x21ee1ef: call   1e426e0 <GameCore::Definition::Building_ResourceCost::SetStartProductionCost(int)@plt>
    0x21ee1f4: mov    rax,rbx
    0x21ee1f7: add    rsp,0x8
    0x21ee1fb: pop    rbx
    0x21ee1fc: pop    r14
    0x21ee1fe: ret
    0x21ee1ff: mov    r14,rax
    0x21ee202: mov    rdi,rbx
    0x21ee205: call   1e79f60 <operator delete(void*)@plt>
    0x21ee20a: mov    rdi,r14
    0x21ee20d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ee140);
}

// XP2 pending 0x21ee220
const char * Building_ResourceCostCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ee220: lea    rax,[rip+0xc49647]        # 2e3786e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c4e>
    0x21ee227: ret
    */
    xp2::unimplemented(0x21ee220);
}

// XP2 pending 0x21ee230
const char * Building_ResourceCostCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ee230: lea    rax,[rip+0xc49663]        # 2e3789a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c7a>
    0x21ee237: ret
    */
    xp2::unimplemented(0x21ee230);
}

} // namespace xp2::GameCore::Definition
