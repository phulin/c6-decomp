#include "xp2/GameEffects/Effects/AdjustRockBandLevelNaturalWonder.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d6980
const char * AdjustRockBandLevelNaturalWonder::GetTypeName() {
    /* XP2 assembly
    0x23d6980: lea    rax,[rip+0xaccfdb]        # 2ea3962 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe232>
    0x23d6987: ret
    */
    xp2::unimplemented(0x23d6980);
}

// XP2 pending 0x23d6990
void AdjustRockBandLevelNaturalWonder::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d6990: ret
    */
    xp2::unimplemented(0x23d6990);
}

// XP2 pending 0x24382c0
AdjustRockBandLevelNaturalWonder::~AdjustRockBandLevelNaturalWonder() {
    /* XP2 assembly
    0x24382c0: push   rbx
    0x24382c1: mov    rbx,rdi
    0x24382c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24382c9: mov    rdi,rbx
    0x24382cc: pop    rbx
    0x24382cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24382c0);
}

// XP2 pending 0x260bd00
AdjustRockBandLevelNaturalWonder::AdjustRockBandLevelNaturalWonder() {
    /* XP2 assembly
    0x260bd00: push   rbx
    0x260bd01: mov    rbx,rdi
    0x260bd04: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260bd09: mov    rax,QWORD PTR [rip+0x14ff828]        # 3b0b538 <vtable for GameEffects::Effects::AdjustRockBandLevelNaturalWonder+0xaecd0>
    0x260bd10: add    rax,0x10
    0x260bd14: mov    QWORD PTR [rbx],rax
    0x260bd17: pop    rbx
    0x260bd18: ret
    */
    xp2::unimplemented(0x260bd00);
}

} // namespace xp2::GameEffects::Effects
