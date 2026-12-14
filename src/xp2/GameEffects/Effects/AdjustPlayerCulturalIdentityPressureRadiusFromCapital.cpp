#include "xp2/GameEffects/Effects/AdjustPlayerCulturalIdentityPressureRadiusFromCapital.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a5ba0
const char * AdjustPlayerCulturalIdentityPressureRadiusFromCapital::GetTypeName() {
    /* XP2 assembly
    0x23a5ba0: lea    rax,[rip+0xaf8965]        # 2e9e50c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8ddc>
    0x23a5ba7: ret
    */
    xp2::unimplemented(0x23a5ba0);
}

// XP2 pending 0x23a5bb0
void AdjustPlayerCulturalIdentityPressureRadiusFromCapital::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a5bb0: ret
    */
    xp2::unimplemented(0x23a5bb0);
}

// XP2 pending 0x2435fb0
AdjustPlayerCulturalIdentityPressureRadiusFromCapital::~AdjustPlayerCulturalIdentityPressureRadiusFromCapital() {
    /* XP2 assembly
    0x2435fb0: push   rbx
    0x2435fb1: mov    rbx,rdi
    0x2435fb4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435fb9: mov    rdi,rbx
    0x2435fbc: pop    rbx
    0x2435fbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435fb0);
}

// XP2 pending 0x2586570
AdjustPlayerCulturalIdentityPressureRadiusFromCapital::AdjustPlayerCulturalIdentityPressureRadiusFromCapital() {
    /* XP2 assembly
    0x2586570: push   rbx
    0x2586571: mov    rbx,rdi
    0x2586574: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2586579: mov    rax,QWORD PTR [rip+0x1586588]        # 3b0cb08 <vtable for GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital+0xbaa50>
    0x2586580: add    rax,0x10
    0x2586584: mov    QWORD PTR [rbx],rax
    0x2586587: pop    rbx
    0x2586588: ret
    */
    xp2::unimplemented(0x2586570);
}

} // namespace xp2::GameEffects::Effects
