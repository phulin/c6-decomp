#include "GameEffects/Effects/AdjustPlayerMaxWarmongerPercent.hpp"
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

// Linux XP2 RVA 0x234f420
const char * AdjustPlayerMaxWarmongerPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_MAX_WARMONGER_PERCENT"; }

// Linux XP2 RVA 0x234f430
void AdjustPlayerMaxWarmongerPercent::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
