#include "GameEffects/Effects/PlayerAdjustFavorFromEmbassies.hpp"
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

// Linux XP2 RVA 0x23dd5c0
const char * PlayerAdjustFavorFromEmbassies::GetTypeName() { return "EFFECT_PLAYER_ADJUST_FAVOR_FROM_EMBASSIES"; }

// Linux XP2 RVA 0x23dd5d0
void PlayerAdjustFavorFromEmbassies::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
