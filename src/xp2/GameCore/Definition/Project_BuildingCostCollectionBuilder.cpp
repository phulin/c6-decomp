#include "xp2/GameCore/Definition/Project_BuildingCostCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22068c0
GameCore::Definition::Project_BuildingCost * Project_BuildingCostCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22068c0: push   r14
    0x22068c2: push   rbx
    0x22068c3: push   rax
    0x22068c4: mov    r14,rdi
    0x22068c7: mov    edi,0x40
    0x22068cc: call   1e72570 <operator new(unsigned long)@plt>
    0x22068d1: mov    rbx,rax
    0x22068d4: xorps  xmm0,xmm0
    0x22068d7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x22068db: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22068df: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22068e3: movaps XMMWORD PTR [rbx],xmm0
    0x22068e6: mov    rdi,rbx
    0x22068e9: call   1edeff0 <GameCore::Definition::Project_BuildingCost::Project_BuildingCost()@plt>
    0x22068ee: mov    rax,QWORD PTR [r14]
    0x22068f1: xor    esi,esi
    0x22068f3: mov    rdi,r14
    0x22068f6: call   QWORD PTR [rax+0xf8]
    0x22068fc: mov    rdi,rbx
    0x22068ff: mov    esi,eax
    0x2206901: call   1f00510 <GameCore::Definition::Project_BuildingCost::SetDatabaseRowId(int)@plt>
    0x2206906: mov    rax,QWORD PTR [r14]
    0x2206909: mov    esi,0x1
    0x220690e: mov    rdi,r14
    0x2206911: call   QWORD PTR [rax+0xe8]
    0x2206917: mov    rdi,rbx
    0x220691a: mov    rsi,rax
    0x220691d: call   1e977a0 <GameCore::Definition::Project_BuildingCost::SetConsumedBuildingType(char const*)@plt>
    0x2206922: mov    rax,QWORD PTR [r14]
    0x2206925: mov    esi,0x2
    0x220692a: mov    rdi,r14
    0x220692d: call   QWORD PTR [rax+0xe8]
    0x2206933: mov    rdi,rbx
    0x2206936: mov    rsi,rax
    0x2206939: call   1eba830 <GameCore::Definition::Project_BuildingCost::SetProjectType(char const*)@plt>
    0x220693e: mov    rax,rbx
    0x2206941: add    rsp,0x8
    0x2206945: pop    rbx
    0x2206946: pop    r14
    0x2206948: ret
    0x2206949: mov    r14,rax
    0x220694c: mov    rdi,rbx
    0x220694f: call   1e79f60 <operator delete(void*)@plt>
    0x2206954: mov    rdi,r14
    0x2206957: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22068c0);
}

// XP2 pending 0x2206960
const char * Project_BuildingCostCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2206960: lea    rax,[rip+0xc389b0]        # 2e3f317 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x96f7>
    0x2206967: ret
    */
    xp2::unimplemented(0x2206960);
}

// XP2 pending 0x2206970
const char * Project_BuildingCostCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2206970: lea    rax,[rip+0xc389cb]        # 2e3f342 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9722>
    0x2206977: ret
    */
    xp2::unimplemented(0x2206970);
}

} // namespace xp2::GameCore::Definition
