#include "xp2/GameCore/Definition/NamedLakeCivilizationCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2203b10
GameCore::Definition::NamedLakeCivilization * NamedLakeCivilizationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2203b10: push   r14
    0x2203b12: push   rbx
    0x2203b13: push   rax
    0x2203b14: mov    r14,rdi
    0x2203b17: mov    edi,0x30
    0x2203b1c: call   1e72570 <operator new(unsigned long)@plt>
    0x2203b21: mov    rbx,rax
    0x2203b24: xorps  xmm0,xmm0
    0x2203b27: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2203b2b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2203b2f: movaps XMMWORD PTR [rbx],xmm0
    0x2203b32: mov    rdi,rbx
    0x2203b35: call   1f8a4d0 <GameCore::Definition::NamedLakeCivilization::NamedLakeCivilization()@plt>
    0x2203b3a: mov    rax,QWORD PTR [r14]
    0x2203b3d: xor    esi,esi
    0x2203b3f: mov    rdi,r14
    0x2203b42: call   QWORD PTR [rax+0xf8]
    0x2203b48: mov    rdi,rbx
    0x2203b4b: mov    esi,eax
    0x2203b4d: call   1e52150 <GameCore::Definition::NamedLakeCivilization::SetDatabaseRowId(int)@plt>
    0x2203b52: mov    rax,QWORD PTR [r14]
    0x2203b55: mov    esi,0x1
    0x2203b5a: mov    rdi,r14
    0x2203b5d: call   QWORD PTR [rax+0xe8]
    0x2203b63: mov    rdi,rbx
    0x2203b66: mov    rsi,rax
    0x2203b69: call   1f20750 <GameCore::Definition::NamedLakeCivilization::SetCivilizationType(char const*)@plt>
    0x2203b6e: mov    rax,QWORD PTR [r14]
    0x2203b71: mov    esi,0x2
    0x2203b76: mov    rdi,r14
    0x2203b79: call   QWORD PTR [rax+0xe8]
    0x2203b7f: mov    rdi,rbx
    0x2203b82: mov    rsi,rax
    0x2203b85: call   1e5ae50 <GameCore::Definition::NamedLakeCivilization::SetNamedLakeType(char const*)@plt>
    0x2203b8a: mov    rax,rbx
    0x2203b8d: add    rsp,0x8
    0x2203b91: pop    rbx
    0x2203b92: pop    r14
    0x2203b94: ret
    0x2203b95: mov    r14,rax
    0x2203b98: mov    rdi,rbx
    0x2203b9b: call   1e79f60 <operator delete(void*)@plt>
    0x2203ba0: mov    rdi,r14
    0x2203ba3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2203b10);
}

// XP2 pending 0x2203bb0
const char * NamedLakeCivilizationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2203bb0: lea    rax,[rip+0xc3aa6e]        # 2e3e625 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8a05>
    0x2203bb7: ret
    */
    xp2::unimplemented(0x2203bb0);
}

// XP2 pending 0x2203bc0
const char * NamedLakeCivilizationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2203bc0: lea    rax,[rip+0xc3aa8a]        # 2e3e651 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8a31>
    0x2203bc7: ret
    */
    xp2::unimplemented(0x2203bc0);
}

} // namespace xp2::GameCore::Definition
