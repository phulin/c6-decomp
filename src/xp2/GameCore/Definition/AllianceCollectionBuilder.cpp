#include "xp2/GameCore/Definition/AllianceCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e8e90
GameCore::Definition::Alliance * AllianceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e8e90: push   r14
    0x21e8e92: push   rbx
    0x21e8e93: push   rax
    0x21e8e94: mov    r14,rdi
    0x21e8e97: mov    edi,0x58
    0x21e8e9c: call   1e72570 <operator new(unsigned long)@plt>
    0x21e8ea1: mov    rbx,rax
    0x21e8ea4: xorps  xmm0,xmm0
    0x21e8ea7: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x21e8eab: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21e8eaf: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21e8eb3: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21e8eb7: movaps XMMWORD PTR [rbx],xmm0
    0x21e8eba: mov    QWORD PTR [rbx+0x50],0x0
    0x21e8ec2: mov    rdi,rbx
    0x21e8ec5: call   1e8bb00 <GameCore::Definition::Alliance::Alliance()@plt>
    0x21e8eca: mov    rax,QWORD PTR [r14]
    0x21e8ecd: xor    esi,esi
    0x21e8ecf: mov    rdi,r14
    0x21e8ed2: call   QWORD PTR [rax+0xf8]
    0x21e8ed8: mov    rdi,rbx
    0x21e8edb: mov    esi,eax
    0x21e8edd: call   1f08990 <GameCore::Definition::Alliance::SetDatabaseRowId(int)@plt>
    0x21e8ee2: mov    rax,QWORD PTR [r14]
    0x21e8ee5: mov    esi,0x1
    0x21e8eea: mov    rdi,r14
    0x21e8eed: call   QWORD PTR [rax+0xd0]
    0x21e8ef3: cmp    eax,0x5
    0x21e8ef6: jne    21e8eff
    0x21e8ef8: xor    esi,esi
    0x21e8efa: mov    rdi,rbx
    0x21e8efd: jmp    21e8f16
    0x21e8eff: mov    rax,QWORD PTR [r14]
    0x21e8f02: mov    esi,0x1
    0x21e8f07: mov    rdi,r14
    0x21e8f0a: call   QWORD PTR [rax+0xe8]
    0x21e8f10: mov    rdi,rbx
    0x21e8f13: mov    rsi,rax
    0x21e8f16: call   1f20b80 <GameCore::Definition::Alliance::SetAllianceType(char const*)@plt>
    0x21e8f1b: mov    rax,QWORD PTR [r14]
    0x21e8f1e: mov    esi,0x2
    0x21e8f23: mov    rdi,r14
    0x21e8f26: call   QWORD PTR [rax+0xe8]
    0x21e8f2c: mov    rdi,rbx
    0x21e8f2f: mov    rsi,rax
    0x21e8f32: call   1e1af20 <GameCore::Definition::Alliance::SetDescription(char const*)@plt>
    0x21e8f37: mov    rax,QWORD PTR [r14]
    0x21e8f3a: mov    esi,0x3
    0x21e8f3f: mov    rdi,r14
    0x21e8f42: call   QWORD PTR [rax+0xe8]
    0x21e8f48: mov    rdi,rbx
    0x21e8f4b: mov    rsi,rax
    0x21e8f4e: call   1eb0ab0 <GameCore::Definition::Alliance::SetName(char const*)@plt>
    0x21e8f53: mov    rax,rbx
    0x21e8f56: add    rsp,0x8
    0x21e8f5a: pop    rbx
    0x21e8f5b: pop    r14
    0x21e8f5d: ret
    0x21e8f5e: mov    r14,rax
    0x21e8f61: mov    rdi,rbx
    0x21e8f64: call   1e79f60 <operator delete(void*)@plt>
    0x21e8f69: mov    rdi,r14
    0x21e8f6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e8e90);
}

// XP2 pending 0x21e8f80
const char * AllianceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e8f80: lea    rax,[rip+0xc4d3df]        # 2e36366 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x746>
    0x21e8f87: ret
    */
    xp2::unimplemented(0x21e8f80);
}

// XP2 pending 0x21e8f90
const char * AllianceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e8f90: lea    rax,[rip+0xc4d3ee]        # 2e36385 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x765>
    0x21e8f97: ret
    */
    xp2::unimplemented(0x21e8f90);
}

} // namespace xp2::GameCore::Definition
