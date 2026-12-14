#include "xp2/GameCore/Definition/NamedMountainCivilizationCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2203d60
GameCore::Definition::NamedMountainCivilization * NamedMountainCivilizationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2203d60: push   r14
    0x2203d62: push   rbx
    0x2203d63: push   rax
    0x2203d64: mov    r14,rdi
    0x2203d67: mov    edi,0x30
    0x2203d6c: call   1e72570 <operator new(unsigned long)@plt>
    0x2203d71: mov    rbx,rax
    0x2203d74: xorps  xmm0,xmm0
    0x2203d77: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2203d7b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2203d7f: movaps XMMWORD PTR [rbx],xmm0
    0x2203d82: mov    rdi,rbx
    0x2203d85: call   1e72360 <GameCore::Definition::NamedMountainCivilization::NamedMountainCivilization()@plt>
    0x2203d8a: mov    rax,QWORD PTR [r14]
    0x2203d8d: xor    esi,esi
    0x2203d8f: mov    rdi,r14
    0x2203d92: call   QWORD PTR [rax+0xf8]
    0x2203d98: mov    rdi,rbx
    0x2203d9b: mov    esi,eax
    0x2203d9d: call   1e78e60 <GameCore::Definition::NamedMountainCivilization::SetDatabaseRowId(int)@plt>
    0x2203da2: mov    rax,QWORD PTR [r14]
    0x2203da5: mov    esi,0x1
    0x2203daa: mov    rdi,r14
    0x2203dad: call   QWORD PTR [rax+0xe8]
    0x2203db3: mov    rdi,rbx
    0x2203db6: mov    rsi,rax
    0x2203db9: call   1faa460 <GameCore::Definition::NamedMountainCivilization::SetCivilizationType(char const*)@plt>
    0x2203dbe: mov    rax,QWORD PTR [r14]
    0x2203dc1: mov    esi,0x2
    0x2203dc6: mov    rdi,r14
    0x2203dc9: call   QWORD PTR [rax+0xe8]
    0x2203dcf: mov    rdi,rbx
    0x2203dd2: mov    rsi,rax
    0x2203dd5: call   1f69f80 <GameCore::Definition::NamedMountainCivilization::SetNamedMountainType(char const*)@plt>
    0x2203dda: mov    rax,rbx
    0x2203ddd: add    rsp,0x8
    0x2203de1: pop    rbx
    0x2203de2: pop    r14
    0x2203de4: ret
    0x2203de5: mov    r14,rax
    0x2203de8: mov    rdi,rbx
    0x2203deb: call   1e79f60 <operator delete(void*)@plt>
    0x2203df0: mov    rdi,r14
    0x2203df3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2203d60);
}

// XP2 pending 0x2203e00
const char * NamedMountainCivilizationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2203e00: lea    rax,[rip+0xc3a910]        # 2e3e717 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8af7>
    0x2203e07: ret
    */
    xp2::unimplemented(0x2203e00);
}

// XP2 pending 0x2203e10
const char * NamedMountainCivilizationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2203e10: lea    rax,[rip+0xc3a930]        # 2e3e747 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8b27>
    0x2203e17: ret
    */
    xp2::unimplemented(0x2203e10);
}

} // namespace xp2::GameCore::Definition
