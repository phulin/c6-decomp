#include "xp2/GameEffects/Effects/PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23700e0
const char * PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::GetTypeName() {
    /* XP2 assembly
    0x23700e0: lea    rax,[rip+0xb2b53f]        # 2e9b626 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5ef6>
    0x23700e7: ret
    */
    xp2::unimplemented(0x23700e0);
}

// XP2 pending 0x23700f0
void PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23700f0: ret
    */
    xp2::unimplemented(0x23700f0);
}

// XP2 pending 0x2434c00
PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::~PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity() {
    /* XP2 assembly
    0x2434c00: push   rbx
    0x2434c01: mov    rbx,rdi
    0x2434c04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434c09: mov    rdi,rbx
    0x2434c0c: pop    rbx
    0x2434c0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434c00);
}

// XP2 pending 0x24f6bd0
PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity() {
    /* XP2 assembly
    0x24f6bd0: push   rbx
    0x24f6bd1: mov    rbx,rdi
    0x24f6bd4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f6bd9: mov    rax,QWORD PTR [rip+0x161f320]        # 3b15f00 <vtable for GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity+0xcbdc8>
    0x24f6be0: add    rax,0x10
    0x24f6be4: mov    QWORD PTR [rbx],rax
    0x24f6be7: pop    rbx
    0x24f6be8: ret
    */
    xp2::unimplemented(0x24f6bd0);
}

} // namespace xp2::GameEffects::Effects
