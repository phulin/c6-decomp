#include "xp2/GameCore/Definition/PrevailingWindCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2205c90
GameCore::Definition::PrevailingWind * PrevailingWindCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2205c90: push   r14
    0x2205c92: push   rbx
    0x2205c93: push   rax
    0x2205c94: mov    rbx,rdi
    0x2205c97: mov    edi,0x30
    0x2205c9c: call   1e72570 <operator new(unsigned long)@plt>
    0x2205ca1: mov    r14,rax
    0x2205ca4: xorps  xmm0,xmm0
    0x2205ca7: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2205cac: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2205cb1: movaps XMMWORD PTR [r14],xmm0
    0x2205cb5: mov    rdi,r14
    0x2205cb8: call   1e66450 <GameCore::Definition::PrevailingWind::PrevailingWind()@plt>
    0x2205cbd: mov    rax,QWORD PTR [rbx]
    0x2205cc0: xor    esi,esi
    0x2205cc2: mov    rdi,rbx
    0x2205cc5: call   QWORD PTR [rax+0xf8]
    0x2205ccb: mov    rdi,r14
    0x2205cce: mov    esi,eax
    0x2205cd0: call   1ebb7e0 <GameCore::Definition::PrevailingWind::SetDatabaseRowId(int)@plt>
    0x2205cd5: mov    rax,QWORD PTR [rbx]
    0x2205cd8: mov    esi,0x1
    0x2205cdd: mov    rdi,rbx
    0x2205ce0: call   QWORD PTR [rax+0xe8]
    0x2205ce6: mov    rdi,r14
    0x2205ce9: mov    rsi,rax
    0x2205cec: call   1f128c0 <GameCore::Definition::PrevailingWind::SetDirectionType(char const*)@plt>
    0x2205cf1: mov    rax,QWORD PTR [rbx]
    0x2205cf4: mov    esi,0x2
    0x2205cf9: mov    rdi,rbx
    0x2205cfc: call   QWORD PTR [rax+0xf8]
    0x2205d02: mov    rdi,r14
    0x2205d05: mov    esi,eax
    0x2205d07: call   1ec1070 <GameCore::Definition::PrevailingWind::SetMaximumLatitude(int)@plt>
    0x2205d0c: mov    rax,QWORD PTR [rbx]
    0x2205d0f: mov    esi,0x3
    0x2205d14: mov    rdi,rbx
    0x2205d17: call   QWORD PTR [rax+0xf8]
    0x2205d1d: mov    rdi,r14
    0x2205d20: mov    esi,eax
    0x2205d22: call   1e48f90 <GameCore::Definition::PrevailingWind::SetMinimumLatitude(int)@plt>
    0x2205d27: mov    rax,QWORD PTR [rbx]
    0x2205d2a: mov    esi,0x4
    0x2205d2f: mov    rdi,rbx
    0x2205d32: call   QWORD PTR [rax+0xf8]
    0x2205d38: mov    rdi,r14
    0x2205d3b: mov    esi,eax
    0x2205d3d: call   1f3b710 <GameCore::Definition::PrevailingWind::SetWeight(int)@plt>
    0x2205d42: mov    rax,r14
    0x2205d45: add    rsp,0x8
    0x2205d49: pop    rbx
    0x2205d4a: pop    r14
    0x2205d4c: ret
    0x2205d4d: mov    rbx,rax
    0x2205d50: mov    rdi,r14
    0x2205d53: call   1e79f60 <operator delete(void*)@plt>
    0x2205d58: mov    rdi,rbx
    0x2205d5b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2205c90);
}

// XP2 pending 0x2205d60
const char * PrevailingWindCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2205d60: lea    rax,[rip+0xc39317]        # 2e3f07e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x945e>
    0x2205d67: ret
    */
    xp2::unimplemented(0x2205d60);
}

// XP2 pending 0x2205d70
const char * PrevailingWindCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2205d70: lea    rax,[rip+0xc3932c]        # 2e3f0a3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9483>
    0x2205d77: ret
    */
    xp2::unimplemented(0x2205d70);
}

} // namespace xp2::GameCore::Definition
