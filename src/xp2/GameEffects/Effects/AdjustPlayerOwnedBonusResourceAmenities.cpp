#include "xp2/GameEffects/Effects/AdjustPlayerOwnedBonusResourceAmenities.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234f7e0
const char * AdjustPlayerOwnedBonusResourceAmenities::GetTypeName() {
    /* XP2 assembly
    0x234f7e0: lea    rax,[rip+0xb48a1f]        # 2e98206 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2ad6>
    0x234f7e7: ret
    */
    xp2::unimplemented(0x234f7e0);
}

// XP2 pending 0x234f7f0
void AdjustPlayerOwnedBonusResourceAmenities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234f7f0: ret
    */
    xp2::unimplemented(0x234f7f0);
}

// XP2 pending 0x2432270
AdjustPlayerOwnedBonusResourceAmenities::~AdjustPlayerOwnedBonusResourceAmenities() {
    /* XP2 assembly
    0x2432270: push   rbx
    0x2432271: mov    rbx,rdi
    0x2432274: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432279: mov    rdi,rbx
    0x243227c: pop    rbx
    0x243227d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432270);
}

// XP2 pending 0x2499dc0
AdjustPlayerOwnedBonusResourceAmenities::AdjustPlayerOwnedBonusResourceAmenities() {
    /* XP2 assembly
    0x2499dc0: push   rbx
    0x2499dc1: mov    rbx,rdi
    0x2499dc4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2499dc9: mov    rax,QWORD PTR [rip+0x16788c8]        # 3b12698 <vtable for GameEffects::Effects::AdjustPlayerOwnedBonusResourceAmenities+0xd32c0>
    0x2499dd0: add    rax,0x10
    0x2499dd4: mov    QWORD PTR [rbx],rax
    0x2499dd7: pop    rbx
    0x2499dd8: ret
    */
    xp2::unimplemented(0x2499dc0);
}

} // namespace xp2::GameEffects::Effects
