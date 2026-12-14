#include "xp2/GameEffects/IModifierCollectionFactory.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x243e130
IModifierCollectionFactory::IModifierCollectionFactory() {
    /* XP2 assembly
    0x243e130: mov    rax,QWORD PTR [rip+0x16cf339]        # 3b0d470 <vtable for GameEffects::IModifierCollectionFactory+0x9c728>
    0x243e137: add    rax,0x10
    0x243e13b: mov    QWORD PTR [rdi],rax
    0x243e13e: ret
    */
    xp2::unimplemented(0x243e130);
}

// XP2 pending 0x243e340
// XP2 pending 0x243e350
IModifierCollectionFactory::~IModifierCollectionFactory() {
    /* XP2 assembly
    0x243e340: ret
    */
    /* XP2 assembly
    0x243e350: ud2
    */
    xp2::unimplemented(0x243e340);
}

} // namespace xp2::GameEffects
