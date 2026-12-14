#include "xp2/GameEffects/Effects/AdjustPlayerUnitProjectPercent.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a82e0
const char * AdjustPlayerUnitProjectPercent::GetTypeName() {
    /* XP2 assembly
    0x23a82e0: lea    rax,[rip+0xaf69f2]        # 2e9ecd9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x95a9>
    0x23a82e7: ret
    */
    xp2::unimplemented(0x23a82e0);
}

// XP2 pending 0x23a82f0
void AdjustPlayerUnitProjectPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a82f0: ret
    */
    xp2::unimplemented(0x23a82f0);
}

// XP2 pending 0x2436390
AdjustPlayerUnitProjectPercent::~AdjustPlayerUnitProjectPercent() {
    /* XP2 assembly
    0x2436390: push   rbx
    0x2436391: mov    rbx,rdi
    0x2436394: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436399: mov    rdi,rbx
    0x243639c: pop    rbx
    0x243639d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436390);
}

// XP2 pending 0x2590c50
AdjustPlayerUnitProjectPercent::AdjustPlayerUnitProjectPercent() {
    /* XP2 assembly
    0x2590c50: push   rbx
    0x2590c51: mov    rbx,rdi
    0x2590c54: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2590c59: mov    rax,QWORD PTR [rip+0x1589238]        # 3b19e98 <vtable for GameEffects::Effects::AdjustPlayerUnitProjectPercent+0xc6a80>
    0x2590c60: add    rax,0x10
    0x2590c64: mov    QWORD PTR [rbx],rax
    0x2590c67: pop    rbx
    0x2590c68: ret
    */
    xp2::unimplemented(0x2590c50);
}

} // namespace xp2::GameEffects::Effects
