#include "xp2/GameEffects/EffectParameters.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x241b760
EffectParameters::EffectParameters(GameEffects::Instance & gameEffects, GameEffects::ModifierDefinitionReference definition, GameEffects::ModifierObjectReference owner) {
    /* XP2 assembly
    0x241b760: mov    QWORD PTR [rdi],rsi
    0x241b763: mov    rax,QWORD PTR [rdx]
    0x241b766: mov    QWORD PTR [rdi+0x8],rax
    0x241b76a: mov    rax,QWORD PTR [rdx+0x8]
    0x241b76e: mov    QWORD PTR [rdi+0x10],rax
    0x241b772: xorps  xmm0,xmm0
    0x241b775: movups XMMWORD PTR [rdx],xmm0
    0x241b778: mov    rax,QWORD PTR [rcx]
    0x241b77b: mov    QWORD PTR [rdi+0x18],rax
    0x241b77f: mov    rax,QWORD PTR [rcx+0x8]
    0x241b783: mov    QWORD PTR [rdi+0x20],rax
    0x241b787: movups XMMWORD PTR [rcx],xmm0
    0x241b78a: ret
    */
    xp2::unimplemented(0x241b760);
}

// XP2 pending 0x241b800
EffectParameters::~EffectParameters() {
    /* XP2 assembly
    0x241b800: push   rbx
    0x241b801: mov    rbx,rdi
    0x241b804: lea    rdi,[rbx+0x18]
    0x241b808: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x241b80d: add    rbx,0x8
    0x241b811: mov    rdi,rbx
    0x241b814: pop    rbx
    0x241b815: jmp    1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    */
    xp2::unimplemented(0x241b800);
}

} // namespace xp2::GameEffects
