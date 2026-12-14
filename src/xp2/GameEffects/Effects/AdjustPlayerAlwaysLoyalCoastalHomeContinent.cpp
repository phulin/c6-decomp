#include "xp2/GameEffects/Effects/AdjustPlayerAlwaysLoyalCoastalHomeContinent.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d26b0
const char * AdjustPlayerAlwaysLoyalCoastalHomeContinent::GetTypeName() {
    /* XP2 assembly
    0x23d26b0: lea    rax,[rip+0xad0747]        # 2ea2dfe <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd6ce>
    0x23d26b7: ret
    */
    xp2::unimplemented(0x23d26b0);
}

// XP2 pending 0x23d26c0
void AdjustPlayerAlwaysLoyalCoastalHomeContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d26c0: ret
    */
    xp2::unimplemented(0x23d26c0);
}

// XP2 pending 0x2437c40
AdjustPlayerAlwaysLoyalCoastalHomeContinent::~AdjustPlayerAlwaysLoyalCoastalHomeContinent() {
    /* XP2 assembly
    0x2437c40: push   rbx
    0x2437c41: mov    rbx,rdi
    0x2437c44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437c49: mov    rdi,rbx
    0x2437c4c: pop    rbx
    0x2437c4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437c40);
}

// XP2 pending 0x25fa970
AdjustPlayerAlwaysLoyalCoastalHomeContinent::AdjustPlayerAlwaysLoyalCoastalHomeContinent() {
    /* XP2 assembly
    0x25fa970: push   rbx
    0x25fa971: mov    rbx,rdi
    0x25fa974: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fa979: mov    rax,QWORD PTR [rip+0x150fbd0]        # 3b0a550 <vtable for GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent+0xafce8>
    0x25fa980: add    rax,0x10
    0x25fa984: mov    QWORD PTR [rbx],rax
    0x25fa987: pop    rbx
    0x25fa988: ret
    */
    xp2::unimplemented(0x25fa970);
}

} // namespace xp2::GameEffects::Effects
