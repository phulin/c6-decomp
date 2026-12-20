#include "GameEffects/Effects/AdjustPlayerFavorRefundForSuccessfulResolution.hpp"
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

// Linux XP2 RVA 0x23d3a20
bool GameEffects::Effects::AdjustPlayerFavorRefundForSuccessfulResolution::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d3820
const char * AdjustPlayerFavorRefundForSuccessfulResolution::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FAVOR_REFUND_FOR_SUCCESSFUL_RESOLUTION"; }

// Linux XP2 RVA 0x23d3830
void AdjustPlayerFavorRefundForSuccessfulResolution::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
