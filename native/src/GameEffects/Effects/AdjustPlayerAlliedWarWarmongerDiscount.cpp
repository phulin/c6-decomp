#include "GameEffects/Effects/AdjustPlayerAlliedWarWarmongerDiscount.hpp"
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

// Linux XP2 RVA 0x234dfc0
const char * AdjustPlayerAlliedWarWarmongerDiscount::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALLIED_WAR_DISCOUNT"; }

// Linux XP2 RVA 0x234dfd0
void AdjustPlayerAlliedWarWarmongerDiscount::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
