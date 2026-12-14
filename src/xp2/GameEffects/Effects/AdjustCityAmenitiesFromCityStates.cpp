#include "xp2/GameEffects/Effects/AdjustCityAmenitiesFromCityStates.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2346020
const char * AdjustCityAmenitiesFromCityStates::GetTypeName() {
    /* XP2 assembly
    0x2346020: lea    rax,[rip+0xb512c5]        # 2e972ec <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1bbc>
    0x2346027: ret
    */
    xp2::unimplemented(0x2346020);
}

// XP2 pending 0x2346030
void AdjustCityAmenitiesFromCityStates::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2346030: ret
    */
    xp2::unimplemented(0x2346030);
}

// XP2 pending 0x2431190
AdjustCityAmenitiesFromCityStates::~AdjustCityAmenitiesFromCityStates() {
    /* XP2 assembly
    0x2431190: push   rbx
    0x2431191: mov    rbx,rdi
    0x2431194: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431199: mov    rdi,rbx
    0x243119c: pop    rbx
    0x243119d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431190);
}

// XP2 pending 0x2470c80
AdjustCityAmenitiesFromCityStates::AdjustCityAmenitiesFromCityStates() {
    /* XP2 assembly
    0x2470c80: push   rbx
    0x2470c81: mov    rbx,rdi
    0x2470c84: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2470c89: mov    rax,QWORD PTR [rip+0x16977d0]        # 3b08460 <vtable for GameEffects::Effects::AdjustCityAmenitiesFromCityStates+0xcdc28>
    0x2470c90: add    rax,0x10
    0x2470c94: mov    QWORD PTR [rbx],rax
    0x2470c97: pop    rbx
    0x2470c98: ret
    */
    xp2::unimplemented(0x2470c80);
}

} // namespace xp2::GameEffects::Effects
