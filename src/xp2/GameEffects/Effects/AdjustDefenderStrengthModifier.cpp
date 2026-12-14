#include "xp2/GameEffects/Effects/AdjustDefenderStrengthModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a4350
void AdjustDefenderStrengthModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a4350: ret
    */
    xp2::unimplemented(0x23a4350);
}

// XP2 pending 0x2435d10
// XP2 pending 0x2435d40
AdjustDefenderStrengthModifier::~AdjustDefenderStrengthModifier() {
    /* XP2 assembly
    0x2435d10: push   rbx
    0x2435d11: mov    rbx,rdi
    0x2435d14: mov    rax,QWORD PTR [rip+0x16ea555]        # 3b20270 <vtable for GameEffects::Effects::AdjustDefenderStrengthModifier+0xced08>
    0x2435d1b: add    rax,0x10
    0x2435d1f: mov    QWORD PTR [rbx],rax
    0x2435d22: lea    rdi,[rbx+0x10]
    0x2435d26: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2435d2b: mov    rdi,rbx
    0x2435d2e: pop    rbx
    0x2435d2f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2435d40: push   rbx
    0x2435d41: mov    rbx,rdi
    0x2435d44: call   1f28f00 <GameEffects::Effects::AdjustDefenderStrengthModifier::~AdjustDefenderStrengthModifier()@plt>
    0x2435d49: mov    rdi,rbx
    0x2435d4c: pop    rbx
    0x2435d4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435d10);
}

// XP2 pending 0x25803a0
AdjustDefenderStrengthModifier::AdjustDefenderStrengthModifier() {
    /* XP2 assembly
    0x25803a0: push   rbx
    0x25803a1: mov    rbx,rdi
    0x25803a4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x25803a9: mov    rax,QWORD PTR [rip+0x159fec0]        # 3b20270 <vtable for GameEffects::Effects::AdjustDefenderStrengthModifier+0xced08>
    0x25803b0: add    rax,0x10
    0x25803b4: mov    QWORD PTR [rbx],rax
    0x25803b7: xorps  xmm0,xmm0
    0x25803ba: movups XMMWORD PTR [rbx+0x10],xmm0
    0x25803be: mov    QWORD PTR [rbx+0x20],0x0
    0x25803c6: pop    rbx
    0x25803c7: ret
    */
    xp2::unimplemented(0x25803a0);
}

} // namespace xp2::GameEffects::Effects
