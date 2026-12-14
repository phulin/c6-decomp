#include "xp2/GameEffects/Effects/GovernorAdjustCityTokensGrantedModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23adc80
const char * GovernorAdjustCityTokensGrantedModifier::GetTypeName() {
    /* XP2 assembly
    0x23adc80: lea    rax,[rip+0xa65c11]        # 2e13898 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1de8>
    0x23adc87: ret
    */
    xp2::unimplemented(0x23adc80);
}

// XP2 pending 0x23adc90
void GovernorAdjustCityTokensGrantedModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23adc90: ret
    */
    xp2::unimplemented(0x23adc90);
}

// XP2 pending 0x2436cc0
GovernorAdjustCityTokensGrantedModifier::~GovernorAdjustCityTokensGrantedModifier() {
    /* XP2 assembly
    0x2436cc0: push   rbx
    0x2436cc1: mov    rbx,rdi
    0x2436cc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436cc9: mov    rdi,rbx
    0x2436ccc: pop    rbx
    0x2436ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436cc0);
}

// XP2 pending 0x259fef0
GovernorAdjustCityTokensGrantedModifier::GovernorAdjustCityTokensGrantedModifier() {
    /* XP2 assembly
    0x259fef0: push   rbx
    0x259fef1: mov    rbx,rdi
    0x259fef4: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x259fef9: mov    rax,QWORD PTR [rip+0x1577618]        # 3b17518 <vtable for GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier+0xc2420>
    0x259ff00: add    rax,0x10
    0x259ff04: mov    QWORD PTR [rbx],rax
    0x259ff07: pop    rbx
    0x259ff08: ret
    */
    xp2::unimplemented(0x259fef0);
}

} // namespace xp2::GameEffects::Effects
