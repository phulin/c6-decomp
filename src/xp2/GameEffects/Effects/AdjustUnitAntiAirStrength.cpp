#include "xp2/GameEffects/Effects/AdjustUnitAntiAirStrength.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d77b0
const char * AdjustUnitAntiAirStrength::GetTypeName() {
    /* XP2 assembly
    0x23d77b0: lea    rax,[rip+0xacc426]        # 2ea3bdd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe4ad>
    0x23d77b7: ret
    */
    xp2::unimplemented(0x23d77b0);
}

// XP2 pending 0x23d77c0
void AdjustUnitAntiAirStrength::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d77c0: ret
    */
    xp2::unimplemented(0x23d77c0);
}

// XP2 pending 0x2438480
AdjustUnitAntiAirStrength::~AdjustUnitAntiAirStrength() {
    /* XP2 assembly
    0x2438480: push   rbx
    0x2438481: mov    rbx,rdi
    0x2438484: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438489: mov    rdi,rbx
    0x243848c: pop    rbx
    0x243848d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438480);
}

// XP2 pending 0x2610840
AdjustUnitAntiAirStrength::AdjustUnitAntiAirStrength() {
    /* XP2 assembly
    0x2610840: push   rbx
    0x2610841: mov    rbx,rdi
    0x2610844: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2610849: mov    rax,QWORD PTR [rip+0x150bbe0]        # 3b1c430 <vtable for GameEffects::Effects::AdjustUnitAntiAirStrength+0xbf308>
    0x2610850: add    rax,0x10
    0x2610854: mov    QWORD PTR [rbx],rax
    0x2610857: pop    rbx
    0x2610858: ret
    */
    xp2::unimplemented(0x2610840);
}

} // namespace xp2::GameEffects::Effects
