#include "xp2/GameEffects/Effects/AdjustIdentityPerTurnFromNearbyGreatWorks.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d16f0
const char * AdjustIdentityPerTurnFromNearbyGreatWorks::GetTypeName() {
    /* XP2 assembly
    0x23d16f0: lea    rax,[rip+0xad1517]        # 2ea2c0e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd4de>
    0x23d16f7: ret
    */
    xp2::unimplemented(0x23d16f0);
}

// XP2 pending 0x23d1700
void AdjustIdentityPerTurnFromNearbyGreatWorks::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d1700: ret
    */
    xp2::unimplemented(0x23d1700);
}

// XP2 pending 0x2437ac0
AdjustIdentityPerTurnFromNearbyGreatWorks::~AdjustIdentityPerTurnFromNearbyGreatWorks() {
    /* XP2 assembly
    0x2437ac0: push   rbx
    0x2437ac1: mov    rbx,rdi
    0x2437ac4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437ac9: mov    rdi,rbx
    0x2437acc: pop    rbx
    0x2437acd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437ac0);
}

// XP2 pending 0x25f68c0
AdjustIdentityPerTurnFromNearbyGreatWorks::AdjustIdentityPerTurnFromNearbyGreatWorks() {
    /* XP2 assembly
    0x25f68c0: push   rbx
    0x25f68c1: mov    rbx,rdi
    0x25f68c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f68c9: mov    rax,QWORD PTR [rip+0x1519190]        # 3b0fa60 <vtable for GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks+0xb5978>
    0x25f68d0: add    rax,0x10
    0x25f68d4: mov    QWORD PTR [rbx],rax
    0x25f68d7: add    rbx,0xc
    0x25f68db: mov    rdi,rbx
    0x25f68de: pop    rbx
    0x25f68df: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x25f68c0);
}

} // namespace xp2::GameEffects::Effects
