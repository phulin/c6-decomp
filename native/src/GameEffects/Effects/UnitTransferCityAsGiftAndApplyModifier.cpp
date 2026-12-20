#include "GameEffects/Effects/UnitTransferCityAsGiftAndApplyModifier.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23723c0
bool GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2372100
const char * UnitTransferCityAsGiftAndApplyModifier::GetTypeName() { return "EFFECT_UNIT_TRANSFER_CITY_AS_GIFT_AND_APPLY_MODIFIER"; }

// Linux XP2 RVA 0x2372110
void UnitTransferCityAsGiftAndApplyModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2372120
bool UnitTransferCityAsGiftAndApplyModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_pGameEffects = &parameters.GameEffects;
    m_ModifierId = args.GetStringValue("ModifierId", "");
    return true;
}

// Linux XP2 RVA 0x23723b0
bool UnitTransferCityAsGiftAndApplyModifier::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects
