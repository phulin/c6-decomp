#include "xp2/GameEffects/Effects/AdjustPlayerAlliancePointsForCommonEnemyModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a5700
const char * AdjustPlayerAlliancePointsForCommonEnemyModifier::GetTypeName() {
    /* XP2 assembly
    0x23a5700: lea    rax,[rip+0xaf8cff]        # 2e9e406 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8cd6>
    0x23a5707: ret
    */
    xp2::unimplemented(0x23a5700);
}

// XP2 pending 0x23a5710
void AdjustPlayerAlliancePointsForCommonEnemyModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a5710: ret
    */
    xp2::unimplemented(0x23a5710);
}

// XP2 pending 0x2435f10
AdjustPlayerAlliancePointsForCommonEnemyModifier::~AdjustPlayerAlliancePointsForCommonEnemyModifier() {
    /* XP2 assembly
    0x2435f10: push   rbx
    0x2435f11: mov    rbx,rdi
    0x2435f14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435f19: mov    rdi,rbx
    0x2435f1c: pop    rbx
    0x2435f1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435f10);
}

// XP2 pending 0x2584a90
AdjustPlayerAlliancePointsForCommonEnemyModifier::AdjustPlayerAlliancePointsForCommonEnemyModifier() {
    /* XP2 assembly
    0x2584a90: push   rbx
    0x2584a91: mov    rbx,rdi
    0x2584a94: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2584a99: mov    rax,QWORD PTR [rip+0x15828f0]        # 3b07390 <vtable for GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier+0xb55f8>
    0x2584aa0: add    rax,0x10
    0x2584aa4: mov    QWORD PTR [rbx],rax
    0x2584aa7: pop    rbx
    0x2584aa8: ret
    */
    xp2::unimplemented(0x2584a90);
}

} // namespace xp2::GameEffects::Effects
