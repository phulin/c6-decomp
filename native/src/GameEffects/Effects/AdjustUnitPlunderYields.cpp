#include "GameEffects/Effects/AdjustUnitPlunderYields.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235a050
const char * AdjustUnitPlunderYields::GetTypeName() { return "EFFECT_ADJUST_UNIT_PLUNDER_YIELDS"; }

// Linux XP2 RVA 0x235a060
void AdjustUnitPlunderYields::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
