#include "xp2/GameEffects/Effects/AdjustUnitEnableWallAttackPromotionClass.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d7af0
const char * AdjustUnitEnableWallAttackPromotionClass::GetTypeName() {
    /* XP2 assembly
    0x23d7af0: lea    rax,[rip+0xacc15f]        # 2ea3c56 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe526>
    0x23d7af7: ret
    */
    xp2::unimplemented(0x23d7af0);
}

// XP2 pending 0x23d7b00
void AdjustUnitEnableWallAttackPromotionClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d7b00: ret
    */
    xp2::unimplemented(0x23d7b00);
}

// XP2 pending 0x2438510
AdjustUnitEnableWallAttackPromotionClass::~AdjustUnitEnableWallAttackPromotionClass() {
    /* XP2 assembly
    0x2438510: push   rbx
    0x2438511: mov    rbx,rdi
    0x2438514: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438519: mov    rdi,rbx
    0x243851c: pop    rbx
    0x243851d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438510);
}

// XP2 pending 0x2611860
AdjustUnitEnableWallAttackPromotionClass::AdjustUnitEnableWallAttackPromotionClass() {
    /* XP2 assembly
    0x2611860: push   rbx
    0x2611861: mov    rbx,rdi
    0x2611864: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2611869: mov    rax,QWORD PTR [rip+0x1504a70]        # 3b162e0 <vtable for GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass+0xb8fd8>
    0x2611870: add    rax,0x10
    0x2611874: mov    QWORD PTR [rbx],rax
    0x2611877: pop    rbx
    0x2611878: ret
    */
    xp2::unimplemented(0x2611860);
}

} // namespace xp2::GameEffects::Effects
