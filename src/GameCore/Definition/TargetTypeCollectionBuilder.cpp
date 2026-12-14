#include "GameCore/Definition/TargetTypeCollectionBuilder.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2219420
GameCore::Definition::TargetType * TargetTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2219420: push   r14
    0x2219422: push   rbx
    0x2219423: push   rax
    0x2219424: mov    r14,rdi
    0x2219427: mov    edi,0x28
    0x221942c: call   1e72570 <operator new(unsigned long)@plt>
    0x2219431: mov    rbx,rax
    0x2219434: xorps  xmm0,xmm0
    0x2219437: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221943b: movaps XMMWORD PTR [rbx],xmm0
    0x221943e: mov    QWORD PTR [rbx+0x20],0x0
    0x2219446: mov    rdi,rbx
    0x2219449: call   1e8e5f0 <GameCore::Definition::TargetType::TargetType()@plt>
    0x221944e: mov    rax,QWORD PTR [r14]
    0x2219451: xor    esi,esi
    0x2219453: mov    rdi,r14
    0x2219456: call   QWORD PTR [rax+0xf8]
    0x221945c: mov    rdi,rbx
    0x221945f: mov    esi,eax
    0x2219461: call   1f90540 <GameCore::Definition::TargetType::SetDatabaseRowId(int)@plt>
    0x2219466: mov    rax,QWORD PTR [r14]
    0x2219469: mov    esi,0x1
    0x221946e: mov    rdi,r14
    0x2219471: call   QWORD PTR [rax+0xe8]
    0x2219477: mov    rdi,rbx
    0x221947a: mov    rsi,rax
    0x221947d: call   1e5a2e0 <GameCore::Definition::TargetType::SetTargetType(char const*)@plt>
    0x2219482: mov    rax,rbx
    0x2219485: add    rsp,0x8
    0x2219489: pop    rbx
    0x221948a: pop    r14
    0x221948c: ret
    0x221948d: mov    r14,rax
    0x2219490: mov    rdi,rbx
    0x2219493: call   1e79f60 <operator delete(void*)@plt>
    0x2219498: mov    rdi,r14
    0x221949b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2219420);
}

// Linux XP2 RVA 0x22194a0
const char* TargetTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TargetTypes";
}

// Linux XP2 RVA 0x22194b0
const char* TargetTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, TargetType FROM TargetTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
