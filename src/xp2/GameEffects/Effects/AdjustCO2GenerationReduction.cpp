#include "xp2/GameEffects/Effects/AdjustCO2GenerationReduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ce2f0
const char * AdjustCO2GenerationReduction::GetTypeName() {
    /* XP2 assembly
    0x23ce2f0: lea    rax,[rip+0xad3ed3]        # 2ea21ca <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xca9a>
    0x23ce2f7: ret
    */
    xp2::unimplemented(0x23ce2f0);
}

// XP2 pending 0x23ce300
void AdjustCO2GenerationReduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ce300: ret
    */
    xp2::unimplemented(0x23ce300);
}

// XP2 pending 0x2437530
AdjustCO2GenerationReduction::~AdjustCO2GenerationReduction() {
    /* XP2 assembly
    0x2437530: push   rbx
    0x2437531: mov    rbx,rdi
    0x2437534: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437539: mov    rdi,rbx
    0x243753c: pop    rbx
    0x243753d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437530);
}

// XP2 pending 0x25e7f40
AdjustCO2GenerationReduction::AdjustCO2GenerationReduction() {
    /* XP2 assembly
    0x25e7f40: push   rbx
    0x25e7f41: mov    rbx,rdi
    0x25e7f44: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e7f49: mov    rax,QWORD PTR [rip+0x15246f8]        # 3b0c648 <vtable for GameEffects::Effects::AdjustCO2GenerationReduction+0xb4020>
    0x25e7f50: add    rax,0x10
    0x25e7f54: mov    QWORD PTR [rbx],rax
    0x25e7f57: pop    rbx
    0x25e7f58: ret
    */
    xp2::unimplemented(0x25e7f40);
}

} // namespace xp2::GameEffects::Effects
