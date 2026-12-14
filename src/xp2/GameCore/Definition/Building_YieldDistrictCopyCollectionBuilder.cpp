#include "xp2/GameCore/Definition/Building_YieldDistrictCopyCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ee950
GameCore::Definition::Building_YieldDistrictCopy * Building_YieldDistrictCopyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ee950: push   r14
    0x21ee952: push   rbx
    0x21ee953: push   rax
    0x21ee954: mov    r14,rdi
    0x21ee957: mov    edi,0x48
    0x21ee95c: call   1e72570 <operator new(unsigned long)@plt>
    0x21ee961: mov    rbx,rax
    0x21ee964: xorps  xmm0,xmm0
    0x21ee967: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21ee96b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21ee96f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21ee973: movaps XMMWORD PTR [rbx],xmm0
    0x21ee976: mov    QWORD PTR [rbx+0x40],0x0
    0x21ee97e: mov    rdi,rbx
    0x21ee981: call   1f41e10 <GameCore::Definition::Building_YieldDistrictCopy::Building_YieldDistrictCopy()@plt>
    0x21ee986: mov    rax,QWORD PTR [r14]
    0x21ee989: xor    esi,esi
    0x21ee98b: mov    rdi,r14
    0x21ee98e: call   QWORD PTR [rax+0xf8]
    0x21ee994: mov    rdi,rbx
    0x21ee997: mov    esi,eax
    0x21ee999: call   1fab0a0 <GameCore::Definition::Building_YieldDistrictCopy::SetDatabaseRowId(int)@plt>
    0x21ee99e: mov    rax,QWORD PTR [r14]
    0x21ee9a1: mov    esi,0x1
    0x21ee9a6: mov    rdi,r14
    0x21ee9a9: call   QWORD PTR [rax+0xe8]
    0x21ee9af: mov    rdi,rbx
    0x21ee9b2: mov    rsi,rax
    0x21ee9b5: call   1e73080 <GameCore::Definition::Building_YieldDistrictCopy::SetBuildingType(char const*)@plt>
    0x21ee9ba: mov    rax,QWORD PTR [r14]
    0x21ee9bd: mov    esi,0x2
    0x21ee9c2: mov    rdi,r14
    0x21ee9c5: call   QWORD PTR [rax+0xe8]
    0x21ee9cb: mov    rdi,rbx
    0x21ee9ce: mov    rsi,rax
    0x21ee9d1: call   1e23350 <GameCore::Definition::Building_YieldDistrictCopy::SetNewYieldType(char const*)@plt>
    0x21ee9d6: mov    rax,QWORD PTR [r14]
    0x21ee9d9: mov    esi,0x3
    0x21ee9de: mov    rdi,r14
    0x21ee9e1: call   QWORD PTR [rax+0xe8]
    0x21ee9e7: mov    rdi,rbx
    0x21ee9ea: mov    rsi,rax
    0x21ee9ed: call   1ef9890 <GameCore::Definition::Building_YieldDistrictCopy::SetOldYieldType(char const*)@plt>
    0x21ee9f2: mov    rax,rbx
    0x21ee9f5: add    rsp,0x8
    0x21ee9f9: pop    rbx
    0x21ee9fa: pop    r14
    0x21ee9fc: ret
    0x21ee9fd: mov    r14,rax
    0x21eea00: mov    rdi,rbx
    0x21eea03: call   1e79f60 <operator delete(void*)@plt>
    0x21eea08: mov    rdi,r14
    0x21eea0b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ee950);
}

// XP2 pending 0x21eea10
const char * Building_YieldDistrictCopyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21eea10: lea    rax,[rip+0xc491fc]        # 2e37c13 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ff3>
    0x21eea17: ret
    */
    xp2::unimplemented(0x21eea10);
}

// XP2 pending 0x21eea20
const char * Building_YieldDistrictCopyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21eea20: lea    rax,[rip+0xc4921e]        # 2e37c45 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2025>
    0x21eea27: ret
    */
    xp2::unimplemented(0x21eea20);
}

} // namespace xp2::GameCore::Definition
