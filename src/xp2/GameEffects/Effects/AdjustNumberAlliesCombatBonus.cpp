#include "xp2/GameEffects/Effects/AdjustNumberAlliesCombatBonus.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d2360
const char * AdjustNumberAlliesCombatBonus::GetTypeName() {
    /* XP2 assembly
    0x23d2360: lea    rax,[rip+0xad0a16]        # 2ea2d7d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd64d>
    0x23d2367: ret
    */
    xp2::unimplemented(0x23d2360);
}

// XP2 pending 0x23d2370
void AdjustNumberAlliesCombatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d2370: ret
    */
    xp2::unimplemented(0x23d2370);
}

// XP2 pending 0x2437be0
AdjustNumberAlliesCombatBonus::~AdjustNumberAlliesCombatBonus() {
    /* XP2 assembly
    0x2437be0: push   rbx
    0x2437be1: mov    rbx,rdi
    0x2437be4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437be9: mov    rdi,rbx
    0x2437bec: pop    rbx
    0x2437bed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437be0);
}

// XP2 pending 0x25f9970
AdjustNumberAlliesCombatBonus::AdjustNumberAlliesCombatBonus() {
    /* XP2 assembly
    0x25f9970: push   rbx
    0x25f9971: mov    rbx,rdi
    0x25f9974: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x25f9979: mov    rax,QWORD PTR [rip+0x1521588]        # 3b1af08 <vtable for GameEffects::Effects::AdjustNumberAlliesCombatBonus+0xc0880>
    0x25f9980: add    rax,0x10
    0x25f9984: mov    QWORD PTR [rbx],rax
    0x25f9987: pop    rbx
    0x25f9988: ret
    */
    xp2::unimplemented(0x25f9970);
}

} // namespace xp2::GameEffects::Effects
