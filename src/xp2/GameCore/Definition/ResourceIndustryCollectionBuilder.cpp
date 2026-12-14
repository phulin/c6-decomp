#include "xp2/GameCore/Definition/ResourceIndustryCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2215860
GameCore::Definition::ResourceIndustry * ResourceIndustryCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2215860: push   r14
    0x2215862: push   rbx
    0x2215863: push   rax
    0x2215864: mov    r14,rdi
    0x2215867: mov    edi,0x48
    0x221586c: call   1e72570 <operator new(unsigned long)@plt>
    0x2215871: mov    rbx,rax
    0x2215874: xorps  xmm0,xmm0
    0x2215877: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221587b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221587f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2215883: movaps XMMWORD PTR [rbx],xmm0
    0x2215886: mov    QWORD PTR [rbx+0x40],0x0
    0x221588e: mov    rdi,rbx
    0x2215891: call   1f7b6f0 <GameCore::Definition::ResourceIndustry::ResourceIndustry()@plt>
    0x2215896: mov    rax,QWORD PTR [r14]
    0x2215899: xor    esi,esi
    0x221589b: mov    rdi,r14
    0x221589e: call   QWORD PTR [rax+0xf8]
    0x22158a4: mov    rdi,rbx
    0x22158a7: mov    esi,eax
    0x22158a9: call   1f7ff00 <GameCore::Definition::ResourceIndustry::SetDatabaseRowId(int)@plt>
    0x22158ae: mov    rax,QWORD PTR [r14]
    0x22158b1: mov    esi,0x1
    0x22158b6: mov    rdi,r14
    0x22158b9: call   QWORD PTR [rax+0xd0]
    0x22158bf: cmp    eax,0x5
    0x22158c2: jne    22158cb
    0x22158c4: xor    esi,esi
    0x22158c6: mov    rdi,rbx
    0x22158c9: jmp    22158e2
    0x22158cb: mov    rax,QWORD PTR [r14]
    0x22158ce: mov    esi,0x1
    0x22158d3: mov    rdi,r14
    0x22158d6: call   QWORD PTR [rax+0xe8]
    0x22158dc: mov    rdi,rbx
    0x22158df: mov    rsi,rax
    0x22158e2: call   1e38da0 <GameCore::Definition::ResourceIndustry::SetResourceEffect(char const*)@plt>
    0x22158e7: mov    rax,QWORD PTR [r14]
    0x22158ea: mov    esi,0x2
    0x22158ef: mov    rdi,r14
    0x22158f2: call   QWORD PTR [rax+0xd0]
    0x22158f8: cmp    eax,0x5
    0x22158fb: jne    2215904
    0x22158fd: xor    esi,esi
    0x22158ff: mov    rdi,rbx
    0x2215902: jmp    221591b
    0x2215904: mov    rax,QWORD PTR [r14]
    0x2215907: mov    esi,0x2
    0x221590c: mov    rdi,r14
    0x221590f: call   QWORD PTR [rax+0xe8]
    0x2215915: mov    rdi,rbx
    0x2215918: mov    rsi,rax
    0x221591b: call   1f1c6c0 <GameCore::Definition::ResourceIndustry::SetResourceEffectTExt(char const*)@plt>
    0x2215920: mov    rax,QWORD PTR [r14]
    0x2215923: mov    esi,0x3
    0x2215928: mov    rdi,r14
    0x221592b: call   QWORD PTR [rax+0xe8]
    0x2215931: mov    rdi,rbx
    0x2215934: mov    rsi,rax
    0x2215937: call   1ed54e0 <GameCore::Definition::ResourceIndustry::SetResourceType(char const*)@plt>
    0x221593c: mov    rax,rbx
    0x221593f: add    rsp,0x8
    0x2215943: pop    rbx
    0x2215944: pop    r14
    0x2215946: ret
    0x2215947: mov    r14,rax
    0x221594a: mov    rdi,rbx
    0x221594d: call   1e79f60 <operator delete(void*)@plt>
    0x2215952: mov    rdi,r14
    0x2215955: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2215860);
}

// XP2 pending 0x2215960
const char * ResourceIndustryCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2215960: lea    rax,[rip+0xc2b01d]        # 2e40984 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xad64>
    0x2215967: ret
    */
    xp2::unimplemented(0x2215960);
}

// XP2 pending 0x2215970
const char * ResourceIndustryCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2215970: lea    rax,[rip+0xc2b035]        # 2e409ac <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xad8c>
    0x2215977: ret
    */
    xp2::unimplemented(0x2215970);
}

} // namespace xp2::GameCore::Definition
