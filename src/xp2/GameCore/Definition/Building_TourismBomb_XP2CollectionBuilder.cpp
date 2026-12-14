#include "xp2/GameCore/Definition/Building_TourismBomb_XP2CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ee2a0
GameCore::Definition::Building_TourismBomb_XP2 * Building_TourismBomb_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ee2a0: push   r14
    0x21ee2a2: push   rbx
    0x21ee2a3: push   rax
    0x21ee2a4: mov    r14,rdi
    0x21ee2a7: mov    edi,0x30
    0x21ee2ac: call   1e72570 <operator new(unsigned long)@plt>
    0x21ee2b1: mov    rbx,rax
    0x21ee2b4: xorps  xmm0,xmm0
    0x21ee2b7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21ee2bb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21ee2bf: movaps XMMWORD PTR [rbx],xmm0
    0x21ee2c2: mov    rdi,rbx
    0x21ee2c5: call   1f39d10 <GameCore::Definition::Building_TourismBomb_XP2::Building_TourismBomb_XP2()@plt>
    0x21ee2ca: mov    rax,QWORD PTR [r14]
    0x21ee2cd: xor    esi,esi
    0x21ee2cf: mov    rdi,r14
    0x21ee2d2: call   QWORD PTR [rax+0xf8]
    0x21ee2d8: mov    rdi,rbx
    0x21ee2db: mov    esi,eax
    0x21ee2dd: call   1e8dde0 <GameCore::Definition::Building_TourismBomb_XP2::SetDatabaseRowId(int)@plt>
    0x21ee2e2: mov    rax,QWORD PTR [r14]
    0x21ee2e5: mov    esi,0x1
    0x21ee2ea: mov    rdi,r14
    0x21ee2ed: call   QWORD PTR [rax+0xe8]
    0x21ee2f3: mov    rdi,rbx
    0x21ee2f6: mov    rsi,rax
    0x21ee2f9: call   1f89060 <GameCore::Definition::Building_TourismBomb_XP2::SetBuildingType(char const*)@plt>
    0x21ee2fe: mov    rax,QWORD PTR [r14]
    0x21ee301: mov    esi,0x2
    0x21ee306: mov    rdi,r14
    0x21ee309: call   QWORD PTR [rax+0xf8]
    0x21ee30f: mov    rdi,rbx
    0x21ee312: mov    esi,eax
    0x21ee314: call   1ed8d20 <GameCore::Definition::Building_TourismBomb_XP2::SetTourismBombValue(int)@plt>
    0x21ee319: mov    rax,rbx
    0x21ee31c: add    rsp,0x8
    0x21ee320: pop    rbx
    0x21ee321: pop    r14
    0x21ee323: ret
    0x21ee324: mov    r14,rax
    0x21ee327: mov    rdi,rbx
    0x21ee32a: call   1e79f60 <operator delete(void*)@plt>
    0x21ee32f: mov    rdi,r14
    0x21ee332: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ee2a0);
}

// XP2 pending 0x21ee340
const char * Building_TourismBomb_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ee340: lea    rax,[rip+0xc495d4]        # 2e3791b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1cfb>
    0x21ee347: ret
    */
    xp2::unimplemented(0x21ee340);
}

// XP2 pending 0x21ee350
const char * Building_TourismBomb_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ee350: lea    rax,[rip+0xc495f3]        # 2e3794a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d2a>
    0x21ee357: ret
    */
    xp2::unimplemented(0x21ee350);
}

} // namespace xp2::GameCore::Definition
