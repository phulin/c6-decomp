#include "xp2/GameEffects/IRequirementSetDefinition.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x241ece0
IRequirementSetDefinition::IRequirementSetDefinition() {
    /* XP2 assembly
    0x241ece0: mov    rax,QWORD PTR [rip+0x16f7cd9]        # 3b169c0 <vtable for GameEffects::IRequirementSetDefinition+0xa6178>
    0x241ece7: add    rax,0x10
    0x241eceb: mov    QWORD PTR [rdi],rax
    0x241ecee: ret
    */
    xp2::unimplemented(0x241ece0);
}

// XP2 pending 0x243a730
// XP2 pending 0x243a740
IRequirementSetDefinition::~IRequirementSetDefinition() {
    /* XP2 assembly
    0x243a730: ret
    */
    /* XP2 assembly
    0x243a740: ud2
    */
    xp2::unimplemented(0x243a730);
}

} // namespace xp2::GameEffects
