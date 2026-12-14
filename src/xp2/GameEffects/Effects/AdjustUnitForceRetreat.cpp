#include "xp2/GameEffects/Effects/AdjustUnitForceRetreat.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2357840
const char * AdjustUnitForceRetreat::GetTypeName() {
    /* XP2 assembly
    0x2357840: lea    rax,[rip+0xb415bf]        # 2e98e06 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x36d6>
    0x2357847: ret
    */
    xp2::unimplemented(0x2357840);
}

// XP2 pending 0x2357850
void AdjustUnitForceRetreat::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357850: ret
    */
    xp2::unimplemented(0x2357850);
}

// XP2 pending 0x2432fb0
AdjustUnitForceRetreat::~AdjustUnitForceRetreat() {
    /* XP2 assembly
    0x2432fb0: push   rbx
    0x2432fb1: mov    rbx,rdi
    0x2432fb4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432fb9: mov    rdi,rbx
    0x2432fbc: pop    rbx
    0x2432fbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432fb0);
}

// XP2 pending 0x24b97d0
AdjustUnitForceRetreat::AdjustUnitForceRetreat() {
    /* XP2 assembly
    0x24b97d0: push   rbx
    0x24b97d1: mov    rbx,rdi
    0x24b97d4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b97d9: mov    rax,QWORD PTR [rip+0x164f1c0]        # 3b089a0 <vtable for GameEffects::Effects::AdjustUnitForceRetreat+0xc5c88>
    0x24b97e0: add    rax,0x10
    0x24b97e4: mov    QWORD PTR [rbx],rax
    0x24b97e7: pop    rbx
    0x24b97e8: ret
    */
    xp2::unimplemented(0x24b97d0);
}

} // namespace xp2::GameEffects::Effects
