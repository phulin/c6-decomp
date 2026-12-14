#include "xp2/GameEffects/Effects/AdjustExtraStartingPopulationOffHomeContinent.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a5040
const char * AdjustExtraStartingPopulationOffHomeContinent::GetTypeName() {
    /* XP2 assembly
    0x23a5040: lea    rax,[rip+0xaf9144]        # 2e9e18b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8a5b>
    0x23a5047: ret
    */
    xp2::unimplemented(0x23a5040);
}

// XP2 pending 0x23a5050
void AdjustExtraStartingPopulationOffHomeContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a5050: ret
    */
    xp2::unimplemented(0x23a5050);
}

// XP2 pending 0x2435e70
AdjustExtraStartingPopulationOffHomeContinent::~AdjustExtraStartingPopulationOffHomeContinent() {
    /* XP2 assembly
    0x2435e70: push   rbx
    0x2435e71: mov    rbx,rdi
    0x2435e74: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435e79: mov    rdi,rbx
    0x2435e7c: pop    rbx
    0x2435e7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435e70);
}

// XP2 pending 0x2582f70
AdjustExtraStartingPopulationOffHomeContinent::AdjustExtraStartingPopulationOffHomeContinent() {
    /* XP2 assembly
    0x2582f70: push   rbx
    0x2582f71: mov    rbx,rdi
    0x2582f74: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2582f79: mov    rax,QWORD PTR [rip+0x15998e8]        # 3b1c868 <vtable for GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent+0xcae10>
    0x2582f80: add    rax,0x10
    0x2582f84: mov    QWORD PTR [rbx],rax
    0x2582f87: pop    rbx
    0x2582f88: ret
    */
    xp2::unimplemented(0x2582f70);
}

} // namespace xp2::GameEffects::Effects
