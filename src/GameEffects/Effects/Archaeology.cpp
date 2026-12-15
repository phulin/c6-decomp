#include "GameEffects/Effects/Archaeology.hpp"

#include "GameCore/Game/Archaeology.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23576a0
bool AdjustUnitExtractSeaArtifacts::Initialize(std::optional<bool> argument) {
    extract = argument.value_or(false);
    return true;
}

// Linux XP2 RVA 0x2357700
bool AdjustUnitExtractSeaArtifacts::Apply(Simulation::Archaeology::Unit& unit) const {
    unit.SetCanExtractSeaArtifacts(extract);
    return true;
}

// Linux XP2 RVA 0x2357720
bool AdjustUnitExtractSeaArtifacts::Remove(Simulation::Archaeology::Unit& unit) const {
    unit.SetCanExtractSeaArtifacts(!extract);
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357680
const char* AdjustUnitExtractSeaArtifacts::GetTypeName() { return "EFFECT_ADJUST_UNIT_EXTRACT_SEA_ARTIFACTS"; }

// Linux XP2 RVA 0x2357690
void AdjustUnitExtractSeaArtifacts::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b8d10
void AdjustUnitExtractSeaArtifacts::Construct() {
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
    ::xp2::unimplemented(0x24b8d10);
}

} // namespace GameEffects::Effects
