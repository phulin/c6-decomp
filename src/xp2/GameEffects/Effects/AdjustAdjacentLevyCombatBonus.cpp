#include "xp2/GameEffects/Effects/AdjustAdjacentLevyCombatBonus.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cd050
const char * AdjustAdjacentLevyCombatBonus::GetTypeName() {
    /* XP2 assembly
    0x23cd050: lea    rax,[rip+0xad4f90]        # 2ea1fe7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc8b7>
    0x23cd057: ret
    */
    xp2::unimplemented(0x23cd050);
}

// XP2 pending 0x23cd060
void AdjustAdjacentLevyCombatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cd060: ret
    */
    xp2::unimplemented(0x23cd060);
}

// XP2 pending 0x2437360
AdjustAdjacentLevyCombatBonus::~AdjustAdjacentLevyCombatBonus() {
    /* XP2 assembly
    0x2437360: push   rbx
    0x2437361: mov    rbx,rdi
    0x2437364: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437369: mov    rdi,rbx
    0x243736c: pop    rbx
    0x243736d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437360);
}

// XP2 pending 0x25e3920
AdjustAdjacentLevyCombatBonus::AdjustAdjacentLevyCombatBonus() {
    /* XP2 assembly
    0x25e3920: push   rbx
    0x25e3921: mov    rbx,rdi
    0x25e3924: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x25e3929: mov    rax,QWORD PTR [rip+0x1525c68]        # 3b09598 <vtable for GameEffects::Effects::AdjustAdjacentLevyCombatBonus+0xb1780>
    0x25e3930: add    rax,0x10
    0x25e3934: mov    QWORD PTR [rbx],rax
    0x25e3937: pop    rbx
    0x25e3938: ret
    */
    xp2::unimplemented(0x25e3920);
}

} // namespace xp2::GameEffects::Effects
