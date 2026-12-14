#include "xp2/GameEffects/Effects/AdjustPlayerAllAlliancesProvideSharedVis.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a59a0
const char * AdjustPlayerAllAlliancesProvideSharedVis::GetTypeName() {
    /* XP2 assembly
    0x23a59a0: lea    rax,[rip+0xaf8af3]        # 2e9e49a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8d6a>
    0x23a59a7: ret
    */
    xp2::unimplemented(0x23a59a0);
}

// XP2 pending 0x23a59b0
void AdjustPlayerAllAlliancesProvideSharedVis::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a59b0: ret
    */
    xp2::unimplemented(0x23a59b0);
}

// XP2 pending 0x2435f70
AdjustPlayerAllAlliancesProvideSharedVis::~AdjustPlayerAllAlliancesProvideSharedVis() {
    /* XP2 assembly
    0x2435f70: push   rbx
    0x2435f71: mov    rbx,rdi
    0x2435f74: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435f79: mov    rdi,rbx
    0x2435f7c: pop    rbx
    0x2435f7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435f70);
}

// XP2 pending 0x2585ab0
AdjustPlayerAllAlliancesProvideSharedVis::AdjustPlayerAllAlliancesProvideSharedVis() {
    /* XP2 assembly
    0x2585ab0: push   rbx
    0x2585ab1: mov    rbx,rdi
    0x2585ab4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2585ab9: mov    rax,QWORD PTR [rip+0x1599ce0]        # 3b1f7a0 <vtable for GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis+0xcd828>
    0x2585ac0: add    rax,0x10
    0x2585ac4: mov    QWORD PTR [rbx],rax
    0x2585ac7: pop    rbx
    0x2585ac8: ret
    */
    xp2::unimplemented(0x2585ab0);
}

} // namespace xp2::GameEffects::Effects
