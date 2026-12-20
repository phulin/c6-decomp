#include "GameEffects/Effects/AdjustGameProperty.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234cb70
const char * AdjustGameProperty::GetTypeName() { return "EFFECT_ADJUST_GAME_PROPERTY"; }

// Linux XP2 RVA 0x234cb80
void AdjustGameProperty::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
