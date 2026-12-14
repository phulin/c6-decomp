#include "c6/modifiers/requirements_player_has_improvement.hpp"

namespace c6::requirements {

// XP2 pending 0x2383190
void PlayerHasImprovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2383190: ret
    */
    ::xp2::unimplemented(0x2383190);
}

// XP2 pending 0x23834f0
void PlayerHasImprovement::Destruct() {
    /* XP2 assembly
    0x23834f0: push   rbx
    0x23834f1: mov    rbx,rdi
    0x23834f4: call   1eff550 <GameEffects::Requirements::PlayerHasImprovement::~PlayerHasImprovement()@plt>
    0x23834f9: mov    rdi,rbx
    0x23834fc: pop    rbx
    0x23834fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x23834f0);
}

} // namespace c6::requirements
