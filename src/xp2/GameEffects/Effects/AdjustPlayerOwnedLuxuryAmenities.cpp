#include "xp2/GameEffects/Effects/AdjustPlayerOwnedLuxuryAmenities.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234f8c0
const char * AdjustPlayerOwnedLuxuryAmenities::GetTypeName() {
    /* XP2 assembly
    0x234f8c0: lea    rax,[rip+0xb48972]        # 2e98239 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2b09>
    0x234f8c7: ret
    */
    xp2::unimplemented(0x234f8c0);
}

// XP2 pending 0x234f8d0
void AdjustPlayerOwnedLuxuryAmenities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234f8d0: ret
    */
    xp2::unimplemented(0x234f8d0);
}

// XP2 pending 0x2432290
AdjustPlayerOwnedLuxuryAmenities::~AdjustPlayerOwnedLuxuryAmenities() {
    /* XP2 assembly
    0x2432290: push   rbx
    0x2432291: mov    rbx,rdi
    0x2432294: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432299: mov    rdi,rbx
    0x243229c: pop    rbx
    0x243229d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432290);
}

// XP2 pending 0x249a320
AdjustPlayerOwnedLuxuryAmenities::AdjustPlayerOwnedLuxuryAmenities() {
    /* XP2 assembly
    0x249a320: push   rbx
    0x249a321: mov    rbx,rdi
    0x249a324: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249a329: mov    rax,QWORD PTR [rip+0x16724d0]        # 3b0c800 <vtable for GameEffects::Effects::AdjustPlayerOwnedLuxuryAmenities+0xcd388>
    0x249a330: add    rax,0x10
    0x249a334: mov    QWORD PTR [rbx],rax
    0x249a337: pop    rbx
    0x249a338: ret
    */
    xp2::unimplemented(0x249a320);
}

} // namespace xp2::GameEffects::Effects
