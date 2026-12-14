#include "xp2/GameEffects/Effects/AdjustPlayerEraScorePerIndustrialBuildingConstructed.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a6c60
const char * AdjustPlayerEraScorePerIndustrialBuildingConstructed::GetTypeName() {
    /* XP2 assembly
    0x23a6c60: lea    rax,[rip+0xaf7b7d]        # 2e9e7e4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x90b4>
    0x23a6c67: ret
    */
    xp2::unimplemented(0x23a6c60);
}

// XP2 pending 0x23a6c70
void AdjustPlayerEraScorePerIndustrialBuildingConstructed::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a6c70: ret
    */
    xp2::unimplemented(0x23a6c70);
}

// XP2 pending 0x2436170
AdjustPlayerEraScorePerIndustrialBuildingConstructed::~AdjustPlayerEraScorePerIndustrialBuildingConstructed() {
    /* XP2 assembly
    0x2436170: push   rbx
    0x2436171: mov    rbx,rdi
    0x2436174: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436179: mov    rdi,rbx
    0x243617c: pop    rbx
    0x243617d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436170);
}

// XP2 pending 0x258b0b0
AdjustPlayerEraScorePerIndustrialBuildingConstructed::AdjustPlayerEraScorePerIndustrialBuildingConstructed() {
    /* XP2 assembly
    0x258b0b0: push   rbx
    0x258b0b1: mov    rbx,rdi
    0x258b0b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258b0b9: mov    rax,QWORD PTR [rip+0x1595d88]        # 3b20e48 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed+0xce4d0>
    0x258b0c0: add    rax,0x10
    0x258b0c4: mov    QWORD PTR [rbx],rax
    0x258b0c7: pop    rbx
    0x258b0c8: ret
    */
    xp2::unimplemented(0x258b0b0);
}

} // namespace xp2::GameEffects::Effects
