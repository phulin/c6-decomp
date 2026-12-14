#include "xp2/GameEffects/Effects/AdjustPlayerHealingFromDispersal.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d3c60
const char * AdjustPlayerHealingFromDispersal::GetTypeName() {
    /* XP2 assembly
    0x23d3c60: lea    rax,[rip+0xa3edd2]        # 2e12a39 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xf89>
    0x23d3c67: ret
    */
    xp2::unimplemented(0x23d3c60);
}

// XP2 pending 0x23d3c70
void AdjustPlayerHealingFromDispersal::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d3c70: ret
    */
    xp2::unimplemented(0x23d3c70);
}

// XP2 pending 0x2437e80
AdjustPlayerHealingFromDispersal::~AdjustPlayerHealingFromDispersal() {
    /* XP2 assembly
    0x2437e80: push   rbx
    0x2437e81: mov    rbx,rdi
    0x2437e84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437e89: mov    rdi,rbx
    0x2437e8c: pop    rbx
    0x2437e8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437e80);
}

// XP2 pending 0x2600590
AdjustPlayerHealingFromDispersal::AdjustPlayerHealingFromDispersal() {
    /* XP2 assembly
    0x2600590: push   rbx
    0x2600591: mov    rbx,rdi
    0x2600594: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2600599: mov    rax,QWORD PTR [rip+0x1515468]        # 3b15a08 <vtable for GameEffects::Effects::AdjustPlayerHealingFromDispersal+0xba6e0>
    0x26005a0: add    rax,0x10
    0x26005a4: mov    QWORD PTR [rbx],rax
    0x26005a7: pop    rbx
    0x26005a8: ret
    */
    xp2::unimplemented(0x2600590);
}

} // namespace xp2::GameEffects::Effects
