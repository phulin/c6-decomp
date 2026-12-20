#include "GameEffects/Effects/ActivateVolcanoes.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cc680
const char * ActivateVolcanoes::GetTypeName() { return "EFFECT_ACTIVATE_VOLCANOES"; }

// Linux XP2 RVA 0x23cc690
void ActivateVolcanoes::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
