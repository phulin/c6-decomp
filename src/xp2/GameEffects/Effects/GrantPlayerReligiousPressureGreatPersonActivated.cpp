#include "xp2/GameEffects/Effects/GrantPlayerReligiousPressureGreatPersonActivated.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236beb0
const char * GrantPlayerReligiousPressureGreatPersonActivated::GetTypeName() {
    /* XP2 assembly
    0x236beb0: lea    rax,[rip+0xb2f195]        # 2e9b04c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x591c>
    0x236beb7: ret
    */
    xp2::unimplemented(0x236beb0);
}

// XP2 pending 0x236bec0
void GrantPlayerReligiousPressureGreatPersonActivated::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236bec0: ret
    */
    xp2::unimplemented(0x236bec0);
}

// XP2 pending 0x24346f0
GrantPlayerReligiousPressureGreatPersonActivated::~GrantPlayerReligiousPressureGreatPersonActivated() {
    /* XP2 assembly
    0x24346f0: push   rbx
    0x24346f1: mov    rbx,rdi
    0x24346f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24346f9: mov    rdi,rbx
    0x24346fc: pop    rbx
    0x24346fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24346f0);
}

// XP2 pending 0x24eac90
GrantPlayerReligiousPressureGreatPersonActivated::GrantPlayerReligiousPressureGreatPersonActivated() {
    /* XP2 assembly
    0x24eac90: push   rbx
    0x24eac91: mov    rbx,rdi
    0x24eac94: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24eac99: mov    rax,QWORD PTR [rip+0x1626f88]        # 3b11c28 <vtable for GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated+0xc9080>
    0x24eaca0: add    rax,0x10
    0x24eaca4: mov    QWORD PTR [rbx],rax
    0x24eaca7: pop    rbx
    0x24eaca8: ret
    */
    xp2::unimplemented(0x24eac90);
}

} // namespace xp2::GameEffects::Effects
