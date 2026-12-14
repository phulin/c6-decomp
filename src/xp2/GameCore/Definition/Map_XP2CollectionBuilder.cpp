#include "xp2/GameCore/Definition/Map_XP2CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22025f0
GameCore::Definition::Map_XP2 * Map_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22025f0: push   r14
    0x22025f2: push   rbx
    0x22025f3: push   rax
    0x22025f4: mov    rbx,rdi
    0x22025f7: mov    edi,0x40
    0x22025fc: call   1e72570 <operator new(unsigned long)@plt>
    0x2202601: mov    r14,rax
    0x2202604: xorps  xmm0,xmm0
    0x2202607: movaps XMMWORD PTR [r14+0x30],xmm0
    0x220260c: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2202611: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2202616: movaps XMMWORD PTR [r14],xmm0
    0x220261a: mov    rdi,r14
    0x220261d: call   1ecf8f0 <GameCore::Definition::Map_XP2::Map_XP2()@plt>
    0x2202622: mov    rax,QWORD PTR [rbx]
    0x2202625: xor    esi,esi
    0x2202627: mov    rdi,rbx
    0x220262a: call   QWORD PTR [rax+0xf8]
    0x2202630: mov    rdi,r14
    0x2202633: mov    esi,eax
    0x2202635: call   1e38460 <GameCore::Definition::Map_XP2::SetDatabaseRowId(int)@plt>
    0x220263a: mov    rax,QWORD PTR [rbx]
    0x220263d: mov    esi,0x1
    0x2202642: mov    rdi,rbx
    0x2202645: call   QWORD PTR [rax+0xf8]
    0x220264b: mov    rdi,r14
    0x220264e: mov    esi,eax
    0x2202650: call   1ed8630 <GameCore::Definition::Map_XP2::SetCO2For1DegreeTempRise(int)@plt>
    0x2202655: mov    rax,QWORD PTR [rbx]
    0x2202658: mov    esi,0x2
    0x220265d: mov    rdi,rbx
    0x2202660: call   QWORD PTR [rax+0xf8]
    0x2202666: mov    rdi,r14
    0x2202669: mov    esi,eax
    0x220266b: call   1e93440 <GameCore::Definition::Map_XP2::SetDesertPlotCountToLabel(int)@plt>
    0x2202670: mov    rax,QWORD PTR [rbx]
    0x2202673: mov    esi,0x3
    0x2202678: mov    rdi,rbx
    0x220267b: call   QWORD PTR [rax+0xf8]
    0x2202681: mov    rdi,r14
    0x2202684: mov    esi,eax
    0x2202686: call   1ea5020 <GameCore::Definition::Map_XP2::SetLakePlotCountToLabel(int)@plt>
    0x220268b: mov    rax,QWORD PTR [rbx]
    0x220268e: mov    esi,0x4
    0x2202693: mov    rdi,rbx
    0x2202696: call   QWORD PTR [rax+0xe8]
    0x220269c: mov    rdi,r14
    0x220269f: mov    rsi,rax
    0x22026a2: call   1f0aa70 <GameCore::Definition::Map_XP2::SetMapSizeType(char const*)@plt>
    0x22026a7: mov    rax,QWORD PTR [rbx]
    0x22026aa: mov    esi,0x5
    0x22026af: mov    rdi,rbx
    0x22026b2: call   QWORD PTR [rax+0xf8]
    0x22026b8: mov    rdi,r14
    0x22026bb: mov    esi,eax
    0x22026bd: call   1f77560 <GameCore::Definition::Map_XP2::SetMountainPlotCountToLabel(int)@plt>
    0x22026c2: mov    rax,QWORD PTR [rbx]
    0x22026c5: mov    esi,0x6
    0x22026ca: mov    rdi,rbx
    0x22026cd: call   QWORD PTR [rax+0xf8]
    0x22026d3: mov    rdi,r14
    0x22026d6: mov    esi,eax
    0x22026d8: call   1f56060 <GameCore::Definition::Map_XP2::SetOceanPlotCountToLabel(int)@plt>
    0x22026dd: mov    rax,QWORD PTR [rbx]
    0x22026e0: mov    esi,0x7
    0x22026e5: mov    rdi,rbx
    0x22026e8: call   QWORD PTR [rax+0xf8]
    0x22026ee: mov    rdi,r14
    0x22026f1: mov    esi,eax
    0x22026f3: call   1f68980 <GameCore::Definition::Map_XP2::SetSeaPlotCountToLabel(int)@plt>
    0x22026f8: mov    rax,r14
    0x22026fb: add    rsp,0x8
    0x22026ff: pop    rbx
    0x2202700: pop    r14
    0x2202702: ret
    0x2202703: mov    rbx,rax
    0x2202706: mov    rdi,r14
    0x2202709: call   1e79f60 <operator delete(void*)@plt>
    0x220270e: mov    rdi,rbx
    0x2202711: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22025f0);
}

// XP2 pending 0x2202720
const char * Map_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2202720: lea    rax,[rip+0xc3b838]        # 2e3df5f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x833f>
    0x2202727: ret
    */
    xp2::unimplemented(0x2202720);
}

// XP2 pending 0x2202730
const char * Map_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2202730: lea    rax,[rip+0xc3b846]        # 2e3df7d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x835d>
    0x2202737: ret
    */
    xp2::unimplemented(0x2202730);
}

} // namespace xp2::GameCore::Definition
