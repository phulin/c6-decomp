#include "xp2/GameEffects/Effects/AdjustBannedDiplomaticActionsSpecificCivilization.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cdf70
const char * AdjustBannedDiplomaticActionsSpecificCivilization::GetTypeName() {
    /* XP2 assembly
    0x23cdf70: lea    rax,[rip+0xad41f2]        # 2ea2169 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xca39>
    0x23cdf77: ret
    */
    xp2::unimplemented(0x23cdf70);
}

// XP2 pending 0x23cdf80
void AdjustBannedDiplomaticActionsSpecificCivilization::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cdf80: ret
    */
    xp2::unimplemented(0x23cdf80);
}

// XP2 pending 0x24374d0
AdjustBannedDiplomaticActionsSpecificCivilization::~AdjustBannedDiplomaticActionsSpecificCivilization() {
    /* XP2 assembly
    0x24374d0: push   rbx
    0x24374d1: mov    rbx,rdi
    0x24374d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24374d9: mov    rdi,rbx
    0x24374dc: pop    rbx
    0x24374dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24374d0);
}

// XP2 pending 0x25e6f10
AdjustBannedDiplomaticActionsSpecificCivilization::AdjustBannedDiplomaticActionsSpecificCivilization() {
    /* XP2 assembly
    0x25e6f10: push   rbx
    0x25e6f11: mov    rbx,rdi
    0x25e6f14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e6f19: mov    rax,QWORD PTR [rip+0x1524288]        # 3b0b1a8 <vtable for GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization+0xb2d60>
    0x25e6f20: add    rax,0x10
    0x25e6f24: mov    QWORD PTR [rbx],rax
    0x25e6f27: pop    rbx
    0x25e6f28: ret
    */
    xp2::unimplemented(0x25e6f10);
}

} // namespace xp2::GameEffects::Effects
