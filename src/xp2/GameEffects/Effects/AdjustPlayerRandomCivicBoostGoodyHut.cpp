#include "xp2/GameEffects/Effects/AdjustPlayerRandomCivicBoostGoodyHut.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234fc70
const char * AdjustPlayerRandomCivicBoostGoodyHut::GetTypeName() {
    /* XP2 assembly
    0x234fc70: lea    rax,[rip+0xb4862f]        # 2e982a6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2b76>
    0x234fc77: ret
    */
    xp2::unimplemented(0x234fc70);
}

// XP2 pending 0x234fc80
void AdjustPlayerRandomCivicBoostGoodyHut::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234fc80: ret
    */
    xp2::unimplemented(0x234fc80);
}

// XP2 pending 0x24322f0
AdjustPlayerRandomCivicBoostGoodyHut::~AdjustPlayerRandomCivicBoostGoodyHut() {
    /* XP2 assembly
    0x24322f0: push   rbx
    0x24322f1: mov    rbx,rdi
    0x24322f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24322f9: mov    rdi,rbx
    0x24322fc: pop    rbx
    0x24322fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24322f0);
}

// XP2 pending 0x249b4b0
AdjustPlayerRandomCivicBoostGoodyHut::AdjustPlayerRandomCivicBoostGoodyHut() {
    /* XP2 assembly
    0x249b4b0: push   rbx
    0x249b4b1: mov    rbx,rdi
    0x249b4b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249b4b9: mov    rax,QWORD PTR [rip+0x167d540]        # 3b18a00 <vtable for GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut+0xd93a8>
    0x249b4c0: add    rax,0x10
    0x249b4c4: mov    QWORD PTR [rbx],rax
    0x249b4c7: pop    rbx
    0x249b4c8: ret
    */
    xp2::unimplemented(0x249b4b0);
}

} // namespace xp2::GameEffects::Effects
