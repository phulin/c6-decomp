#include "xp2/GameEffects/RequirementSetParameters.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x241e130
RequirementSetParameters::RequirementSetParameters(GameEffects::Instance & gameEffects, GameEffects::RequirementSetDefinitionReference definition, GameEffects::ModifierObjectReference context, GameEffects::ModifierObjectReference subject) {
    /* XP2 assembly
    0x241e130: mov    QWORD PTR [rdi],rsi
    0x241e133: mov    rax,QWORD PTR [rdx]
    0x241e136: mov    QWORD PTR [rdi+0x8],rax
    0x241e13a: mov    rax,QWORD PTR [rdx+0x8]
    0x241e13e: mov    QWORD PTR [rdi+0x10],rax
    0x241e142: xorps  xmm0,xmm0
    0x241e145: movups XMMWORD PTR [rdx],xmm0
    0x241e148: mov    rax,QWORD PTR [rcx]
    0x241e14b: mov    QWORD PTR [rdi+0x18],rax
    0x241e14f: mov    rax,QWORD PTR [rcx+0x8]
    0x241e153: mov    QWORD PTR [rdi+0x20],rax
    0x241e157: movups XMMWORD PTR [rcx],xmm0
    0x241e15a: mov    rax,QWORD PTR [r8]
    0x241e15d: mov    QWORD PTR [rdi+0x28],rax
    0x241e161: mov    rax,QWORD PTR [r8+0x8]
    0x241e165: mov    QWORD PTR [rdi+0x30],rax
    0x241e169: movups XMMWORD PTR [r8],xmm0
    0x241e16d: ret
    */
    xp2::unimplemented(0x241e130);
}

// XP2 pending 0x241e170
RequirementSetParameters::~RequirementSetParameters() {
    /* XP2 assembly
    0x241e170: push   rbx
    0x241e171: mov    rbx,rdi
    0x241e174: lea    rdi,[rbx+0x28]
    0x241e178: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x241e17d: lea    rdi,[rbx+0x18]
    0x241e181: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x241e186: add    rbx,0x8
    0x241e18a: mov    rdi,rbx
    0x241e18d: pop    rbx
    0x241e18e: jmp    1e1e6b0 <std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>::~shared_ptr()@plt>
    */
    xp2::unimplemented(0x241e170);
}

} // namespace xp2::GameEffects
