#include "xp2/GameCore/Definition/WMDCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221f3d0
GameCore::Definition::WMD * WMDCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221f3d0: push   r14
    0x221f3d2: push   rbx
    0x221f3d3: push   rax
    0x221f3d4: mov    rbx,rdi
    0x221f3d7: mov    edi,0x48
    0x221f3dc: call   1e72570 <operator new(unsigned long)@plt>
    0x221f3e1: mov    r14,rax
    0x221f3e4: xorps  xmm0,xmm0
    0x221f3e7: movaps XMMWORD PTR [r14+0x30],xmm0
    0x221f3ec: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221f3f1: movaps XMMWORD PTR [r14+0x10],xmm0
    0x221f3f6: movaps XMMWORD PTR [r14],xmm0
    0x221f3fa: mov    QWORD PTR [r14+0x40],0x0
    0x221f402: mov    rdi,r14
    0x221f405: call   1f14bc0 <GameCore::Definition::WMD::WMD()@plt>
    0x221f40a: mov    rax,QWORD PTR [rbx]
    0x221f40d: xor    esi,esi
    0x221f40f: mov    rdi,rbx
    0x221f412: call   QWORD PTR [rax+0xf8]
    0x221f418: mov    rdi,r14
    0x221f41b: mov    esi,eax
    0x221f41d: call   1e79ba0 <GameCore::Definition::WMD::SetDatabaseRowId(int)@plt>
    0x221f422: mov    rax,QWORD PTR [rbx]
    0x221f425: mov    esi,0x1
    0x221f42a: mov    rdi,rbx
    0x221f42d: call   QWORD PTR [rax+0xf0]
    0x221f433: movzx  esi,al
    0x221f436: mov    rdi,r14
    0x221f439: call   1e25290 <GameCore::Definition::WMD::SetIsAffectBuildings(bool)@plt>
    0x221f43e: mov    rax,QWORD PTR [rbx]
    0x221f441: mov    esi,0x2
    0x221f446: mov    rdi,rbx
    0x221f449: call   QWORD PTR [rax+0xf0]
    0x221f44f: movzx  esi,al
    0x221f452: mov    rdi,r14
    0x221f455: call   1ed9120 <GameCore::Definition::WMD::SetIsAffectImprovements(bool)@plt>
    0x221f45a: mov    rax,QWORD PTR [rbx]
    0x221f45d: mov    esi,0x3
    0x221f462: mov    rdi,rbx
    0x221f465: call   QWORD PTR [rax+0xf0]
    0x221f46b: movzx  esi,al
    0x221f46e: mov    rdi,r14
    0x221f471: call   1f4c750 <GameCore::Definition::WMD::SetIsAffectPopulation(bool)@plt>
    0x221f476: mov    rax,QWORD PTR [rbx]
    0x221f479: mov    esi,0x4
    0x221f47e: mov    rdi,rbx
    0x221f481: call   QWORD PTR [rax+0xf0]
    0x221f487: movzx  esi,al
    0x221f48a: mov    rdi,r14
    0x221f48d: call   1f7fd00 <GameCore::Definition::WMD::SetIsAffectResources(bool)@plt>
    0x221f492: mov    rax,QWORD PTR [rbx]
    0x221f495: mov    esi,0x5
    0x221f49a: mov    rdi,rbx
    0x221f49d: call   QWORD PTR [rax+0xf0]
    0x221f4a3: movzx  esi,al
    0x221f4a6: mov    rdi,r14
    0x221f4a9: call   1e69b70 <GameCore::Definition::WMD::SetIsAffectRoutes(bool)@plt>
    0x221f4ae: mov    rax,QWORD PTR [rbx]
    0x221f4b1: mov    esi,0x6
    0x221f4b6: mov    rdi,rbx
    0x221f4b9: call   QWORD PTR [rax+0xf0]
    0x221f4bf: movzx  esi,al
    0x221f4c2: mov    rdi,r14
    0x221f4c5: call   1e88370 <GameCore::Definition::WMD::SetIsAffectUnits(bool)@plt>
    0x221f4ca: mov    rax,QWORD PTR [rbx]
    0x221f4cd: mov    esi,0x7
    0x221f4d2: mov    rdi,rbx
    0x221f4d5: call   QWORD PTR [rax+0xf8]
    0x221f4db: mov    rdi,r14
    0x221f4de: mov    esi,eax
    0x221f4e0: call   1f4dab0 <GameCore::Definition::WMD::SetBlastRadius(int)@plt>
    0x221f4e5: mov    rax,QWORD PTR [rbx]
    0x221f4e8: mov    esi,0x8
    0x221f4ed: mov    rdi,rbx
    0x221f4f0: call   QWORD PTR [rax+0xf8]
    0x221f4f6: mov    rdi,r14
    0x221f4f9: mov    esi,eax
    0x221f4fb: call   1f1dbd0 <GameCore::Definition::WMD::SetFalloutDuration(int)@plt>
    0x221f500: mov    rax,QWORD PTR [rbx]
    0x221f503: mov    esi,0x9
    0x221f508: mov    rdi,rbx
    0x221f50b: call   QWORD PTR [rax+0xf8]
    0x221f511: mov    rdi,r14
    0x221f514: mov    esi,eax
    0x221f516: call   1f7f090 <GameCore::Definition::WMD::SetICBMStrikeRange(int)@plt>
    0x221f51b: mov    rax,QWORD PTR [rbx]
    0x221f51e: mov    esi,0xa
    0x221f523: mov    rdi,rbx
    0x221f526: call   QWORD PTR [rax+0xf8]
    0x221f52c: mov    rdi,r14
    0x221f52f: mov    esi,eax
    0x221f531: call   1ef0f40 <GameCore::Definition::WMD::SetMaintenance(int)@plt>
    0x221f536: mov    rax,QWORD PTR [rbx]
    0x221f539: mov    esi,0xb
    0x221f53e: mov    rdi,rbx
    0x221f541: call   QWORD PTR [rax+0xe8]
    0x221f547: mov    rdi,r14
    0x221f54a: mov    rsi,rax
    0x221f54d: call   1eddb20 <GameCore::Definition::WMD::SetName(char const*)@plt>
    0x221f552: mov    rax,QWORD PTR [rbx]
    0x221f555: mov    esi,0xc
    0x221f55a: mov    rdi,rbx
    0x221f55d: call   QWORD PTR [rax+0xe8]
    0x221f563: mov    rdi,r14
    0x221f566: mov    rsi,rax
    0x221f569: call   1fa5030 <GameCore::Definition::WMD::SetWeaponType(char const*)@plt>
    0x221f56e: mov    rax,r14
    0x221f571: add    rsp,0x8
    0x221f575: pop    rbx
    0x221f576: pop    r14
    0x221f578: ret
    0x221f579: mov    rbx,rax
    0x221f57c: mov    rdi,r14
    0x221f57f: call   1e79f60 <operator delete(void*)@plt>
    0x221f584: mov    rdi,rbx
    0x221f587: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221f3d0);
}

// XP2 pending 0x221f590
const char * WMDCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221f590: lea    rax,[rip+0xc24480]        # 2e43a17 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xddf7>
    0x221f597: ret
    */
    xp2::unimplemented(0x221f590);
}

// XP2 pending 0x221f5a0
const char * WMDCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221f5a0: lea    rax,[rip+0xc2448a]        # 2e43a31 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xde11>
    0x221f5a7: ret
    */
    xp2::unimplemented(0x221f5a0);
}

} // namespace xp2::GameCore::Definition
