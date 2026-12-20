#include "GameEffects/Effects/AdjustPlayerEraScore.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5c80
const char * AdjustPlayerEraScore::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_PRIDE_MOMENT"; }

// Linux XP2 RVA 0x23a5c90
void AdjustPlayerEraScore::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
