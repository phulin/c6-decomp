#include "GameCore/Definition/GreatWork_MODECollectionBuilder.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21fe040
GameCore::Definition::GreatWork_MODE * GreatWork_MODECollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fe040: push   r14
    0x21fe042: push   rbx
    0x21fe043: push   rax
    0x21fe044: mov    r14,rdi
    0x21fe047: mov    edi,0x38
    0x21fe04c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fe051: mov    rbx,rax
    0x21fe054: xorps  xmm0,xmm0
    0x21fe057: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fe05b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fe05f: movaps XMMWORD PTR [rbx],xmm0
    0x21fe062: mov    QWORD PTR [rbx+0x30],0x0
    0x21fe06a: mov    rdi,rbx
    0x21fe06d: call   1e03c60 <GameCore::Definition::GreatWork_MODE::GreatWork_MODE()@plt>
    0x21fe072: mov    rax,QWORD PTR [r14]
    0x21fe075: xor    esi,esi
    0x21fe077: mov    rdi,r14
    0x21fe07a: call   QWORD PTR [rax+0xf8]
    0x21fe080: mov    rdi,rbx
    0x21fe083: mov    esi,eax
    0x21fe085: call   1ebb5e0 <GameCore::Definition::GreatWork_MODE::SetDatabaseRowId(int)@plt>
    0x21fe08a: mov    rax,QWORD PTR [r14]
    0x21fe08d: mov    esi,0x1
    0x21fe092: mov    rdi,r14
    0x21fe095: call   QWORD PTR [rax+0xe8]
    0x21fe09b: mov    rdi,rbx
    0x21fe09e: mov    rsi,rax
    0x21fe0a1: call   1e4e1d0 <GameCore::Definition::GreatWork_MODE::SetGreatWorkType(char const*)@plt>
    0x21fe0a6: mov    rax,QWORD PTR [r14]
    0x21fe0a9: mov    esi,0x2
    0x21fe0ae: mov    rdi,r14
    0x21fe0b1: call   QWORD PTR [rax+0xd0]
    0x21fe0b7: cmp    eax,0x5
    0x21fe0ba: jne    21fe0c3
    0x21fe0bc: xor    esi,esi
    0x21fe0be: mov    rdi,rbx
    0x21fe0c1: jmp    21fe0da
    0x21fe0c3: mov    rax,QWORD PTR [r14]
    0x21fe0c6: mov    esi,0x2
    0x21fe0cb: mov    rdi,r14
    0x21fe0ce: call   QWORD PTR [rax+0xe8]
    0x21fe0d4: mov    rdi,rbx
    0x21fe0d7: mov    rsi,rax
    0x21fe0da: call   1f29da0 <GameCore::Definition::GreatWork_MODE::SetRequiredGovernor(char const*)@plt>
    0x21fe0df: mov    rax,rbx
    0x21fe0e2: add    rsp,0x8
    0x21fe0e6: pop    rbx
    0x21fe0e7: pop    r14
    0x21fe0e9: ret
    0x21fe0ea: mov    r14,rax
    0x21fe0ed: mov    rdi,rbx
    0x21fe0f0: call   1e79f60 <operator delete(void*)@plt>
    0x21fe0f5: mov    rdi,r14
    0x21fe0f8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fe040);
}

// Linux XP2 RVA 0x21fe100
const char* GreatWork_MODECollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWorks_MODE";
}

// Linux XP2 RVA 0x21fe110
const char* GreatWork_MODECollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatWorkType, RequiredGovernor FROM GreatWorks_MODE ORDER BY rowid";
}

} // namespace GameCore::Definition
