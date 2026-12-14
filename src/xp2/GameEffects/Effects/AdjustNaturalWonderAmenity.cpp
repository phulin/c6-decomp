#include "xp2/GameEffects/Effects/AdjustNaturalWonderAmenity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d21a0
const char * AdjustNaturalWonderAmenity::GetTypeName() {
    /* XP2 assembly
    0x23d21a0: lea    rax,[rip+0xad0bb1]        # 2ea2d58 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd628>
    0x23d21a7: ret
    */
    xp2::unimplemented(0x23d21a0);
}

// XP2 pending 0x23d21b0
void AdjustNaturalWonderAmenity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d21b0: ret
    */
    xp2::unimplemented(0x23d21b0);
}

// XP2 pending 0x2437ba0
AdjustNaturalWonderAmenity::~AdjustNaturalWonderAmenity() {
    /* XP2 assembly
    0x2437ba0: push   rbx
    0x2437ba1: mov    rbx,rdi
    0x2437ba4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437ba9: mov    rdi,rbx
    0x2437bac: pop    rbx
    0x2437bad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437ba0);
}

// XP2 pending 0x25f8eb0
AdjustNaturalWonderAmenity::AdjustNaturalWonderAmenity() {
    /* XP2 assembly
    0x25f8eb0: push   rbx
    0x25f8eb1: mov    rbx,rdi
    0x25f8eb4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25f8eb9: mov    rax,QWORD PTR [rip+0x1525d88]        # 3b1ec48 <vtable for GameEffects::Effects::AdjustNaturalWonderAmenity+0xc4700>
    0x25f8ec0: add    rax,0x10
    0x25f8ec4: mov    QWORD PTR [rbx],rax
    0x25f8ec7: pop    rbx
    0x25f8ec8: ret
    */
    xp2::unimplemented(0x25f8eb0);
}

} // namespace xp2::GameEffects::Effects
