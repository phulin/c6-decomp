#include "xp2/GameEffects/Effects/AdjustUnitExtractSeaArtifacts.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2357680
const char * AdjustUnitExtractSeaArtifacts::GetTypeName() {
    /* XP2 assembly
    0x2357680: lea    rax,[rip+0xb41723]        # 2e98daa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x367a>
    0x2357687: ret
    */
    xp2::unimplemented(0x2357680);
}

// XP2 pending 0x2357690
void AdjustUnitExtractSeaArtifacts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357690: ret
    */
    xp2::unimplemented(0x2357690);
}

// XP2 pending 0x2432f70
AdjustUnitExtractSeaArtifacts::~AdjustUnitExtractSeaArtifacts() {
    /* XP2 assembly
    0x2432f70: push   rbx
    0x2432f71: mov    rbx,rdi
    0x2432f74: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432f79: mov    rdi,rbx
    0x2432f7c: pop    rbx
    0x2432f7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432f70);
}

// XP2 pending 0x24b8d10
AdjustUnitExtractSeaArtifacts::AdjustUnitExtractSeaArtifacts() {
    /* XP2 assembly
    0x24b8d10: push   rbx
    0x24b8d11: mov    rbx,rdi
    0x24b8d14: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b8d19: mov    rax,QWORD PTR [rip+0x1667240]        # 3b1ff60 <vtable for GameEffects::Effects::AdjustUnitExtractSeaArtifacts+0xdd388>
    0x24b8d20: add    rax,0x10
    0x24b8d24: mov    QWORD PTR [rbx],rax
    0x24b8d27: pop    rbx
    0x24b8d28: ret
    */
    xp2::unimplemented(0x24b8d10);
}

} // namespace xp2::GameEffects::Effects
