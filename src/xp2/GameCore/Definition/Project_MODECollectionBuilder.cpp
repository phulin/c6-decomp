#include "xp2/GameCore/Definition/Project_MODECollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2206ca0
GameCore::Definition::Project_MODE * Project_MODECollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2206ca0: push   r14
    0x2206ca2: push   rbx
    0x2206ca3: push   rax
    0x2206ca4: mov    rbx,rdi
    0x2206ca7: mov    edi,0x50
    0x2206cac: call   1e72570 <operator new(unsigned long)@plt>
    0x2206cb1: mov    r14,rax
    0x2206cb4: xorps  xmm0,xmm0
    0x2206cb7: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2206cbc: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2206cc1: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2206cc6: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2206ccb: movaps XMMWORD PTR [r14],xmm0
    0x2206ccf: mov    rdi,r14
    0x2206cd2: call   1f34810 <GameCore::Definition::Project_MODE::Project_MODE()@plt>
    0x2206cd7: mov    rax,QWORD PTR [rbx]
    0x2206cda: xor    esi,esi
    0x2206cdc: mov    rdi,rbx
    0x2206cdf: call   QWORD PTR [rax+0xf8]
    0x2206ce5: mov    rdi,r14
    0x2206ce8: mov    esi,eax
    0x2206cea: call   1f52980 <GameCore::Definition::Project_MODE::SetDatabaseRowId(int)@plt>
    0x2206cef: mov    rax,QWORD PTR [rbx]
    0x2206cf2: mov    esi,0x1
    0x2206cf7: mov    rdi,rbx
    0x2206cfa: call   QWORD PTR [rax+0xd0]
    0x2206d00: cmp    eax,0x5
    0x2206d03: jne    2206d0c
    0x2206d05: xor    esi,esi
    0x2206d07: mov    rdi,r14
    0x2206d0a: jmp    2206d23
    0x2206d0c: mov    rax,QWORD PTR [rbx]
    0x2206d0f: mov    esi,0x1
    0x2206d14: mov    rdi,rbx
    0x2206d17: call   QWORD PTR [rax+0xe8]
    0x2206d1d: mov    rdi,r14
    0x2206d20: mov    rsi,rax
    0x2206d23: call   1f919a0 <GameCore::Definition::Project_MODE::SetPrereqImprovement(char const*)@plt>
    0x2206d28: mov    rax,QWORD PTR [rbx]
    0x2206d2b: mov    esi,0x2
    0x2206d30: mov    rdi,rbx
    0x2206d33: call   QWORD PTR [rax+0xe8]
    0x2206d39: mov    rdi,r14
    0x2206d3c: mov    rsi,rax
    0x2206d3f: call   1e3ef60 <GameCore::Definition::Project_MODE::SetProjectType(char const*)@plt>
    0x2206d44: mov    rax,QWORD PTR [rbx]
    0x2206d47: mov    esi,0x3
    0x2206d4c: mov    rdi,rbx
    0x2206d4f: call   QWORD PTR [rax+0xd0]
    0x2206d55: cmp    eax,0x5
    0x2206d58: jne    2206d61
    0x2206d5a: xor    esi,esi
    0x2206d5c: mov    rdi,r14
    0x2206d5f: jmp    2206d78
    0x2206d61: mov    rax,QWORD PTR [rbx]
    0x2206d64: mov    esi,0x3
    0x2206d69: mov    rdi,rbx
    0x2206d6c: call   QWORD PTR [rax+0xe8]
    0x2206d72: mov    rdi,r14
    0x2206d75: mov    rsi,rax
    0x2206d78: call   1f762d0 <GameCore::Definition::Project_MODE::SetResourceType(char const*)@plt>
    0x2206d7d: mov    rax,r14
    0x2206d80: add    rsp,0x8
    0x2206d84: pop    rbx
    0x2206d85: pop    r14
    0x2206d87: ret
    0x2206d88: mov    rbx,rax
    0x2206d8b: mov    rdi,r14
    0x2206d8e: call   1e79f60 <operator delete(void*)@plt>
    0x2206d93: mov    rdi,rbx
    0x2206d96: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2206ca0);
}

// XP2 pending 0x2206da0
const char * Project_MODECollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2206da0: lea    rax,[rip+0xc386b9]        # 2e3f460 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9840>
    0x2206da7: ret
    */
    xp2::unimplemented(0x2206da0);
}

// XP2 pending 0x2206db0
const char * Project_MODECollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2206db0: lea    rax,[rip+0xc386cc]        # 2e3f483 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9863>
    0x2206db7: ret
    */
    xp2::unimplemented(0x2206db0);
}

} // namespace xp2::GameCore::Definition
