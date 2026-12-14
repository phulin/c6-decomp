#include "xp2/GameCore/Definition/FlavorCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f99b0
GameCore::Definition::Flavor * FlavorCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f99b0: push   r14
    0x21f99b2: push   rbx
    0x21f99b3: push   rax
    0x21f99b4: mov    r14,rdi
    0x21f99b7: mov    edi,0x28
    0x21f99bc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f99c1: mov    rbx,rax
    0x21f99c4: xorps  xmm0,xmm0
    0x21f99c7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f99cb: movaps XMMWORD PTR [rbx],xmm0
    0x21f99ce: mov    QWORD PTR [rbx+0x20],0x0
    0x21f99d6: mov    rdi,rbx
    0x21f99d9: call   1e94fe0 <GameCore::Definition::Flavor::Flavor()@plt>
    0x21f99de: mov    rax,QWORD PTR [r14]
    0x21f99e1: xor    esi,esi
    0x21f99e3: mov    rdi,r14
    0x21f99e6: call   QWORD PTR [rax+0xf8]
    0x21f99ec: mov    rdi,rbx
    0x21f99ef: mov    esi,eax
    0x21f99f1: call   1e02180 <GameCore::Definition::Flavor::SetDatabaseRowId(int)@plt>
    0x21f99f6: mov    rax,QWORD PTR [r14]
    0x21f99f9: mov    esi,0x1
    0x21f99fe: mov    rdi,r14
    0x21f9a01: call   QWORD PTR [rax+0xe8]
    0x21f9a07: mov    rdi,rbx
    0x21f9a0a: mov    rsi,rax
    0x21f9a0d: call   1f13f40 <GameCore::Definition::Flavor::SetFlavorType(char const*)@plt>
    0x21f9a12: mov    rax,rbx
    0x21f9a15: add    rsp,0x8
    0x21f9a19: pop    rbx
    0x21f9a1a: pop    r14
    0x21f9a1c: ret
    0x21f9a1d: mov    r14,rax
    0x21f9a20: mov    rdi,rbx
    0x21f9a23: call   1e79f60 <operator delete(void*)@plt>
    0x21f9a28: mov    rdi,r14
    0x21f9a2b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f99b0);
}

// XP2 pending 0x21f9a30
const char * FlavorCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f9a30: lea    rax,[rip+0xc416d7]        # 2e3b10e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x54ee>
    0x21f9a37: ret
    */
    xp2::unimplemented(0x21f9a30);
}

// XP2 pending 0x21f9a40
const char * FlavorCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f9a40: lea    rax,[rip+0xc416e4]        # 2e3b12b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x550b>
    0x21f9a47: ret
    */
    xp2::unimplemented(0x21f9a40);
}

} // namespace xp2::GameCore::Definition
