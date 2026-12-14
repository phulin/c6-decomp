#include "xp2/GameCore/Definition/YieldCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221f850
GameCore::Definition::Yield * YieldCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221f850: push   r14
    0x221f852: push   rbx
    0x221f853: push   rax
    0x221f854: mov    r14,rdi
    0x221f857: mov    edi,0xa0
    0x221f85c: call   1e72570 <operator new(unsigned long)@plt>
    0x221f861: mov    rbx,rax
    0x221f864: xorps  xmm0,xmm0
    0x221f867: movaps XMMWORD PTR [rbx+0x90],xmm0
    0x221f86e: movaps XMMWORD PTR [rbx+0x80],xmm0
    0x221f875: movaps XMMWORD PTR [rbx+0x70],xmm0
    0x221f879: movaps XMMWORD PTR [rbx+0x60],xmm0
    0x221f87d: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x221f881: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x221f885: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221f889: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221f88d: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221f891: movaps XMMWORD PTR [rbx],xmm0
    0x221f894: mov    rdi,rbx
    0x221f897: call   1f3ce50 <GameCore::Definition::Yield::Yield()@plt>
    0x221f89c: mov    rax,QWORD PTR [r14]
    0x221f89f: xor    esi,esi
    0x221f8a1: mov    rdi,r14
    0x221f8a4: call   QWORD PTR [rax+0xf8]
    0x221f8aa: mov    rdi,rbx
    0x221f8ad: mov    esi,eax
    0x221f8af: call   1f9e0e0 <GameCore::Definition::Yield::SetDatabaseRowId(int)@plt>
    0x221f8b4: mov    rax,QWORD PTR [r14]
    0x221f8b7: mov    esi,0x1
    0x221f8bc: mov    rdi,r14
    0x221f8bf: call   QWORD PTR [rax+0x118]
    0x221f8c5: mov    rdi,rbx
    0x221f8c8: call   1f89bd0 <GameCore::Definition::Yield::SetDefaultValue(float)@plt>
    0x221f8cd: mov    rax,QWORD PTR [r14]
    0x221f8d0: mov    esi,0x2
    0x221f8d5: mov    rdi,r14
    0x221f8d8: call   QWORD PTR [rax+0xe8]
    0x221f8de: mov    rdi,rbx
    0x221f8e1: mov    rsi,rax
    0x221f8e4: call   1f7bf30 <GameCore::Definition::Yield::SetIconString(char const*)@plt>
    0x221f8e9: mov    rax,QWORD PTR [r14]
    0x221f8ec: mov    esi,0x3
    0x221f8f1: mov    rdi,r14
    0x221f8f4: call   QWORD PTR [rax+0xe8]
    0x221f8fa: mov    rdi,rbx
    0x221f8fd: mov    rsi,rax
    0x221f900: call   1edb5d0 <GameCore::Definition::Yield::SetName(char const*)@plt>
    0x221f905: mov    rax,QWORD PTR [r14]
    0x221f908: mov    esi,0x4
    0x221f90d: mov    rdi,r14
    0x221f910: call   QWORD PTR [rax+0x118]
    0x221f916: mov    rdi,rbx
    0x221f919: call   1e41cb0 <GameCore::Definition::Yield::SetOccupiedCityChange(float)@plt>
    0x221f91e: mov    rax,QWORD PTR [r14]
    0x221f921: mov    esi,0x5
    0x221f926: mov    rdi,r14
    0x221f929: call   QWORD PTR [rax+0xe8]
    0x221f92f: mov    rdi,rbx
    0x221f932: mov    rsi,rax
    0x221f935: call   1e4dd90 <GameCore::Definition::Yield::SetYieldType(char const*)@plt>
    0x221f93a: mov    rax,rbx
    0x221f93d: add    rsp,0x8
    0x221f941: pop    rbx
    0x221f942: pop    r14
    0x221f944: ret
    0x221f945: mov    r14,rax
    0x221f948: mov    rdi,rbx
    0x221f94b: call   1e79f60 <operator delete(void*)@plt>
    0x221f950: mov    rdi,r14
    0x221f953: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221f850);
}

// XP2 pending 0x221f960
const char * YieldCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221f960: lea    rax,[rip+0xc241fd]        # 2e43b64 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdf44>
    0x221f967: ret
    */
    xp2::unimplemented(0x221f960);
}

// XP2 pending 0x221f970
const char * YieldCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221f970: lea    rax,[rip+0xc24209]        # 2e43b80 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdf60>
    0x221f977: ret
    */
    xp2::unimplemented(0x221f970);
}

} // namespace xp2::GameCore::Definition
