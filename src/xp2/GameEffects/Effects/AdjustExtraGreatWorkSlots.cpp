#include "xp2/GameEffects/Effects/AdjustExtraGreatWorkSlots.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234b6c0
const char * AdjustExtraGreatWorkSlots::GetTypeName() {
    /* XP2 assembly
    0x234b6c0: lea    rax,[rip+0xb4c437]        # 2e97afe <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x23ce>
    0x234b6c7: ret
    */
    xp2::unimplemented(0x234b6c0);
}

// XP2 pending 0x234b6d0
void AdjustExtraGreatWorkSlots::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234b6d0: ret
    */
    xp2::unimplemented(0x234b6d0);
}

// XP2 pending 0x2431b00
AdjustExtraGreatWorkSlots::~AdjustExtraGreatWorkSlots() {
    /* XP2 assembly
    0x2431b00: push   rbx
    0x2431b01: mov    rbx,rdi
    0x2431b04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431b09: mov    rdi,rbx
    0x2431b0c: pop    rbx
    0x2431b0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431b00);
}

// XP2 pending 0x2487f30
AdjustExtraGreatWorkSlots::AdjustExtraGreatWorkSlots() {
    /* XP2 assembly
    0x2487f30: push   rbx
    0x2487f31: mov    rbx,rdi
    0x2487f34: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2487f39: mov    rax,QWORD PTR [rip+0x1684fc8]        # 3b0cf08 <vtable for GameEffects::Effects::AdjustExtraGreatWorkSlots+0xcfc40>
    0x2487f40: add    rax,0x10
    0x2487f44: mov    QWORD PTR [rbx],rax
    0x2487f47: pop    rbx
    0x2487f48: ret
    */
    xp2::unimplemented(0x2487f30);
}

} // namespace xp2::GameEffects::Effects
