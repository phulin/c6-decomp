#include "xp2/GameEffects/Effects/AdjustUnitCombatStrength.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2355e40
const char * AdjustUnitCombatStrength::GetTypeName() {
    /* XP2 assembly
    0x2355e40: lea    rax,[rip+0xb42ca1]        # 2e98ae8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x33b8>
    0x2355e47: ret
    */
    xp2::unimplemented(0x2355e40);
}

// XP2 pending 0x2355e50
void AdjustUnitCombatStrength::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2355e50: ret
    */
    xp2::unimplemented(0x2355e50);
}

// XP2 pending 0x2432d00
AdjustUnitCombatStrength::~AdjustUnitCombatStrength() {
    /* XP2 assembly
    0x2432d00: push   rbx
    0x2432d01: mov    rbx,rdi
    0x2432d04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432d09: mov    rdi,rbx
    0x2432d0c: pop    rbx
    0x2432d0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432d00);
}

// XP2 pending 0x24b3c40
AdjustUnitCombatStrength::AdjustUnitCombatStrength() {
    /* XP2 assembly
    0x24b3c40: push   rbx
    0x24b3c41: mov    rbx,rdi
    0x24b3c44: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b3c49: mov    rax,QWORD PTR [rip+0x1657388]        # 3b0afd8 <vtable for GameEffects::Effects::AdjustUnitCombatStrength+0xc8d60>
    0x24b3c50: add    rax,0x10
    0x24b3c54: mov    QWORD PTR [rbx],rax
    0x24b3c57: pop    rbx
    0x24b3c58: ret
    */
    xp2::unimplemented(0x24b3c40);
}

} // namespace xp2::GameEffects::Effects
