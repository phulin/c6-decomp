#include "xp2/GameCore/Definition/Improvement_ValidAdjacentTerrainCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22006a0
GameCore::Definition::Improvement_ValidAdjacentTerrain * Improvement_ValidAdjacentTerrainCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22006a0: push   r14
    0x22006a2: push   rbx
    0x22006a3: push   rax
    0x22006a4: mov    r14,rdi
    0x22006a7: mov    edi,0x38
    0x22006ac: call   1e72570 <operator new(unsigned long)@plt>
    0x22006b1: mov    rbx,rax
    0x22006b4: xorps  xmm0,xmm0
    0x22006b7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22006bb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22006bf: movaps XMMWORD PTR [rbx],xmm0
    0x22006c2: mov    QWORD PTR [rbx+0x30],0x0
    0x22006ca: mov    rdi,rbx
    0x22006cd: call   1fb4b80 <GameCore::Definition::Improvement_ValidAdjacentTerrain::Improvement_ValidAdjacentTerrain()@plt>
    0x22006d2: mov    rax,QWORD PTR [r14]
    0x22006d5: xor    esi,esi
    0x22006d7: mov    rdi,r14
    0x22006da: call   QWORD PTR [rax+0xf8]
    0x22006e0: mov    rdi,rbx
    0x22006e3: mov    esi,eax
    0x22006e5: call   1eb91f0 <GameCore::Definition::Improvement_ValidAdjacentTerrain::SetDatabaseRowId(int)@plt>
    0x22006ea: mov    rax,QWORD PTR [r14]
    0x22006ed: mov    esi,0x1
    0x22006f2: mov    rdi,r14
    0x22006f5: call   QWORD PTR [rax+0xe8]
    0x22006fb: mov    rdi,rbx
    0x22006fe: mov    rsi,rax
    0x2200701: call   1e13fd0 <GameCore::Definition::Improvement_ValidAdjacentTerrain::SetImprovementType(char const*)@plt>
    0x2200706: mov    rax,QWORD PTR [r14]
    0x2200709: mov    esi,0x2
    0x220070e: mov    rdi,r14
    0x2200711: call   QWORD PTR [rax+0xe8]
    0x2200717: mov    rdi,rbx
    0x220071a: mov    rsi,rax
    0x220071d: call   1fb7750 <GameCore::Definition::Improvement_ValidAdjacentTerrain::SetTerrainType(char const*)@plt>
    0x2200722: mov    rax,rbx
    0x2200725: add    rsp,0x8
    0x2200729: pop    rbx
    0x220072a: pop    r14
    0x220072c: ret
    0x220072d: mov    r14,rax
    0x2200730: mov    rdi,rbx
    0x2200733: call   1e79f60 <operator delete(void*)@plt>
    0x2200738: mov    rdi,r14
    0x220073b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22006a0);
}

// XP2 pending 0x2200740
const char * Improvement_ValidAdjacentTerrainCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2200740: lea    rax,[rip+0xc3cd03]        # 2e3d44a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x782a>
    0x2200747: ret
    */
    xp2::unimplemented(0x2200740);
}

// XP2 pending 0x2200750
const char * Improvement_ValidAdjacentTerrainCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2200750: lea    rax,[rip+0xc3cd2a]        # 2e3d481 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7861>
    0x2200757: ret
    */
    xp2::unimplemented(0x2200750);
}

} // namespace xp2::GameCore::Definition
