#include "GameEffects/Effects/AdjustAnyonePlunderFavor.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cdb00
const char * AdjustAnyonePlunderFavor::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ANYONE_PLUNDER_FAVOR"; }

// Linux XP2 RVA 0x23cdb10
void AdjustAnyonePlunderFavor::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
