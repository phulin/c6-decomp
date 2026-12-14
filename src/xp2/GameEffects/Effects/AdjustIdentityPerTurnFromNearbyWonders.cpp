#include "xp2/GameEffects/Effects/AdjustIdentityPerTurnFromNearbyWonders.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d18f0
const char * AdjustIdentityPerTurnFromNearbyWonders::GetTypeName() {
    /* XP2 assembly
    0x23d18f0: lea    rax,[rip+0xad134f]        # 2ea2c46 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd516>
    0x23d18f7: ret
    */
    xp2::unimplemented(0x23d18f0);
}

// XP2 pending 0x23d1900
void AdjustIdentityPerTurnFromNearbyWonders::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d1900: ret
    */
    xp2::unimplemented(0x23d1900);
}

// XP2 pending 0x2437ae0
AdjustIdentityPerTurnFromNearbyWonders::~AdjustIdentityPerTurnFromNearbyWonders() {
    /* XP2 assembly
    0x2437ae0: push   rbx
    0x2437ae1: mov    rbx,rdi
    0x2437ae4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437ae9: mov    rdi,rbx
    0x2437aec: pop    rbx
    0x2437aed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437ae0);
}

// XP2 pending 0x25f6e60
AdjustIdentityPerTurnFromNearbyWonders::AdjustIdentityPerTurnFromNearbyWonders() {
    /* XP2 assembly
    0x25f6e60: push   rbx
    0x25f6e61: mov    rbx,rdi
    0x25f6e64: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f6e69: mov    rax,QWORD PTR [rip+0x1526fc0]        # 3b1de30 <vtable for GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders+0xc3ca8>
    0x25f6e70: add    rax,0x10
    0x25f6e74: mov    QWORD PTR [rbx],rax
    0x25f6e77: add    rbx,0xc
    0x25f6e7b: mov    rdi,rbx
    0x25f6e7e: pop    rbx
    0x25f6e7f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x25f6e60);
}

} // namespace xp2::GameEffects::Effects
