#include "GameEffects/Effects/AdjustPlayerOtherGovernmentIntolerance.hpp"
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

// Linux XP2 RVA 0x234f670
const char * AdjustPlayerOtherGovernmentIntolerance::GetTypeName() { return "EFFECT_ADJUST_PLAYER_OTHER_GOVERNMENT_INTOLERANCE"; }

// Linux XP2 RVA 0x234f680
void AdjustPlayerOtherGovernmentIntolerance::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
