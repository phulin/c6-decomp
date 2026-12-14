#include "xp2/GameEffects/Effects/AdjustPlayerEmergencyFavorModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d3410
const char * AdjustPlayerEmergencyFavorModifier::GetTypeName() {
    /* XP2 assembly
    0x23d3410: lea    rax,[rip+0xacfc9c]        # 2ea30b3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd983>
    0x23d3417: ret
    */
    xp2::unimplemented(0x23d3410);
}

// XP2 pending 0x23d3420
void AdjustPlayerEmergencyFavorModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d3420: ret
    */
    xp2::unimplemented(0x23d3420);
}

// XP2 pending 0x2437dc0
AdjustPlayerEmergencyFavorModifier::~AdjustPlayerEmergencyFavorModifier() {
    /* XP2 assembly
    0x2437dc0: push   rbx
    0x2437dc1: mov    rbx,rdi
    0x2437dc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437dc9: mov    rdi,rbx
    0x2437dcc: pop    rbx
    0x2437dcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437dc0);
}

// XP2 pending 0x25fe550
AdjustPlayerEmergencyFavorModifier::AdjustPlayerEmergencyFavorModifier() {
    /* XP2 assembly
    0x25fe550: push   rbx
    0x25fe551: mov    rbx,rdi
    0x25fe554: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fe559: mov    rax,QWORD PTR [rip+0x151dc60]        # 3b1c1c0 <vtable for GameEffects::Effects::AdjustPlayerEmergencyFavorModifier+0xc1258>
    0x25fe560: add    rax,0x10
    0x25fe564: mov    QWORD PTR [rbx],rax
    0x25fe567: pop    rbx
    0x25fe568: ret
    */
    xp2::unimplemented(0x25fe550);
}

} // namespace xp2::GameEffects::Effects
