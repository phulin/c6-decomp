#include "xp2/GameEffects/Effects/AdjustReligionEnableAutoSpread.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2353880
const char * AdjustReligionEnableAutoSpread::GetTypeName() {
    /* XP2 assembly
    0x2353880: lea    rax,[rip+0xb44f3b]        # 2e987c2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3092>
    0x2353887: ret
    */
    xp2::unimplemented(0x2353880);
}

// XP2 pending 0x2353890
void AdjustReligionEnableAutoSpread::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2353890: ret
    */
    xp2::unimplemented(0x2353890);
}

// XP2 pending 0x24328c0
AdjustReligionEnableAutoSpread::~AdjustReligionEnableAutoSpread() {
    /* XP2 assembly
    0x24328c0: push   rbx
    0x24328c1: mov    rbx,rdi
    0x24328c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24328c9: mov    rdi,rbx
    0x24328cc: pop    rbx
    0x24328cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24328c0);
}

// XP2 pending 0x24a9440
AdjustReligionEnableAutoSpread::AdjustReligionEnableAutoSpread() {
    /* XP2 assembly
    0x24a9440: push   rbx
    0x24a9441: mov    rbx,rdi
    0x24a9444: call   1f98900 <GameEffects::Effects::BeliefEffect::BeliefEffect()@plt>
    0x24a9449: mov    rax,QWORD PTR [rip+0x1671450]        # 3b1a8a0 <vtable for GameEffects::Effects::AdjustReligionEnableAutoSpread+0xd9978>
    0x24a9450: add    rax,0x10
    0x24a9454: mov    QWORD PTR [rbx],rax
    0x24a9457: pop    rbx
    0x24a9458: ret
    */
    xp2::unimplemented(0x24a9440);
}

} // namespace xp2::GameEffects::Effects
