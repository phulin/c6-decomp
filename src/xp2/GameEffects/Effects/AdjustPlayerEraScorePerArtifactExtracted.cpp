#include "xp2/GameEffects/Effects/AdjustPlayerEraScorePerArtifactExtracted.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a6080
const char * AdjustPlayerEraScorePerArtifactExtracted::GetTypeName() {
    /* XP2 assembly
    0x23a6080: lea    rax,[rip+0xaf8573]        # 2e9e5fa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8eca>
    0x23a6087: ret
    */
    xp2::unimplemented(0x23a6080);
}

// XP2 pending 0x23a6090
void AdjustPlayerEraScorePerArtifactExtracted::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a6090: ret
    */
    xp2::unimplemented(0x23a6090);
}

// XP2 pending 0x2436030
AdjustPlayerEraScorePerArtifactExtracted::~AdjustPlayerEraScorePerArtifactExtracted() {
    /* XP2 assembly
    0x2436030: push   rbx
    0x2436031: mov    rbx,rdi
    0x2436034: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436039: mov    rdi,rbx
    0x243603c: pop    rbx
    0x243603d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436030);
}

// XP2 pending 0x2587af0
AdjustPlayerEraScorePerArtifactExtracted::AdjustPlayerEraScorePerArtifactExtracted() {
    /* XP2 assembly
    0x2587af0: push   rbx
    0x2587af1: mov    rbx,rdi
    0x2587af4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2587af9: mov    rax,QWORD PTR [rip+0x1591018]        # 3b18b18 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted+0xc67e0>
    0x2587b00: add    rax,0x10
    0x2587b04: mov    QWORD PTR [rbx],rax
    0x2587b07: pop    rbx
    0x2587b08: ret
    */
    xp2::unimplemented(0x2587af0);
}

} // namespace xp2::GameEffects::Effects
