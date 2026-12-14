#include "xp2/GameEffects/Effects/AdjustPlayerSuzerainBonusDisabled.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d5110
const char * AdjustPlayerSuzerainBonusDisabled::GetTypeName() {
    /* XP2 assembly
    0x23d5110: lea    rax,[rip+0xace3e0]        # 2ea34f7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xddc7>
    0x23d5117: ret
    */
    xp2::unimplemented(0x23d5110);
}

// XP2 pending 0x23d5120
void AdjustPlayerSuzerainBonusDisabled::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d5120: ret
    */
    xp2::unimplemented(0x23d5120);
}

// XP2 pending 0x2438060
AdjustPlayerSuzerainBonusDisabled::~AdjustPlayerSuzerainBonusDisabled() {
    /* XP2 assembly
    0x2438060: push   rbx
    0x2438061: mov    rbx,rdi
    0x2438064: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438069: mov    rdi,rbx
    0x243806c: pop    rbx
    0x243806d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438060);
}

// XP2 pending 0x26056e0
AdjustPlayerSuzerainBonusDisabled::AdjustPlayerSuzerainBonusDisabled() {
    /* XP2 assembly
    0x26056e0: push   rbx
    0x26056e1: mov    rbx,rdi
    0x26056e4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26056e9: mov    rax,QWORD PTR [rip+0x1517b10]        # 3b1d200 <vtable for GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled+0xc1578>
    0x26056f0: add    rax,0x10
    0x26056f4: mov    QWORD PTR [rbx],rax
    0x26056f7: pop    rbx
    0x26056f8: ret
    */
    xp2::unimplemented(0x26056e0);
}

} // namespace xp2::GameEffects::Effects
