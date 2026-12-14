#include "xp2/GameEffects/Effects/AdjustUnitExertZoc.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23573d0
const char * AdjustUnitExertZoc::GetTypeName() {
    /* XP2 assembly
    0x23573d0: lea    rax,[rip+0xb4198c]        # 2e98d63 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3633>
    0x23573d7: ret
    */
    xp2::unimplemented(0x23573d0);
}

// XP2 pending 0x23573e0
void AdjustUnitExertZoc::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23573e0: ret
    */
    xp2::unimplemented(0x23573e0);
}

// XP2 pending 0x2432f10
AdjustUnitExertZoc::~AdjustUnitExertZoc() {
    /* XP2 assembly
    0x2432f10: push   rbx
    0x2432f11: mov    rbx,rdi
    0x2432f14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432f19: mov    rdi,rbx
    0x2432f1c: pop    rbx
    0x2432f1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432f10);
}

// XP2 pending 0x24b7cf0
AdjustUnitExertZoc::AdjustUnitExertZoc() {
    /* XP2 assembly
    0x24b7cf0: push   rbx
    0x24b7cf1: mov    rbx,rdi
    0x24b7cf4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b7cf9: mov    rax,QWORD PTR [rip+0x165ad18]        # 3b12a18 <vtable for GameEffects::Effects::AdjustUnitExertZoc+0xd0020>
    0x24b7d00: add    rax,0x10
    0x24b7d04: mov    QWORD PTR [rbx],rax
    0x24b7d07: pop    rbx
    0x24b7d08: ret
    */
    xp2::unimplemented(0x24b7cf0);
}

} // namespace xp2::GameEffects::Effects
