#include "xp2/GameEffects/Effects/GrantProductionInCity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236c620
const char * GrantProductionInCity::GetTypeName() {
    /* XP2 assembly
    0x236c620: lea    rax,[rip+0xb2eb21]        # 2e9b148 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a18>
    0x236c627: ret
    */
    xp2::unimplemented(0x236c620);
}

// XP2 pending 0x236c630
void GrantProductionInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236c630: ret
    */
    xp2::unimplemented(0x236c630);
}

// XP2 pending 0x2434770
GrantProductionInCity::~GrantProductionInCity() {
    /* XP2 assembly
    0x2434770: push   rbx
    0x2434771: mov    rbx,rdi
    0x2434774: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434779: mov    rdi,rbx
    0x243477c: pop    rbx
    0x243477d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434770);
}

// XP2 pending 0x24ec770
GrantProductionInCity::GrantProductionInCity() {
    /* XP2 assembly
    0x24ec770: push   rbx
    0x24ec771: mov    rbx,rdi
    0x24ec774: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24ec779: mov    rax,QWORD PTR [rip+0x1621598]        # 3b0dd18 <vtable for GameEffects::Effects::GrantProductionInCity+0xc4e70>
    0x24ec780: add    rax,0x10
    0x24ec784: mov    QWORD PTR [rbx],rax
    0x24ec787: pop    rbx
    0x24ec788: ret
    */
    xp2::unimplemented(0x24ec770);
}

} // namespace xp2::GameEffects::Effects
