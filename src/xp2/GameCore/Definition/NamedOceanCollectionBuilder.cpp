#include "xp2/GameCore/Definition/NamedOceanCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2203e90
GameCore::Definition::NamedOcean * NamedOceanCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2203e90: push   r14
    0x2203e92: push   rbx
    0x2203e93: push   rax
    0x2203e94: mov    r14,rdi
    0x2203e97: mov    edi,0x48
    0x2203e9c: call   1e72570 <operator new(unsigned long)@plt>
    0x2203ea1: mov    rbx,rax
    0x2203ea4: xorps  xmm0,xmm0
    0x2203ea7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2203eab: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2203eaf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2203eb3: movaps XMMWORD PTR [rbx],xmm0
    0x2203eb6: mov    QWORD PTR [rbx+0x40],0x0
    0x2203ebe: mov    rdi,rbx
    0x2203ec1: call   1f81110 <GameCore::Definition::NamedOcean::NamedOcean()@plt>
    0x2203ec6: mov    rax,QWORD PTR [r14]
    0x2203ec9: xor    esi,esi
    0x2203ecb: mov    rdi,r14
    0x2203ece: call   QWORD PTR [rax+0xf8]
    0x2203ed4: mov    rdi,rbx
    0x2203ed7: mov    esi,eax
    0x2203ed9: call   1f58910 <GameCore::Definition::NamedOcean::SetDatabaseRowId(int)@plt>
    0x2203ede: mov    rax,QWORD PTR [r14]
    0x2203ee1: mov    esi,0x1
    0x2203ee6: mov    rdi,r14
    0x2203ee9: call   QWORD PTR [rax+0xe8]
    0x2203eef: mov    rdi,rbx
    0x2203ef2: mov    rsi,rax
    0x2203ef5: call   1e47a00 <GameCore::Definition::NamedOcean::SetName(char const*)@plt>
    0x2203efa: mov    rax,QWORD PTR [r14]
    0x2203efd: mov    esi,0x2
    0x2203f02: mov    rdi,r14
    0x2203f05: call   QWORD PTR [rax+0xe8]
    0x2203f0b: mov    rdi,rbx
    0x2203f0e: mov    rsi,rax
    0x2203f11: call   1f3f550 <GameCore::Definition::NamedOcean::SetNamedOceanType(char const*)@plt>
    0x2203f16: mov    rax,rbx
    0x2203f19: add    rsp,0x8
    0x2203f1d: pop    rbx
    0x2203f1e: pop    r14
    0x2203f20: ret
    0x2203f21: mov    r14,rax
    0x2203f24: mov    rdi,rbx
    0x2203f27: call   1e79f60 <operator delete(void*)@plt>
    0x2203f2c: mov    rdi,r14
    0x2203f2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2203e90);
}

// XP2 pending 0x2203f40
const char * NamedOceanCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2203f40: lea    rax,[rip+0xc3a861]        # 2e3e7a8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8b88>
    0x2203f47: ret
    */
    xp2::unimplemented(0x2203f40);
}

// XP2 pending 0x2203f50
const char * NamedOceanCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2203f50: lea    rax,[rip+0xc3a872]        # 2e3e7c9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8ba9>
    0x2203f57: ret
    */
    xp2::unimplemented(0x2203f50);
}

} // namespace xp2::GameCore::Definition
