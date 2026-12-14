#include "xp2/GameEffects/Effects/AdjustPlayerRandomTechnologyBoostGoodyHut.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234fdf0
const char * AdjustPlayerRandomTechnologyBoostGoodyHut::GetTypeName() {
    /* XP2 assembly
    0x234fdf0: lea    rax,[rip+0xb484ef]        # 2e982e6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2bb6>
    0x234fdf7: ret
    */
    xp2::unimplemented(0x234fdf0);
}

// XP2 pending 0x234fe00
void AdjustPlayerRandomTechnologyBoostGoodyHut::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234fe00: ret
    */
    xp2::unimplemented(0x234fe00);
}

// XP2 pending 0x2432310
AdjustPlayerRandomTechnologyBoostGoodyHut::~AdjustPlayerRandomTechnologyBoostGoodyHut() {
    /* XP2 assembly
    0x2432310: push   rbx
    0x2432311: mov    rbx,rdi
    0x2432314: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432319: mov    rdi,rbx
    0x243231c: pop    rbx
    0x243231d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432310);
}

// XP2 pending 0x249ba10
AdjustPlayerRandomTechnologyBoostGoodyHut::AdjustPlayerRandomTechnologyBoostGoodyHut() {
    /* XP2 assembly
    0x249ba10: push   rbx
    0x249ba11: mov    rbx,rdi
    0x249ba14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249ba19: mov    rax,QWORD PTR [rip+0x166beb0]        # 3b078d0 <vtable for GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut+0xc81d8>
    0x249ba20: add    rax,0x10
    0x249ba24: mov    QWORD PTR [rbx],rax
    0x249ba27: pop    rbx
    0x249ba28: ret
    */
    xp2::unimplemented(0x249ba10);
}

} // namespace xp2::GameEffects::Effects
