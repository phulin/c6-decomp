#include "GameEffects/Effects/AdjustPlayerAlliancePointsForModifier.hpp"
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

// Linux XP2 RVA 0x23a57e0
const char * AdjustPlayerAlliancePointsForModifier::GetTypeName() { return "EFFECT_ADJUST_ALLIANCE_POINTS_FOR_MODIFIER"; }

// Linux XP2 RVA 0x23a57f0
void AdjustPlayerAlliancePointsForModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
