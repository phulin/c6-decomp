#include "xp2/GameEffects/Effects/GrantYieldPerGreatWorkInCity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236f2e0
const char * GrantYieldPerGreatWorkInCity::GetTypeName() {
    /* XP2 assembly
    0x236f2e0: lea    rax,[rip+0xb2c16d]        # 2e9b454 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5d24>
    0x236f2e7: ret
    */
    xp2::unimplemented(0x236f2e0);
}

// XP2 pending 0x236f2f0
void GrantYieldPerGreatWorkInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236f2f0: ret
    */
    xp2::unimplemented(0x236f2f0);
}

// XP2 pending 0x2434ab0
GrantYieldPerGreatWorkInCity::~GrantYieldPerGreatWorkInCity() {
    /* XP2 assembly
    0x2434ab0: push   rbx
    0x2434ab1: mov    rbx,rdi
    0x2434ab4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434ab9: mov    rdi,rbx
    0x2434abc: pop    rbx
    0x2434abd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434ab0);
}

// XP2 pending 0x24f3b20
GrantYieldPerGreatWorkInCity::GrantYieldPerGreatWorkInCity() {
    /* XP2 assembly
    0x24f3b20: push   rbx
    0x24f3b21: mov    rbx,rdi
    0x24f3b24: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24f3b29: mov    rax,QWORD PTR [rip+0x1628030]        # 3b1bb60 <vtable for GameEffects::Effects::GrantYieldPerGreatWorkInCity+0xd1fb8>
    0x24f3b30: add    rax,0x10
    0x24f3b34: mov    QWORD PTR [rbx],rax
    0x24f3b37: pop    rbx
    0x24f3b38: ret
    */
    xp2::unimplemented(0x24f3b20);
}

} // namespace xp2::GameEffects::Effects
