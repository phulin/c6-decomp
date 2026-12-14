#include "xp2/GameEffects/Effects/AdjustPlayerEraScorePerScienceBuildingConstructed.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a6ff0
const char * AdjustPlayerEraScorePerScienceBuildingConstructed::GetTypeName() {
    /* XP2 assembly
    0x23a6ff0: lea    rax,[rip+0xaf78ae]        # 2e9e8a5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9175>
    0x23a6ff7: ret
    */
    xp2::unimplemented(0x23a6ff0);
}

// XP2 pending 0x23a7000
void AdjustPlayerEraScorePerScienceBuildingConstructed::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a7000: ret
    */
    xp2::unimplemented(0x23a7000);
}

// XP2 pending 0x24361d0
AdjustPlayerEraScorePerScienceBuildingConstructed::~AdjustPlayerEraScorePerScienceBuildingConstructed() {
    /* XP2 assembly
    0x24361d0: push   rbx
    0x24361d1: mov    rbx,rdi
    0x24361d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24361d9: mov    rdi,rbx
    0x24361dc: pop    rbx
    0x24361dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24361d0);
}

// XP2 pending 0x258c0d0
AdjustPlayerEraScorePerScienceBuildingConstructed::AdjustPlayerEraScorePerScienceBuildingConstructed() {
    /* XP2 assembly
    0x258c0d0: push   rbx
    0x258c0d1: mov    rbx,rdi
    0x258c0d4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258c0d9: mov    rax,QWORD PTR [rip+0x1579d40]        # 3b05e20 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed+0xb32c8>
    0x258c0e0: add    rax,0x10
    0x258c0e4: mov    QWORD PTR [rbx],rax
    0x258c0e7: pop    rbx
    0x258c0e8: ret
    */
    xp2::unimplemented(0x258c0d0);
}

} // namespace xp2::GameEffects::Effects
