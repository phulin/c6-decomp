#include "xp2/GameEffects/Effects/AdjustFreeCivicBoostFirstTradingPostEachCiv.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234c5f0
const char * AdjustFreeCivicBoostFirstTradingPostEachCiv::GetTypeName() {
    /* XP2 assembly
    0x234c5f0: lea    rax,[rip+0xb4b604]        # 2e97bfb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x24cb>
    0x234c5f7: ret
    */
    xp2::unimplemented(0x234c5f0);
}

// XP2 pending 0x234c600
void AdjustFreeCivicBoostFirstTradingPostEachCiv::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234c600: ret
    */
    xp2::unimplemented(0x234c600);
}

// XP2 pending 0x2431cc0
AdjustFreeCivicBoostFirstTradingPostEachCiv::~AdjustFreeCivicBoostFirstTradingPostEachCiv() {
    /* XP2 assembly
    0x2431cc0: push   rbx
    0x2431cc1: mov    rbx,rdi
    0x2431cc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431cc9: mov    rdi,rbx
    0x2431ccc: pop    rbx
    0x2431ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431cc0);
}

// XP2 pending 0x248afc0
AdjustFreeCivicBoostFirstTradingPostEachCiv::AdjustFreeCivicBoostFirstTradingPostEachCiv() {
    /* XP2 assembly
    0x248afc0: push   rbx
    0x248afc1: mov    rbx,rdi
    0x248afc4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x248afc9: mov    rax,QWORD PTR [rip+0x167d6f8]        # 3b086c8 <vtable for GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv+0xcae80>
    0x248afd0: add    rax,0x10
    0x248afd4: mov    QWORD PTR [rbx],rax
    0x248afd7: pop    rbx
    0x248afd8: ret
    */
    xp2::unimplemented(0x248afc0);
}

} // namespace xp2::GameEffects::Effects
