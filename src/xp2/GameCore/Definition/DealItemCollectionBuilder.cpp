#include "xp2/GameCore/Definition/DealItemCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f1bd0
GameCore::Definition::DealItem * DealItemCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f1bd0: push   r14
    0x21f1bd2: push   rbx
    0x21f1bd3: push   rax
    0x21f1bd4: mov    r14,rdi
    0x21f1bd7: mov    edi,0x40
    0x21f1bdc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f1be1: mov    rbx,rax
    0x21f1be4: xorps  xmm0,xmm0
    0x21f1be7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f1beb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f1bef: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f1bf3: movaps XMMWORD PTR [rbx],xmm0
    0x21f1bf6: mov    rdi,rbx
    0x21f1bf9: call   1e31420 <GameCore::Definition::DealItem::DealItem()@plt>
    0x21f1bfe: mov    rax,QWORD PTR [r14]
    0x21f1c01: xor    esi,esi
    0x21f1c03: mov    rdi,r14
    0x21f1c06: call   QWORD PTR [rax+0xf8]
    0x21f1c0c: mov    rdi,rbx
    0x21f1c0f: mov    esi,eax
    0x21f1c11: call   1f21040 <GameCore::Definition::DealItem::SetDatabaseRowId(int)@plt>
    0x21f1c16: mov    rax,QWORD PTR [r14]
    0x21f1c19: mov    esi,0x1
    0x21f1c1e: mov    rdi,r14
    0x21f1c21: call   QWORD PTR [rax+0xf0]
    0x21f1c27: movzx  esi,al
    0x21f1c2a: mov    rdi,rbx
    0x21f1c2d: call   1fa4620 <GameCore::Definition::DealItem::SetIsAllowDurationTrade(bool)@plt>
    0x21f1c32: mov    rax,QWORD PTR [r14]
    0x21f1c35: mov    esi,0x2
    0x21f1c3a: mov    rdi,r14
    0x21f1c3d: call   QWORD PTR [rax+0xe8]
    0x21f1c43: mov    rdi,rbx
    0x21f1c46: mov    rsi,rax
    0x21f1c49: call   1e79e70 <GameCore::Definition::DealItem::SetDealItemType(char const*)@plt>
    0x21f1c4e: mov    rax,QWORD PTR [r14]
    0x21f1c51: mov    esi,0x3
    0x21f1c56: mov    rdi,r14
    0x21f1c59: call   QWORD PTR [rax+0xe8]
    0x21f1c5f: mov    rdi,rbx
    0x21f1c62: mov    rsi,rax
    0x21f1c65: call   1e0ec20 <GameCore::Definition::DealItem::SetDescription(char const*)@plt>
    0x21f1c6a: mov    rax,QWORD PTR [r14]
    0x21f1c6d: mov    esi,0x4
    0x21f1c72: mov    rdi,r14
    0x21f1c75: call   QWORD PTR [rax+0xe8]
    0x21f1c7b: mov    rdi,rbx
    0x21f1c7e: mov    rsi,rax
    0x21f1c81: call   1eb4ca0 <GameCore::Definition::DealItem::SetName(char const*)@plt>
    0x21f1c86: mov    rax,rbx
    0x21f1c89: add    rsp,0x8
    0x21f1c8d: pop    rbx
    0x21f1c8e: pop    r14
    0x21f1c90: ret
    0x21f1c91: mov    r14,rax
    0x21f1c94: mov    rdi,rbx
    0x21f1c97: call   1e79f60 <operator delete(void*)@plt>
    0x21f1c9c: mov    rdi,r14
    0x21f1c9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f1bd0);
}

// XP2 pending 0x21f1cb0
const char * DealItemCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f1cb0: lea    rax,[rip+0xc46d35]        # 2e389ec <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2dcc>
    0x21f1cb7: ret
    */
    xp2::unimplemented(0x21f1cb0);
}

// XP2 pending 0x21f1cc0
const char * DealItemCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f1cc0: lea    rax,[rip+0xc46d44]        # 2e38a0b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2deb>
    0x21f1cc7: ret
    */
    xp2::unimplemented(0x21f1cc0);
}

} // namespace xp2::GameCore::Definition
