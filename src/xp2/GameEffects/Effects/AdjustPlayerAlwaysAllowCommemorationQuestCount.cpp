#include "xp2/GameEffects/Effects/AdjustPlayerAlwaysAllowCommemorationQuestCount.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a5a70
const char * AdjustPlayerAlwaysAllowCommemorationQuestCount::GetTypeName() {
    /* XP2 assembly
    0x23a5a70: lea    rax,[rip+0xaf8a59]        # 2e9e4d0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8da0>
    0x23a5a77: ret
    */
    xp2::unimplemented(0x23a5a70);
}

// XP2 pending 0x23a5a80
void AdjustPlayerAlwaysAllowCommemorationQuestCount::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a5a80: ret
    */
    xp2::unimplemented(0x23a5a80);
}

// XP2 pending 0x2435f90
AdjustPlayerAlwaysAllowCommemorationQuestCount::~AdjustPlayerAlwaysAllowCommemorationQuestCount() {
    /* XP2 assembly
    0x2435f90: push   rbx
    0x2435f91: mov    rbx,rdi
    0x2435f94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435f99: mov    rdi,rbx
    0x2435f9c: pop    rbx
    0x2435f9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435f90);
}

// XP2 pending 0x2586010
AdjustPlayerAlwaysAllowCommemorationQuestCount::AdjustPlayerAlwaysAllowCommemorationQuestCount() {
    /* XP2 assembly
    0x2586010: push   rbx
    0x2586011: mov    rbx,rdi
    0x2586014: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2586019: mov    rax,QWORD PTR [rip+0x1586a20]        # 3b0ca40 <vtable for GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount+0xbaa28>
    0x2586020: add    rax,0x10
    0x2586024: mov    QWORD PTR [rbx],rax
    0x2586027: pop    rbx
    0x2586028: ret
    */
    xp2::unimplemented(0x2586010);
}

} // namespace xp2::GameEffects::Effects
