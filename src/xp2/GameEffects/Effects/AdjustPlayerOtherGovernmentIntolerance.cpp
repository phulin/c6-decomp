#include "xp2/GameEffects/Effects/AdjustPlayerOtherGovernmentIntolerance.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234f670
const char * AdjustPlayerOtherGovernmentIntolerance::GetTypeName() {
    /* XP2 assembly
    0x234f670: lea    rax,[rip+0xb48b41]        # 2e981b8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2a88>
    0x234f677: ret
    */
    xp2::unimplemented(0x234f670);
}

// XP2 pending 0x234f680
void AdjustPlayerOtherGovernmentIntolerance::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234f680: ret
    */
    xp2::unimplemented(0x234f680);
}

// XP2 pending 0x2432250
AdjustPlayerOtherGovernmentIntolerance::~AdjustPlayerOtherGovernmentIntolerance() {
    /* XP2 assembly
    0x2432250: push   rbx
    0x2432251: mov    rbx,rdi
    0x2432254: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432259: mov    rdi,rbx
    0x243225c: pop    rbx
    0x243225d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432250);
}

// XP2 pending 0x2499860
AdjustPlayerOtherGovernmentIntolerance::AdjustPlayerOtherGovernmentIntolerance() {
    /* XP2 assembly
    0x2499860: push   rbx
    0x2499861: mov    rbx,rdi
    0x2499864: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2499869: mov    rax,QWORD PTR [rip+0x167c220]        # 3b15a90 <vtable for GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance+0xd6758>
    0x2499870: add    rax,0x10
    0x2499874: mov    QWORD PTR [rbx],rax
    0x2499877: pop    rbx
    0x2499878: ret
    */
    xp2::unimplemented(0x2499860);
}

} // namespace xp2::GameEffects::Effects
