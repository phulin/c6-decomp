#include "xp2/GameEffects/Effects/AdjustFeatureAppealModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234c050
const char * AdjustFeatureAppealModifier::GetTypeName() {
    /* XP2 assembly
    0x234c050: lea    rax,[rip+0xb4bb1b]        # 2e97b72 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2442>
    0x234c057: ret
    */
    xp2::unimplemented(0x234c050);
}

// XP2 pending 0x234c060
void AdjustFeatureAppealModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234c060: ret
    */
    xp2::unimplemented(0x234c060);
}

// XP2 pending 0x2431c10
AdjustFeatureAppealModifier::~AdjustFeatureAppealModifier() {
    /* XP2 assembly
    0x2431c10: push   rbx
    0x2431c11: mov    rbx,rdi
    0x2431c14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431c19: mov    rdi,rbx
    0x2431c1c: pop    rbx
    0x2431c1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431c10);
}

// XP2 pending 0x24894e0
AdjustFeatureAppealModifier::AdjustFeatureAppealModifier() {
    /* XP2 assembly
    0x24894e0: push   rbx
    0x24894e1: mov    rbx,rdi
    0x24894e4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24894e9: mov    rax,QWORD PTR [rip+0x167ca80]        # 3b05f70 <vtable for GameEffects::Effects::AdjustFeatureAppealModifier+0xc8a48>
    0x24894f0: add    rax,0x10
    0x24894f4: mov    QWORD PTR [rbx],rax
    0x24894f7: pop    rbx
    0x24894f8: ret
    */
    xp2::unimplemented(0x24894e0);
}

} // namespace xp2::GameEffects::Effects
