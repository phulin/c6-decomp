#include "xp2/GameEffects/Effects/RestoreUnitMovement.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23710a0
void RestoreUnitMovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23710a0: ret
    */
    xp2::unimplemented(0x23710a0);
}

// XP2 pending 0x2434d50
RestoreUnitMovement::~RestoreUnitMovement() {
    /* XP2 assembly
    0x2434d50: push   rbx
    0x2434d51: mov    rbx,rdi
    0x2434d54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434d59: mov    rdi,rbx
    0x2434d5c: pop    rbx
    0x2434d5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434d50);
}

} // namespace xp2::GameEffects::Effects
