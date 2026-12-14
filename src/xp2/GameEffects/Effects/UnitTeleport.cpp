#include "xp2/GameEffects/Effects/UnitTeleport.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2434e40
UnitTeleport::~UnitTeleport() {
    /* XP2 assembly
    0x2434e40: push   rbx
    0x2434e41: mov    rbx,rdi
    0x2434e44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434e49: mov    rdi,rbx
    0x2434e4c: pop    rbx
    0x2434e4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434e40);
}

} // namespace xp2::GameEffects::Effects
