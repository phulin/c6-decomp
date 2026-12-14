#include "xp2/GameCore/Definition/Building_YieldPerEraCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21eeae0
GameCore::Definition::Building_YieldPerEra * Building_YieldPerEraCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21eeae0: push   r14
    0x21eeae2: push   rbx
    0x21eeae3: push   rax
    0x21eeae4: mov    r14,rdi
    0x21eeae7: mov    edi,0x38
    0x21eeaec: call   1e72570 <operator new(unsigned long)@plt>
    0x21eeaf1: mov    rbx,rax
    0x21eeaf4: xorps  xmm0,xmm0
    0x21eeaf7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21eeafb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21eeaff: movaps XMMWORD PTR [rbx],xmm0
    0x21eeb02: mov    QWORD PTR [rbx+0x30],0x0
    0x21eeb0a: mov    rdi,rbx
    0x21eeb0d: call   1eb29a0 <GameCore::Definition::Building_YieldPerEra::Building_YieldPerEra()@plt>
    0x21eeb12: mov    rax,QWORD PTR [r14]
    0x21eeb15: xor    esi,esi
    0x21eeb17: mov    rdi,r14
    0x21eeb1a: call   QWORD PTR [rax+0xf8]
    0x21eeb20: mov    rdi,rbx
    0x21eeb23: mov    esi,eax
    0x21eeb25: call   1f8c930 <GameCore::Definition::Building_YieldPerEra::SetDatabaseRowId(int)@plt>
    0x21eeb2a: mov    rax,QWORD PTR [r14]
    0x21eeb2d: mov    esi,0x1
    0x21eeb32: mov    rdi,r14
    0x21eeb35: call   QWORD PTR [rax+0xe8]
    0x21eeb3b: mov    rdi,rbx
    0x21eeb3e: mov    rsi,rax
    0x21eeb41: call   1f1f480 <GameCore::Definition::Building_YieldPerEra::SetBuildingType(char const*)@plt>
    0x21eeb46: mov    rax,QWORD PTR [r14]
    0x21eeb49: mov    esi,0x2
    0x21eeb4e: mov    rdi,r14
    0x21eeb51: call   QWORD PTR [rax+0xf8]
    0x21eeb57: mov    rdi,rbx
    0x21eeb5a: mov    esi,eax
    0x21eeb5c: call   1f14d20 <GameCore::Definition::Building_YieldPerEra::SetYieldChange(int)@plt>
    0x21eeb61: mov    rax,QWORD PTR [r14]
    0x21eeb64: mov    esi,0x3
    0x21eeb69: mov    rdi,r14
    0x21eeb6c: call   QWORD PTR [rax+0xe8]
    0x21eeb72: mov    rdi,rbx
    0x21eeb75: mov    rsi,rax
    0x21eeb78: call   1f2c2a0 <GameCore::Definition::Building_YieldPerEra::SetYieldType(char const*)@plt>
    0x21eeb7d: mov    rax,rbx
    0x21eeb80: add    rsp,0x8
    0x21eeb84: pop    rbx
    0x21eeb85: pop    r14
    0x21eeb87: ret
    0x21eeb88: mov    r14,rax
    0x21eeb8b: mov    rdi,rbx
    0x21eeb8e: call   1e79f60 <operator delete(void*)@plt>
    0x21eeb93: mov    rdi,r14
    0x21eeb96: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eeae0);
}

// XP2 pending 0x21eeba0
const char * Building_YieldPerEraCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21eeba0: lea    rax,[rip+0xc49106]        # 2e37cad <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x208d>
    0x21eeba7: ret
    */
    xp2::unimplemented(0x21eeba0);
}

// XP2 pending 0x21eebb0
const char * Building_YieldPerEraCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21eebb0: lea    rax,[rip+0xc49121]        # 2e37cd8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x20b8>
    0x21eebb7: ret
    */
    xp2::unimplemented(0x21eebb0);
}

} // namespace xp2::GameCore::Definition
