#include "xp2/GameCore/Definition/DiplomaticTriggerCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f3c40
GameCore::Definition::DiplomaticTrigger * DiplomaticTriggerCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f3c40: push   r14
    0x21f3c42: push   rbx
    0x21f3c43: push   rax
    0x21f3c44: mov    r14,rdi
    0x21f3c47: mov    edi,0x40
    0x21f3c4c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f3c51: mov    rbx,rax
    0x21f3c54: xorps  xmm0,xmm0
    0x21f3c57: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f3c5b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f3c5f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f3c63: movaps XMMWORD PTR [rbx],xmm0
    0x21f3c66: mov    rdi,rbx
    0x21f3c69: call   1f064f0 <GameCore::Definition::DiplomaticTrigger::DiplomaticTrigger()@plt>
    0x21f3c6e: mov    rax,QWORD PTR [r14]
    0x21f3c71: xor    esi,esi
    0x21f3c73: mov    rdi,r14
    0x21f3c76: call   QWORD PTR [rax+0xf8]
    0x21f3c7c: mov    rdi,rbx
    0x21f3c7f: mov    esi,eax
    0x21f3c81: call   1e2f690 <GameCore::Definition::DiplomaticTrigger::SetDatabaseRowId(int)@plt>
    0x21f3c86: mov    rax,QWORD PTR [r14]
    0x21f3c89: mov    esi,0x1
    0x21f3c8e: mov    rdi,r14
    0x21f3c91: call   QWORD PTR [rax+0xe8]
    0x21f3c97: mov    rdi,rbx
    0x21f3c9a: mov    rsi,rax
    0x21f3c9d: call   1e0beb0 <GameCore::Definition::DiplomaticTrigger::SetTriggerType(char const*)@plt>
    0x21f3ca2: mov    rax,rbx
    0x21f3ca5: add    rsp,0x8
    0x21f3ca9: pop    rbx
    0x21f3caa: pop    r14
    0x21f3cac: ret
    0x21f3cad: mov    r14,rax
    0x21f3cb0: mov    rdi,rbx
    0x21f3cb3: call   1e79f60 <operator delete(void*)@plt>
    0x21f3cb8: mov    rdi,r14
    0x21f3cbb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f3c40);
}

// XP2 pending 0x21f3cc0
const char * DiplomaticTriggerCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f3cc0: lea    rax,[rip+0xc457fb]        # 2e394c2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x38a2>
    0x21f3cc7: ret
    */
    xp2::unimplemented(0x21f3cc0);
}

// XP2 pending 0x21f3cd0
const char * DiplomaticTriggerCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f3cd0: lea    rax,[rip+0xc45813]        # 2e394ea <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x38ca>
    0x21f3cd7: ret
    */
    xp2::unimplemented(0x21f3cd0);
}

} // namespace xp2::GameCore::Definition
