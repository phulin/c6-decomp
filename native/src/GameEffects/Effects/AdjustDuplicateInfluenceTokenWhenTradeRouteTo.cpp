#include "GameEffects/Effects/AdjustDuplicateInfluenceTokenWhenTradeRouteTo.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234b400
const char * AdjustDuplicateInfluenceTokenWhenTradeRouteTo::GetTypeName() { return "EFFECT_ADJUST_DUPLICATE_INFLUENCE_TOKEN_WHEN_TRADE_ROUTE_TO"; }

// Linux XP2 RVA 0x234b410
void AdjustDuplicateInfluenceTokenWhenTradeRouteTo::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
