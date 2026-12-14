#include "xp2/GameEffects/Effects/GrantBoostWithGreatPerson.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23adf90
const char * GrantBoostWithGreatPerson::GetTypeName() {
    /* XP2 assembly
    0x23adf90: lea    rax,[rip+0xaf14fd]        # 2e9f494 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9d64>
    0x23adf97: ret
    */
    xp2::unimplemented(0x23adf90);
}

// XP2 pending 0x23adfa0
void GrantBoostWithGreatPerson::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23adfa0: ret
    */
    xp2::unimplemented(0x23adfa0);
}

// XP2 pending 0x2436d10
GrantBoostWithGreatPerson::~GrantBoostWithGreatPerson() {
    /* XP2 assembly
    0x2436d10: push   rbx
    0x2436d11: mov    rbx,rdi
    0x2436d14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436d19: mov    rdi,rbx
    0x2436d1c: pop    rbx
    0x2436d1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436d10);
}

// XP2 pending 0x25a09b0
GrantBoostWithGreatPerson::GrantBoostWithGreatPerson() {
    /* XP2 assembly
    0x25a09b0: push   rbx
    0x25a09b1: mov    rbx,rdi
    0x25a09b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25a09b9: mov    rax,QWORD PTR [rip+0x1568818]        # 3b091d8 <vtable for GameEffects::Effects::GrantBoostWithGreatPerson+0xb3f18>
    0x25a09c0: add    rax,0x10
    0x25a09c4: mov    QWORD PTR [rbx],rax
    0x25a09c7: pop    rbx
    0x25a09c8: ret
    */
    xp2::unimplemented(0x25a09b0);
}

} // namespace xp2::GameEffects::Effects
