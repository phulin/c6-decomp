#include "xp2/GameEffects/Effects/AdjustCityIdentityPressure.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a3250
const char * AdjustCityIdentityPressure::GetTypeName() {
    /* XP2 assembly
    0x23a3250: lea    rax,[rip+0xafac9d]        # 2e9def4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x87c4>
    0x23a3257: ret
    */
    xp2::unimplemented(0x23a3250);
}

// XP2 pending 0x23a3260
void AdjustCityIdentityPressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a3260: ret
    */
    xp2::unimplemented(0x23a3260);
}

// XP2 pending 0x2435b30
AdjustCityIdentityPressure::~AdjustCityIdentityPressure() {
    /* XP2 assembly
    0x2435b30: push   rbx
    0x2435b31: mov    rbx,rdi
    0x2435b34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435b39: mov    rdi,rbx
    0x2435b3c: pop    rbx
    0x2435b3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435b30);
}

// XP2 pending 0x257b2b0
AdjustCityIdentityPressure::AdjustCityIdentityPressure() {
    /* XP2 assembly
    0x257b2b0: push   rbx
    0x257b2b1: mov    rbx,rdi
    0x257b2b4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257b2b9: mov    rax,QWORD PTR [rip+0x15971b0]        # 3b12470 <vtable for GameEffects::Effects::AdjustCityIdentityPressure+0xc1858>
    0x257b2c0: add    rax,0x10
    0x257b2c4: mov    QWORD PTR [rbx],rax
    0x257b2c7: pop    rbx
    0x257b2c8: ret
    */
    xp2::unimplemented(0x257b2b0);
}

} // namespace xp2::GameEffects::Effects
