#include "xp2/GameCore/Definition/Unit_BuildingPrereqCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221e3b0
GameCore::Definition::Unit_BuildingPrereq * Unit_BuildingPrereqCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221e3b0: push   r14
    0x221e3b2: push   rbx
    0x221e3b3: push   rax
    0x221e3b4: mov    r14,rdi
    0x221e3b7: mov    edi,0x40
    0x221e3bc: call   1e72570 <operator new(unsigned long)@plt>
    0x221e3c1: mov    rbx,rax
    0x221e3c4: xorps  xmm0,xmm0
    0x221e3c7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221e3cb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221e3cf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221e3d3: movaps XMMWORD PTR [rbx],xmm0
    0x221e3d6: mov    rdi,rbx
    0x221e3d9: call   1e0be70 <GameCore::Definition::Unit_BuildingPrereq::Unit_BuildingPrereq()@plt>
    0x221e3de: mov    rax,QWORD PTR [r14]
    0x221e3e1: xor    esi,esi
    0x221e3e3: mov    rdi,r14
    0x221e3e6: call   QWORD PTR [rax+0xf8]
    0x221e3ec: mov    rdi,rbx
    0x221e3ef: mov    esi,eax
    0x221e3f1: call   1e07890 <GameCore::Definition::Unit_BuildingPrereq::SetDatabaseRowId(int)@plt>
    0x221e3f6: mov    rax,QWORD PTR [r14]
    0x221e3f9: mov    esi,0x1
    0x221e3fe: mov    rdi,r14
    0x221e401: call   QWORD PTR [rax+0xf8]
    0x221e407: mov    rdi,rbx
    0x221e40a: mov    esi,eax
    0x221e40c: call   1fac950 <GameCore::Definition::Unit_BuildingPrereq::SetNumSupported(int)@plt>
    0x221e411: mov    rax,QWORD PTR [r14]
    0x221e414: mov    esi,0x2
    0x221e419: mov    rdi,r14
    0x221e41c: call   QWORD PTR [rax+0xe8]
    0x221e422: mov    rdi,rbx
    0x221e425: mov    rsi,rax
    0x221e428: call   1f6e170 <GameCore::Definition::Unit_BuildingPrereq::SetPrereqBuilding(char const*)@plt>
    0x221e42d: mov    rax,QWORD PTR [r14]
    0x221e430: mov    esi,0x3
    0x221e435: mov    rdi,r14
    0x221e438: call   QWORD PTR [rax+0xe8]
    0x221e43e: mov    rdi,rbx
    0x221e441: mov    rsi,rax
    0x221e444: call   1e6a870 <GameCore::Definition::Unit_BuildingPrereq::SetUnit(char const*)@plt>
    0x221e449: mov    rax,rbx
    0x221e44c: add    rsp,0x8
    0x221e450: pop    rbx
    0x221e451: pop    r14
    0x221e453: ret
    0x221e454: mov    r14,rax
    0x221e457: mov    rdi,rbx
    0x221e45a: call   1e79f60 <operator delete(void*)@plt>
    0x221e45f: mov    rdi,r14
    0x221e462: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221e3b0);
}

// XP2 pending 0x221e470
const char * Unit_BuildingPrereqCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221e470: lea    rax,[rip+0xc24fcc]        # 2e43443 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd823>
    0x221e477: ret
    */
    xp2::unimplemented(0x221e470);
}

// XP2 pending 0x221e480
const char * Unit_BuildingPrereqCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221e480: lea    rax,[rip+0xc24fe6]        # 2e4346d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd84d>
    0x221e487: ret
    */
    xp2::unimplemented(0x221e480);
}

} // namespace xp2::GameCore::Definition
