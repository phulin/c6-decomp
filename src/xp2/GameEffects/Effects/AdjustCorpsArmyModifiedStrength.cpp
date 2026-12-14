#include "xp2/GameEffects/Effects/AdjustCorpsArmyModifiedStrength.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a4190
const char * AdjustCorpsArmyModifiedStrength::GetTypeName() {
    /* XP2 assembly
    0x23a4190: lea    rax,[rip+0xaf9ed9]        # 2e9e070 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8940>
    0x23a4197: ret
    */
    xp2::unimplemented(0x23a4190);
}

// XP2 pending 0x23a41a0
void AdjustCorpsArmyModifiedStrength::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a41a0: ret
    */
    xp2::unimplemented(0x23a41a0);
}

// XP2 pending 0x2435cf0
AdjustCorpsArmyModifiedStrength::~AdjustCorpsArmyModifiedStrength() {
    /* XP2 assembly
    0x2435cf0: push   rbx
    0x2435cf1: mov    rbx,rdi
    0x2435cf4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435cf9: mov    rdi,rbx
    0x2435cfc: pop    rbx
    0x2435cfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435cf0);
}

// XP2 pending 0x257fe30
AdjustCorpsArmyModifiedStrength::AdjustCorpsArmyModifiedStrength() {
    /* XP2 assembly
    0x257fe30: push   rbx
    0x257fe31: mov    rbx,rdi
    0x257fe34: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x257fe39: mov    rax,QWORD PTR [rip+0x1591710]        # 3b11550 <vtable for GameEffects::Effects::AdjustCorpsArmyModifiedStrength+0xc0088>
    0x257fe40: add    rax,0x10
    0x257fe44: mov    QWORD PTR [rbx],rax
    0x257fe47: pop    rbx
    0x257fe48: ret
    */
    xp2::unimplemented(0x257fe30);
}

} // namespace xp2::GameEffects::Effects
