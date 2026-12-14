#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2433b90
CityEffect::~CityEffect() {
    /* XP2 assembly
    0x2433b90: ud2
    */
    xp2::unimplemented(0x2433b90);
}

// XP2 pending 0x2468510
CityEffect::CityEffect() {
    /* XP2 assembly
    0x2468510: push   rbx
    0x2468511: mov    rbx,rdi
    0x2468514: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2468519: mov    rax,QWORD PTR [rip+0x16a39a8]        # 3b0bec8 <vtable for GameEffects::Effects::CityEffect+0xc6440>
    0x2468520: add    rax,0x10
    0x2468524: mov    QWORD PTR [rbx],rax
    0x2468527: pop    rbx
    0x2468528: ret
    */
    xp2::unimplemented(0x2468510);
}

} // namespace xp2::GameEffects::Effects
