#include "xp2/GameEffects/Effects/AdjustPlayerAllianceFavorMultiplier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d25a0
const char * AdjustPlayerAllianceFavorMultiplier::GetTypeName() {
    /* XP2 assembly
    0x23d25a0: lea    rax,[rip+0xad0828]        # 2ea2dcf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd69f>
    0x23d25a7: ret
    */
    xp2::unimplemented(0x23d25a0);
}

// XP2 pending 0x23d25b0
void AdjustPlayerAllianceFavorMultiplier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d25b0: ret
    */
    xp2::unimplemented(0x23d25b0);
}

// XP2 pending 0x2437c20
AdjustPlayerAllianceFavorMultiplier::~AdjustPlayerAllianceFavorMultiplier() {
    /* XP2 assembly
    0x2437c20: push   rbx
    0x2437c21: mov    rbx,rdi
    0x2437c24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437c29: mov    rdi,rbx
    0x2437c2c: pop    rbx
    0x2437c2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437c20);
}

// XP2 pending 0x25fa430
AdjustPlayerAllianceFavorMultiplier::AdjustPlayerAllianceFavorMultiplier() {
    /* XP2 assembly
    0x25fa430: push   rbx
    0x25fa431: mov    rbx,rdi
    0x25fa434: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fa439: mov    rax,QWORD PTR [rip+0x150e860]        # 3b08ca0 <vtable for GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier+0xae4d8>
    0x25fa440: add    rax,0x10
    0x25fa444: mov    QWORD PTR [rbx],rax
    0x25fa447: pop    rbx
    0x25fa448: ret
    */
    xp2::unimplemented(0x25fa430);
}

} // namespace xp2::GameEffects::Effects
