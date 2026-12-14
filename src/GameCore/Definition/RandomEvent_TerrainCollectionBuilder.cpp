#include "GameCore/Definition/RandomEvent_TerrainCollectionBuilder.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2209bc0
GameCore::Definition::RandomEvent_Terrain * RandomEvent_TerrainCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2209bc0: push   r14
    0x2209bc2: push   rbx
    0x2209bc3: push   rax
    0x2209bc4: mov    r14,rdi
    0x2209bc7: mov    edi,0x30
    0x2209bcc: call   1e72570 <operator new(unsigned long)@plt>
    0x2209bd1: mov    rbx,rax
    0x2209bd4: xorps  xmm0,xmm0
    0x2209bd7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2209bdb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2209bdf: movaps XMMWORD PTR [rbx],xmm0
    0x2209be2: mov    rdi,rbx
    0x2209be5: call   1eeeb50 <GameCore::Definition::RandomEvent_Terrain::RandomEvent_Terrain()@plt>
    0x2209bea: mov    rax,QWORD PTR [r14]
    0x2209bed: xor    esi,esi
    0x2209bef: mov    rdi,r14
    0x2209bf2: call   QWORD PTR [rax+0xf8]
    0x2209bf8: mov    rdi,rbx
    0x2209bfb: mov    esi,eax
    0x2209bfd: call   1e52cb0 <GameCore::Definition::RandomEvent_Terrain::SetDatabaseRowId(int)@plt>
    0x2209c02: mov    rax,QWORD PTR [r14]
    0x2209c05: mov    esi,0x1
    0x2209c0a: mov    rdi,r14
    0x2209c0d: call   QWORD PTR [rax+0xe8]
    0x2209c13: mov    rdi,rbx
    0x2209c16: mov    rsi,rax
    0x2209c19: call   1e018d0 <GameCore::Definition::RandomEvent_Terrain::SetRandomEventType(char const*)@plt>
    0x2209c1e: mov    rax,QWORD PTR [r14]
    0x2209c21: mov    esi,0x2
    0x2209c26: mov    rdi,r14
    0x2209c29: call   QWORD PTR [rax+0xe8]
    0x2209c2f: mov    rdi,rbx
    0x2209c32: mov    rsi,rax
    0x2209c35: call   1eb3690 <GameCore::Definition::RandomEvent_Terrain::SetTerrainType(char const*)@plt>
    0x2209c3a: mov    rax,rbx
    0x2209c3d: add    rsp,0x8
    0x2209c41: pop    rbx
    0x2209c42: pop    r14
    0x2209c44: ret
    0x2209c45: mov    r14,rax
    0x2209c48: mov    rdi,rbx
    0x2209c4b: call   1e79f60 <operator delete(void*)@plt>
    0x2209c50: mov    rdi,r14
    0x2209c53: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2209bc0);
}

// Linux XP2 RVA 0x2209c60
const char* RandomEvent_TerrainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Terrains";
}

// Linux XP2 RVA 0x2209c70
const char* RandomEvent_TerrainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, RandomEventType, TerrainType FROM RandomEvent_Terrains ORDER BY rowid";
}

} // namespace GameCore::Definition
