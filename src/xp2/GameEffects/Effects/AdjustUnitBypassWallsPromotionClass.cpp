#include "xp2/GameEffects/Effects/AdjustUnitBypassWallsPromotionClass.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d7890
const char * AdjustUnitBypassWallsPromotionClass::GetTypeName() {
    /* XP2 assembly
    0x23d7890: lea    rax,[rip+0xacc36b]        # 2ea3c02 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe4d2>
    0x23d7897: ret
    */
    xp2::unimplemented(0x23d7890);
}

// XP2 pending 0x23d78a0
void AdjustUnitBypassWallsPromotionClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d78a0: ret
    */
    xp2::unimplemented(0x23d78a0);
}

// XP2 pending 0x24384a0
AdjustUnitBypassWallsPromotionClass::~AdjustUnitBypassWallsPromotionClass() {
    /* XP2 assembly
    0x24384a0: push   rbx
    0x24384a1: mov    rbx,rdi
    0x24384a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24384a9: mov    rdi,rbx
    0x24384ac: pop    rbx
    0x24384ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24384a0);
}

// XP2 pending 0x2610da0
AdjustUnitBypassWallsPromotionClass::AdjustUnitBypassWallsPromotionClass() {
    /* XP2 assembly
    0x2610da0: push   rbx
    0x2610da1: mov    rbx,rdi
    0x2610da4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2610da9: mov    rax,QWORD PTR [rip+0x15017d8]        # 3b12588 <vtable for GameEffects::Effects::AdjustUnitBypassWallsPromotionClass+0xb53c0>
    0x2610db0: add    rax,0x10
    0x2610db4: mov    QWORD PTR [rbx],rax
    0x2610db7: pop    rbx
    0x2610db8: ret
    */
    xp2::unimplemented(0x2610da0);
}

} // namespace xp2::GameEffects::Effects
