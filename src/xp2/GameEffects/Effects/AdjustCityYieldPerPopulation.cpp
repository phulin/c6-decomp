#include "xp2/GameEffects/Effects/AdjustCityYieldPerPopulation.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a4030
const char * AdjustCityYieldPerPopulation::GetTypeName() {
    /* XP2 assembly
    0x23a4030: lea    rax,[rip+0xa6e262]        # 2e12299 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x7e9>
    0x23a4037: ret
    */
    xp2::unimplemented(0x23a4030);
}

// XP2 pending 0x23a4040
void AdjustCityYieldPerPopulation::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a4040: ret
    */
    xp2::unimplemented(0x23a4040);
}

// XP2 pending 0x2435cd0
AdjustCityYieldPerPopulation::~AdjustCityYieldPerPopulation() {
    /* XP2 assembly
    0x2435cd0: push   rbx
    0x2435cd1: mov    rbx,rdi
    0x2435cd4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435cd9: mov    rdi,rbx
    0x2435cdc: pop    rbx
    0x2435cdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435cd0);
}

// XP2 pending 0x257f8d0
AdjustCityYieldPerPopulation::AdjustCityYieldPerPopulation() {
    /* XP2 assembly
    0x257f8d0: push   rbx
    0x257f8d1: mov    rbx,rdi
    0x257f8d4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257f8d9: mov    rax,QWORD PTR [rip+0x1587720]        # 3b07000 <vtable for GameEffects::Effects::AdjustCityYieldPerPopulation+0xb5bd8>
    0x257f8e0: add    rax,0x10
    0x257f8e4: mov    QWORD PTR [rbx],rax
    0x257f8e7: pop    rbx
    0x257f8e8: ret
    */
    xp2::unimplemented(0x257f8d0);
}

} // namespace xp2::GameEffects::Effects
