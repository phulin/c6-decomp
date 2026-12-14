#include "xp2/GameCore/Definition/District_TradeRouteYieldCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f5ab0
GameCore::Definition::District_TradeRouteYield * District_TradeRouteYieldCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f5ab0: push   r14
    0x21f5ab2: push   rbx
    0x21f5ab3: push   rax
    0x21f5ab4: mov    r14,rdi
    0x21f5ab7: mov    edi,0x48
    0x21f5abc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f5ac1: mov    rbx,rax
    0x21f5ac4: xorps  xmm0,xmm0
    0x21f5ac7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f5acb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f5acf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f5ad3: movaps XMMWORD PTR [rbx],xmm0
    0x21f5ad6: mov    QWORD PTR [rbx+0x40],0x0
    0x21f5ade: mov    rdi,rbx
    0x21f5ae1: call   1f19680 <GameCore::Definition::District_TradeRouteYield::District_TradeRouteYield()@plt>
    0x21f5ae6: mov    rax,QWORD PTR [r14]
    0x21f5ae9: xor    esi,esi
    0x21f5aeb: mov    rdi,r14
    0x21f5aee: call   QWORD PTR [rax+0xf8]
    0x21f5af4: mov    rdi,rbx
    0x21f5af7: mov    esi,eax
    0x21f5af9: call   1f86960 <GameCore::Definition::District_TradeRouteYield::SetDatabaseRowId(int)@plt>
    0x21f5afe: mov    rax,QWORD PTR [r14]
    0x21f5b01: mov    esi,0x1
    0x21f5b06: mov    rdi,r14
    0x21f5b09: call   QWORD PTR [rax+0xe8]
    0x21f5b0f: mov    rdi,rbx
    0x21f5b12: mov    rsi,rax
    0x21f5b15: call   1ecf840 <GameCore::Definition::District_TradeRouteYield::SetDistrictType(char const*)@plt>
    0x21f5b1a: mov    rax,QWORD PTR [r14]
    0x21f5b1d: mov    esi,0x2
    0x21f5b22: mov    rdi,r14
    0x21f5b25: call   QWORD PTR [rax+0x118]
    0x21f5b2b: mov    rdi,rbx
    0x21f5b2e: call   1ef2c50 <GameCore::Definition::District_TradeRouteYield::SetYieldChangeAsDomesticDestination(float)@plt>
    0x21f5b33: mov    rax,QWORD PTR [r14]
    0x21f5b36: mov    esi,0x3
    0x21f5b3b: mov    rdi,r14
    0x21f5b3e: call   QWORD PTR [rax+0x118]
    0x21f5b44: mov    rdi,rbx
    0x21f5b47: call   1ebd300 <GameCore::Definition::District_TradeRouteYield::SetYieldChangeAsInternationalDestination(float)@plt>
    0x21f5b4c: mov    rax,QWORD PTR [r14]
    0x21f5b4f: mov    esi,0x4
    0x21f5b54: mov    rdi,r14
    0x21f5b57: call   QWORD PTR [rax+0x118]
    0x21f5b5d: mov    rdi,rbx
    0x21f5b60: call   1e0c660 <GameCore::Definition::District_TradeRouteYield::SetYieldChangeAsOrigin(float)@plt>
    0x21f5b65: mov    rax,QWORD PTR [r14]
    0x21f5b68: mov    esi,0x5
    0x21f5b6d: mov    rdi,r14
    0x21f5b70: call   QWORD PTR [rax+0xe8]
    0x21f5b76: mov    rdi,rbx
    0x21f5b79: mov    rsi,rax
    0x21f5b7c: call   1efb140 <GameCore::Definition::District_TradeRouteYield::SetYieldType(char const*)@plt>
    0x21f5b81: mov    rax,rbx
    0x21f5b84: add    rsp,0x8
    0x21f5b88: pop    rbx
    0x21f5b89: pop    r14
    0x21f5b8b: ret
    0x21f5b8c: mov    r14,rax
    0x21f5b8f: mov    rdi,rbx
    0x21f5b92: call   1e79f60 <operator delete(void*)@plt>
    0x21f5b97: mov    rdi,r14
    0x21f5b9a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f5ab0);
}

// XP2 pending 0x21f5ba0
const char * District_TradeRouteYieldCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f5ba0: lea    rax,[rip+0xc4432e]        # 2e39ed5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x42b5>
    0x21f5ba7: ret
    */
    xp2::unimplemented(0x21f5ba0);
}

// XP2 pending 0x21f5bb0
const char * District_TradeRouteYieldCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f5bb0: lea    rax,[rip+0xc4434d]        # 2e39f04 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x42e4>
    0x21f5bb7: ret
    */
    xp2::unimplemented(0x21f5bb0);
}

} // namespace xp2::GameCore::Definition
