#include "xp2/GameEffects/Effects/AdjustPlayerEraScorePerCurrentCivic.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a67a0
const char * AdjustPlayerEraScorePerCurrentCivic::GetTypeName() {
    /* XP2 assembly
    0x23a67a0: lea    rax,[rip+0xaf7f6d]        # 2e9e714 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8fe4>
    0x23a67a7: ret
    */
    xp2::unimplemented(0x23a67a0);
}

// XP2 pending 0x23a67b0
void AdjustPlayerEraScorePerCurrentCivic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a67b0: ret
    */
    xp2::unimplemented(0x23a67b0);
}

// XP2 pending 0x24360f0
AdjustPlayerEraScorePerCurrentCivic::~AdjustPlayerEraScorePerCurrentCivic() {
    /* XP2 assembly
    0x24360f0: push   rbx
    0x24360f1: mov    rbx,rdi
    0x24360f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24360f9: mov    rdi,rbx
    0x24360fc: pop    rbx
    0x24360fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24360f0);
}

// XP2 pending 0x2589b30
AdjustPlayerEraScorePerCurrentCivic::AdjustPlayerEraScorePerCurrentCivic() {
    /* XP2 assembly
    0x2589b30: push   rbx
    0x2589b31: mov    rbx,rdi
    0x2589b34: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2589b39: mov    rax,QWORD PTR [rip+0x1589818]        # 3b13358 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic+0xc0c60>
    0x2589b40: add    rax,0x10
    0x2589b44: mov    QWORD PTR [rbx],rax
    0x2589b47: pop    rbx
    0x2589b48: ret
    */
    xp2::unimplemented(0x2589b30);
}

} // namespace xp2::GameEffects::Effects
