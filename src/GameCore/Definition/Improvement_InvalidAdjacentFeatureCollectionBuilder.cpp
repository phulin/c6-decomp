#include "GameCore/Definition/Improvement_InvalidAdjacentFeatureCollectionBuilder.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2200070
GameCore::Definition::Improvement_InvalidAdjacentFeature * Improvement_InvalidAdjacentFeatureCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2200070: push   r14
    0x2200072: push   rbx
    0x2200073: push   rax
    0x2200074: mov    r14,rdi
    0x2200077: mov    edi,0x38
    0x220007c: call   1e72570 <operator new(unsigned long)@plt>
    0x2200081: mov    rbx,rax
    0x2200084: xorps  xmm0,xmm0
    0x2200087: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220008b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220008f: movaps XMMWORD PTR [rbx],xmm0
    0x2200092: mov    QWORD PTR [rbx+0x30],0x0
    0x220009a: mov    rdi,rbx
    0x220009d: call   1faeb90 <GameCore::Definition::Improvement_InvalidAdjacentFeature::Improvement_InvalidAdjacentFeature()@plt>
    0x22000a2: mov    rax,QWORD PTR [r14]
    0x22000a5: xor    esi,esi
    0x22000a7: mov    rdi,r14
    0x22000aa: call   QWORD PTR [rax+0xf8]
    0x22000b0: mov    rdi,rbx
    0x22000b3: mov    esi,eax
    0x22000b5: call   1eb8b80 <GameCore::Definition::Improvement_InvalidAdjacentFeature::SetDatabaseRowId(int)@plt>
    0x22000ba: mov    rax,QWORD PTR [r14]
    0x22000bd: mov    esi,0x1
    0x22000c2: mov    rdi,r14
    0x22000c5: call   QWORD PTR [rax+0xe8]
    0x22000cb: mov    rdi,rbx
    0x22000ce: mov    rsi,rax
    0x22000d1: call   1f03b10 <GameCore::Definition::Improvement_InvalidAdjacentFeature::SetFeatureType(char const*)@plt>
    0x22000d6: mov    rax,QWORD PTR [r14]
    0x22000d9: mov    esi,0x2
    0x22000de: mov    rdi,r14
    0x22000e1: call   QWORD PTR [rax+0xe8]
    0x22000e7: mov    rdi,rbx
    0x22000ea: mov    rsi,rax
    0x22000ed: call   1f3a500 <GameCore::Definition::Improvement_InvalidAdjacentFeature::SetImprovementType(char const*)@plt>
    0x22000f2: mov    rax,rbx
    0x22000f5: add    rsp,0x8
    0x22000f9: pop    rbx
    0x22000fa: pop    r14
    0x22000fc: ret
    0x22000fd: mov    r14,rax
    0x2200100: mov    rdi,rbx
    0x2200103: call   1e79f60 <operator delete(void*)@plt>
    0x2200108: mov    rdi,r14
    0x220010b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2200070);
}

// Linux XP2 RVA 0x2200110
const char* Improvement_InvalidAdjacentFeatureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_InvalidAdjacentFeatures";
}

// Linux XP2 RVA 0x2200120
const char* Improvement_InvalidAdjacentFeatureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, ImprovementType FROM Improvement_InvalidAdjacentFeatures ORDER BY rowid";
}

} // namespace GameCore::Definition
