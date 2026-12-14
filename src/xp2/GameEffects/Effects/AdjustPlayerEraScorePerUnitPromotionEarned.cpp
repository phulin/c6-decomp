#include "xp2/GameEffects/Effects/AdjustPlayerEraScorePerUnitPromotionEarned.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a74b0
const char * AdjustPlayerEraScorePerUnitPromotionEarned::GetTypeName() {
    /* XP2 assembly
    0x23a74b0: lea    rax,[rip+0xaf74a1]        # 2e9e958 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9228>
    0x23a74b7: ret
    */
    xp2::unimplemented(0x23a74b0);
}

// XP2 pending 0x23a74c0
void AdjustPlayerEraScorePerUnitPromotionEarned::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a74c0: ret
    */
    xp2::unimplemented(0x23a74c0);
}

// XP2 pending 0x2436250
AdjustPlayerEraScorePerUnitPromotionEarned::~AdjustPlayerEraScorePerUnitPromotionEarned() {
    /* XP2 assembly
    0x2436250: push   rbx
    0x2436251: mov    rbx,rdi
    0x2436254: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436259: mov    rdi,rbx
    0x243625c: pop    rbx
    0x243625d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436250);
}

// XP2 pending 0x258d650
AdjustPlayerEraScorePerUnitPromotionEarned::AdjustPlayerEraScorePerUnitPromotionEarned() {
    /* XP2 assembly
    0x258d650: push   rbx
    0x258d651: mov    rbx,rdi
    0x258d654: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258d659: mov    rax,QWORD PTR [rip+0x1585108]        # 3b12768 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned+0xbf990>
    0x258d660: add    rax,0x10
    0x258d664: mov    QWORD PTR [rbx],rax
    0x258d667: pop    rbx
    0x258d668: ret
    */
    xp2::unimplemented(0x258d650);
}

} // namespace xp2::GameEffects::Effects
