#include "GameEffects/Effects/AdjustPlayerAlliancePointsForTradeModifier.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a58c0
const char * AdjustPlayerAlliancePointsForTradeModifier::GetTypeName() { return "EFFECT_ADJUST_ALLIANCE_POINTS_FOR_TRADE_MODIFIER"; }

// Linux XP2 RVA 0x23a58d0
void AdjustPlayerAlliancePointsForTradeModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
