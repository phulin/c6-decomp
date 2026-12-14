#include "xp2/GameEffects/Effects/AdjustUnitIgnoreRivers.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2358a40
const char * AdjustUnitIgnoreRivers::GetTypeName() {
    /* XP2 assembly
    0x2358a40: lea    rax,[rip+0xb406af]        # 2e990f6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c6>
    0x2358a47: ret
    */
    xp2::unimplemented(0x2358a40);
}

// XP2 pending 0x2358a50
void AdjustUnitIgnoreRivers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2358a50: ret
    */
    xp2::unimplemented(0x2358a50);
}

// XP2 pending 0x24331c0
AdjustUnitIgnoreRivers::~AdjustUnitIgnoreRivers() {
    /* XP2 assembly
    0x24331c0: push   rbx
    0x24331c1: mov    rbx,rdi
    0x24331c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24331c9: mov    rdi,rbx
    0x24331cc: pop    rbx
    0x24331cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24331c0);
}

// XP2 pending 0x24be870
AdjustUnitIgnoreRivers::AdjustUnitIgnoreRivers() {
    /* XP2 assembly
    0x24be870: push   rbx
    0x24be871: mov    rbx,rdi
    0x24be874: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24be879: mov    rax,QWORD PTR [rip+0x164e350]        # 3b0cbd0 <vtable for GameEffects::Effects::AdjustUnitIgnoreRivers+0xc9558>
    0x24be880: add    rax,0x10
    0x24be884: mov    QWORD PTR [rbx],rax
    0x24be887: pop    rbx
    0x24be888: ret
    */
    xp2::unimplemented(0x24be870);
}

} // namespace xp2::GameEffects::Effects
