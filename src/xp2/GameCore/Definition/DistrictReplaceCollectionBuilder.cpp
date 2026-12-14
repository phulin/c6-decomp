#include "xp2/GameCore/Definition/DistrictReplaceCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f5380
GameCore::Definition::DistrictReplace * DistrictReplaceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f5380: push   r14
    0x21f5382: push   rbx
    0x21f5383: push   rax
    0x21f5384: mov    r14,rdi
    0x21f5387: mov    edi,0x40
    0x21f538c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f5391: mov    rbx,rax
    0x21f5394: xorps  xmm0,xmm0
    0x21f5397: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f539b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f539f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f53a3: movaps XMMWORD PTR [rbx],xmm0
    0x21f53a6: mov    rdi,rbx
    0x21f53a9: call   1e73b10 <GameCore::Definition::DistrictReplace::DistrictReplace()@plt>
    0x21f53ae: mov    rax,QWORD PTR [r14]
    0x21f53b1: xor    esi,esi
    0x21f53b3: mov    rdi,r14
    0x21f53b6: call   QWORD PTR [rax+0xf8]
    0x21f53bc: mov    rdi,rbx
    0x21f53bf: mov    esi,eax
    0x21f53c1: call   1f31350 <GameCore::Definition::DistrictReplace::SetDatabaseRowId(int)@plt>
    0x21f53c6: mov    rax,QWORD PTR [r14]
    0x21f53c9: mov    esi,0x1
    0x21f53ce: mov    rdi,r14
    0x21f53d1: call   QWORD PTR [rax+0xe8]
    0x21f53d7: mov    rdi,rbx
    0x21f53da: mov    rsi,rax
    0x21f53dd: call   1fb1860 <GameCore::Definition::DistrictReplace::SetCivUniqueDistrictType(char const*)@plt>
    0x21f53e2: mov    rax,QWORD PTR [r14]
    0x21f53e5: mov    esi,0x2
    0x21f53ea: mov    rdi,r14
    0x21f53ed: call   QWORD PTR [rax+0xe8]
    0x21f53f3: mov    rdi,rbx
    0x21f53f6: mov    rsi,rax
    0x21f53f9: call   1e3e6b0 <GameCore::Definition::DistrictReplace::SetReplacesDistrictType(char const*)@plt>
    0x21f53fe: mov    rax,rbx
    0x21f5401: add    rsp,0x8
    0x21f5405: pop    rbx
    0x21f5406: pop    r14
    0x21f5408: ret
    0x21f5409: mov    r14,rax
    0x21f540c: mov    rdi,rbx
    0x21f540f: call   1e79f60 <operator delete(void*)@plt>
    0x21f5414: mov    rdi,r14
    0x21f5417: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f5380);
}

// XP2 pending 0x21f5420
const char * DistrictReplaceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f5420: lea    rax,[rip+0xc44720]        # 2e39b47 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3f27>
    0x21f5427: ret
    */
    xp2::unimplemented(0x21f5420);
}

// XP2 pending 0x21f5430
const char * DistrictReplaceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f5430: lea    rax,[rip+0xc44736]        # 2e39b6d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3f4d>
    0x21f5437: ret
    */
    xp2::unimplemented(0x21f5430);
}

} // namespace xp2::GameCore::Definition
