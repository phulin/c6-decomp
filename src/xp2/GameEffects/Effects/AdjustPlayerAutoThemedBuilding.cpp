#include "xp2/GameEffects/Effects/AdjustPlayerAutoThemedBuilding.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234e170
const char * AdjustPlayerAutoThemedBuilding::GetTypeName() {
    /* XP2 assembly
    0x234e170: lea    rax,[rip+0xb49d0e]        # 2e97e85 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2755>
    0x234e177: ret
    */
    xp2::unimplemented(0x234e170);
}

// XP2 pending 0x234e180
void AdjustPlayerAutoThemedBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234e180: ret
    */
    xp2::unimplemented(0x234e180);
}

// XP2 pending 0x2431fc0
AdjustPlayerAutoThemedBuilding::~AdjustPlayerAutoThemedBuilding() {
    /* XP2 assembly
    0x2431fc0: push   rbx
    0x2431fc1: mov    rbx,rdi
    0x2431fc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431fc9: mov    rdi,rbx
    0x2431fcc: pop    rbx
    0x2431fcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431fc0);
}

// XP2 pending 0x2493160
AdjustPlayerAutoThemedBuilding::AdjustPlayerAutoThemedBuilding() {
    /* XP2 assembly
    0x2493160: push   rbx
    0x2493161: mov    rbx,rdi
    0x2493164: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2493169: mov    rax,QWORD PTR [rip+0x167b5a8]        # 3b0e718 <vtable for GameEffects::Effects::AdjustPlayerAutoThemedBuilding+0xcffc0>
    0x2493170: add    rax,0x10
    0x2493174: mov    QWORD PTR [rbx],rax
    0x2493177: pop    rbx
    0x2493178: ret
    */
    xp2::unimplemented(0x2493160);
}

} // namespace xp2::GameEffects::Effects
