#include "xp2/GameEffects/Effects/AdjustAttackerStrengthModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a1c50
void AdjustAttackerStrengthModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a1c50: ret
    */
    xp2::unimplemented(0x23a1c50);
}

// XP2 pending 0x24358c0
// XP2 pending 0x24358f0
AdjustAttackerStrengthModifier::~AdjustAttackerStrengthModifier() {
    /* XP2 assembly
    0x24358c0: push   rbx
    0x24358c1: mov    rbx,rdi
    0x24358c4: mov    rax,QWORD PTR [rip+0x16ddc85]        # 3b13550 <vtable for GameEffects::Effects::AdjustAttackerStrengthModifier+0xc3468>
    0x24358cb: add    rax,0x10
    0x24358cf: mov    QWORD PTR [rbx],rax
    0x24358d2: lea    rdi,[rbx+0x10]
    0x24358d6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24358db: mov    rdi,rbx
    0x24358de: pop    rbx
    0x24358df: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x24358f0: push   rbx
    0x24358f1: mov    rbx,rdi
    0x24358f4: call   1f195c0 <GameEffects::Effects::AdjustAttackerStrengthModifier::~AdjustAttackerStrengthModifier()@plt>
    0x24358f9: mov    rdi,rbx
    0x24358fc: pop    rbx
    0x24358fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24358c0);
}

// XP2 pending 0x25751a0
AdjustAttackerStrengthModifier::AdjustAttackerStrengthModifier() {
    /* XP2 assembly
    0x25751a0: push   rbx
    0x25751a1: mov    rbx,rdi
    0x25751a4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x25751a9: mov    rax,QWORD PTR [rip+0x159e3a0]        # 3b13550 <vtable for GameEffects::Effects::AdjustAttackerStrengthModifier+0xc3468>
    0x25751b0: add    rax,0x10
    0x25751b4: mov    QWORD PTR [rbx],rax
    0x25751b7: xorps  xmm0,xmm0
    0x25751ba: movups XMMWORD PTR [rbx+0x10],xmm0
    0x25751be: mov    QWORD PTR [rbx+0x20],0x0
    0x25751c6: pop    rbx
    0x25751c7: ret
    */
    xp2::unimplemented(0x25751a0);
}

} // namespace xp2::GameEffects::Effects
