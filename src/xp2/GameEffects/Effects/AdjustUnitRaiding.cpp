#include "xp2/GameEffects/Effects/AdjustUnitRaiding.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235ae40
const char * AdjustUnitRaiding::GetTypeName() {
    /* XP2 assembly
    0x235ae40: lea    rax,[rip+0xb3e579]        # 2e993c0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3c90>
    0x235ae47: ret
    */
    xp2::unimplemented(0x235ae40);
}

// XP2 pending 0x235ae50
void AdjustUnitRaiding::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235ae50: ret
    */
    xp2::unimplemented(0x235ae50);
}

// XP2 pending 0x2433600
AdjustUnitRaiding::~AdjustUnitRaiding() {
    /* XP2 assembly
    0x2433600: push   rbx
    0x2433601: mov    rbx,rdi
    0x2433604: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433609: mov    rdi,rbx
    0x243360c: pop    rbx
    0x243360d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433600);
}

// XP2 pending 0x24c7010
AdjustUnitRaiding::AdjustUnitRaiding() {
    /* XP2 assembly
    0x24c7010: push   rbx
    0x24c7011: mov    rbx,rdi
    0x24c7014: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c7019: mov    rax,QWORD PTR [rip+0x164b448]        # 3b12468 <vtable for GameEffects::Effects::AdjustUnitRaiding+0xcde60>
    0x24c7020: add    rax,0x10
    0x24c7024: mov    QWORD PTR [rbx],rax
    0x24c7027: pop    rbx
    0x24c7028: ret
    */
    xp2::unimplemented(0x24c7010);
}

} // namespace xp2::GameEffects::Effects
