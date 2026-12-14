#include "xp2/GameEffects/Effects/AdjustTraitAmenity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a8f30
const char * AdjustTraitAmenity::GetTypeName() {
    /* XP2 assembly
    0x23a8f30: lea    rax,[rip+0xaf5ea6]        # 2e9eddd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x96ad>
    0x23a8f37: ret
    */
    xp2::unimplemented(0x23a8f30);
}

// XP2 pending 0x23a8f40
void AdjustTraitAmenity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a8f40: ret
    */
    xp2::unimplemented(0x23a8f40);
}

// XP2 pending 0x2436490
AdjustTraitAmenity::~AdjustTraitAmenity() {
    /* XP2 assembly
    0x2436490: push   rbx
    0x2436491: mov    rbx,rdi
    0x2436494: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436499: mov    rdi,rbx
    0x243649c: pop    rbx
    0x243649d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436490);
}

// XP2 pending 0x2593840
AdjustTraitAmenity::AdjustTraitAmenity() {
    /* XP2 assembly
    0x2593840: push   rbx
    0x2593841: mov    rbx,rdi
    0x2593844: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2593849: mov    rax,QWORD PTR [rip+0x1578d18]        # 3b0c568 <vtable for GameEffects::Effects::AdjustTraitAmenity+0xb8c30>
    0x2593850: add    rax,0x10
    0x2593854: mov    QWORD PTR [rbx],rax
    0x2593857: pop    rbx
    0x2593858: ret
    */
    xp2::unimplemented(0x2593840);
}

} // namespace xp2::GameEffects::Effects
