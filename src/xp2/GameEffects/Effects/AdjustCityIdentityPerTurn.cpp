#include "xp2/GameEffects/Effects/AdjustCityIdentityPerTurn.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a3120
const char * AdjustCityIdentityPerTurn::GetTypeName() {
    /* XP2 assembly
    0x23a3120: lea    rax,[rip+0xafada8]        # 2e9decf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x879f>
    0x23a3127: ret
    */
    xp2::unimplemented(0x23a3120);
}

// XP2 pending 0x23a3130
void AdjustCityIdentityPerTurn::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a3130: ret
    */
    xp2::unimplemented(0x23a3130);
}

// XP2 pending 0x2435b10
AdjustCityIdentityPerTurn::~AdjustCityIdentityPerTurn() {
    /* XP2 assembly
    0x2435b10: push   rbx
    0x2435b11: mov    rbx,rdi
    0x2435b14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435b19: mov    rdi,rbx
    0x2435b1c: pop    rbx
    0x2435b1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435b10);
}

// XP2 pending 0x257ad50
AdjustCityIdentityPerTurn::AdjustCityIdentityPerTurn() {
    /* XP2 assembly
    0x257ad50: push   rbx
    0x257ad51: mov    rbx,rdi
    0x257ad54: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257ad59: mov    rax,QWORD PTR [rip+0x159ff98]        # 3b1acf8 <vtable for GameEffects::Effects::AdjustCityIdentityPerTurn+0xca180>
    0x257ad60: add    rax,0x10
    0x257ad64: mov    QWORD PTR [rbx],rax
    0x257ad67: pop    rbx
    0x257ad68: ret
    */
    xp2::unimplemented(0x257ad50);
}

} // namespace xp2::GameEffects::Effects
