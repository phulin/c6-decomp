#include "xp2/GameCore/Definition/Feature_FloodplainCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f9390
GameCore::Definition::Feature_Floodplain * Feature_FloodplainCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f9390: push   r14
    0x21f9392: push   rbx
    0x21f9393: push   rax
    0x21f9394: mov    r14,rdi
    0x21f9397: mov    edi,0x28
    0x21f939c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f93a1: mov    rbx,rax
    0x21f93a4: xorps  xmm0,xmm0
    0x21f93a7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f93ab: movaps XMMWORD PTR [rbx],xmm0
    0x21f93ae: mov    QWORD PTR [rbx+0x20],0x0
    0x21f93b6: mov    rdi,rbx
    0x21f93b9: call   1e9de60 <GameCore::Definition::Feature_Floodplain::Feature_Floodplain()@plt>
    0x21f93be: mov    rax,QWORD PTR [r14]
    0x21f93c1: xor    esi,esi
    0x21f93c3: mov    rdi,r14
    0x21f93c6: call   QWORD PTR [rax+0xf8]
    0x21f93cc: mov    rdi,rbx
    0x21f93cf: mov    esi,eax
    0x21f93d1: call   1e01180 <GameCore::Definition::Feature_Floodplain::SetDatabaseRowId(int)@plt>
    0x21f93d6: mov    rax,QWORD PTR [r14]
    0x21f93d9: mov    esi,0x1
    0x21f93de: mov    rdi,r14
    0x21f93e1: call   QWORD PTR [rax+0xe8]
    0x21f93e7: mov    rdi,rbx
    0x21f93ea: mov    rsi,rax
    0x21f93ed: call   1e5b9a0 <GameCore::Definition::Feature_Floodplain::SetFeatureType(char const*)@plt>
    0x21f93f2: mov    rax,rbx
    0x21f93f5: add    rsp,0x8
    0x21f93f9: pop    rbx
    0x21f93fa: pop    r14
    0x21f93fc: ret
    0x21f93fd: mov    r14,rax
    0x21f9400: mov    rdi,rbx
    0x21f9403: call   1e79f60 <operator delete(void*)@plt>
    0x21f9408: mov    rdi,r14
    0x21f940b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f9390);
}

// XP2 pending 0x21f9410
const char * Feature_FloodplainCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f9410: lea    rax,[rip+0xc41a4b]        # 2e3ae62 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5242>
    0x21f9417: ret
    */
    xp2::unimplemented(0x21f9410);
}

// XP2 pending 0x21f9420
const char * Feature_FloodplainCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f9420: lea    rax,[rip+0xc41a64]        # 2e3ae8b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x526b>
    0x21f9427: ret
    */
    xp2::unimplemented(0x21f9420);
}

} // namespace xp2::GameCore::Definition
