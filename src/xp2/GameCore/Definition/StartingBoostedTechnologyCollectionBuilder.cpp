#include "xp2/GameCore/Definition/StartingBoostedTechnologyCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2218680
GameCore::Definition::StartingBoostedTechnology * StartingBoostedTechnologyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2218680: push   r14
    0x2218682: push   rbx
    0x2218683: push   rax
    0x2218684: mov    r14,rdi
    0x2218687: mov    edi,0x38
    0x221868c: call   1e72570 <operator new(unsigned long)@plt>
    0x2218691: mov    rbx,rax
    0x2218694: xorps  xmm0,xmm0
    0x2218697: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221869b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221869f: movaps XMMWORD PTR [rbx],xmm0
    0x22186a2: mov    QWORD PTR [rbx+0x30],0x0
    0x22186aa: mov    rdi,rbx
    0x22186ad: call   1e09930 <GameCore::Definition::StartingBoostedTechnology::StartingBoostedTechnology()@plt>
    0x22186b2: mov    rax,QWORD PTR [r14]
    0x22186b5: xor    esi,esi
    0x22186b7: mov    rdi,r14
    0x22186ba: call   QWORD PTR [rax+0xf8]
    0x22186c0: mov    rdi,rbx
    0x22186c3: mov    esi,eax
    0x22186c5: call   1f85b70 <GameCore::Definition::StartingBoostedTechnology::SetDatabaseRowId(int)@plt>
    0x22186ca: mov    rax,QWORD PTR [r14]
    0x22186cd: mov    esi,0x1
    0x22186d2: mov    rdi,r14
    0x22186d5: call   QWORD PTR [rax+0xe8]
    0x22186db: mov    rdi,rbx
    0x22186de: mov    rsi,rax
    0x22186e1: call   1f45800 <GameCore::Definition::StartingBoostedTechnology::SetEra(char const*)@plt>
    0x22186e6: mov    rax,QWORD PTR [r14]
    0x22186e9: mov    esi,0x2
    0x22186ee: mov    rdi,r14
    0x22186f1: call   QWORD PTR [rax+0xe8]
    0x22186f7: mov    rdi,rbx
    0x22186fa: mov    rsi,rax
    0x22186fd: call   1f46290 <GameCore::Definition::StartingBoostedTechnology::SetTechnology(char const*)@plt>
    0x2218702: mov    rax,rbx
    0x2218705: add    rsp,0x8
    0x2218709: pop    rbx
    0x221870a: pop    r14
    0x221870c: ret
    0x221870d: mov    r14,rax
    0x2218710: mov    rdi,rbx
    0x2218713: call   1e79f60 <operator delete(void*)@plt>
    0x2218718: mov    rdi,r14
    0x221871b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2218680);
}

// XP2 pending 0x2218720
const char * StartingBoostedTechnologyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2218720: lea    rax,[rip+0xc29428]        # 2e41b4f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbf2f>
    0x2218727: ret
    */
    xp2::unimplemented(0x2218720);
}

// XP2 pending 0x2218730
const char * StartingBoostedTechnologyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2218730: lea    rax,[rip+0xc29449]        # 2e41b80 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xbf60>
    0x2218737: ret
    */
    xp2::unimplemented(0x2218730);
}

} // namespace xp2::GameCore::Definition
