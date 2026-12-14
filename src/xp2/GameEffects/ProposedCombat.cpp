#include "xp2/GameEffects/ProposedCombat.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x242ffd0
ProposedCombat::~ProposedCombat() {
    /* XP2 assembly
    0x242ffd0: push   rbx
    0x242ffd1: mov    rbx,rdi
    0x242ffd4: lea    rdi,[rbx+0x60]
    0x242ffd8: call   1ee5690 <eastl::vector<GameEffects::ProposedCombat::PostCombatYield, eastl::allocator>::~vector()@plt>
    0x242ffdd: add    rbx,0x40
    0x242ffe1: mov    rdi,rbx
    0x242ffe4: pop    rbx
    0x242ffe5: jmp    1ee5690 <eastl::vector<GameEffects::ProposedCombat::PostCombatYield, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x242ffd0);
}

} // namespace xp2::GameEffects
