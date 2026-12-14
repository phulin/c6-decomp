#include "xp2/GameCore/Definition/WarCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221f6b0
GameCore::Definition::War * WarCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221f6b0: push   r14
    0x221f6b2: push   rbx
    0x221f6b3: push   rax
    0x221f6b4: mov    r14,rdi
    0x221f6b7: mov    edi,0x48
    0x221f6bc: call   1e72570 <operator new(unsigned long)@plt>
    0x221f6c1: mov    rbx,rax
    0x221f6c4: xorps  xmm0,xmm0
    0x221f6c7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221f6cb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221f6cf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221f6d3: movaps XMMWORD PTR [rbx],xmm0
    0x221f6d6: mov    QWORD PTR [rbx+0x40],0x0
    0x221f6de: mov    rdi,rbx
    0x221f6e1: call   1e7f910 <GameCore::Definition::War::War()@plt>
    0x221f6e6: mov    rax,QWORD PTR [r14]
    0x221f6e9: xor    esi,esi
    0x221f6eb: mov    rdi,r14
    0x221f6ee: call   QWORD PTR [rax+0xf8]
    0x221f6f4: mov    rdi,rbx
    0x221f6f7: mov    esi,eax
    0x221f6f9: call   1f97a90 <GameCore::Definition::War::SetDatabaseRowId(int)@plt>
    0x221f6fe: mov    rax,QWORD PTR [r14]
    0x221f701: mov    esi,0x1
    0x221f706: mov    rdi,r14
    0x221f709: call   QWORD PTR [rax+0xd0]
    0x221f70f: cmp    eax,0x5
    0x221f712: jne    221f71b
    0x221f714: xor    esi,esi
    0x221f716: mov    rdi,rbx
    0x221f719: jmp    221f732
    0x221f71b: mov    rax,QWORD PTR [r14]
    0x221f71e: mov    esi,0x1
    0x221f723: mov    rdi,r14
    0x221f726: call   QWORD PTR [rax+0xe8]
    0x221f72c: mov    rdi,rbx
    0x221f72f: mov    rsi,rax
    0x221f732: call   1f30240 <GameCore::Definition::War::SetDescription(char const*)@plt>
    0x221f737: mov    rax,QWORD PTR [r14]
    0x221f73a: mov    esi,0x2
    0x221f73f: mov    rdi,r14
    0x221f742: call   QWORD PTR [rax+0xd0]
    0x221f748: cmp    eax,0x5
    0x221f74b: jne    221f754
    0x221f74d: xor    esi,esi
    0x221f74f: mov    rdi,rbx
    0x221f752: jmp    221f76b
    0x221f754: mov    rax,QWORD PTR [r14]
    0x221f757: mov    esi,0x2
    0x221f75c: mov    rdi,r14
    0x221f75f: call   QWORD PTR [rax+0xe8]
    0x221f765: mov    rdi,rbx
    0x221f768: mov    rsi,rax
    0x221f76b: call   1f14c70 <GameCore::Definition::War::SetName(char const*)@plt>
    0x221f770: mov    rax,QWORD PTR [r14]
    0x221f773: mov    esi,0x3
    0x221f778: mov    rdi,r14
    0x221f77b: call   QWORD PTR [rax+0xe8]
    0x221f781: mov    rdi,rbx
    0x221f784: mov    rsi,rax
    0x221f787: call   1f80f50 <GameCore::Definition::War::SetWarType(char const*)@plt>
    0x221f78c: mov    rax,rbx
    0x221f78f: add    rsp,0x8
    0x221f793: pop    rbx
    0x221f794: pop    r14
    0x221f796: ret
    0x221f797: mov    r14,rax
    0x221f79a: mov    rdi,rbx
    0x221f79d: call   1e79f60 <operator delete(void*)@plt>
    0x221f7a2: mov    rdi,r14
    0x221f7a5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221f6b0);
}

// XP2 pending 0x221f7b0
const char * WarCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221f7b0: lea    rax,[rip+0xc24351]        # 2e43b08 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdee8>
    0x221f7b7: ret
    */
    xp2::unimplemented(0x221f7b0);
}

// XP2 pending 0x221f7c0
const char * WarCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221f7c0: lea    rax,[rip+0xc2435b]        # 2e43b22 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdf02>
    0x221f7c7: ret
    */
    xp2::unimplemented(0x221f7c0);
}

} // namespace xp2::GameCore::Definition
