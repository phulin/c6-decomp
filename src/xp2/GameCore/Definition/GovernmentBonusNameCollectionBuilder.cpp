#include "xp2/GameCore/Definition/GovernmentBonusNameCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fae90
GameCore::Definition::GovernmentBonusName * GovernmentBonusNameCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fae90: push   r14
    0x21fae92: push   rbx
    0x21fae93: push   rax
    0x21fae94: mov    r14,rdi
    0x21fae97: mov    edi,0x28
    0x21fae9c: call   1e72570 <operator new(unsigned long)@plt>
    0x21faea1: mov    rbx,rax
    0x21faea4: xorps  xmm0,xmm0
    0x21faea7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21faeab: movaps XMMWORD PTR [rbx],xmm0
    0x21faeae: mov    QWORD PTR [rbx+0x20],0x0
    0x21faeb6: mov    rdi,rbx
    0x21faeb9: call   1e22d80 <GameCore::Definition::GovernmentBonusName::GovernmentBonusName()@plt>
    0x21faebe: mov    rax,QWORD PTR [r14]
    0x21faec1: xor    esi,esi
    0x21faec3: mov    rdi,r14
    0x21faec6: call   QWORD PTR [rax+0xf8]
    0x21faecc: mov    rdi,rbx
    0x21faecf: mov    esi,eax
    0x21faed1: call   1f39590 <GameCore::Definition::GovernmentBonusName::SetDatabaseRowId(int)@plt>
    0x21faed6: mov    rax,QWORD PTR [r14]
    0x21faed9: mov    esi,0x1
    0x21faede: mov    rdi,r14
    0x21faee1: call   QWORD PTR [rax+0xe8]
    0x21faee7: mov    rdi,rbx
    0x21faeea: mov    rsi,rax
    0x21faeed: call   1eb6700 <GameCore::Definition::GovernmentBonusName::SetGovernmentBonusType(char const*)@plt>
    0x21faef2: mov    rax,rbx
    0x21faef5: add    rsp,0x8
    0x21faef9: pop    rbx
    0x21faefa: pop    r14
    0x21faefc: ret
    0x21faefd: mov    r14,rax
    0x21faf00: mov    rdi,rbx
    0x21faf03: call   1e79f60 <operator delete(void*)@plt>
    0x21faf08: mov    rdi,r14
    0x21faf0b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fae90);
}

// XP2 pending 0x21faf10
const char * GovernmentBonusNameCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21faf10: lea    rax,[rip+0xc408b4]        # 2e3b7cb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5bab>
    0x21faf17: ret
    */
    xp2::unimplemented(0x21faf10);
}

// XP2 pending 0x21faf20
const char * GovernmentBonusNameCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21faf20: lea    rax,[rip+0xc408ce]        # 2e3b7f5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5bd5>
    0x21faf27: ret
    */
    xp2::unimplemented(0x21faf20);
}

} // namespace xp2::GameCore::Definition
