#include "xp2/GameEffects/RequirementParameters.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x241e040
RequirementParameters::RequirementParameters(GameEffects::Instance & gameEffects, GameEffects::RequirementDefinitionReference definition, GameEffects::ModifierObjectReference context, GameEffects::ModifierObjectReference subject) {
    /* XP2 assembly
    0x241e040: mov    QWORD PTR [rdi],rsi
    0x241e043: mov    rax,QWORD PTR [rdx]
    0x241e046: mov    QWORD PTR [rdi+0x8],rax
    0x241e04a: mov    rax,QWORD PTR [rdx+0x8]
    0x241e04e: mov    QWORD PTR [rdi+0x10],rax
    0x241e052: xorps  xmm0,xmm0
    0x241e055: movups XMMWORD PTR [rdx],xmm0
    0x241e058: mov    rax,QWORD PTR [rcx]
    0x241e05b: mov    QWORD PTR [rdi+0x18],rax
    0x241e05f: mov    rax,QWORD PTR [rcx+0x8]
    0x241e063: mov    QWORD PTR [rdi+0x20],rax
    0x241e067: movups XMMWORD PTR [rcx],xmm0
    0x241e06a: mov    rax,QWORD PTR [r8]
    0x241e06d: mov    QWORD PTR [rdi+0x28],rax
    0x241e071: mov    rax,QWORD PTR [r8+0x8]
    0x241e075: mov    QWORD PTR [rdi+0x30],rax
    0x241e079: movups XMMWORD PTR [r8],xmm0
    0x241e07d: ret
    */
    xp2::unimplemented(0x241e040);
}

// XP2 pending 0x241e080
RequirementParameters::~RequirementParameters() {
    /* XP2 assembly
    0x241e080: push   rbx
    0x241e081: mov    rbx,rdi
    0x241e084: lea    rdi,[rbx+0x28]
    0x241e088: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x241e08d: lea    rdi,[rbx+0x18]
    0x241e091: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x241e096: add    rbx,0x8
    0x241e09a: mov    rdi,rbx
    0x241e09d: pop    rbx
    0x241e09e: jmp    1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    */
    xp2::unimplemented(0x241e080);
}

} // namespace xp2::GameEffects
