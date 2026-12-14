#include "xp2/GameCore/Definition/UnitAiInfoCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221c580
GameCore::Definition::UnitAiInfo * UnitAiInfoCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221c580: push   r14
    0x221c582: push   rbx
    0x221c583: push   rax
    0x221c584: mov    r14,rdi
    0x221c587: mov    edi,0x38
    0x221c58c: call   1e72570 <operator new(unsigned long)@plt>
    0x221c591: mov    rbx,rax
    0x221c594: xorps  xmm0,xmm0
    0x221c597: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221c59b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221c59f: movaps XMMWORD PTR [rbx],xmm0
    0x221c5a2: mov    QWORD PTR [rbx+0x30],0x0
    0x221c5aa: mov    rdi,rbx
    0x221c5ad: call   1f93400 <GameCore::Definition::UnitAiInfo::UnitAiInfo()@plt>
    0x221c5b2: mov    rax,QWORD PTR [r14]
    0x221c5b5: xor    esi,esi
    0x221c5b7: mov    rdi,r14
    0x221c5ba: call   QWORD PTR [rax+0xf8]
    0x221c5c0: mov    rdi,rbx
    0x221c5c3: mov    esi,eax
    0x221c5c5: call   1ee7320 <GameCore::Definition::UnitAiInfo::SetDatabaseRowId(int)@plt>
    0x221c5ca: mov    rax,QWORD PTR [r14]
    0x221c5cd: mov    esi,0x1
    0x221c5d2: mov    rdi,r14
    0x221c5d5: call   QWORD PTR [rax+0xe8]
    0x221c5db: mov    rdi,rbx
    0x221c5de: mov    rsi,rax
    0x221c5e1: call   1e9f110 <GameCore::Definition::UnitAiInfo::SetAiType(char const*)@plt>
    0x221c5e6: mov    rax,QWORD PTR [r14]
    0x221c5e9: mov    esi,0x2
    0x221c5ee: mov    rdi,r14
    0x221c5f1: call   QWORD PTR [rax+0xe8]
    0x221c5f7: mov    rdi,rbx
    0x221c5fa: mov    rsi,rax
    0x221c5fd: call   1f364b0 <GameCore::Definition::UnitAiInfo::SetUnitType(char const*)@plt>
    0x221c602: mov    rax,rbx
    0x221c605: add    rsp,0x8
    0x221c609: pop    rbx
    0x221c60a: pop    r14
    0x221c60c: ret
    0x221c60d: mov    r14,rax
    0x221c610: mov    rdi,rbx
    0x221c613: call   1e79f60 <operator delete(void*)@plt>
    0x221c618: mov    rdi,r14
    0x221c61b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221c580);
}

// XP2 pending 0x221c620
const char * UnitAiInfoCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221c620: lea    rax,[rip+0xc26704]        # 2e42d2b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd10b>
    0x221c627: ret
    */
    xp2::unimplemented(0x221c620);
}

// XP2 pending 0x221c630
const char * UnitAiInfoCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221c630: lea    rax,[rip+0xc26715]        # 2e42d4c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd12c>
    0x221c637: ret
    */
    xp2::unimplemented(0x221c630);
}

} // namespace xp2::GameCore::Definition
