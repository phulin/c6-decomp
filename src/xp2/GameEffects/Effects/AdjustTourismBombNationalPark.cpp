#include "xp2/GameEffects/Effects/AdjustTourismBombNationalPark.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d71a0
const char * AdjustTourismBombNationalPark::GetTypeName() {
    /* XP2 assembly
    0x23d71a0: lea    rax,[rip+0xacc916]        # 2ea3abd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe38d>
    0x23d71a7: ret
    */
    xp2::unimplemented(0x23d71a0);
}

// XP2 pending 0x23d71b0
void AdjustTourismBombNationalPark::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d71b0: ret
    */
    xp2::unimplemented(0x23d71b0);
}

// XP2 pending 0x24383c0
AdjustTourismBombNationalPark::~AdjustTourismBombNationalPark() {
    /* XP2 assembly
    0x24383c0: push   rbx
    0x24383c1: mov    rbx,rdi
    0x24383c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24383c9: mov    rdi,rbx
    0x24383cc: pop    rbx
    0x24383cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24383c0);
}

// XP2 pending 0x260e800
AdjustTourismBombNationalPark::AdjustTourismBombNationalPark() {
    /* XP2 assembly
    0x260e800: push   rbx
    0x260e801: mov    rbx,rdi
    0x260e804: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x260e809: mov    rax,QWORD PTR [rip+0x14fb158]        # 3b09968 <vtable for GameEffects::Effects::AdjustTourismBombNationalPark+0xacc00>
    0x260e810: add    rax,0x10
    0x260e814: mov    QWORD PTR [rbx],rax
    0x260e817: pop    rbx
    0x260e818: ret
    */
    xp2::unimplemented(0x260e800);
}

} // namespace xp2::GameEffects::Effects
