#include "xp2/GameCore/Definition/ComplimentModifiersCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f0ad0
GameCore::Definition::ComplimentModifiers * ComplimentModifiersCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f0ad0: push   r14
    0x21f0ad2: push   rbx
    0x21f0ad3: push   rax
    0x21f0ad4: mov    r14,rdi
    0x21f0ad7: mov    edi,0x28
    0x21f0adc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f0ae1: mov    rbx,rax
    0x21f0ae4: xorps  xmm0,xmm0
    0x21f0ae7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f0aeb: movaps XMMWORD PTR [rbx],xmm0
    0x21f0aee: mov    QWORD PTR [rbx+0x20],0x0
    0x21f0af6: mov    rdi,rbx
    0x21f0af9: call   1f1e4a0 <GameCore::Definition::ComplimentModifiers::ComplimentModifiers()@plt>
    0x21f0afe: mov    rax,QWORD PTR [r14]
    0x21f0b01: xor    esi,esi
    0x21f0b03: mov    rdi,r14
    0x21f0b06: call   QWORD PTR [rax+0xf8]
    0x21f0b0c: mov    rdi,rbx
    0x21f0b0f: mov    esi,eax
    0x21f0b11: call   1f1f740 <GameCore::Definition::ComplimentModifiers::SetDatabaseRowId(int)@plt>
    0x21f0b16: mov    rax,QWORD PTR [r14]
    0x21f0b19: mov    esi,0x1
    0x21f0b1e: mov    rdi,r14
    0x21f0b21: call   QWORD PTR [rax+0xe8]
    0x21f0b27: mov    rdi,rbx
    0x21f0b2a: mov    rsi,rax
    0x21f0b2d: call   1eebab0 <GameCore::Definition::ComplimentModifiers::SetCommemorationType(char const*)@plt>
    0x21f0b32: mov    rax,QWORD PTR [r14]
    0x21f0b35: mov    esi,0x2
    0x21f0b3a: mov    rdi,r14
    0x21f0b3d: call   QWORD PTR [rax+0xe8]
    0x21f0b43: mov    rdi,rbx
    0x21f0b46: mov    rsi,rax
    0x21f0b49: call   1e7ef00 <GameCore::Definition::ComplimentModifiers::SetModifierId(char const*)@plt>
    0x21f0b4e: mov    rax,rbx
    0x21f0b51: add    rsp,0x8
    0x21f0b55: pop    rbx
    0x21f0b56: pop    r14
    0x21f0b58: ret
    0x21f0b59: mov    r14,rax
    0x21f0b5c: mov    rdi,rbx
    0x21f0b5f: call   1e79f60 <operator delete(void*)@plt>
    0x21f0b64: mov    rdi,r14
    0x21f0b67: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f0ad0);
}

// XP2 pending 0x21f0b70
const char * ComplimentModifiersCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f0b70: lea    rax,[rip+0xc47ae6]        # 2e3865d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2a3d>
    0x21f0b77: ret
    */
    xp2::unimplemented(0x21f0b70);
}

// XP2 pending 0x21f0b80
const char * ComplimentModifiersCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f0b80: lea    rax,[rip+0xc47aff]        # 2e38686 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2a66>
    0x21f0b87: ret
    */
    xp2::unimplemented(0x21f0b80);
}

} // namespace xp2::GameCore::Definition
