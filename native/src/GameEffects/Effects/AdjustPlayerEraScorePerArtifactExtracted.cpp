#include "GameEffects/Effects/AdjustPlayerEraScorePerArtifactExtracted.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a6080
const char * AdjustPlayerEraScorePerArtifactExtracted::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_ARTIFACT_EXTRACTED"; }

// Linux XP2 RVA 0x23a6090
void AdjustPlayerEraScorePerArtifactExtracted::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
