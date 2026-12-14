#include "xp2/GameCore/Definition/District_BuildChargeProductionCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f55b0
GameCore::Definition::District_BuildChargeProduction * District_BuildChargeProductionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f55b0: push   r14
    0x21f55b2: push   rbx
    0x21f55b3: push   rax
    0x21f55b4: mov    r14,rdi
    0x21f55b7: mov    edi,0x30
    0x21f55bc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f55c1: mov    rbx,rax
    0x21f55c4: xorps  xmm0,xmm0
    0x21f55c7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f55cb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f55cf: movaps XMMWORD PTR [rbx],xmm0
    0x21f55d2: mov    rdi,rbx
    0x21f55d5: call   1e85730 <GameCore::Definition::District_BuildChargeProduction::District_BuildChargeProduction()@plt>
    0x21f55da: mov    rax,QWORD PTR [r14]
    0x21f55dd: xor    esi,esi
    0x21f55df: mov    rdi,r14
    0x21f55e2: call   QWORD PTR [rax+0xf8]
    0x21f55e8: mov    rdi,rbx
    0x21f55eb: mov    esi,eax
    0x21f55ed: call   1ee40b0 <GameCore::Definition::District_BuildChargeProduction::SetDatabaseRowId(int)@plt>
    0x21f55f2: mov    rax,QWORD PTR [r14]
    0x21f55f5: mov    esi,0x1
    0x21f55fa: mov    rdi,r14
    0x21f55fd: call   QWORD PTR [rax+0xe8]
    0x21f5603: mov    rdi,rbx
    0x21f5606: mov    rsi,rax
    0x21f5609: call   1f6fe60 <GameCore::Definition::District_BuildChargeProduction::SetDistrictType(char const*)@plt>
    0x21f560e: mov    rax,QWORD PTR [r14]
    0x21f5611: mov    esi,0x2
    0x21f5616: mov    rdi,r14
    0x21f5619: call   QWORD PTR [rax+0xf8]
    0x21f561f: mov    rdi,rbx
    0x21f5622: mov    esi,eax
    0x21f5624: call   1ed72f0 <GameCore::Definition::District_BuildChargeProduction::SetPercentProductionPerCharge(int)@plt>
    0x21f5629: mov    rax,QWORD PTR [r14]
    0x21f562c: mov    esi,0x3
    0x21f5631: mov    rdi,r14
    0x21f5634: call   QWORD PTR [rax+0xe8]
    0x21f563a: mov    rdi,rbx
    0x21f563d: mov    rsi,rax
    0x21f5640: call   1ee99e0 <GameCore::Definition::District_BuildChargeProduction::SetUnitType(char const*)@plt>
    0x21f5645: mov    rax,rbx
    0x21f5648: add    rsp,0x8
    0x21f564c: pop    rbx
    0x21f564d: pop    r14
    0x21f564f: ret
    0x21f5650: mov    r14,rax
    0x21f5653: mov    rdi,rbx
    0x21f5656: call   1e79f60 <operator delete(void*)@plt>
    0x21f565b: mov    rdi,r14
    0x21f565e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f55b0);
}

// XP2 pending 0x21f5670
const char * District_BuildChargeProductionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f5670: lea    rax,[rip+0xc445d2]        # 2e39c49 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4029>
    0x21f5677: ret
    */
    xp2::unimplemented(0x21f5670);
}

// XP2 pending 0x21f5680
const char * District_BuildChargeProductionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f5680: lea    rax,[rip+0xc445f7]        # 2e39c7e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x405e>
    0x21f5687: ret
    */
    xp2::unimplemented(0x21f5680);
}

} // namespace xp2::GameCore::Definition
