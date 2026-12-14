#include "xp2/GameEffects/Effects/AdjustFreeTechBoostFirstTradingPostEachCiv.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234c7d0
const char * AdjustFreeTechBoostFirstTradingPostEachCiv::GetTypeName() {
    /* XP2 assembly
    0x234c7d0: lea    rax,[rip+0xb4b489]        # 2e97c60 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2530>
    0x234c7d7: ret
    */
    xp2::unimplemented(0x234c7d0);
}

// XP2 pending 0x234c7e0
void AdjustFreeTechBoostFirstTradingPostEachCiv::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234c7e0: ret
    */
    xp2::unimplemented(0x234c7e0);
}

// XP2 pending 0x2431d00
AdjustFreeTechBoostFirstTradingPostEachCiv::~AdjustFreeTechBoostFirstTradingPostEachCiv() {
    /* XP2 assembly
    0x2431d00: push   rbx
    0x2431d01: mov    rbx,rdi
    0x2431d04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431d09: mov    rdi,rbx
    0x2431d0c: pop    rbx
    0x2431d0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431d00);
}

// XP2 pending 0x248ba80
AdjustFreeTechBoostFirstTradingPostEachCiv::AdjustFreeTechBoostFirstTradingPostEachCiv() {
    /* XP2 assembly
    0x248ba80: push   rbx
    0x248ba81: mov    rbx,rdi
    0x248ba84: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248ba89: mov    rax,QWORD PTR [rip+0x1686a60]        # 3b124f0 <vtable for GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv+0xd4b68>
    0x248ba90: add    rax,0x10
    0x248ba94: mov    QWORD PTR [rbx],rax
    0x248ba97: pop    rbx
    0x248ba98: ret
    */
    xp2::unimplemented(0x248ba80);
}

} // namespace xp2::GameEffects::Effects
