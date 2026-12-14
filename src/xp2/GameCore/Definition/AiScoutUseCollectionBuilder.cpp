#include "xp2/GameCore/Definition/AiScoutUseCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e8d30
GameCore::Definition::AiScoutUse * AiScoutUseCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e8d30: push   r14
    0x21e8d32: push   rbx
    0x21e8d33: push   rax
    0x21e8d34: mov    r14,rdi
    0x21e8d37: mov    edi,0x28
    0x21e8d3c: call   1e72570 <operator new(unsigned long)@plt>
    0x21e8d41: mov    rbx,rax
    0x21e8d44: xorps  xmm0,xmm0
    0x21e8d47: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21e8d4b: movaps XMMWORD PTR [rbx],xmm0
    0x21e8d4e: mov    QWORD PTR [rbx+0x20],0x0
    0x21e8d56: mov    rdi,rbx
    0x21e8d59: call   1f6cd60 <GameCore::Definition::AiScoutUse::AiScoutUse()@plt>
    0x21e8d5e: mov    rax,QWORD PTR [r14]
    0x21e8d61: xor    esi,esi
    0x21e8d63: mov    rdi,r14
    0x21e8d66: call   QWORD PTR [rax+0xf8]
    0x21e8d6c: mov    rdi,rbx
    0x21e8d6f: mov    esi,eax
    0x21e8d71: call   1f9a8d0 <GameCore::Definition::AiScoutUse::SetDatabaseRowId(int)@plt>
    0x21e8d76: mov    rax,QWORD PTR [r14]
    0x21e8d79: mov    esi,0x1
    0x21e8d7e: mov    rdi,r14
    0x21e8d81: call   QWORD PTR [rax+0xe8]
    0x21e8d87: mov    rdi,rbx
    0x21e8d8a: mov    rsi,rax
    0x21e8d8d: call   1f4e520 <GameCore::Definition::AiScoutUse::SetScoutUseType(char const*)@plt>
    0x21e8d92: mov    rax,rbx
    0x21e8d95: add    rsp,0x8
    0x21e8d99: pop    rbx
    0x21e8d9a: pop    r14
    0x21e8d9c: ret
    0x21e8d9d: mov    r14,rax
    0x21e8da0: mov    rdi,rbx
    0x21e8da3: call   1e79f60 <operator delete(void*)@plt>
    0x21e8da8: mov    rdi,r14
    0x21e8dab: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e8d30);
}

// XP2 pending 0x21e8db0
const char * AiScoutUseCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e8db0: lea    rax,[rip+0xc4d553]        # 2e3630a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6ea>
    0x21e8db7: ret
    */
    xp2::unimplemented(0x21e8db0);
}

// XP2 pending 0x21e8dc0
const char * AiScoutUseCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e8dc0: lea    rax,[rip+0xc4d564]        # 2e3632b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x70b>
    0x21e8dc7: ret
    */
    xp2::unimplemented(0x21e8dc0);
}

} // namespace xp2::GameCore::Definition
