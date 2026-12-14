#include "xp2/GameEffects/Effects/AdjustPlayerLoyaltyMartialLawModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a79b0
const char * AdjustPlayerLoyaltyMartialLawModifier::GetTypeName() {
    /* XP2 assembly
    0x23a79b0: lea    rax,[rip+0xaf70a0]        # 2e9ea57 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9327>
    0x23a79b7: ret
    */
    xp2::unimplemented(0x23a79b0);
}

// XP2 pending 0x23a79c0
void AdjustPlayerLoyaltyMartialLawModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a79c0: ret
    */
    xp2::unimplemented(0x23a79c0);
}

// XP2 pending 0x24362f0
AdjustPlayerLoyaltyMartialLawModifier::~AdjustPlayerLoyaltyMartialLawModifier() {
    /* XP2 assembly
    0x24362f0: push   rbx
    0x24362f1: mov    rbx,rdi
    0x24362f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24362f9: mov    rdi,rbx
    0x24362fc: pop    rbx
    0x24362fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24362f0);
}

// XP2 pending 0x258f170
AdjustPlayerLoyaltyMartialLawModifier::AdjustPlayerLoyaltyMartialLawModifier() {
    /* XP2 assembly
    0x258f170: push   rbx
    0x258f171: mov    rbx,rdi
    0x258f174: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258f179: mov    rax,QWORD PTR [rip+0x158b090]        # 3b1a210 <vtable for GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier+0xc7118>
    0x258f180: add    rax,0x10
    0x258f184: mov    QWORD PTR [rbx],rax
    0x258f187: pop    rbx
    0x258f188: ret
    */
    xp2::unimplemented(0x258f170);
}

} // namespace xp2::GameEffects::Effects
