#include "GameEffects/Effects/AdjustUnitExtractSeaArtifacts.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357680
const char * AdjustUnitExtractSeaArtifacts::GetTypeName() { return "EFFECT_ADJUST_UNIT_EXTRACT_SEA_ARTIFACTS"; }

// Linux XP2 RVA 0x2357690
void AdjustUnitExtractSeaArtifacts::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23576a0
bool AdjustUnitExtractSeaArtifacts::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Extract = args.GetBooleanValue("Extract", false);
    return true;
}

} // namespace GameEffects::Effects
