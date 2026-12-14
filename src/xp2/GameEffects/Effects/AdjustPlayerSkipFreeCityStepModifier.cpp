#include "xp2/GameEffects/Effects/AdjustPlayerSkipFreeCityStepModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d5030
const char * AdjustPlayerSkipFreeCityStepModifier::GetTypeName() {
    /* XP2 assembly
    0x23d5030: lea    rax,[rip+0xace492]        # 2ea34c9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdd99>
    0x23d5037: ret
    */
    xp2::unimplemented(0x23d5030);
}

// XP2 pending 0x23d5040
void AdjustPlayerSkipFreeCityStepModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d5040: ret
    */
    xp2::unimplemented(0x23d5040);
}

// XP2 pending 0x2438040
AdjustPlayerSkipFreeCityStepModifier::~AdjustPlayerSkipFreeCityStepModifier() {
    /* XP2 assembly
    0x2438040: push   rbx
    0x2438041: mov    rbx,rdi
    0x2438044: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438049: mov    rdi,rbx
    0x243804c: pop    rbx
    0x243804d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438040);
}

// XP2 pending 0x26051a0
AdjustPlayerSkipFreeCityStepModifier::AdjustPlayerSkipFreeCityStepModifier() {
    /* XP2 assembly
    0x26051a0: push   rbx
    0x26051a1: mov    rbx,rdi
    0x26051a4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26051a9: mov    rax,QWORD PTR [rip+0x15177a8]        # 3b1c958 <vtable for GameEffects::Effects::AdjustPlayerSkipFreeCityStepModifier+0xc0d70>
    0x26051b0: add    rax,0x10
    0x26051b4: mov    QWORD PTR [rbx],rax
    0x26051b7: pop    rbx
    0x26051b8: ret
    */
    xp2::unimplemented(0x26051a0);
}

} // namespace xp2::GameEffects::Effects
