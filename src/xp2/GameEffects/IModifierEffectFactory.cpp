#include "xp2/GameEffects/IModifierEffectFactory.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x243fa80
IModifierEffectFactory::IModifierEffectFactory() {
    /* XP2 assembly
    0x243fa80: mov    rax,QWORD PTR [rip+0x16def51]        # 3b1e9d8 <vtable for GameEffects::IModifierEffectFactory+0xadb00>
    0x243fa87: add    rax,0x10
    0x243fa8b: mov    QWORD PTR [rdi],rax
    0x243fa8e: ret
    */
    xp2::unimplemented(0x243fa80);
}

// XP2 pending 0x243fb90
// XP2 pending 0x24b4390
IModifierEffectFactory::~IModifierEffectFactory() {
    /* XP2 assembly
    0x243fb90: ud2
    */
    /* XP2 assembly
    0x24b4390: ret
    */
    xp2::unimplemented(0x243fb90);
}

} // namespace xp2::GameEffects
