#include "xp2/GameEffects/IRequirementFactory.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x2450240
IRequirementFactory::IRequirementFactory() {
    /* XP2 assembly
    0x2450240: mov    rax,QWORD PTR [rip+0x16bb099]        # 3b0b2e0 <vtable for GameEffects::IRequirementFactory+0x998f8>
    0x2450247: add    rax,0x10
    0x245024b: mov    QWORD PTR [rdi],rax
    0x245024e: ret
    */
    xp2::unimplemented(0x2450240);
}

// XP2 pending 0x2450500
// XP2 pending 0x25cead0
IRequirementFactory::~IRequirementFactory() {
    /* XP2 assembly
    0x2450500: ud2
    */
    /* XP2 assembly
    0x25cead0: ret
    */
    xp2::unimplemented(0x2450500);
}

} // namespace xp2::GameEffects
