#include "xp2/GameEffects/Effects/AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d35e0
const char * AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::GetTypeName() {
    /* XP2 assembly
    0x23d35e0: lea    rax,[rip+0xacfb01]        # 2ea30e8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd9b8>
    0x23d35e7: ret
    */
    xp2::unimplemented(0x23d35e0);
}

// XP2 pending 0x23d35f0
void AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d35f0: ret
    */
    xp2::unimplemented(0x23d35f0);
}

// XP2 pending 0x2437de0
AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::~AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR() {
    /* XP2 assembly
    0x2437de0: push   rbx
    0x2437de1: mov    rbx,rdi
    0x2437de4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437de9: mov    rdi,rbx
    0x2437dec: pop    rbx
    0x2437ded: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437de0);
}

// XP2 pending 0x25feab0
AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR() {
    /* XP2 assembly
    0x25feab0: push   rbx
    0x25feab1: mov    rbx,rdi
    0x25feab4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25feab9: mov    rax,QWORD PTR [rip+0x1522db0]        # 3b21870 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR+0xc6868>
    0x25feac0: add    rax,0x10
    0x25feac4: mov    QWORD PTR [rbx],rax
    0x25feac7: pop    rbx
    0x25feac8: ret
    */
    xp2::unimplemented(0x25feab0);
}

} // namespace xp2::GameEffects::Effects
