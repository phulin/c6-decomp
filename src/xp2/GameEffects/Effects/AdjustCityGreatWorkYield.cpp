#include "xp2/GameEffects/Effects/AdjustCityGreatWorkYield.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2346980
const char * AdjustCityGreatWorkYield::GetTypeName() {
    /* XP2 assembly
    0x2346980: lea    rax,[rip+0xb50a3d]        # 2e973c4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1c94>
    0x2346987: ret
    */
    xp2::unimplemented(0x2346980);
}

// XP2 pending 0x2346990
void AdjustCityGreatWorkYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2346990: ret
    */
    xp2::unimplemented(0x2346990);
}

// XP2 pending 0x24312a0
AdjustCityGreatWorkYield::~AdjustCityGreatWorkYield() {
    /* XP2 assembly
    0x24312a0: push   rbx
    0x24312a1: mov    rbx,rdi
    0x24312a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24312a9: mov    rdi,rbx
    0x24312ac: pop    rbx
    0x24312ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24312a0);
}

// XP2 pending 0x2473250
AdjustCityGreatWorkYield::AdjustCityGreatWorkYield() {
    /* XP2 assembly
    0x2473250: push   rbx
    0x2473251: mov    rbx,rdi
    0x2473254: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2473259: mov    rax,QWORD PTR [rip+0x16a48e8]        # 3b17b48 <vtable for GameEffects::Effects::AdjustCityGreatWorkYield+0xdceb0>
    0x2473260: add    rax,0x10
    0x2473264: mov    QWORD PTR [rbx],rax
    0x2473267: pop    rbx
    0x2473268: ret
    */
    xp2::unimplemented(0x2473250);
}

} // namespace xp2::GameEffects::Effects
