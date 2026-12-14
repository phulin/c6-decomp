#include "xp2/GameEffects/Effects/AdjustFeatureNoImprovementAppealGovernor.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d03c0
const char * AdjustFeatureNoImprovementAppealGovernor::GetTypeName() {
    /* XP2 assembly
    0x23d03c0: lea    rax,[rip+0xad22e3]        # 2ea26aa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcf7a>
    0x23d03c7: ret
    */
    xp2::unimplemented(0x23d03c0);
}

// XP2 pending 0x23d03d0
void AdjustFeatureNoImprovementAppealGovernor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d03d0: ret
    */
    xp2::unimplemented(0x23d03d0);
}

// XP2 pending 0x2437910
AdjustFeatureNoImprovementAppealGovernor::~AdjustFeatureNoImprovementAppealGovernor() {
    /* XP2 assembly
    0x2437910: push   rbx
    0x2437911: mov    rbx,rdi
    0x2437914: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437919: mov    rdi,rbx
    0x243791c: pop    rbx
    0x243791d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437910);
}

// XP2 pending 0x25f25a0
AdjustFeatureNoImprovementAppealGovernor::AdjustFeatureNoImprovementAppealGovernor() {
    /* XP2 assembly
    0x25f25a0: push   rbx
    0x25f25a1: mov    rbx,rdi
    0x25f25a4: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25f25a9: mov    rax,QWORD PTR [rip+0x152d568]        # 3b1fb18 <vtable for GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor+0xc61b0>
    0x25f25b0: add    rax,0x10
    0x25f25b4: mov    QWORD PTR [rbx],rax
    0x25f25b7: pop    rbx
    0x25f25b8: ret
    */
    xp2::unimplemented(0x25f25a0);
}

} // namespace xp2::GameEffects::Effects
