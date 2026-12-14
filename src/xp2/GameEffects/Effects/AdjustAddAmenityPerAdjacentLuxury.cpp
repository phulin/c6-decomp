#include "xp2/GameEffects/Effects/AdjustAddAmenityPerAdjacentLuxury.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2344830
const char * AdjustAddAmenityPerAdjacentLuxury::GetTypeName() {
    /* XP2 assembly
    0x2344830: lea    rax,[rip+0xb52963]        # 2e9719a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1a6a>
    0x2344837: ret
    */
    xp2::unimplemented(0x2344830);
}

// XP2 pending 0x2344840
void AdjustAddAmenityPerAdjacentLuxury::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2344840: ret
    */
    xp2::unimplemented(0x2344840);
}

// XP2 pending 0x2430f90
AdjustAddAmenityPerAdjacentLuxury::~AdjustAddAmenityPerAdjacentLuxury() {
    /* XP2 assembly
    0x2430f90: push   rbx
    0x2430f91: mov    rbx,rdi
    0x2430f94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430f99: mov    rdi,rbx
    0x2430f9c: pop    rbx
    0x2430f9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430f90);
}

// XP2 pending 0x246c5b0
AdjustAddAmenityPerAdjacentLuxury::AdjustAddAmenityPerAdjacentLuxury() {
    /* XP2 assembly
    0x246c5b0: push   rbx
    0x246c5b1: mov    rbx,rdi
    0x246c5b4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x246c5b9: mov    rax,QWORD PTR [rip+0x16a4118]        # 3b106d8 <vtable for GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury+0xd66e0>
    0x246c5c0: add    rax,0x10
    0x246c5c4: mov    QWORD PTR [rbx],rax
    0x246c5c7: pop    rbx
    0x246c5c8: ret
    */
    xp2::unimplemented(0x246c5b0);
}

} // namespace xp2::GameEffects::Effects
