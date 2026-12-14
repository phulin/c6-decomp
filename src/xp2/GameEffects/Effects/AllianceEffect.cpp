#include "xp2/GameEffects/Effects/AllianceEffect.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x24366a0
AllianceEffect::~AllianceEffect() {
    /* XP2 assembly
    0x24366a0: ud2
    */
    xp2::unimplemented(0x24366a0);
}

// XP2 pending 0x2597930
AllianceEffect::AllianceEffect() {
    /* XP2 assembly
    0x2597930: push   rbx
    0x2597931: mov    rbx,rdi
    0x2597934: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2597939: mov    rax,QWORD PTR [rip+0x1588928]        # 3b20268 <vtable for GameEffects::Effects::AllianceEffect+0xcc1d0>
    0x2597940: add    rax,0x10
    0x2597944: mov    QWORD PTR [rbx],rax
    0x2597947: pop    rbx
    0x2597948: ret
    */
    xp2::unimplemented(0x2597930);
}

} // namespace xp2::GameEffects::Effects
