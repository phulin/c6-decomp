#include "GameEffects/Effects/AdjustPlayerEraScorePerCivicBoost.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a62e0
const char * AdjustPlayerEraScorePerCivicBoost::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_CIVIC_BOOST"; }

// Linux XP2 RVA 0x23a62f0
void AdjustPlayerEraScorePerCivicBoost::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
