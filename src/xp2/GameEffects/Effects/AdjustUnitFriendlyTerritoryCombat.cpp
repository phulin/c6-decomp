#include "xp2/GameEffects/Effects/AdjustUnitFriendlyTerritoryCombat.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23579f0
const char * AdjustUnitFriendlyTerritoryCombat::GetTypeName() {
    /* XP2 assembly
    0x23579f0: lea    rax,[rip+0xb41468]        # 2e98e5f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x372f>
    0x23579f7: ret
    */
    xp2::unimplemented(0x23579f0);
}

// XP2 pending 0x2357a00
void AdjustUnitFriendlyTerritoryCombat::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357a00: ret
    */
    xp2::unimplemented(0x2357a00);
}

// XP2 pending 0x2433020
AdjustUnitFriendlyTerritoryCombat::~AdjustUnitFriendlyTerritoryCombat() {
    /* XP2 assembly
    0x2433020: push   rbx
    0x2433021: mov    rbx,rdi
    0x2433024: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433029: mov    rdi,rbx
    0x243302c: pop    rbx
    0x243302d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433020);
}

// XP2 pending 0x24ba290
AdjustUnitFriendlyTerritoryCombat::AdjustUnitFriendlyTerritoryCombat() {
    /* XP2 assembly
    0x24ba290: push   rbx
    0x24ba291: mov    rbx,rdi
    0x24ba294: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24ba299: mov    rax,QWORD PTR [rip+0x1666020]        # 3b202c0 <vtable for GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat+0xdd468>
    0x24ba2a0: add    rax,0x10
    0x24ba2a4: mov    QWORD PTR [rbx],rax
    0x24ba2a7: pop    rbx
    0x24ba2a8: ret
    */
    xp2::unimplemented(0x24ba290);
}

} // namespace xp2::GameEffects::Effects
