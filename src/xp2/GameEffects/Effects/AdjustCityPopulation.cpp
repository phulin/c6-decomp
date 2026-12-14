#include "xp2/GameEffects/Effects/AdjustCityPopulation.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2347330
const char * AdjustCityPopulation::GetTypeName() {
    /* XP2 assembly
    0x2347330: lea    rax,[rip+0xacac89]        # 2e11fc0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x510>
    0x2347337: ret
    */
    xp2::unimplemented(0x2347330);
}

// XP2 pending 0x2347340
void AdjustCityPopulation::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2347340: ret
    */
    xp2::unimplemented(0x2347340);
}

// XP2 pending 0x24313a0
AdjustCityPopulation::~AdjustCityPopulation() {
    /* XP2 assembly
    0x24313a0: push   rbx
    0x24313a1: mov    rbx,rdi
    0x24313a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24313a9: mov    rdi,rbx
    0x24313ac: pop    rbx
    0x24313ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24313a0);
}

// XP2 pending 0x2475d80
AdjustCityPopulation::AdjustCityPopulation() {
    /* XP2 assembly
    0x2475d80: push   rbx
    0x2475d81: mov    rbx,rdi
    0x2475d84: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2475d89: mov    rax,QWORD PTR [rip+0x169f318]        # 3b150a8 <vtable for GameEffects::Effects::AdjustCityPopulation+0xd9f10>
    0x2475d90: add    rax,0x10
    0x2475d94: mov    QWORD PTR [rbx],rax
    0x2475d97: pop    rbx
    0x2475d98: ret
    */
    xp2::unimplemented(0x2475d80);
}

} // namespace xp2::GameEffects::Effects
