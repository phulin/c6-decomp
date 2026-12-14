#include "xp2/GameCore/Definition/SeasonCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2217690
GameCore::Definition::Season * SeasonCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2217690: push   r14
    0x2217692: push   rbx
    0x2217693: push   rax
    0x2217694: mov    r14,rdi
    0x2217697: mov    edi,0x30
    0x221769c: call   1e72570 <operator new(unsigned long)@plt>
    0x22176a1: mov    rbx,rax
    0x22176a4: xorps  xmm0,xmm0
    0x22176a7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22176ab: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22176af: movaps XMMWORD PTR [rbx],xmm0
    0x22176b2: mov    rdi,rbx
    0x22176b5: call   1f2ee60 <GameCore::Definition::Season::Season()@plt>
    0x22176ba: mov    rax,QWORD PTR [r14]
    0x22176bd: xor    esi,esi
    0x22176bf: mov    rdi,r14
    0x22176c2: call   QWORD PTR [rax+0xf8]
    0x22176c8: mov    rdi,rbx
    0x22176cb: mov    esi,eax
    0x22176cd: call   1ef4c50 <GameCore::Definition::Season::SetDatabaseRowId(int)@plt>
    0x22176d2: mov    rax,QWORD PTR [r14]
    0x22176d5: mov    esi,0x1
    0x22176da: mov    rdi,r14
    0x22176dd: call   QWORD PTR [rax+0xe8]
    0x22176e3: mov    rdi,rbx
    0x22176e6: mov    rsi,rax
    0x22176e9: call   1f42df0 <GameCore::Definition::Season::SetDescription(char const*)@plt>
    0x22176ee: mov    rax,QWORD PTR [r14]
    0x22176f1: mov    esi,0x2
    0x22176f6: mov    rdi,r14
    0x22176f9: call   QWORD PTR [rax+0xe8]
    0x22176ff: mov    rdi,rbx
    0x2217702: mov    rsi,rax
    0x2217705: call   1f7f3f0 <GameCore::Definition::Season::SetSeasonType(char const*)@plt>
    0x221770a: mov    rax,rbx
    0x221770d: add    rsp,0x8
    0x2217711: pop    rbx
    0x2217712: pop    r14
    0x2217714: ret
    0x2217715: mov    r14,rax
    0x2217718: mov    rdi,rbx
    0x221771b: call   1e79f60 <operator delete(void*)@plt>
    0x2217720: mov    rdi,r14
    0x2217723: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2217690);
}

// XP2 pending 0x2217730
const char * SeasonCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2217730: lea    rax,[rip+0xc29d4f]        # 2e41486 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb866>
    0x2217737: ret
    */
    xp2::unimplemented(0x2217730);
}

// XP2 pending 0x2217740
const char * SeasonCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2217740: lea    rax,[rip+0xc29d5c]        # 2e414a3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb883>
    0x2217747: ret
    */
    xp2::unimplemented(0x2217740);
}

} // namespace xp2::GameCore::Definition
