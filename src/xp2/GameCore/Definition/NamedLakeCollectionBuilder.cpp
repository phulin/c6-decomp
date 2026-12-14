#include "xp2/GameCore/Definition/NamedLakeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22039f0
GameCore::Definition::NamedLake * NamedLakeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22039f0: push   r14
    0x22039f2: push   rbx
    0x22039f3: push   rax
    0x22039f4: mov    r14,rdi
    0x22039f7: mov    edi,0x48
    0x22039fc: call   1e72570 <operator new(unsigned long)@plt>
    0x2203a01: mov    rbx,rax
    0x2203a04: xorps  xmm0,xmm0
    0x2203a07: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2203a0b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2203a0f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2203a13: movaps XMMWORD PTR [rbx],xmm0
    0x2203a16: mov    QWORD PTR [rbx+0x40],0x0
    0x2203a1e: mov    rdi,rbx
    0x2203a21: call   1e0f670 <GameCore::Definition::NamedLake::NamedLake()@plt>
    0x2203a26: mov    rax,QWORD PTR [r14]
    0x2203a29: xor    esi,esi
    0x2203a2b: mov    rdi,r14
    0x2203a2e: call   QWORD PTR [rax+0xf8]
    0x2203a34: mov    rdi,rbx
    0x2203a37: mov    esi,eax
    0x2203a39: call   1e4c8a0 <GameCore::Definition::NamedLake::SetDatabaseRowId(int)@plt>
    0x2203a3e: mov    rax,QWORD PTR [r14]
    0x2203a41: mov    esi,0x1
    0x2203a46: mov    rdi,r14
    0x2203a49: call   QWORD PTR [rax+0xe8]
    0x2203a4f: mov    rdi,rbx
    0x2203a52: mov    rsi,rax
    0x2203a55: call   1e05420 <GameCore::Definition::NamedLake::SetName(char const*)@plt>
    0x2203a5a: mov    rax,QWORD PTR [r14]
    0x2203a5d: mov    esi,0x2
    0x2203a62: mov    rdi,r14
    0x2203a65: call   QWORD PTR [rax+0xe8]
    0x2203a6b: mov    rdi,rbx
    0x2203a6e: mov    rsi,rax
    0x2203a71: call   1e60ad0 <GameCore::Definition::NamedLake::SetNamedLakeType(char const*)@plt>
    0x2203a76: mov    rax,rbx
    0x2203a79: add    rsp,0x8
    0x2203a7d: pop    rbx
    0x2203a7e: pop    r14
    0x2203a80: ret
    0x2203a81: mov    r14,rax
    0x2203a84: mov    rdi,rbx
    0x2203a87: call   1e79f60 <operator delete(void*)@plt>
    0x2203a8c: mov    rdi,r14
    0x2203a8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22039f0);
}

// XP2 pending 0x2203aa0
const char * NamedLakeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2203aa0: lea    rax,[rip+0xc3ab1d]        # 2e3e5c4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x89a4>
    0x2203aa7: ret
    */
    xp2::unimplemented(0x2203aa0);
}

// XP2 pending 0x2203ab0
const char * NamedLakeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2203ab0: lea    rax,[rip+0xc3ab2d]        # 2e3e5e4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x89c4>
    0x2203ab7: ret
    */
    xp2::unimplemented(0x2203ab0);
}

} // namespace xp2::GameCore::Definition
