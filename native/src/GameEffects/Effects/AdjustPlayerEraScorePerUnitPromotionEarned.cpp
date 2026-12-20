#include "GameEffects/Effects/AdjustPlayerEraScorePerUnitPromotionEarned.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a74b0
const char * AdjustPlayerEraScorePerUnitPromotionEarned::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_UNIT_PROMOTION_EARNED"; }

// Linux XP2 RVA 0x23a74c0
void AdjustPlayerEraScorePerUnitPromotionEarned::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
