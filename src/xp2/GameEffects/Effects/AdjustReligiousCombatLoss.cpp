#include "xp2/GameEffects/Effects/AdjustReligiousCombatLoss.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2353980
const char * AdjustReligiousCombatLoss::GetTypeName() {
    /* XP2 assembly
    0x2353980: lea    rax,[rip+0xb44e5e]        # 2e987e5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x30b5>
    0x2353987: ret
    */
    xp2::unimplemented(0x2353980);
}

// XP2 pending 0x2353990
void AdjustReligiousCombatLoss::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2353990: ret
    */
    xp2::unimplemented(0x2353990);
}

// XP2 pending 0x24328e0
AdjustReligiousCombatLoss::~AdjustReligiousCombatLoss() {
    /* XP2 assembly
    0x24328e0: push   rbx
    0x24328e1: mov    rbx,rdi
    0x24328e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24328e9: mov    rdi,rbx
    0x24328ec: pop    rbx
    0x24328ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24328e0);
}

// XP2 pending 0x24a99a0
AdjustReligiousCombatLoss::AdjustReligiousCombatLoss() {
    /* XP2 assembly
    0x24a99a0: push   rbx
    0x24a99a1: mov    rbx,rdi
    0x24a99a4: call   1f98900 <GameEffects::Effects::BeliefEffect::BeliefEffect()@plt>
    0x24a99a9: mov    rax,QWORD PTR [rip+0x16638c0]        # 3b0d270 <vtable for GameEffects::Effects::AdjustReligiousCombatLoss+0xcc2a8>
    0x24a99b0: add    rax,0x10
    0x24a99b4: mov    QWORD PTR [rbx],rax
    0x24a99b7: pop    rbx
    0x24a99b8: ret
    */
    xp2::unimplemented(0x24a99a0);
}

} // namespace xp2::GameEffects::Effects
