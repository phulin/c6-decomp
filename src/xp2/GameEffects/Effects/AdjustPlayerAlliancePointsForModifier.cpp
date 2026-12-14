#include "xp2/GameEffects/Effects/AdjustPlayerAlliancePointsForModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a57e0
const char * AdjustPlayerAlliancePointsForModifier::GetTypeName() {
    /* XP2 assembly
    0x23a57e0: lea    rax,[rip+0xaf8c57]        # 2e9e43e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8d0e>
    0x23a57e7: ret
    */
    xp2::unimplemented(0x23a57e0);
}

// XP2 pending 0x23a57f0
void AdjustPlayerAlliancePointsForModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a57f0: ret
    */
    xp2::unimplemented(0x23a57f0);
}

// XP2 pending 0x2435f30
AdjustPlayerAlliancePointsForModifier::~AdjustPlayerAlliancePointsForModifier() {
    /* XP2 assembly
    0x2435f30: push   rbx
    0x2435f31: mov    rbx,rdi
    0x2435f34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435f39: mov    rdi,rbx
    0x2435f3c: pop    rbx
    0x2435f3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435f30);
}

// XP2 pending 0x2584ff0
AdjustPlayerAlliancePointsForModifier::AdjustPlayerAlliancePointsForModifier() {
    /* XP2 assembly
    0x2584ff0: push   rbx
    0x2584ff1: mov    rbx,rdi
    0x2584ff4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2584ff9: mov    rax,QWORD PTR [rip+0x158bf60]        # 3b10f60 <vtable for GameEffects::Effects::AdjustPlayerAlliancePointsForModifier+0xbf128>
    0x2585000: add    rax,0x10
    0x2585004: mov    QWORD PTR [rbx],rax
    0x2585007: pop    rbx
    0x2585008: ret
    */
    xp2::unimplemented(0x2584ff0);
}

} // namespace xp2::GameEffects::Effects
