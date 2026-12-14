#include "xp2/GameEffects/Effects/AdjustUnitInitiationYieldPopulation.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d80f0
const char * AdjustUnitInitiationYieldPopulation::GetTypeName() {
    /* XP2 assembly
    0x23d80f0: lea    rax,[rip+0xacbc92]        # 2ea3d89 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe659>
    0x23d80f7: ret
    */
    xp2::unimplemented(0x23d80f0);
}

// XP2 pending 0x23d8100
void AdjustUnitInitiationYieldPopulation::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d8100: ret
    */
    xp2::unimplemented(0x23d8100);
}

// XP2 pending 0x24385f0
AdjustUnitInitiationYieldPopulation::~AdjustUnitInitiationYieldPopulation() {
    /* XP2 assembly
    0x24385f0: push   rbx
    0x24385f1: mov    rbx,rdi
    0x24385f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24385f9: mov    rdi,rbx
    0x24385fc: pop    rbx
    0x24385fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24385f0);
}

// XP2 pending 0x2613e00
AdjustUnitInitiationYieldPopulation::AdjustUnitInitiationYieldPopulation() {
    /* XP2 assembly
    0x2613e00: push   rbx
    0x2613e01: mov    rbx,rdi
    0x2613e04: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2613e09: mov    rax,QWORD PTR [rip+0x150a208]        # 3b1e018 <vtable for GameEffects::Effects::AdjustUnitInitiationYieldPopulation+0xc08b0>
    0x2613e10: add    rax,0x10
    0x2613e14: mov    QWORD PTR [rbx],rax
    0x2613e17: pop    rbx
    0x2613e18: ret
    */
    xp2::unimplemented(0x2613e00);
}

} // namespace xp2::GameEffects::Effects
