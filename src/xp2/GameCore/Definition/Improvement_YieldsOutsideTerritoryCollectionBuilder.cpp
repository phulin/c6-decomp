#include "xp2/GameCore/Definition/Improvement_YieldsOutsideTerritoryCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22011d0
GameCore::Definition::Improvement_YieldsOutsideTerritory * Improvement_YieldsOutsideTerritoryCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22011d0: push   r14
    0x22011d2: push   rbx
    0x22011d3: push   rax
    0x22011d4: mov    r14,rdi
    0x22011d7: mov    edi,0x28
    0x22011dc: call   1e72570 <operator new(unsigned long)@plt>
    0x22011e1: mov    rbx,rax
    0x22011e4: xorps  xmm0,xmm0
    0x22011e7: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22011eb: movaps XMMWORD PTR [rbx],xmm0
    0x22011ee: mov    QWORD PTR [rbx+0x20],0x0
    0x22011f6: mov    rdi,rbx
    0x22011f9: call   1fb39d0 <GameCore::Definition::Improvement_YieldsOutsideTerritory::Improvement_YieldsOutsideTerritory()@plt>
    0x22011fe: mov    rax,QWORD PTR [r14]
    0x2201201: xor    esi,esi
    0x2201203: mov    rdi,r14
    0x2201206: call   QWORD PTR [rax+0xf8]
    0x220120c: mov    rdi,rbx
    0x220120f: mov    esi,eax
    0x2201211: call   1e59470 <GameCore::Definition::Improvement_YieldsOutsideTerritory::SetDatabaseRowId(int)@plt>
    0x2201216: mov    rax,QWORD PTR [r14]
    0x2201219: mov    esi,0x1
    0x220121e: mov    rdi,r14
    0x2201221: call   QWORD PTR [rax+0xe8]
    0x2201227: mov    rdi,rbx
    0x220122a: mov    rsi,rax
    0x220122d: call   1e20590 <GameCore::Definition::Improvement_YieldsOutsideTerritory::SetImprovementType(char const*)@plt>
    0x2201232: mov    rax,rbx
    0x2201235: add    rsp,0x8
    0x2201239: pop    rbx
    0x220123a: pop    r14
    0x220123c: ret
    0x220123d: mov    r14,rax
    0x2201240: mov    rdi,rbx
    0x2201243: call   1e79f60 <operator delete(void*)@plt>
    0x2201248: mov    rdi,r14
    0x220124b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22011d0);
}

// XP2 pending 0x2201250
const char * Improvement_YieldsOutsideTerritoryCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2201250: lea    rax,[rip+0xc3c661]        # 2e3d8b8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7c98>
    0x2201257: ret
    */
    xp2::unimplemented(0x2201250);
}

// XP2 pending 0x2201260
const char * Improvement_YieldsOutsideTerritoryCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2201260: lea    rax,[rip+0xc3c68b]        # 2e3d8f2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x7cd2>
    0x2201267: ret
    */
    xp2::unimplemented(0x2201260);
}

} // namespace xp2::GameCore::Definition
