#include "xp2/GameEffects/Effects/AdjustRockBandLevelImprovement.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d6780
const char * AdjustRockBandLevelImprovement::GetTypeName() {
    /* XP2 assembly
    0x23d6780: lea    rax,[rip+0xacd17b]        # 2ea3902 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe1d2>
    0x23d6787: ret
    */
    xp2::unimplemented(0x23d6780);
}

// XP2 pending 0x23d6790
void AdjustRockBandLevelImprovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d6790: ret
    */
    xp2::unimplemented(0x23d6790);
}

// XP2 pending 0x2438280
AdjustRockBandLevelImprovement::~AdjustRockBandLevelImprovement() {
    /* XP2 assembly
    0x2438280: push   rbx
    0x2438281: mov    rbx,rdi
    0x2438284: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438289: mov    rdi,rbx
    0x243828c: pop    rbx
    0x243828d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438280);
}

// XP2 pending 0x260b240
AdjustRockBandLevelImprovement::AdjustRockBandLevelImprovement() {
    /* XP2 assembly
    0x260b240: push   rbx
    0x260b241: mov    rbx,rdi
    0x260b244: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260b249: mov    rax,QWORD PTR [rip+0x14fc1b8]        # 3b07408 <vtable for GameEffects::Effects::AdjustRockBandLevelImprovement+0xaace0>
    0x260b250: add    rax,0x10
    0x260b254: mov    QWORD PTR [rbx],rax
    0x260b257: pop    rbx
    0x260b258: ret
    */
    xp2::unimplemented(0x260b240);
}

} // namespace xp2::GameEffects::Effects
