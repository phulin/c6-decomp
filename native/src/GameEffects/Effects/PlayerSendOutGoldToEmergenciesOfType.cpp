#include "GameEffects/Effects/PlayerSendOutGoldToEmergenciesOfType.hpp"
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

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dd6a0
const char * PlayerSendOutGoldToEmergenciesOfType::GetTypeName() { return "EFFECT_PLAYER_SEND_GOLD_TO_EMERGENCIES_OF_TYPE"; }

// Linux XP2 RVA 0x23dd6b0
void PlayerSendOutGoldToEmergenciesOfType::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
