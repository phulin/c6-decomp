#include "xp2/GameEffects/Effects/AdjustModifiedFreePowerInCity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d1dc0
const char * AdjustModifiedFreePowerInCity::GetTypeName() {
    /* XP2 assembly
    0x23d1dc0: lea    rax,[rip+0xad0f32]        # 2ea2cf9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd5c9>
    0x23d1dc7: ret
    */
    xp2::unimplemented(0x23d1dc0);
}

// XP2 pending 0x23d1dd0
void AdjustModifiedFreePowerInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d1dd0: ret
    */
    xp2::unimplemented(0x23d1dd0);
}

// XP2 pending 0x2437b60
AdjustModifiedFreePowerInCity::~AdjustModifiedFreePowerInCity() {
    /* XP2 assembly
    0x2437b60: push   rbx
    0x2437b61: mov    rbx,rdi
    0x2437b64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437b69: mov    rdi,rbx
    0x2437b6c: pop    rbx
    0x2437b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437b60);
}

// XP2 pending 0x25f83f0
AdjustModifiedFreePowerInCity::AdjustModifiedFreePowerInCity() {
    /* XP2 assembly
    0x25f83f0: push   rbx
    0x25f83f1: mov    rbx,rdi
    0x25f83f4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25f83f9: mov    rax,QWORD PTR [rip+0x150e2f8]        # 3b066f8 <vtable for GameEffects::Effects::AdjustModifiedFreePowerInCity+0xac2f0>
    0x25f8400: add    rax,0x10
    0x25f8404: mov    QWORD PTR [rbx],rax
    0x25f8407: pop    rbx
    0x25f8408: ret
    */
    xp2::unimplemented(0x25f83f0);
}

} // namespace xp2::GameEffects::Effects
