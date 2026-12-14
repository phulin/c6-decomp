#include "xp2/GameEffects/Effects/AdjustPlayerUnitWonderPercent.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2351f60
const char * AdjustPlayerUnitWonderPercent::GetTypeName() {
    /* XP2 assembly
    0x2351f60: lea    rax,[rip+0xb46635]        # 2e9859c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2e6c>
    0x2351f67: ret
    */
    xp2::unimplemented(0x2351f60);
}

// XP2 pending 0x2351f70
void AdjustPlayerUnitWonderPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2351f70: ret
    */
    xp2::unimplemented(0x2351f70);
}

// XP2 pending 0x24325f0
AdjustPlayerUnitWonderPercent::~AdjustPlayerUnitWonderPercent() {
    /* XP2 assembly
    0x24325f0: push   rbx
    0x24325f1: mov    rbx,rdi
    0x24325f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24325f9: mov    rdi,rbx
    0x24325fc: pop    rbx
    0x24325fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24325f0);
}

// XP2 pending 0x24a2ce0
AdjustPlayerUnitWonderPercent::AdjustPlayerUnitWonderPercent() {
    /* XP2 assembly
    0x24a2ce0: push   rbx
    0x24a2ce1: mov    rbx,rdi
    0x24a2ce4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a2ce9: mov    rax,QWORD PTR [rip+0x166ff20]        # 3b12c10 <vtable for GameEffects::Effects::AdjustPlayerUnitWonderPercent+0xd2808>
    0x24a2cf0: add    rax,0x10
    0x24a2cf4: mov    QWORD PTR [rbx],rax
    0x24a2cf7: pop    rbx
    0x24a2cf8: ret
    */
    xp2::unimplemented(0x24a2ce0);
}

} // namespace xp2::GameEffects::Effects
