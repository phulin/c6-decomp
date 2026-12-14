#include "GameCore/Definition/RandomEvent_FeatureCollectionBuilder.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2209170
GameCore::Definition::RandomEvent_Feature * RandomEvent_FeatureCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2209170: push   r14
    0x2209172: push   rbx
    0x2209173: push   rax
    0x2209174: mov    r14,rdi
    0x2209177: mov    edi,0x30
    0x220917c: call   1e72570 <operator new(unsigned long)@plt>
    0x2209181: mov    rbx,rax
    0x2209184: xorps  xmm0,xmm0
    0x2209187: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220918b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220918f: movaps XMMWORD PTR [rbx],xmm0
    0x2209192: mov    rdi,rbx
    0x2209195: call   1f959a0 <GameCore::Definition::RandomEvent_Feature::RandomEvent_Feature()@plt>
    0x220919a: mov    rax,QWORD PTR [r14]
    0x220919d: xor    esi,esi
    0x220919f: mov    rdi,r14
    0x22091a2: call   QWORD PTR [rax+0xf8]
    0x22091a8: mov    rdi,rbx
    0x22091ab: mov    esi,eax
    0x22091ad: call   1f3b270 <GameCore::Definition::RandomEvent_Feature::SetDatabaseRowId(int)@plt>
    0x22091b2: mov    rax,QWORD PTR [r14]
    0x22091b5: mov    esi,0x1
    0x22091ba: mov    rdi,r14
    0x22091bd: call   QWORD PTR [rax+0xe8]
    0x22091c3: mov    rdi,rbx
    0x22091c6: mov    rsi,rax
    0x22091c9: call   1f9def0 <GameCore::Definition::RandomEvent_Feature::SetFeatureType(char const*)@plt>
    0x22091ce: mov    rax,QWORD PTR [r14]
    0x22091d1: mov    esi,0x2
    0x22091d6: mov    rdi,r14
    0x22091d9: call   QWORD PTR [rax+0xe8]
    0x22091df: mov    rdi,rbx
    0x22091e2: mov    rsi,rax
    0x22091e5: call   1e22650 <GameCore::Definition::RandomEvent_Feature::SetRandomEventType(char const*)@plt>
    0x22091ea: mov    rax,rbx
    0x22091ed: add    rsp,0x8
    0x22091f1: pop    rbx
    0x22091f2: pop    r14
    0x22091f4: ret
    0x22091f5: mov    r14,rax
    0x22091f8: mov    rdi,rbx
    0x22091fb: call   1e79f60 <operator delete(void*)@plt>
    0x2209200: mov    rdi,r14
    0x2209203: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2209170);
}

// Linux XP2 RVA 0x2209210
const char* RandomEvent_FeatureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Features";
}

// Linux XP2 RVA 0x2209220
const char* RandomEvent_FeatureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, RandomEventType FROM RandomEvent_Features ORDER BY rowid";
}

} // namespace GameCore::Definition
