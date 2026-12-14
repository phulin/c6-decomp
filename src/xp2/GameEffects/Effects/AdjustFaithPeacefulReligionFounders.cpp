#include "xp2/GameEffects/Effects/AdjustFaithPeacefulReligionFounders.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234bf70
const char * AdjustFaithPeacefulReligionFounders::GetTypeName() {
    /* XP2 assembly
    0x234bf70: lea    rax,[rip+0xb4bbce]        # 2e97b45 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2415>
    0x234bf77: ret
    */
    xp2::unimplemented(0x234bf70);
}

// XP2 pending 0x234bf80
void AdjustFaithPeacefulReligionFounders::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234bf80: ret
    */
    xp2::unimplemented(0x234bf80);
}

// XP2 pending 0x2431bf0
AdjustFaithPeacefulReligionFounders::~AdjustFaithPeacefulReligionFounders() {
    /* XP2 assembly
    0x2431bf0: push   rbx
    0x2431bf1: mov    rbx,rdi
    0x2431bf4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431bf9: mov    rdi,rbx
    0x2431bfc: pop    rbx
    0x2431bfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431bf0);
}

// XP2 pending 0x2488f80
AdjustFaithPeacefulReligionFounders::AdjustFaithPeacefulReligionFounders() {
    /* XP2 assembly
    0x2488f80: push   rbx
    0x2488f81: mov    rbx,rdi
    0x2488f84: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2488f89: mov    rax,QWORD PTR [rip+0x16879d0]        # 3b10960 <vtable for GameEffects::Effects::AdjustFaithPeacefulReligionFounders+0xd34d8>
    0x2488f90: add    rax,0x10
    0x2488f94: mov    QWORD PTR [rbx],rax
    0x2488f97: pop    rbx
    0x2488f98: ret
    */
    xp2::unimplemented(0x2488f80);
}

} // namespace xp2::GameEffects::Effects
