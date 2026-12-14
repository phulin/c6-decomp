#include "xp2/GameEffects/Effects/AdjustRandomEventNoUnitDamage.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d63d0
const char * AdjustRandomEventNoUnitDamage::GetTypeName() {
    /* XP2 assembly
    0x23d63d0: lea    rax,[rip+0xacd495]        # 2ea386c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe13c>
    0x23d63d7: ret
    */
    xp2::unimplemented(0x23d63d0);
}

// XP2 pending 0x23d63e0
void AdjustRandomEventNoUnitDamage::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d63e0: ret
    */
    xp2::unimplemented(0x23d63e0);
}

// XP2 pending 0x2438220
AdjustRandomEventNoUnitDamage::~AdjustRandomEventNoUnitDamage() {
    /* XP2 assembly
    0x2438220: push   rbx
    0x2438221: mov    rbx,rdi
    0x2438224: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438229: mov    rdi,rbx
    0x243822c: pop    rbx
    0x243822d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438220);
}

// XP2 pending 0x260a220
AdjustRandomEventNoUnitDamage::AdjustRandomEventNoUnitDamage() {
    /* XP2 assembly
    0x260a220: push   rbx
    0x260a221: mov    rbx,rdi
    0x260a224: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x260a229: mov    rax,QWORD PTR [rip+0x1504fb8]        # 3b0f1e8 <vtable for GameEffects::Effects::AdjustRandomEventNoUnitDamage+0xb2ca0>
    0x260a230: add    rax,0x10
    0x260a234: mov    QWORD PTR [rbx],rax
    0x260a237: pop    rbx
    0x260a238: ret
    */
    xp2::unimplemented(0x260a220);
}

} // namespace xp2::GameEffects::Effects
