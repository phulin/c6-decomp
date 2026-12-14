#include "xp2/GameEffects/Effects/AddExpendedGreatPersonTiles.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2343d70
const char * AddExpendedGreatPersonTiles::GetTypeName() {
    /* XP2 assembly
    0x2343d70: lea    rax,[rip+0xb53351]        # 2e970c8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1998>
    0x2343d77: ret
    */
    xp2::unimplemented(0x2343d70);
}

// XP2 pending 0x2343d80
void AddExpendedGreatPersonTiles::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2343d80: ret
    */
    xp2::unimplemented(0x2343d80);
}

// XP2 pending 0x2430e90
AddExpendedGreatPersonTiles::~AddExpendedGreatPersonTiles() {
    /* XP2 assembly
    0x2430e90: push   rbx
    0x2430e91: mov    rbx,rdi
    0x2430e94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430e99: mov    rdi,rbx
    0x2430e9c: pop    rbx
    0x2430e9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430e90);
}

// XP2 pending 0x2469ab0
AddExpendedGreatPersonTiles::AddExpendedGreatPersonTiles() {
    /* XP2 assembly
    0x2469ab0: push   rbx
    0x2469ab1: mov    rbx,rdi
    0x2469ab4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2469ab9: mov    rax,QWORD PTR [rip+0x16a5fd0]        # 3b0fa90 <vtable for GameEffects::Effects::AddExpendedGreatPersonTiles+0xd5fb8>
    0x2469ac0: add    rax,0x10
    0x2469ac4: mov    QWORD PTR [rbx],rax
    0x2469ac7: pop    rbx
    0x2469ac8: ret
    */
    xp2::unimplemented(0x2469ab0);
}

} // namespace xp2::GameEffects::Effects
