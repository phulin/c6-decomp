#include "GameEffects/Effects/AdjustPlayerNoOccupationPenalties.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234f500
const char * AdjustPlayerNoOccupationPenalties::GetTypeName() { return "EFFECT_ADJUST_PLAYER_NO_OCCUPATION_PENALTIES"; }

// Linux XP2 RVA 0x234f510
void AdjustPlayerNoOccupationPenalties::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
