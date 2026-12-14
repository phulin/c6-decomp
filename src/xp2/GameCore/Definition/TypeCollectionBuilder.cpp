#include "xp2/GameCore/Definition/TypeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221ae60
GameCore::Definition::Type * TypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221ae60: push   r14
    0x221ae62: push   rbx
    0x221ae63: push   rax
    0x221ae64: mov    r14,rdi
    0x221ae67: mov    edi,0x30
    0x221ae6c: call   1e72570 <operator new(unsigned long)@plt>
    0x221ae71: mov    rbx,rax
    0x221ae74: xorps  xmm0,xmm0
    0x221ae77: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221ae7b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221ae7f: movaps XMMWORD PTR [rbx],xmm0
    0x221ae82: mov    rdi,rbx
    0x221ae85: call   1edb6c0 <GameCore::Definition::Type::Type()@plt>
    0x221ae8a: mov    rax,QWORD PTR [r14]
    0x221ae8d: xor    esi,esi
    0x221ae8f: mov    rdi,r14
    0x221ae92: call   QWORD PTR [rax+0xf8]
    0x221ae98: mov    rdi,rbx
    0x221ae9b: mov    esi,eax
    0x221ae9d: call   1ec8bc0 <GameCore::Definition::Type::SetDatabaseRowId(int)@plt>
    0x221aea2: mov    rax,QWORD PTR [r14]
    0x221aea5: mov    esi,0x1
    0x221aeaa: mov    rdi,r14
    0x221aead: call   QWORD PTR [rax+0xf8]
    0x221aeb3: mov    rdi,rbx
    0x221aeb6: mov    esi,eax
    0x221aeb8: call   1ea3580 <GameCore::Definition::Type::SetHash(int)@plt>
    0x221aebd: mov    rax,QWORD PTR [r14]
    0x221aec0: mov    esi,0x2
    0x221aec5: mov    rdi,r14
    0x221aec8: call   QWORD PTR [rax+0xe8]
    0x221aece: mov    rdi,rbx
    0x221aed1: mov    rsi,rax
    0x221aed4: call   1e993a0 <GameCore::Definition::Type::SetKind(char const*)@plt>
    0x221aed9: mov    rax,QWORD PTR [r14]
    0x221aedc: mov    esi,0x3
    0x221aee1: mov    rdi,r14
    0x221aee4: call   QWORD PTR [rax+0xe8]
    0x221aeea: mov    rdi,rbx
    0x221aeed: mov    rsi,rax
    0x221aef0: call   1f5c230 <GameCore::Definition::Type::SetType(char const*)@plt>
    0x221aef5: mov    rax,rbx
    0x221aef8: add    rsp,0x8
    0x221aefc: pop    rbx
    0x221aefd: pop    r14
    0x221aeff: ret
    0x221af00: mov    r14,rax
    0x221af03: mov    rdi,rbx
    0x221af06: call   1e79f60 <operator delete(void*)@plt>
    0x221af0b: mov    rdi,r14
    0x221af0e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221ae60);
}

// XP2 pending 0x221af20
const char * TypeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221af20: lea    rax,[rip+0xc27862]        # 2e42789 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xcb69>
    0x221af27: ret
    */
    xp2::unimplemented(0x221af20);
}

// XP2 pending 0x221af30
const char * TypeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221af30: lea    rax,[rip+0xc2786d]        # 2e427a4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xcb84>
    0x221af37: ret
    */
    xp2::unimplemented(0x221af30);
}

} // namespace xp2::GameCore::Definition
