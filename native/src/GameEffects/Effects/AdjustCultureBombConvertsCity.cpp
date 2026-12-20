#include "GameEffects/Effects/AdjustCultureBombConvertsCity.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2349db0
const char * AdjustCultureBombConvertsCity::GetTypeName() { return "EFFECT_ADJUST_CULTURE_BOMB_CONVERTS_CITY"; }

// Linux XP2 RVA 0x2349dc0
void AdjustCultureBombConvertsCity::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
