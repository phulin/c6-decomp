#include "xp2/GameEffects/CollectionParameters.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x241b730
CollectionParameters::CollectionParameters(GameEffects::Instance & gameEffects, GameEffects::ModifierObjectReference owner) {
    /* XP2 assembly
    0x241b730: mov    QWORD PTR [rdi],rsi
    0x241b733: mov    rax,QWORD PTR [rdx]
    0x241b736: mov    QWORD PTR [rdi+0x8],rax
    0x241b73a: mov    rax,QWORD PTR [rdx+0x8]
    0x241b73e: mov    QWORD PTR [rdi+0x10],rax
    0x241b742: xorps  xmm0,xmm0
    0x241b745: movups XMMWORD PTR [rdx],xmm0
    0x241b748: ret
    */
    xp2::unimplemented(0x241b730);
}

// XP2 pending 0x241b750
CollectionParameters::~CollectionParameters() {
    /* XP2 assembly
    0x241b750: add    rdi,0x8
    0x241b754: jmp    1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    */
    xp2::unimplemented(0x241b750);
}

} // namespace xp2::GameEffects
