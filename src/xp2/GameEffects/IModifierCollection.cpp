#include "xp2/GameEffects/IModifierCollection.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x241b250
IModifierCollection::IModifierCollection() {
    /* XP2 assembly
    0x241b250: xorps  xmm0,xmm0
    0x241b253: movups XMMWORD PTR [rdi+0x8],xmm0
    0x241b257: mov    rax,QWORD PTR [rip+0x16ef90a]        # 3b0ab68 <vtable for GameEffects::IModifierCollection+0x9ac30>
    0x241b25e: add    rax,0x10
    0x241b262: mov    QWORD PTR [rdi],rax
    0x241b265: ret
    */
    xp2::unimplemented(0x241b250);
}

// XP2 pending 0x241b3a0
IModifierCollection::~IModifierCollection() {
    /* XP2 assembly
    0x241b3a0: add    rdi,0x8
    0x241b3a4: jmp    1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    */
    xp2::unimplemented(0x241b3a0);
}

} // namespace xp2::GameEffects
