#include "xp2/GameEffects/Effects/AdjustUnitRelicUponDeath.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235afa0
const char * AdjustUnitRelicUponDeath::GetTypeName() {
    /* XP2 assembly
    0x235afa0: lea    rax,[rip+0xb3e43c]        # 2e993e3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3cb3>
    0x235afa7: ret
    */
    xp2::unimplemented(0x235afa0);
}

// XP2 pending 0x235afb0
void AdjustUnitRelicUponDeath::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235afb0: ret
    */
    xp2::unimplemented(0x235afb0);
}

// XP2 pending 0x2433620
AdjustUnitRelicUponDeath::~AdjustUnitRelicUponDeath() {
    /* XP2 assembly
    0x2433620: push   rbx
    0x2433621: mov    rbx,rdi
    0x2433624: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433629: mov    rdi,rbx
    0x243362c: pop    rbx
    0x243362d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433620);
}

// XP2 pending 0x24c7570
AdjustUnitRelicUponDeath::AdjustUnitRelicUponDeath() {
    /* XP2 assembly
    0x24c7570: push   rbx
    0x24c7571: mov    rbx,rdi
    0x24c7574: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c7579: mov    rax,QWORD PTR [rip+0x1654ba0]        # 3b1c120 <vtable for GameEffects::Effects::AdjustUnitRelicUponDeath+0xd7a78>
    0x24c7580: add    rax,0x10
    0x24c7584: mov    QWORD PTR [rbx],rax
    0x24c7587: pop    rbx
    0x24c7588: ret
    */
    xp2::unimplemented(0x24c7570);
}

} // namespace xp2::GameEffects::Effects
