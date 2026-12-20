#include "GameEffects/Effects/AdjustPlayerLevyDiscount.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234f340
const char * AdjustPlayerLevyDiscount::GetTypeName() { return "EFFECT_ADJUST_PLAYER_LEVY_DISCOUNT_PERCENT"; }

// Linux XP2 RVA 0x234f350
void AdjustPlayerLevyDiscount::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
