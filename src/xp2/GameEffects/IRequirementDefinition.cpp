#include "xp2/GameEffects/IRequirementDefinition.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x241ecd0
IRequirementDefinition::IRequirementDefinition() {
    /* XP2 assembly
    0x241ecd0: mov    rax,QWORD PTR [rip+0x16faa91]        # 3b19768 <vtable for GameEffects::IRequirementDefinition+0xa8fa0>
    0x241ecd7: add    rax,0x10
    0x241ecdb: mov    QWORD PTR [rdi],rax
    0x241ecde: ret
    */
    xp2::unimplemented(0x241ecd0);
}

// XP2 pending 0x243a710
// XP2 pending 0x243a720
IRequirementDefinition::~IRequirementDefinition() {
    /* XP2 assembly
    0x243a710: ret
    */
    /* XP2 assembly
    0x243a720: ud2
    */
    xp2::unimplemented(0x243a710);
}

} // namespace xp2::GameEffects
