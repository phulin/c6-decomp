#include "xp2/GameEffects/Effects/AdjustPlayerLeviedUnitUpgradeDiscountPercent.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d3d40
const char * AdjustPlayerLeviedUnitUpgradeDiscountPercent::GetTypeName() {
    /* XP2 assembly
    0x23d3d40: lea    rax,[rip+0xacf492]        # 2ea31d9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdaa9>
    0x23d3d47: ret
    */
    xp2::unimplemented(0x23d3d40);
}

// XP2 pending 0x23d3d50
void AdjustPlayerLeviedUnitUpgradeDiscountPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d3d50: ret
    */
    xp2::unimplemented(0x23d3d50);
}

// XP2 pending 0x2437ea0
AdjustPlayerLeviedUnitUpgradeDiscountPercent::~AdjustPlayerLeviedUnitUpgradeDiscountPercent() {
    /* XP2 assembly
    0x2437ea0: push   rbx
    0x2437ea1: mov    rbx,rdi
    0x2437ea4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437ea9: mov    rdi,rbx
    0x2437eac: pop    rbx
    0x2437ead: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437ea0);
}

// XP2 pending 0x2600af0
AdjustPlayerLeviedUnitUpgradeDiscountPercent::AdjustPlayerLeviedUnitUpgradeDiscountPercent() {
    /* XP2 assembly
    0x2600af0: push   rbx
    0x2600af1: mov    rbx,rdi
    0x2600af4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2600af9: mov    rax,QWORD PTR [rip+0x150ced8]        # 3b0d9d8 <vtable for GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent+0xb2610>
    0x2600b00: add    rax,0x10
    0x2600b04: mov    QWORD PTR [rbx],rax
    0x2600b07: pop    rbx
    0x2600b08: ret
    */
    xp2::unimplemented(0x2600af0);
}

} // namespace xp2::GameEffects::Effects
