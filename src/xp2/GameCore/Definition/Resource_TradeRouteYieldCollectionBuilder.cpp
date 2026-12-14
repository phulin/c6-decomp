#include "xp2/GameCore/Definition/Resource_TradeRouteYieldCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2216540
GameCore::Definition::Resource_TradeRouteYield * Resource_TradeRouteYieldCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2216540: push   r14
    0x2216542: push   rbx
    0x2216543: push   rax
    0x2216544: mov    r14,rdi
    0x2216547: mov    edi,0x38
    0x221654c: call   1e72570 <operator new(unsigned long)@plt>
    0x2216551: mov    rbx,rax
    0x2216554: xorps  xmm0,xmm0
    0x2216557: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221655b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221655f: movaps XMMWORD PTR [rbx],xmm0
    0x2216562: mov    QWORD PTR [rbx+0x30],0x0
    0x221656a: mov    rdi,rbx
    0x221656d: call   1f465f0 <GameCore::Definition::Resource_TradeRouteYield::Resource_TradeRouteYield()@plt>
    0x2216572: mov    rax,QWORD PTR [r14]
    0x2216575: xor    esi,esi
    0x2216577: mov    rdi,r14
    0x221657a: call   QWORD PTR [rax+0xf8]
    0x2216580: mov    rdi,rbx
    0x2216583: mov    esi,eax
    0x2216585: call   1eed5b0 <GameCore::Definition::Resource_TradeRouteYield::SetDatabaseRowId(int)@plt>
    0x221658a: mov    rax,QWORD PTR [r14]
    0x221658d: mov    esi,0x1
    0x2216592: mov    rdi,r14
    0x2216595: call   QWORD PTR [rax+0xe8]
    0x221659b: mov    rdi,rbx
    0x221659e: mov    rsi,rax
    0x22165a1: call   1e85770 <GameCore::Definition::Resource_TradeRouteYield::SetResourceType(char const*)@plt>
    0x22165a6: mov    rax,QWORD PTR [r14]
    0x22165a9: mov    esi,0x2
    0x22165ae: mov    rdi,r14
    0x22165b1: call   QWORD PTR [rax+0xf8]
    0x22165b7: mov    rdi,rbx
    0x22165ba: mov    esi,eax
    0x22165bc: call   1ed33a0 <GameCore::Definition::Resource_TradeRouteYield::SetYieldChange(int)@plt>
    0x22165c1: mov    rax,QWORD PTR [r14]
    0x22165c4: mov    esi,0x3
    0x22165c9: mov    rdi,r14
    0x22165cc: call   QWORD PTR [rax+0xe8]
    0x22165d2: mov    rdi,rbx
    0x22165d5: mov    rsi,rax
    0x22165d8: call   1ec9ac0 <GameCore::Definition::Resource_TradeRouteYield::SetYieldType(char const*)@plt>
    0x22165dd: mov    rax,rbx
    0x22165e0: add    rsp,0x8
    0x22165e4: pop    rbx
    0x22165e5: pop    r14
    0x22165e7: ret
    0x22165e8: mov    r14,rax
    0x22165eb: mov    rdi,rbx
    0x22165ee: call   1e79f60 <operator delete(void*)@plt>
    0x22165f3: mov    rdi,r14
    0x22165f6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2216540);
}

// XP2 pending 0x2216600
const char * Resource_TradeRouteYieldCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2216600: lea    rax,[rip+0xc2a7ba]        # 2e40dc1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb1a1>
    0x2216607: ret
    */
    xp2::unimplemented(0x2216600);
}

// XP2 pending 0x2216610
const char * Resource_TradeRouteYieldCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2216610: lea    rax,[rip+0xc2a7d9]        # 2e40df0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb1d0>
    0x2216617: ret
    */
    xp2::unimplemented(0x2216610);
}

} // namespace xp2::GameCore::Definition
