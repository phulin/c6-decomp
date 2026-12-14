#include "xp2/GameCore/Definition/Route_ResourceCostCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2216b20
GameCore::Definition::Route_ResourceCost * Route_ResourceCostCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2216b20: push   r14
    0x2216b22: push   rbx
    0x2216b23: push   rax
    0x2216b24: mov    r14,rdi
    0x2216b27: mov    edi,0x40
    0x2216b2c: call   1e72570 <operator new(unsigned long)@plt>
    0x2216b31: mov    rbx,rax
    0x2216b34: xorps  xmm0,xmm0
    0x2216b37: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2216b3b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2216b3f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2216b43: movaps XMMWORD PTR [rbx],xmm0
    0x2216b46: mov    rdi,rbx
    0x2216b49: call   1ed0b20 <GameCore::Definition::Route_ResourceCost::Route_ResourceCost()@plt>
    0x2216b4e: mov    rax,QWORD PTR [r14]
    0x2216b51: xor    esi,esi
    0x2216b53: mov    rdi,r14
    0x2216b56: call   QWORD PTR [rax+0xf8]
    0x2216b5c: mov    rdi,rbx
    0x2216b5f: mov    esi,eax
    0x2216b61: call   1ebe950 <GameCore::Definition::Route_ResourceCost::SetDatabaseRowId(int)@plt>
    0x2216b66: mov    rax,QWORD PTR [r14]
    0x2216b69: mov    esi,0x1
    0x2216b6e: mov    rdi,r14
    0x2216b71: call   QWORD PTR [rax+0xf8]
    0x2216b77: mov    rdi,rbx
    0x2216b7a: mov    esi,eax
    0x2216b7c: call   1f8b6c0 <GameCore::Definition::Route_ResourceCost::SetBuildWithUnitCost(int)@plt>
    0x2216b81: mov    rax,QWORD PTR [r14]
    0x2216b84: mov    esi,0x2
    0x2216b89: mov    rdi,r14
    0x2216b8c: call   QWORD PTR [rax+0xe8]
    0x2216b92: mov    rdi,rbx
    0x2216b95: mov    rsi,rax
    0x2216b98: call   1f187a0 <GameCore::Definition::Route_ResourceCost::SetResourceType(char const*)@plt>
    0x2216b9d: mov    rax,QWORD PTR [r14]
    0x2216ba0: mov    esi,0x3
    0x2216ba5: mov    rdi,r14
    0x2216ba8: call   QWORD PTR [rax+0xe8]
    0x2216bae: mov    rdi,rbx
    0x2216bb1: mov    rsi,rax
    0x2216bb4: call   1f0f1a0 <GameCore::Definition::Route_ResourceCost::SetRouteType(char const*)@plt>
    0x2216bb9: mov    rax,rbx
    0x2216bbc: add    rsp,0x8
    0x2216bc0: pop    rbx
    0x2216bc1: pop    r14
    0x2216bc3: ret
    0x2216bc4: mov    r14,rax
    0x2216bc7: mov    rdi,rbx
    0x2216bca: call   1e79f60 <operator delete(void*)@plt>
    0x2216bcf: mov    rdi,r14
    0x2216bd2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2216b20);
}

// XP2 pending 0x2216be0
const char * Route_ResourceCostCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2216be0: lea    rax,[rip+0xc2a448]        # 2e4102f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb40f>
    0x2216be7: ret
    */
    xp2::unimplemented(0x2216be0);
}

// XP2 pending 0x2216bf0
const char * Route_ResourceCostCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2216bf0: lea    rax,[rip+0xc2a461]        # 2e41058 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb438>
    0x2216bf7: ret
    */
    xp2::unimplemented(0x2216bf0);
}

} // namespace xp2::GameCore::Definition
