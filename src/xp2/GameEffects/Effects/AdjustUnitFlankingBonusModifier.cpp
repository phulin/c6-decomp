#include "xp2/GameEffects/Effects/AdjustUnitFlankingBonusModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2357750
const char * AdjustUnitFlankingBonusModifier::GetTypeName() {
    /* XP2 assembly
    0x2357750: lea    rax,[rip+0xb41684]        # 2e98ddb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x36ab>
    0x2357757: ret
    */
    xp2::unimplemented(0x2357750);
}

// XP2 pending 0x2357760
void AdjustUnitFlankingBonusModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357760: ret
    */
    xp2::unimplemented(0x2357760);
}

// XP2 pending 0x2432f90
AdjustUnitFlankingBonusModifier::~AdjustUnitFlankingBonusModifier() {
    /* XP2 assembly
    0x2432f90: push   rbx
    0x2432f91: mov    rbx,rdi
    0x2432f94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432f99: mov    rdi,rbx
    0x2432f9c: pop    rbx
    0x2432f9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432f90);
}

// XP2 pending 0x24b9270
AdjustUnitFlankingBonusModifier::AdjustUnitFlankingBonusModifier() {
    /* XP2 assembly
    0x24b9270: push   rbx
    0x24b9271: mov    rbx,rdi
    0x24b9274: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b9279: mov    rax,QWORD PTR [rip+0x165b0e0]        # 3b14360 <vtable for GameEffects::Effects::AdjustUnitFlankingBonusModifier+0xd16e8>
    0x24b9280: add    rax,0x10
    0x24b9284: mov    QWORD PTR [rbx],rax
    0x24b9287: pop    rbx
    0x24b9288: ret
    */
    xp2::unimplemented(0x24b9270);
}

} // namespace xp2::GameEffects::Effects
