#include "xp2/GameEffects/Effects/AdjustExtraHealGovernor.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d02e0
const char * AdjustExtraHealGovernor::GetTypeName() {
    /* XP2 assembly
    0x23d02e0: lea    rax,[rip+0xad23a1]        # 2ea2688 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcf58>
    0x23d02e7: ret
    */
    xp2::unimplemented(0x23d02e0);
}

// XP2 pending 0x23d02f0
void AdjustExtraHealGovernor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d02f0: ret
    */
    xp2::unimplemented(0x23d02f0);
}

// XP2 pending 0x24378f0
AdjustExtraHealGovernor::~AdjustExtraHealGovernor() {
    /* XP2 assembly
    0x24378f0: push   rbx
    0x24378f1: mov    rbx,rdi
    0x24378f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24378f9: mov    rdi,rbx
    0x24378fc: pop    rbx
    0x24378fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24378f0);
}

// XP2 pending 0x25f2040
AdjustExtraHealGovernor::AdjustExtraHealGovernor() {
    /* XP2 assembly
    0x25f2040: push   rbx
    0x25f2041: mov    rbx,rdi
    0x25f2044: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25f2049: mov    rax,QWORD PTR [rip+0x152adb8]        # 3b1ce08 <vtable for GameEffects::Effects::AdjustExtraHealGovernor+0xc3540>
    0x25f2050: add    rax,0x10
    0x25f2054: mov    QWORD PTR [rbx],rax
    0x25f2057: pop    rbx
    0x25f2058: ret
    */
    xp2::unimplemented(0x25f2040);
}

} // namespace xp2::GameEffects::Effects
