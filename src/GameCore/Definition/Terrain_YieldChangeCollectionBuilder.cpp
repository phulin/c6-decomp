#include "GameCore/Definition/Terrain_YieldChangeCollectionBuilder.hpp"

namespace GameCore::Definition {

// XP2 pending 0x221a060
GameCore::Definition::Terrain_YieldChange * Terrain_YieldChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221a060: push   r14
    0x221a062: push   rbx
    0x221a063: push   rax
    0x221a064: mov    r14,rdi
    0x221a067: mov    edi,0x40
    0x221a06c: call   1e72570 <operator new(unsigned long)@plt>
    0x221a071: mov    rbx,rax
    0x221a074: xorps  xmm0,xmm0
    0x221a077: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221a07b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221a07f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221a083: movaps XMMWORD PTR [rbx],xmm0
    0x221a086: mov    rdi,rbx
    0x221a089: call   1ef7190 <GameCore::Definition::Terrain_YieldChange::Terrain_YieldChange()@plt>
    0x221a08e: mov    rax,QWORD PTR [r14]
    0x221a091: xor    esi,esi
    0x221a093: mov    rdi,r14
    0x221a096: call   QWORD PTR [rax+0xf8]
    0x221a09c: mov    rdi,rbx
    0x221a09f: mov    esi,eax
    0x221a0a1: call   1f6fbe0 <GameCore::Definition::Terrain_YieldChange::SetDatabaseRowId(int)@plt>
    0x221a0a6: mov    rax,QWORD PTR [r14]
    0x221a0a9: mov    esi,0x1
    0x221a0ae: mov    rdi,r14
    0x221a0b1: call   QWORD PTR [rax+0xe8]
    0x221a0b7: mov    rdi,rbx
    0x221a0ba: mov    rsi,rax
    0x221a0bd: call   1f90ea0 <GameCore::Definition::Terrain_YieldChange::SetTerrainType(char const*)@plt>
    0x221a0c2: mov    rax,QWORD PTR [r14]
    0x221a0c5: mov    esi,0x2
    0x221a0ca: mov    rdi,r14
    0x221a0cd: call   QWORD PTR [rax+0xf8]
    0x221a0d3: mov    rdi,rbx
    0x221a0d6: mov    esi,eax
    0x221a0d8: call   1e9ee10 <GameCore::Definition::Terrain_YieldChange::SetYieldChange(int)@plt>
    0x221a0dd: mov    rax,QWORD PTR [r14]
    0x221a0e0: mov    esi,0x3
    0x221a0e5: mov    rdi,r14
    0x221a0e8: call   QWORD PTR [rax+0xe8]
    0x221a0ee: mov    rdi,rbx
    0x221a0f1: mov    rsi,rax
    0x221a0f4: call   1f88590 <GameCore::Definition::Terrain_YieldChange::SetYieldType(char const*)@plt>
    0x221a0f9: mov    rax,rbx
    0x221a0fc: add    rsp,0x8
    0x221a100: pop    rbx
    0x221a101: pop    r14
    0x221a103: ret
    0x221a104: mov    r14,rax
    0x221a107: mov    rdi,rbx
    0x221a10a: call   1e79f60 <operator delete(void*)@plt>
    0x221a10f: mov    rdi,r14
    0x221a112: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221a060);
}

// Linux XP2 RVA 0x221a120
const char* Terrain_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Terrain_YieldChanges";
}

// Linux XP2 RVA 0x221a130
const char* Terrain_YieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, TerrainType, YieldChange, YieldType FROM Terrain_YieldChanges ORDER BY rowid";
}

} // namespace GameCore::Definition
