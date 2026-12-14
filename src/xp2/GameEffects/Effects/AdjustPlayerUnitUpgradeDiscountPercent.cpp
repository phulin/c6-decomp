#include "xp2/GameEffects/Effects/AdjustPlayerUnitUpgradeDiscountPercent.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2351e80
const char * AdjustPlayerUnitUpgradeDiscountPercent::GetTypeName() {
    /* XP2 assembly
    0x2351e80: lea    rax,[rip+0xac144b]        # 2e132d2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1822>
    0x2351e87: ret
    */
    xp2::unimplemented(0x2351e80);
}

// XP2 pending 0x2351e90
void AdjustPlayerUnitUpgradeDiscountPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2351e90: ret
    */
    xp2::unimplemented(0x2351e90);
}

// XP2 pending 0x24325d0
AdjustPlayerUnitUpgradeDiscountPercent::~AdjustPlayerUnitUpgradeDiscountPercent() {
    /* XP2 assembly
    0x24325d0: push   rbx
    0x24325d1: mov    rbx,rdi
    0x24325d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24325d9: mov    rdi,rbx
    0x24325dc: pop    rbx
    0x24325dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24325d0);
}

// XP2 pending 0x24a2780
AdjustPlayerUnitUpgradeDiscountPercent::AdjustPlayerUnitUpgradeDiscountPercent() {
    /* XP2 assembly
    0x24a2780: push   rbx
    0x24a2781: mov    rbx,rdi
    0x24a2784: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a2789: mov    rax,QWORD PTR [rip+0x1675bb8]        # 3b18348 <vtable for GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent+0xd7fe0>
    0x24a2790: add    rax,0x10
    0x24a2794: mov    QWORD PTR [rbx],rax
    0x24a2797: pop    rbx
    0x24a2798: ret
    */
    xp2::unimplemented(0x24a2780);
}

} // namespace xp2::GameEffects::Effects
