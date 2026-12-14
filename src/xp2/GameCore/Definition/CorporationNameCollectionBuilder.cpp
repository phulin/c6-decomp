#include "xp2/GameCore/Definition/CorporationNameCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f1a70
GameCore::Definition::CorporationName * CorporationNameCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f1a70: push   r14
    0x21f1a72: push   rbx
    0x21f1a73: push   rax
    0x21f1a74: mov    r14,rdi
    0x21f1a77: mov    edi,0x30
    0x21f1a7c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f1a81: mov    rbx,rax
    0x21f1a84: xorps  xmm0,xmm0
    0x21f1a87: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f1a8b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f1a8f: movaps XMMWORD PTR [rbx],xmm0
    0x21f1a92: mov    rdi,rbx
    0x21f1a95: call   1e102f0 <GameCore::Definition::CorporationName::CorporationName()@plt>
    0x21f1a9a: mov    rax,QWORD PTR [r14]
    0x21f1a9d: xor    esi,esi
    0x21f1a9f: mov    rdi,r14
    0x21f1aa2: call   QWORD PTR [rax+0xf8]
    0x21f1aa8: mov    rdi,rbx
    0x21f1aab: mov    esi,eax
    0x21f1aad: call   1f38470 <GameCore::Definition::CorporationName::SetDatabaseRowId(int)@plt>
    0x21f1ab2: mov    rax,QWORD PTR [r14]
    0x21f1ab5: mov    esi,0x1
    0x21f1aba: mov    rdi,r14
    0x21f1abd: call   QWORD PTR [rax+0xf8]
    0x21f1ac3: mov    rdi,rbx
    0x21f1ac6: mov    esi,eax
    0x21f1ac8: call   1efb7f0 <GameCore::Definition::CorporationName::SetID(int)@plt>
    0x21f1acd: mov    rax,QWORD PTR [r14]
    0x21f1ad0: mov    esi,0x2
    0x21f1ad5: mov    rdi,r14
    0x21f1ad8: call   QWORD PTR [rax+0xe8]
    0x21f1ade: mov    rdi,rbx
    0x21f1ae1: mov    rsi,rax
    0x21f1ae4: call   1ee4320 <GameCore::Definition::CorporationName::SetNameType(char const*)@plt>
    0x21f1ae9: mov    rax,QWORD PTR [r14]
    0x21f1aec: mov    esi,0x3
    0x21f1af1: mov    rdi,r14
    0x21f1af4: call   QWORD PTR [rax+0xe8]
    0x21f1afa: mov    rdi,rbx
    0x21f1afd: mov    rsi,rax
    0x21f1b00: call   1f95ce0 <GameCore::Definition::CorporationName::SetTextKey(char const*)@plt>
    0x21f1b05: mov    rax,rbx
    0x21f1b08: add    rsp,0x8
    0x21f1b0c: pop    rbx
    0x21f1b0d: pop    r14
    0x21f1b0f: ret
    0x21f1b10: mov    r14,rax
    0x21f1b13: mov    rdi,rbx
    0x21f1b16: call   1e79f60 <operator delete(void*)@plt>
    0x21f1b1b: mov    rdi,r14
    0x21f1b1e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f1a70);
}

// XP2 pending 0x21f1b30
const char * CorporationNameCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f1b30: lea    rax,[rip+0xc46e46]        # 2e3897d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2d5d>
    0x21f1b37: ret
    */
    xp2::unimplemented(0x21f1b30);
}

// XP2 pending 0x21f1b40
const char * CorporationNameCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f1b40: lea    rax,[rip+0xc46e5c]        # 2e389a3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2d83>
    0x21f1b47: ret
    */
    xp2::unimplemented(0x21f1b40);
}

} // namespace xp2::GameCore::Definition
