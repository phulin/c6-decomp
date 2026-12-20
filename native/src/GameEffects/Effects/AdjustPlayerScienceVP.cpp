#include "GameEffects/Effects/AdjustPlayerScienceVP.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d4b30
const char * AdjustPlayerScienceVP::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SCIENCE_VICTORY_POINTS"; }

// Linux XP2 RVA 0x23d4b40
void AdjustPlayerScienceVP::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
