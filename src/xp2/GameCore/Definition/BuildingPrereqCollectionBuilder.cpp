#include "xp2/GameCore/Definition/BuildingPrereqCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ed840
GameCore::Definition::BuildingPrereq * BuildingPrereqCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ed840: push   r14
    0x21ed842: push   rbx
    0x21ed843: push   rax
    0x21ed844: mov    r14,rdi
    0x21ed847: mov    edi,0x38
    0x21ed84c: call   1e72570 <operator new(unsigned long)@plt>
    0x21ed851: mov    rbx,rax
    0x21ed854: xorps  xmm0,xmm0
    0x21ed857: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21ed85b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21ed85f: movaps XMMWORD PTR [rbx],xmm0
    0x21ed862: mov    QWORD PTR [rbx+0x30],0x0
    0x21ed86a: mov    rdi,rbx
    0x21ed86d: call   1f35e70 <GameCore::Definition::BuildingPrereq::BuildingPrereq()@plt>
    0x21ed872: mov    rax,QWORD PTR [r14]
    0x21ed875: xor    esi,esi
    0x21ed877: mov    rdi,r14
    0x21ed87a: call   QWORD PTR [rax+0xf8]
    0x21ed880: mov    rdi,rbx
    0x21ed883: mov    esi,eax
    0x21ed885: call   1e44fc0 <GameCore::Definition::BuildingPrereq::SetDatabaseRowId(int)@plt>
    0x21ed88a: mov    rax,QWORD PTR [r14]
    0x21ed88d: mov    esi,0x1
    0x21ed892: mov    rdi,r14
    0x21ed895: call   QWORD PTR [rax+0xe8]
    0x21ed89b: mov    rdi,rbx
    0x21ed89e: mov    rsi,rax
    0x21ed8a1: call   1f61b30 <GameCore::Definition::BuildingPrereq::SetBuilding(char const*)@plt>
    0x21ed8a6: mov    rax,QWORD PTR [r14]
    0x21ed8a9: mov    esi,0x2
    0x21ed8ae: mov    rdi,r14
    0x21ed8b1: call   QWORD PTR [rax+0xe8]
    0x21ed8b7: mov    rdi,rbx
    0x21ed8ba: mov    rsi,rax
    0x21ed8bd: call   1e7a300 <GameCore::Definition::BuildingPrereq::SetPrereqBuilding(char const*)@plt>
    0x21ed8c2: mov    rax,rbx
    0x21ed8c5: add    rsp,0x8
    0x21ed8c9: pop    rbx
    0x21ed8ca: pop    r14
    0x21ed8cc: ret
    0x21ed8cd: mov    r14,rax
    0x21ed8d0: mov    rdi,rbx
    0x21ed8d3: call   1e79f60 <operator delete(void*)@plt>
    0x21ed8d8: mov    rdi,r14
    0x21ed8db: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ed840);
}

// XP2 pending 0x21ed8e0
const char * BuildingPrereqCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ed8e0: lea    rax,[rip+0xc49b61]        # 2e37448 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1828>
    0x21ed8e7: ret
    */
    xp2::unimplemented(0x21ed8e0);
}

// XP2 pending 0x21ed8f0
const char * BuildingPrereqCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ed8f0: lea    rax,[rip+0xc49b76]        # 2e3746d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x184d>
    0x21ed8f7: ret
    */
    xp2::unimplemented(0x21ed8f0);
}

} // namespace xp2::GameCore::Definition
