#include "GameEffects/Effects/AdjustPlayerEraScorePerCityReligionConversion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a61b0
const char * AdjustPlayerEraScorePerCityReligionConversion::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_CITY_RELIGION_CONVERSION"; }

// Linux XP2 RVA 0x23a61c0
void AdjustPlayerEraScorePerCityReligionConversion::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
