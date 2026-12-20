#include "GameEffects/Effects/AdjustUnitRaiding.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235ae40
const char * AdjustUnitRaiding::GetTypeName() { return "EFFECT_ADJUST_UNIT_RAIDING"; }

// Linux XP2 RVA 0x235ae50
void AdjustUnitRaiding::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
