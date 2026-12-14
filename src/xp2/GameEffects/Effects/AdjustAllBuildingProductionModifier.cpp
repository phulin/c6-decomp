#include "xp2/GameEffects/Effects/AdjustAllBuildingProductionModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a1690
const char * AdjustAllBuildingProductionModifier::GetTypeName() {
    /* XP2 assembly
    0x23a1690: lea    rax,[rip+0xafc625]        # 2e9dcbc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x858c>
    0x23a1697: ret
    */
    xp2::unimplemented(0x23a1690);
}

// XP2 pending 0x23a16a0
void AdjustAllBuildingProductionModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a16a0: ret
    */
    xp2::unimplemented(0x23a16a0);
}

// XP2 pending 0x2435810
AdjustAllBuildingProductionModifier::~AdjustAllBuildingProductionModifier() {
    /* XP2 assembly
    0x2435810: push   rbx
    0x2435811: mov    rbx,rdi
    0x2435814: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435819: mov    rdi,rbx
    0x243581c: pop    rbx
    0x243581d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435810);
}

// XP2 pending 0x2573c10
AdjustAllBuildingProductionModifier::AdjustAllBuildingProductionModifier() {
    /* XP2 assembly
    0x2573c10: push   rbx
    0x2573c11: mov    rbx,rdi
    0x2573c14: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2573c19: mov    rax,QWORD PTR [rip+0x15a18a0]        # 3b154c0 <vtable for GameEffects::Effects::AdjustAllBuildingProductionModifier+0xc5648>
    0x2573c20: add    rax,0x10
    0x2573c24: mov    QWORD PTR [rbx],rax
    0x2573c27: pop    rbx
    0x2573c28: ret
    */
    xp2::unimplemented(0x2573c10);
}

} // namespace xp2::GameEffects::Effects
