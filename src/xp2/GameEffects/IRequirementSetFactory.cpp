#include "xp2/GameEffects/IRequirementSetFactory.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x244d010
IRequirementSetFactory::IRequirementSetFactory() {
    /* XP2 assembly
    0x244d010: mov    rax,QWORD PTR [rip+0x16d1bb9]        # 3b1ebd0 <vtable for GameEffects::IRequirementSetFactory+0xad398>
    0x244d017: add    rax,0x10
    0x244d01b: mov    QWORD PTR [rdi],rax
    0x244d01e: ret
    */
    xp2::unimplemented(0x244d010);
}

// XP2 pending 0x244d020
// XP2 pending 0x244d160
IRequirementSetFactory::~IRequirementSetFactory() {
    /* XP2 assembly
    0x244d020: ret
    */
    /* XP2 assembly
    0x244d160: ud2
    */
    xp2::unimplemented(0x244d020);
}

} // namespace xp2::GameEffects
