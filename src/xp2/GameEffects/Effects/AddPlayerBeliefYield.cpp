#include "xp2/GameEffects/Effects/AddPlayerBeliefYield.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2343e50
const char * AddPlayerBeliefYield::GetTypeName() {
    /* XP2 assembly
    0x2343e50: lea    rax,[rip+0xb53298]        # 2e970ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19bf>
    0x2343e57: ret
    */
    xp2::unimplemented(0x2343e50);
}

// XP2 pending 0x2343e60
void AddPlayerBeliefYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2343e60: ret
    */
    xp2::unimplemented(0x2343e60);
}

// XP2 pending 0x2430eb0
AddPlayerBeliefYield::~AddPlayerBeliefYield() {
    /* XP2 assembly
    0x2430eb0: push   rbx
    0x2430eb1: mov    rbx,rdi
    0x2430eb4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430eb9: mov    rdi,rbx
    0x2430ebc: pop    rbx
    0x2430ebd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430eb0);
}

// XP2 pending 0x246a000
AddPlayerBeliefYield::AddPlayerBeliefYield() {
    /* XP2 assembly
    0x246a000: push   rbx
    0x246a001: mov    rbx,rdi
    0x246a004: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x246a009: mov    rax,QWORD PTR [rip+0x16aa748]        # 3b14758 <vtable for GameEffects::Effects::AddPlayerBeliefYield+0xdabe0>
    0x246a010: add    rax,0x10
    0x246a014: mov    QWORD PTR [rbx],rax
    0x246a017: pop    rbx
    0x246a018: ret
    */
    xp2::unimplemented(0x246a000);
}

} // namespace xp2::GameEffects::Effects
