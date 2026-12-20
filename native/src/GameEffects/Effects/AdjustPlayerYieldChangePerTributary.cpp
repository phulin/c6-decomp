#include "GameEffects/Effects/AdjustPlayerYieldChangePerTributary.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23527f0
const char * AdjustPlayerYieldChangePerTributary::GetTypeName() { return "EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_TRIBUTARY"; }

// Linux XP2 RVA 0x2352800
void AdjustPlayerYieldChangePerTributary::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
