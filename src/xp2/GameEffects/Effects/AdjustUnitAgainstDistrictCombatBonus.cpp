#include "xp2/GameEffects/Effects/AdjustUnitAgainstDistrictCombatBonus.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d76d0
const char * AdjustUnitAgainstDistrictCombatBonus::GetTypeName() {
    /* XP2 assembly
    0x23d76d0: lea    rax,[rip+0xacc4d5]        # 2ea3bac <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe47c>
    0x23d76d7: ret
    */
    xp2::unimplemented(0x23d76d0);
}

// XP2 pending 0x23d76e0
void AdjustUnitAgainstDistrictCombatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d76e0: ret
    */
    xp2::unimplemented(0x23d76e0);
}

// XP2 pending 0x2438460
AdjustUnitAgainstDistrictCombatBonus::~AdjustUnitAgainstDistrictCombatBonus() {
    /* XP2 assembly
    0x2438460: push   rbx
    0x2438461: mov    rbx,rdi
    0x2438464: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438469: mov    rdi,rbx
    0x243846c: pop    rbx
    0x243846d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438460);
}

// XP2 pending 0x26102e0
AdjustUnitAgainstDistrictCombatBonus::AdjustUnitAgainstDistrictCombatBonus() {
    /* XP2 assembly
    0x26102e0: push   rbx
    0x26102e1: mov    rbx,rdi
    0x26102e4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x26102e9: mov    rax,QWORD PTR [rip+0x15006a0]        # 3b10990 <vtable for GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus+0xb3908>
    0x26102f0: add    rax,0x10
    0x26102f4: mov    QWORD PTR [rbx],rax
    0x26102f7: pop    rbx
    0x26102f8: ret
    */
    xp2::unimplemented(0x26102e0);
}

} // namespace xp2::GameEffects::Effects
