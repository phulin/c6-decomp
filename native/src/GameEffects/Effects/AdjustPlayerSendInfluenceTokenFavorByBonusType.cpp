#include "GameEffects/Effects/AdjustPlayerSendInfluenceTokenFavorByBonusType.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23d4ed0
bool GameEffects::Effects::AdjustPlayerSendInfluenceTokenFavorByBonusType::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d4d90
const char * AdjustPlayerSendInfluenceTokenFavorByBonusType::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SEND_INFLUENCE_TOKEN_FAVOR_BY_BONUS_TYPE"; }

// Linux XP2 RVA 0x23d4da0
void AdjustPlayerSendInfluenceTokenFavorByBonusType::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
