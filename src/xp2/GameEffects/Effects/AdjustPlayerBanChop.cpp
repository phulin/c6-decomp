#include "xp2/GameEffects/Effects/AdjustPlayerBanChop.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d2720
const char * AdjustPlayerBanChop::GetTypeName() {
    /* XP2 assembly
    0x23d2720: lea    rax,[rip+0xad0710]        # 2ea2e37 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd707>
    0x23d2727: ret
    */
    xp2::unimplemented(0x23d2720);
}

// XP2 pending 0x23d2730
void AdjustPlayerBanChop::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d2730: ret
    */
    xp2::unimplemented(0x23d2730);
}

// XP2 pending 0x2437c60
AdjustPlayerBanChop::~AdjustPlayerBanChop() {
    /* XP2 assembly
    0x2437c60: push   rbx
    0x2437c61: mov    rbx,rdi
    0x2437c64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437c69: mov    rdi,rbx
    0x2437c6c: pop    rbx
    0x2437c6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437c60);
}

// XP2 pending 0x25faed0
AdjustPlayerBanChop::AdjustPlayerBanChop() {
    /* XP2 assembly
    0x25faed0: push   rbx
    0x25faed1: mov    rbx,rdi
    0x25faed4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25faed9: mov    rax,QWORD PTR [rip+0x151d9d0]        # 3b188b0 <vtable for GameEffects::Effects::AdjustPlayerBanChop+0xbdfa8>
    0x25faee0: add    rax,0x10
    0x25faee4: mov    QWORD PTR [rbx],rax
    0x25faee7: pop    rbx
    0x25faee8: ret
    */
    xp2::unimplemented(0x25faed0);
}

} // namespace xp2::GameEffects::Effects
