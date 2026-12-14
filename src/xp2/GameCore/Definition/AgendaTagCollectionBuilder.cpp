#include "xp2/GameCore/Definition/AgendaTagCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e8360
GameCore::Definition::AgendaTag * AgendaTagCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e8360: push   r14
    0x21e8362: push   rbx
    0x21e8363: push   rax
    0x21e8364: mov    r14,rdi
    0x21e8367: mov    edi,0x40
    0x21e836c: call   1e72570 <operator new(unsigned long)@plt>
    0x21e8371: mov    rbx,rax
    0x21e8374: xorps  xmm0,xmm0
    0x21e8377: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21e837b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21e837f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21e8383: movaps XMMWORD PTR [rbx],xmm0
    0x21e8386: mov    rdi,rbx
    0x21e8389: call   1f763c0 <GameCore::Definition::AgendaTag::AgendaTag()@plt>
    0x21e838e: mov    rax,QWORD PTR [r14]
    0x21e8391: xor    esi,esi
    0x21e8393: mov    rdi,r14
    0x21e8396: call   QWORD PTR [rax+0xf8]
    0x21e839c: mov    rdi,rbx
    0x21e839f: mov    esi,eax
    0x21e83a1: call   1eacba0 <GameCore::Definition::AgendaTag::SetDatabaseRowId(int)@plt>
    0x21e83a6: mov    rax,QWORD PTR [r14]
    0x21e83a9: mov    esi,0x1
    0x21e83ae: mov    rdi,r14
    0x21e83b1: call   QWORD PTR [rax+0xe8]
    0x21e83b7: mov    rdi,rbx
    0x21e83ba: mov    rsi,rax
    0x21e83bd: call   1ee0c60 <GameCore::Definition::AgendaTag::SetAgendaTagType(char const*)@plt>
    0x21e83c2: mov    rax,rbx
    0x21e83c5: add    rsp,0x8
    0x21e83c9: pop    rbx
    0x21e83ca: pop    r14
    0x21e83cc: ret
    0x21e83cd: mov    r14,rax
    0x21e83d0: mov    rdi,rbx
    0x21e83d3: call   1e79f60 <operator delete(void*)@plt>
    0x21e83d8: mov    rdi,r14
    0x21e83db: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e8360);
}

// XP2 pending 0x21e83e0
const char * AgendaTagCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e83e0: lea    rax,[rip+0xc4dc1a]        # 2e36001 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3e1>
    0x21e83e7: ret
    */
    xp2::unimplemented(0x21e83e0);
}

// XP2 pending 0x21e83f0
const char * AgendaTagCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e83f0: lea    rax,[rip+0xc4dc2a]        # 2e36021 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x401>
    0x21e83f7: ret
    */
    xp2::unimplemented(0x21e83f0);
}

} // namespace xp2::GameCore::Definition
