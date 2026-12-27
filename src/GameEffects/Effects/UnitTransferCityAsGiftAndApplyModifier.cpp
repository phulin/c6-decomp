#include "GameEffects/Effects/UnitTransferCityAsGiftAndApplyModifier.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/AttachModifierResult.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/UnitTransferCityAsGiftAndApplyModifier.cpp.h"

// Linux XP2 RVA 0x23723c0
bool GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2372100
const char * UnitTransferCityAsGiftAndApplyModifier::GetTypeName() { return "EFFECT_UNIT_TRANSFER_CITY_AS_GIFT_AND_APPLY_MODIFIER"; }

// Linux XP2 RVA 0x2372110
void UnitTransferCityAsGiftAndApplyModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2372220
bool UnitTransferCityAsGiftAndApplyModifier::Apply(GameEffects::UnitReference object) {
    if (object == nullptr) {
        return false;
    }

    if (object->GetPlot() == nullptr) {
        return false;
    }

    GameCore::Player::Instance & recipient =
        GameCore::Player::Manager::GetInstance().EditPlayer(object->GetOwner());
    GameCore::Player::Instance & currentOwner =
        GameCore::Player::Manager::GetInstance().EditPlayer(object->GetPlot()->GetOwner());
    if (!currentOwner.IsValid() || !recipient.IsValid() || !currentOwner.IsMinor() || !recipient.IsMajor()) {
        return false;
    }

    GameCore::City::Instance * city = GameCore::City::CManager::EditCity(
        object->GetPlot()->GetCityAttributes().GetOwningCity());
    if (city == nullptr) {
        return false;
    }

    city = GameCore::City::Manager::Transfer(city, recipient.GetID(), GameCore::CityTransferTypes::BY_GIFT);
    if (city == nullptr) {
        return false;
    }

    if (!m_ModifierId.empty() && m_pGameEffects != nullptr) {
        const GameEffects::AttachModifierResult result =
            m_pGameEffects->GetModifierSystem().AttachModifier(GameEffects::MakeObject(city), m_ModifierId, true);
        static_cast<void>(result);
    }
    return true;
}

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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/UnitTransferCityAsGiftAndApplyModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>> autoregUnitTransferCityAsGiftAndApplyModifier;
}
