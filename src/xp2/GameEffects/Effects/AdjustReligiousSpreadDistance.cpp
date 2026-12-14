#include "xp2/GameEffects/Effects/AdjustReligiousSpreadDistance.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2353ab0
const char * AdjustReligiousSpreadDistance::GetTypeName() {
    /* XP2 assembly
    0x2353ab0: lea    rax,[rip+0xb44d63]        # 2e9881a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x30ea>
    0x2353ab7: ret
    */
    xp2::unimplemented(0x2353ab0);
}

// XP2 pending 0x2353ac0
void AdjustReligiousSpreadDistance::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2353ac0: ret
    */
    xp2::unimplemented(0x2353ac0);
}

// XP2 pending 0x2432900
AdjustReligiousSpreadDistance::~AdjustReligiousSpreadDistance() {
    /* XP2 assembly
    0x2432900: push   rbx
    0x2432901: mov    rbx,rdi
    0x2432904: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432909: mov    rdi,rbx
    0x243290c: pop    rbx
    0x243290d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432900);
}

// XP2 pending 0x24a9f00
AdjustReligiousSpreadDistance::AdjustReligiousSpreadDistance() {
    /* XP2 assembly
    0x24a9f00: push   rbx
    0x24a9f01: mov    rbx,rdi
    0x24a9f04: call   1f98900 <GameEffects::Effects::BeliefEffect::BeliefEffect()@plt>
    0x24a9f09: mov    rax,QWORD PTR [rip+0x165e7c0]        # 3b086d0 <vtable for GameEffects::Effects::AdjustReligiousSpreadDistance+0xc7668>
    0x24a9f10: add    rax,0x10
    0x24a9f14: mov    QWORD PTR [rbx],rax
    0x24a9f17: pop    rbx
    0x24a9f18: ret
    */
    xp2::unimplemented(0x24a9f00);
}

} // namespace xp2::GameEffects::Effects
