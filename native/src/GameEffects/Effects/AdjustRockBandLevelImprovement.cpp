#include "GameEffects/Effects/AdjustRockBandLevelImprovement.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d6780
const char * AdjustRockBandLevelImprovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_ROCK_BAND_LEVEL_IMPROVEMENT"; }

// Linux XP2 RVA 0x23d6790
void AdjustRockBandLevelImprovement::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
