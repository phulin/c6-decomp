#include "xp2/GameEffects/Effects/AdjustUnitMilitaryFormation.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23596e0
const char * AdjustUnitMilitaryFormation::GetTypeName() {
    /* XP2 assembly
    0x23596e0: lea    rax,[rip+0xb3fad0]        # 2e991b7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3a87>
    0x23596e7: ret
    */
    xp2::unimplemented(0x23596e0);
}

// XP2 pending 0x23596f0
void AdjustUnitMilitaryFormation::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23596f0: ret
    */
    xp2::unimplemented(0x23596f0);
}

// XP2 pending 0x24332f0
AdjustUnitMilitaryFormation::~AdjustUnitMilitaryFormation() {
    /* XP2 assembly
    0x24332f0: push   rbx
    0x24332f1: mov    rbx,rdi
    0x24332f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24332f9: mov    rdi,rbx
    0x24332fc: pop    rbx
    0x24332fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24332f0);
}

// XP2 pending 0x24c1380
AdjustUnitMilitaryFormation::AdjustUnitMilitaryFormation() {
    /* XP2 assembly
    0x24c1380: push   rbx
    0x24c1381: mov    rbx,rdi
    0x24c1384: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c1389: mov    rax,QWORD PTR [rip+0x1660740]        # 3b21ad0 <vtable for GameEffects::Effects::AdjustUnitMilitaryFormation+0xddf58>
    0x24c1390: add    rax,0x10
    0x24c1394: mov    QWORD PTR [rbx],rax
    0x24c1397: pop    rbx
    0x24c1398: ret
    */
    xp2::unimplemented(0x24c1380);
}

} // namespace xp2::GameEffects::Effects
