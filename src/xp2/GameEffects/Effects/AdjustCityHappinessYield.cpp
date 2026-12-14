#include "xp2/GameEffects/Effects/AdjustCityHappinessYield.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2346e40
const char * AdjustCityHappinessYield::GetTypeName() {
    /* XP2 assembly
    0x2346e40: lea    rax,[rip+0xb505d8]        # 2e9741f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1cef>
    0x2346e47: ret
    */
    xp2::unimplemented(0x2346e40);
}

// XP2 pending 0x2346e50
void AdjustCityHappinessYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2346e50: ret
    */
    xp2::unimplemented(0x2346e50);
}

// XP2 pending 0x2431300
AdjustCityHappinessYield::~AdjustCityHappinessYield() {
    /* XP2 assembly
    0x2431300: push   rbx
    0x2431301: mov    rbx,rdi
    0x2431304: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431309: mov    rdi,rbx
    0x243130c: pop    rbx
    0x243130d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431300);
}

// XP2 pending 0x24742a0
AdjustCityHappinessYield::AdjustCityHappinessYield() {
    /* XP2 assembly
    0x24742a0: push   rbx
    0x24742a1: mov    rbx,rdi
    0x24742a4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24742a9: mov    rax,QWORD PTR [rip+0x1693f00]        # 3b081b0 <vtable for GameEffects::Effects::AdjustCityHappinessYield+0xcd338>
    0x24742b0: add    rax,0x10
    0x24742b4: mov    QWORD PTR [rbx],rax
    0x24742b7: pop    rbx
    0x24742b8: ret
    */
    xp2::unimplemented(0x24742a0);
}

} // namespace xp2::GameEffects::Effects
