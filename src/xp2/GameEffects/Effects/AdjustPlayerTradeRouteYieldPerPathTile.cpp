#include "xp2/GameEffects/Effects/AdjustPlayerTradeRouteYieldPerPathTile.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2351910
const char * AdjustPlayerTradeRouteYieldPerPathTile::GetTypeName() {
    /* XP2 assembly
    0x2351910: lea    rax,[rip+0xb46ba9]        # 2e984c0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2d90>
    0x2351917: ret
    */
    xp2::unimplemented(0x2351910);
}

// XP2 pending 0x2351920
void AdjustPlayerTradeRouteYieldPerPathTile::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2351920: ret
    */
    xp2::unimplemented(0x2351920);
}

// XP2 pending 0x2432550
AdjustPlayerTradeRouteYieldPerPathTile::~AdjustPlayerTradeRouteYieldPerPathTile() {
    /* XP2 assembly
    0x2432550: push   rbx
    0x2432551: mov    rbx,rdi
    0x2432554: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432559: mov    rdi,rbx
    0x243255c: pop    rbx
    0x243255d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432550);
}

// XP2 pending 0x24a11f0
AdjustPlayerTradeRouteYieldPerPathTile::AdjustPlayerTradeRouteYieldPerPathTile() {
    /* XP2 assembly
    0x24a11f0: push   rbx
    0x24a11f1: mov    rbx,rdi
    0x24a11f4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a11f9: mov    rax,QWORD PTR [rip+0x1670ed8]        # 3b120d8 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile+0xd1ff0>
    0x24a1200: add    rax,0x10
    0x24a1204: mov    QWORD PTR [rbx],rax
    0x24a1207: add    rbx,0x8
    0x24a120b: mov    rdi,rbx
    0x24a120e: pop    rbx
    0x24a120f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x24a11f0);
}

} // namespace xp2::GameEffects::Effects
