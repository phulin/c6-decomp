#include "xp2/GameEffects/Effects/AdjustCityYieldModifierFromFaith.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2349470
const char * AdjustCityYieldModifierFromFaith::GetTypeName() {
    /* XP2 assembly
    0x2349470: lea    rax,[rip+0xb4e31d]        # 2e97794 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2064>
    0x2349477: ret
    */
    xp2::unimplemented(0x2349470);
}

// XP2 pending 0x2349480
void AdjustCityYieldModifierFromFaith::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2349480: ret
    */
    xp2::unimplemented(0x2349480);
}

// XP2 pending 0x2431700
AdjustCityYieldModifierFromFaith::~AdjustCityYieldModifierFromFaith() {
    /* XP2 assembly
    0x2431700: push   rbx
    0x2431701: mov    rbx,rdi
    0x2431704: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431709: mov    rdi,rbx
    0x243170c: pop    rbx
    0x243170d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431700);
}

// XP2 pending 0x247e230
AdjustCityYieldModifierFromFaith::AdjustCityYieldModifierFromFaith() {
    /* XP2 assembly
    0x247e230: push   rbx
    0x247e231: mov    rbx,rdi
    0x247e234: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247e239: mov    rax,QWORD PTR [rip+0x169c8f0]        # 3b1ab30 <vtable for GameEffects::Effects::AdjustCityYieldModifierFromFaith+0xdea98>
    0x247e240: add    rax,0x10
    0x247e244: mov    QWORD PTR [rbx],rax
    0x247e247: pop    rbx
    0x247e248: ret
    */
    xp2::unimplemented(0x247e230);
}

} // namespace xp2::GameEffects::Effects
