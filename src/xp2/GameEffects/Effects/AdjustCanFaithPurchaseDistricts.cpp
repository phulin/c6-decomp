#include "xp2/GameEffects/Effects/AdjustCanFaithPurchaseDistricts.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ce440
const char * AdjustCanFaithPurchaseDistricts::GetTypeName() {
    /* XP2 assembly
    0x23ce440: lea    rax,[rip+0xad3dbc]        # 2ea2203 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcad3>
    0x23ce447: ret
    */
    xp2::unimplemented(0x23ce440);
}

// XP2 pending 0x23ce450
void AdjustCanFaithPurchaseDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ce450: ret
    */
    xp2::unimplemented(0x23ce450);
}

// XP2 pending 0x2437550
AdjustCanFaithPurchaseDistricts::~AdjustCanFaithPurchaseDistricts() {
    /* XP2 assembly
    0x2437550: push   rbx
    0x2437551: mov    rbx,rdi
    0x2437554: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437559: mov    rdi,rbx
    0x243755c: pop    rbx
    0x243755d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437550);
}

// XP2 pending 0x25e84a0
AdjustCanFaithPurchaseDistricts::AdjustCanFaithPurchaseDistricts() {
    /* XP2 assembly
    0x25e84a0: push   rbx
    0x25e84a1: mov    rbx,rdi
    0x25e84a4: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25e84a9: mov    rax,QWORD PTR [rip+0x15248e8]        # 3b0cd98 <vtable for GameEffects::Effects::AdjustCanFaithPurchaseDistricts+0xb46d0>
    0x25e84b0: add    rax,0x10
    0x25e84b4: mov    QWORD PTR [rbx],rax
    0x25e84b7: pop    rbx
    0x25e84b8: ret
    */
    xp2::unimplemented(0x25e84a0);
}

} // namespace xp2::GameEffects::Effects
