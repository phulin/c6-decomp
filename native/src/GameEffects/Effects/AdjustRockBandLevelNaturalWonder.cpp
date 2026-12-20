#include "GameEffects/Effects/AdjustRockBandLevelNaturalWonder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d6980
const char * AdjustRockBandLevelNaturalWonder::GetTypeName() { return "EFFECT_ADJUST_UNIT_ROCK_BAND_LEVEL_NATURAL_WONDER"; }

// Linux XP2 RVA 0x23d6990
void AdjustRockBandLevelNaturalWonder::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
