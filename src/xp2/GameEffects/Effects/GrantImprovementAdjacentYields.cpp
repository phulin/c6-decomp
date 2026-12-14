#include "xp2/GameEffects/Effects/GrantImprovementAdjacentYields.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ae1f0
const char * GrantImprovementAdjacentYields::GetTypeName() {
    /* XP2 assembly
    0x23ae1f0: lea    rax,[rip+0xaf12f3]        # 2e9f4ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9dba>
    0x23ae1f7: ret
    */
    xp2::unimplemented(0x23ae1f0);
}

// XP2 pending 0x23ae200
void GrantImprovementAdjacentYields::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ae200: ret
    */
    xp2::unimplemented(0x23ae200);
}

// XP2 pending 0x2436d50
GrantImprovementAdjacentYields::~GrantImprovementAdjacentYields() {
    /* XP2 assembly
    0x2436d50: push   rbx
    0x2436d51: mov    rbx,rdi
    0x2436d54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436d59: mov    rdi,rbx
    0x2436d5c: pop    rbx
    0x2436d5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436d50);
}

// XP2 pending 0x25a14b0
GrantImprovementAdjacentYields::GrantImprovementAdjacentYields() {
    /* XP2 assembly
    0x25a14b0: push   rbx
    0x25a14b1: mov    rbx,rdi
    0x25a14b4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x25a14b9: mov    rax,QWORD PTR [rip+0x1575948]        # 3b16e08 <vtable for GameEffects::Effects::GrantImprovementAdjacentYields+0xc1a00>
    0x25a14c0: add    rax,0x10
    0x25a14c4: mov    QWORD PTR [rbx],rax
    0x25a14c7: pop    rbx
    0x25a14c8: ret
    */
    xp2::unimplemented(0x25a14b0);
}

} // namespace xp2::GameEffects::Effects
