#include "xp2/GameEffects/Effects/PlayerAdjustFavorFromDelegations.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23dd4e0
const char * PlayerAdjustFavorFromDelegations::GetTypeName() {
    /* XP2 assembly
    0x23dd4e0: lea    rax,[rip+0xac70a7]        # 2ea458e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xee5e>
    0x23dd4e7: ret
    */
    xp2::unimplemented(0x23dd4e0);
}

// XP2 pending 0x23dd4f0
void PlayerAdjustFavorFromDelegations::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dd4f0: ret
    */
    xp2::unimplemented(0x23dd4f0);
}

// XP2 pending 0x2438c00
PlayerAdjustFavorFromDelegations::~PlayerAdjustFavorFromDelegations() {
    /* XP2 assembly
    0x2438c00: push   rbx
    0x2438c01: mov    rbx,rdi
    0x2438c04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438c09: mov    rdi,rbx
    0x2438c0c: pop    rbx
    0x2438c0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438c00);
}

// XP2 pending 0x26206c0
PlayerAdjustFavorFromDelegations::PlayerAdjustFavorFromDelegations() {
    /* XP2 assembly
    0x26206c0: push   rbx
    0x26206c1: mov    rbx,rdi
    0x26206c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26206c9: mov    rax,QWORD PTR [rip+0x14eee20]        # 3b0f4f0 <vtable for GameEffects::Effects::PlayerAdjustFavorFromDelegations+0xb05a8>
    0x26206d0: add    rax,0x10
    0x26206d4: mov    QWORD PTR [rbx],rax
    0x26206d7: pop    rbx
    0x26206d8: ret
    */
    xp2::unimplemented(0x26206c0);
}

} // namespace xp2::GameEffects::Effects
