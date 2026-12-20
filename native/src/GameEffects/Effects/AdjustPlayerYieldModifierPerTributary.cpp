#include "GameEffects/Effects/AdjustPlayerYieldModifierPerTributary.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2352c70
const char * AdjustPlayerYieldModifierPerTributary::GetTypeName() { return "EFFECT_ADJUST_PLAYER_YIELD_MODIFIER_PER_TRIBUTARY"; }

// Linux XP2 RVA 0x2352c80
void AdjustPlayerYieldModifierPerTributary::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
