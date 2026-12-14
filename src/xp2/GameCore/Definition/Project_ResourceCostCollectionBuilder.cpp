#include "xp2/GameCore/Definition/Project_ResourceCostCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2206e00
GameCore::Definition::Project_ResourceCost * Project_ResourceCostCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2206e00: push   r14
    0x2206e02: push   rbx
    0x2206e03: push   rax
    0x2206e04: mov    r14,rdi
    0x2206e07: mov    edi,0x40
    0x2206e0c: call   1e72570 <operator new(unsigned long)@plt>
    0x2206e11: mov    rbx,rax
    0x2206e14: xorps  xmm0,xmm0
    0x2206e17: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2206e1b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2206e1f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2206e23: movaps XMMWORD PTR [rbx],xmm0
    0x2206e26: mov    rdi,rbx
    0x2206e29: call   1e4cb50 <GameCore::Definition::Project_ResourceCost::Project_ResourceCost()@plt>
    0x2206e2e: mov    rax,QWORD PTR [r14]
    0x2206e31: xor    esi,esi
    0x2206e33: mov    rdi,r14
    0x2206e36: call   QWORD PTR [rax+0xf8]
    0x2206e3c: mov    rdi,rbx
    0x2206e3f: mov    esi,eax
    0x2206e41: call   1f8a330 <GameCore::Definition::Project_ResourceCost::SetDatabaseRowId(int)@plt>
    0x2206e46: mov    rax,QWORD PTR [r14]
    0x2206e49: mov    esi,0x1
    0x2206e4e: mov    rdi,r14
    0x2206e51: call   QWORD PTR [rax+0xe8]
    0x2206e57: mov    rdi,rbx
    0x2206e5a: mov    rsi,rax
    0x2206e5d: call   1f7aab0 <GameCore::Definition::Project_ResourceCost::SetProjectType(char const*)@plt>
    0x2206e62: mov    rax,QWORD PTR [r14]
    0x2206e65: mov    esi,0x2
    0x2206e6a: mov    rdi,r14
    0x2206e6d: call   QWORD PTR [rax+0xe8]
    0x2206e73: mov    rdi,rbx
    0x2206e76: mov    rsi,rax
    0x2206e79: call   1f739d0 <GameCore::Definition::Project_ResourceCost::SetResourceType(char const*)@plt>
    0x2206e7e: mov    rax,QWORD PTR [r14]
    0x2206e81: mov    esi,0x3
    0x2206e86: mov    rdi,r14
    0x2206e89: call   QWORD PTR [rax+0xf8]
    0x2206e8f: mov    rdi,rbx
    0x2206e92: mov    esi,eax
    0x2206e94: call   1e71b20 <GameCore::Definition::Project_ResourceCost::SetStartProductionCost(int)@plt>
    0x2206e99: mov    rax,rbx
    0x2206e9c: add    rsp,0x8
    0x2206ea0: pop    rbx
    0x2206ea1: pop    r14
    0x2206ea3: ret
    0x2206ea4: mov    r14,rax
    0x2206ea7: mov    rdi,rbx
    0x2206eaa: call   1e79f60 <operator delete(void*)@plt>
    0x2206eaf: mov    rdi,r14
    0x2206eb2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2206e00);
}

// XP2 pending 0x2206ec0
const char * Project_ResourceCostCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2206ec0: lea    rax,[rip+0xc38619]        # 2e3f4e0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x98c0>
    0x2206ec7: ret
    */
    xp2::unimplemented(0x2206ec0);
}

// XP2 pending 0x2206ed0
const char * Project_ResourceCostCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2206ed0: lea    rax,[rip+0xc38634]        # 2e3f50b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x98eb>
    0x2206ed7: ret
    */
    xp2::unimplemented(0x2206ed0);
}

} // namespace xp2::GameCore::Definition
