#include "xp2/GameCore/Definition/Resource_YieldChangeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2216760
GameCore::Definition::Resource_YieldChange * Resource_YieldChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2216760: push   r14
    0x2216762: push   rbx
    0x2216763: push   rax
    0x2216764: mov    r14,rdi
    0x2216767: mov    edi,0x38
    0x221676c: call   1e72570 <operator new(unsigned long)@plt>
    0x2216771: mov    rbx,rax
    0x2216774: xorps  xmm0,xmm0
    0x2216777: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221677b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221677f: movaps XMMWORD PTR [rbx],xmm0
    0x2216782: mov    QWORD PTR [rbx+0x30],0x0
    0x221678a: mov    rdi,rbx
    0x221678d: call   1e02160 <GameCore::Definition::Resource_YieldChange::Resource_YieldChange()@plt>
    0x2216792: mov    rax,QWORD PTR [r14]
    0x2216795: xor    esi,esi
    0x2216797: mov    rdi,r14
    0x221679a: call   QWORD PTR [rax+0xf8]
    0x22167a0: mov    rdi,rbx
    0x22167a3: mov    esi,eax
    0x22167a5: call   1e544d0 <GameCore::Definition::Resource_YieldChange::SetDatabaseRowId(int)@plt>
    0x22167aa: mov    rax,QWORD PTR [r14]
    0x22167ad: mov    esi,0x1
    0x22167b2: mov    rdi,r14
    0x22167b5: call   QWORD PTR [rax+0xe8]
    0x22167bb: mov    rdi,rbx
    0x22167be: mov    rsi,rax
    0x22167c1: call   1f36d70 <GameCore::Definition::Resource_YieldChange::SetResourceType(char const*)@plt>
    0x22167c6: mov    rax,QWORD PTR [r14]
    0x22167c9: mov    esi,0x2
    0x22167ce: mov    rdi,r14
    0x22167d1: call   QWORD PTR [rax+0xf8]
    0x22167d7: mov    rdi,rbx
    0x22167da: mov    esi,eax
    0x22167dc: call   1f0c670 <GameCore::Definition::Resource_YieldChange::SetYieldChange(int)@plt>
    0x22167e1: mov    rax,QWORD PTR [r14]
    0x22167e4: mov    esi,0x3
    0x22167e9: mov    rdi,r14
    0x22167ec: call   QWORD PTR [rax+0xe8]
    0x22167f2: mov    rdi,rbx
    0x22167f5: mov    rsi,rax
    0x22167f8: call   1eb6910 <GameCore::Definition::Resource_YieldChange::SetYieldType(char const*)@plt>
    0x22167fd: mov    rax,rbx
    0x2216800: add    rsp,0x8
    0x2216804: pop    rbx
    0x2216805: pop    r14
    0x2216807: ret
    0x2216808: mov    r14,rax
    0x221680b: mov    rdi,rbx
    0x221680e: call   1e79f60 <operator delete(void*)@plt>
    0x2216813: mov    rdi,r14
    0x2216816: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2216760);
}

// XP2 pending 0x2216820
const char * Resource_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2216820: lea    rax,[rip+0xc2a6a9]        # 2e40ed0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb2b0>
    0x2216827: ret
    */
    xp2::unimplemented(0x2216820);
}

// XP2 pending 0x2216830
const char * Resource_YieldChangeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2216830: lea    rax,[rip+0xc2a6c4]        # 2e40efb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb2db>
    0x2216837: ret
    */
    xp2::unimplemented(0x2216830);
}

} // namespace xp2::GameCore::Definition
