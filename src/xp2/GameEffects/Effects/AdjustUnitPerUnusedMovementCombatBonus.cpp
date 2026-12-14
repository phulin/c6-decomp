#include "xp2/GameEffects/Effects/AdjustUnitPerUnusedMovementCombatBonus.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d8300
const char * AdjustUnitPerUnusedMovementCombatBonus::GetTypeName() {
    /* XP2 assembly
    0x23d8300: lea    rax,[rip+0xacbad1]        # 2ea3dd8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe6a8>
    0x23d8307: ret
    */
    xp2::unimplemented(0x23d8300);
}

// XP2 pending 0x23d8310
void AdjustUnitPerUnusedMovementCombatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d8310: ret
    */
    xp2::unimplemented(0x23d8310);
}

// XP2 pending 0x2438630
AdjustUnitPerUnusedMovementCombatBonus::~AdjustUnitPerUnusedMovementCombatBonus() {
    /* XP2 assembly
    0x2438630: push   rbx
    0x2438631: mov    rbx,rdi
    0x2438634: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438639: mov    rdi,rbx
    0x243863c: pop    rbx
    0x243863d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438630);
}

// XP2 pending 0x26148c0
AdjustUnitPerUnusedMovementCombatBonus::AdjustUnitPerUnusedMovementCombatBonus() {
    /* XP2 assembly
    0x26148c0: push   rbx
    0x26148c1: mov    rbx,rdi
    0x26148c4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x26148c9: mov    rax,QWORD PTR [rip+0x14f7440]        # 3b0bd10 <vtable for GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus+0xae468>
    0x26148d0: add    rax,0x10
    0x26148d4: mov    QWORD PTR [rbx],rax
    0x26148d7: pop    rbx
    0x26148d8: ret
    */
    xp2::unimplemented(0x26148c0);
}

} // namespace xp2::GameEffects::Effects
