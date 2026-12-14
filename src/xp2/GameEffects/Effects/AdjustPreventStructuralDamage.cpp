#include "xp2/GameEffects/Effects/AdjustPreventStructuralDamage.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d61d0
const char * AdjustPreventStructuralDamage::GetTypeName() {
    /* XP2 assembly
    0x23d61d0: lea    rax,[rip+0xacd62a]        # 2ea3801 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe0d1>
    0x23d61d7: ret
    */
    xp2::unimplemented(0x23d61d0);
}

// XP2 pending 0x23d61e0
void AdjustPreventStructuralDamage::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d61e0: ret
    */
    xp2::unimplemented(0x23d61e0);
}

// XP2 pending 0x24381e0
AdjustPreventStructuralDamage::~AdjustPreventStructuralDamage() {
    /* XP2 assembly
    0x24381e0: push   rbx
    0x24381e1: mov    rbx,rdi
    0x24381e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24381e9: mov    rdi,rbx
    0x24381ec: pop    rbx
    0x24381ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24381e0);
}

// XP2 pending 0x2609760
AdjustPreventStructuralDamage::AdjustPreventStructuralDamage() {
    /* XP2 assembly
    0x2609760: push   rbx
    0x2609761: mov    rbx,rdi
    0x2609764: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x2609769: mov    rax,QWORD PTR [rip+0x1507f48]        # 3b116b8 <vtable for GameEffects::Effects::AdjustPreventStructuralDamage+0xb52b0>
    0x2609770: add    rax,0x10
    0x2609774: mov    QWORD PTR [rbx],rax
    0x2609777: pop    rbx
    0x2609778: ret
    */
    xp2::unimplemented(0x2609760);
}

} // namespace xp2::GameEffects::Effects
