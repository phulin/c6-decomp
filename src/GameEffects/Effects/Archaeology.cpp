#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/Effects/Archaeology.hpp"

#include "GameCore/Game/Archaeology.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23576a0
bool AdjustUnitExtractSeaArtifacts::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Extract = args.GetBooleanValue("Extract", false);
    return true;
}

// Linux XP2 RVA 0x2357700
bool AdjustUnitExtractSeaArtifacts::Apply(UnitReference unit) {
    unit->EditArchaeology().SetCanExtractSeaArtifacts(m_Extract);
    return true;
}

// Linux XP2 RVA 0x2357720
bool AdjustUnitExtractSeaArtifacts::Remove(UnitReference unit) {
    unit->EditArchaeology().SetCanExtractSeaArtifacts(!m_Extract);
    return true;
}

// Linux XP2 RVA 0x2357680
const char* AdjustUnitExtractSeaArtifacts::GetTypeName() { return "EFFECT_ADJUST_UNIT_EXTRACT_SEA_ARTIFACTS"; }

// Linux XP2 RVA 0x2357690
void AdjustUnitExtractSeaArtifacts::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
