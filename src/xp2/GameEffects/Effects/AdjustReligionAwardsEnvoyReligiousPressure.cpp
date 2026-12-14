#include "xp2/GameEffects/Effects/AdjustReligionAwardsEnvoyReligiousPressure.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a8610
const char * AdjustReligionAwardsEnvoyReligiousPressure::GetTypeName() {
    /* XP2 assembly
    0x23a8610: lea    rax,[rip+0xaf6716]        # 2e9ed2d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x95fd>
    0x23a8617: ret
    */
    xp2::unimplemented(0x23a8610);
}

// XP2 pending 0x23a8620
void AdjustReligionAwardsEnvoyReligiousPressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a8620: ret
    */
    xp2::unimplemented(0x23a8620);
}

// XP2 pending 0x24363f0
AdjustReligionAwardsEnvoyReligiousPressure::~AdjustReligionAwardsEnvoyReligiousPressure() {
    /* XP2 assembly
    0x24363f0: push   rbx
    0x24363f1: mov    rbx,rdi
    0x24363f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24363f9: mov    rdi,rbx
    0x24363fc: pop    rbx
    0x24363fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24363f0);
}

// XP2 pending 0x2591cb0
AdjustReligionAwardsEnvoyReligiousPressure::AdjustReligionAwardsEnvoyReligiousPressure() {
    /* XP2 assembly
    0x2591cb0: push   rbx
    0x2591cb1: mov    rbx,rdi
    0x2591cb4: call   1f98900 <GameEffects::Effects::BeliefEffect::BeliefEffect()@plt>
    0x2591cb9: mov    rax,QWORD PTR [rip+0x15892d8]        # 3b1af98 <vtable for GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure+0xc79a0>
    0x2591cc0: add    rax,0x10
    0x2591cc4: mov    QWORD PTR [rbx],rax
    0x2591cc7: pop    rbx
    0x2591cc8: ret
    */
    xp2::unimplemented(0x2591cb0);
}

} // namespace xp2::GameEffects::Effects
