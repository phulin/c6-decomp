#include "xp2/GameEffects/Effects/GovernorAdjustIdentityPerTitle.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ade20
const char * GovernorAdjustIdentityPerTitle::GetTypeName() {
    /* XP2 assembly
    0x23ade20: lea    rax,[rip+0xaf1642]        # 2e9f469 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9d39>
    0x23ade27: ret
    */
    xp2::unimplemented(0x23ade20);
}

// XP2 pending 0x23ade30
void GovernorAdjustIdentityPerTitle::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ade30: ret
    */
    xp2::unimplemented(0x23ade30);
}

// XP2 pending 0x2436ce0
GovernorAdjustIdentityPerTitle::~GovernorAdjustIdentityPerTitle() {
    /* XP2 assembly
    0x2436ce0: push   rbx
    0x2436ce1: mov    rbx,rdi
    0x2436ce4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436ce9: mov    rdi,rbx
    0x2436cec: pop    rbx
    0x2436ced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436ce0);
}

// XP2 pending 0x25a0450
GovernorAdjustIdentityPerTitle::GovernorAdjustIdentityPerTitle() {
    /* XP2 assembly
    0x25a0450: push   rbx
    0x25a0451: mov    rbx,rdi
    0x25a0454: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25a0459: mov    rax,QWORD PTR [rip+0x157c228]        # 3b1c688 <vtable for GameEffects::Effects::GovernorAdjustIdentityPerTitle+0xc74f0>
    0x25a0460: add    rax,0x10
    0x25a0464: mov    QWORD PTR [rbx],rax
    0x25a0467: pop    rbx
    0x25a0468: ret
    */
    xp2::unimplemented(0x25a0450);
}

} // namespace xp2::GameEffects::Effects
