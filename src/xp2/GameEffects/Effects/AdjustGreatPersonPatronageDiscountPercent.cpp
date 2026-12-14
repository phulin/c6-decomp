#include "xp2/GameEffects/Effects/AdjustGreatPersonPatronageDiscountPercent.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234d0a0
const char * AdjustGreatPersonPatronageDiscountPercent::GetTypeName() {
    /* XP2 assembly
    0x234d0a0: lea    rax,[rip+0xac5467]        # 2e1250e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xa5e>
    0x234d0a7: ret
    */
    xp2::unimplemented(0x234d0a0);
}

// XP2 pending 0x234d0b0
void AdjustGreatPersonPatronageDiscountPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234d0b0: ret
    */
    xp2::unimplemented(0x234d0b0);
}

// XP2 pending 0x2431e00
AdjustGreatPersonPatronageDiscountPercent::~AdjustGreatPersonPatronageDiscountPercent() {
    /* XP2 assembly
    0x2431e00: push   rbx
    0x2431e01: mov    rbx,rdi
    0x2431e04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431e09: mov    rdi,rbx
    0x2431e0c: pop    rbx
    0x2431e0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431e00);
}

// XP2 pending 0x248e5a0
AdjustGreatPersonPatronageDiscountPercent::AdjustGreatPersonPatronageDiscountPercent() {
    /* XP2 assembly
    0x248e5a0: push   rbx
    0x248e5a1: mov    rbx,rdi
    0x248e5a4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248e5a9: mov    rax,QWORD PTR [rip+0x16791f8]        # 3b077a8 <vtable for GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent+0xc9900>
    0x248e5b0: add    rax,0x10
    0x248e5b4: mov    QWORD PTR [rbx],rax
    0x248e5b7: pop    rbx
    0x248e5b8: ret
    */
    xp2::unimplemented(0x248e5a0);
}

} // namespace xp2::GameEffects::Effects
