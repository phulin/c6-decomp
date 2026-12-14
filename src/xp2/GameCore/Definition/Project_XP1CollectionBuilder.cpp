#include "xp2/GameCore/Definition/Project_XP1CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2206f40
GameCore::Definition::Project_XP1 * Project_XP1CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2206f40: push   r14
    0x2206f42: push   rbx
    0x2206f43: push   rax
    0x2206f44: mov    r14,rdi
    0x2206f47: mov    edi,0x30
    0x2206f4c: call   1e72570 <operator new(unsigned long)@plt>
    0x2206f51: mov    rbx,rax
    0x2206f54: xorps  xmm0,xmm0
    0x2206f57: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2206f5b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2206f5f: movaps XMMWORD PTR [rbx],xmm0
    0x2206f62: mov    rdi,rbx
    0x2206f65: call   1e041e0 <GameCore::Definition::Project_XP1::Project_XP1()@plt>
    0x2206f6a: mov    rax,QWORD PTR [r14]
    0x2206f6d: xor    esi,esi
    0x2206f6f: mov    rdi,r14
    0x2206f72: call   QWORD PTR [rax+0xf8]
    0x2206f78: mov    rdi,rbx
    0x2206f7b: mov    esi,eax
    0x2206f7d: call   1f52910 <GameCore::Definition::Project_XP1::SetDatabaseRowId(int)@plt>
    0x2206f82: mov    rax,QWORD PTR [r14]
    0x2206f85: mov    esi,0x1
    0x2206f8a: mov    rdi,r14
    0x2206f8d: call   QWORD PTR [rax+0x118]
    0x2206f93: mov    rdi,rbx
    0x2206f96: call   1f9e9a0 <GameCore::Definition::Project_XP1::SetIdentityPerCitizenChange(float)@plt>
    0x2206f9b: mov    rax,QWORD PTR [r14]
    0x2206f9e: mov    esi,0x2
    0x2206fa3: mov    rdi,r14
    0x2206fa6: call   QWORD PTR [rax+0xe8]
    0x2206fac: mov    rdi,rbx
    0x2206faf: mov    rsi,rax
    0x2206fb2: call   1f389e0 <GameCore::Definition::Project_XP1::SetProjectType(char const*)@plt>
    0x2206fb7: mov    rax,QWORD PTR [r14]
    0x2206fba: mov    esi,0x3
    0x2206fbf: mov    rdi,r14
    0x2206fc2: call   QWORD PTR [rax+0xf0]
    0x2206fc8: movzx  esi,al
    0x2206fcb: mov    rdi,rbx
    0x2206fce: call   1e8f390 <GameCore::Definition::Project_XP1::SetIsUnlocksFromEffect(bool)@plt>
    0x2206fd3: mov    rax,rbx
    0x2206fd6: add    rsp,0x8
    0x2206fda: pop    rbx
    0x2206fdb: pop    r14
    0x2206fdd: ret
    0x2206fde: mov    r14,rax
    0x2206fe1: mov    rdi,rbx
    0x2206fe4: call   1e79f60 <operator delete(void*)@plt>
    0x2206fe9: mov    rdi,r14
    0x2206fec: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2206f40);
}

// XP2 pending 0x2207000
const char * Project_XP1CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2207000: lea    rax,[rip+0xc3856b]        # 2e3f572 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9952>
    0x2207007: ret
    */
    xp2::unimplemented(0x2207000);
}

// XP2 pending 0x2207010
const char * Project_XP1CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2207010: lea    rax,[rip+0xc3857d]        # 2e3f594 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9974>
    0x2207017: ret
    */
    xp2::unimplemented(0x2207010);
}

} // namespace xp2::GameCore::Definition
