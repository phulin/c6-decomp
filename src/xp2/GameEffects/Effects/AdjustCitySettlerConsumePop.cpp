#include "xp2/GameEffects/Effects/AdjustCitySettlerConsumePop.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a3a80
const char * AdjustCitySettlerConsumePop::GetTypeName() {
    /* XP2 assembly
    0x23a3a80: lea    rax,[rip+0xafa58d]        # 2e9e014 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x88e4>
    0x23a3a87: ret
    */
    xp2::unimplemented(0x23a3a80);
}

// XP2 pending 0x23a3a90
void AdjustCitySettlerConsumePop::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a3a90: ret
    */
    xp2::unimplemented(0x23a3a90);
}

// XP2 pending 0x2435c50
AdjustCitySettlerConsumePop::~AdjustCitySettlerConsumePop() {
    /* XP2 assembly
    0x2435c50: push   rbx
    0x2435c51: mov    rbx,rdi
    0x2435c54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435c59: mov    rdi,rbx
    0x2435c5c: pop    rbx
    0x2435c5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435c50);
}

// XP2 pending 0x257e310
AdjustCitySettlerConsumePop::AdjustCitySettlerConsumePop() {
    /* XP2 assembly
    0x257e310: push   rbx
    0x257e311: mov    rbx,rdi
    0x257e314: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257e319: mov    rax,QWORD PTR [rip+0x159f658]        # 3b1d978 <vtable for GameEffects::Effects::AdjustCitySettlerConsumePop+0xcc7c0>
    0x257e320: add    rax,0x10
    0x257e324: mov    QWORD PTR [rbx],rax
    0x257e327: pop    rbx
    0x257e328: ret
    */
    xp2::unimplemented(0x257e310);
}

} // namespace xp2::GameEffects::Effects
