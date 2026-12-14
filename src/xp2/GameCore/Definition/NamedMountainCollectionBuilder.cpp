#include "xp2/GameCore/Definition/NamedMountainCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2203c40
GameCore::Definition::NamedMountain * NamedMountainCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2203c40: push   r14
    0x2203c42: push   rbx
    0x2203c43: push   rax
    0x2203c44: mov    r14,rdi
    0x2203c47: mov    edi,0x48
    0x2203c4c: call   1e72570 <operator new(unsigned long)@plt>
    0x2203c51: mov    rbx,rax
    0x2203c54: xorps  xmm0,xmm0
    0x2203c57: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2203c5b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2203c5f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2203c63: movaps XMMWORD PTR [rbx],xmm0
    0x2203c66: mov    QWORD PTR [rbx+0x40],0x0
    0x2203c6e: mov    rdi,rbx
    0x2203c71: call   1ef6890 <GameCore::Definition::NamedMountain::NamedMountain()@plt>
    0x2203c76: mov    rax,QWORD PTR [r14]
    0x2203c79: xor    esi,esi
    0x2203c7b: mov    rdi,r14
    0x2203c7e: call   QWORD PTR [rax+0xf8]
    0x2203c84: mov    rdi,rbx
    0x2203c87: mov    esi,eax
    0x2203c89: call   1e569e0 <GameCore::Definition::NamedMountain::SetDatabaseRowId(int)@plt>
    0x2203c8e: mov    rax,QWORD PTR [r14]
    0x2203c91: mov    esi,0x1
    0x2203c96: mov    rdi,r14
    0x2203c99: call   QWORD PTR [rax+0xe8]
    0x2203c9f: mov    rdi,rbx
    0x2203ca2: mov    rsi,rax
    0x2203ca5: call   1f21bb0 <GameCore::Definition::NamedMountain::SetName(char const*)@plt>
    0x2203caa: mov    rax,QWORD PTR [r14]
    0x2203cad: mov    esi,0x2
    0x2203cb2: mov    rdi,r14
    0x2203cb5: call   QWORD PTR [rax+0xe8]
    0x2203cbb: mov    rdi,rbx
    0x2203cbe: mov    rsi,rax
    0x2203cc1: call   1e38f40 <GameCore::Definition::NamedMountain::SetNamedMountainType(char const*)@plt>
    0x2203cc6: mov    rax,rbx
    0x2203cc9: add    rsp,0x8
    0x2203ccd: pop    rbx
    0x2203cce: pop    r14
    0x2203cd0: ret
    0x2203cd1: mov    r14,rax
    0x2203cd4: mov    rdi,rbx
    0x2203cd7: call   1e79f60 <operator delete(void*)@plt>
    0x2203cdc: mov    rdi,r14
    0x2203cdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2203c40);
}

// XP2 pending 0x2203cf0
const char * NamedMountainCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2203cf0: lea    rax,[rip+0xc3a9b3]        # 2e3e6aa <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8a8a>
    0x2203cf7: ret
    */
    xp2::unimplemented(0x2203cf0);
}

// XP2 pending 0x2203d00
const char * NamedMountainCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2203d00: lea    rax,[rip+0xc3a9c7]        # 2e3e6ce <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8aae>
    0x2203d07: ret
    */
    xp2::unimplemented(0x2203d00);
}

} // namespace xp2::GameCore::Definition
