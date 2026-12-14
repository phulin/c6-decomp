#include "xp2/GameEffects/Effects/AdjustRockBandLevelNationalPark.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d68a0
const char * AdjustRockBandLevelNationalPark::GetTypeName() {
    /* XP2 assembly
    0x23d68a0: lea    rax,[rip+0xacd08a]        # 2ea3931 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe201>
    0x23d68a7: ret
    */
    xp2::unimplemented(0x23d68a0);
}

// XP2 pending 0x23d68b0
void AdjustRockBandLevelNationalPark::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d68b0: ret
    */
    xp2::unimplemented(0x23d68b0);
}

// XP2 pending 0x24382a0
AdjustRockBandLevelNationalPark::~AdjustRockBandLevelNationalPark() {
    /* XP2 assembly
    0x24382a0: push   rbx
    0x24382a1: mov    rbx,rdi
    0x24382a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24382a9: mov    rdi,rbx
    0x24382ac: pop    rbx
    0x24382ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24382a0);
}

// XP2 pending 0x260b7a0
AdjustRockBandLevelNationalPark::AdjustRockBandLevelNationalPark() {
    /* XP2 assembly
    0x260b7a0: push   rbx
    0x260b7a1: mov    rbx,rdi
    0x260b7a4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260b7a9: mov    rax,QWORD PTR [rip+0x150f2c0]        # 3b1aa70 <vtable for GameEffects::Effects::AdjustRockBandLevelNationalPark+0xbe2a8>
    0x260b7b0: add    rax,0x10
    0x260b7b4: mov    QWORD PTR [rbx],rax
    0x260b7b7: pop    rbx
    0x260b7b8: ret
    */
    xp2::unimplemented(0x260b7a0);
}

} // namespace xp2::GameEffects::Effects
