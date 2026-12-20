#include "GameEffects/Effects/PlayerAdjustFavorFromDelegations.hpp"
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

// Linux XP2 RVA 0x23dd4e0
const char * PlayerAdjustFavorFromDelegations::GetTypeName() { return "EFFECT_PLAYER_ADJUST_FAVOR_FROM_DELEGATIONS"; }

// Linux XP2 RVA 0x23dd4f0
void PlayerAdjustFavorFromDelegations::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
