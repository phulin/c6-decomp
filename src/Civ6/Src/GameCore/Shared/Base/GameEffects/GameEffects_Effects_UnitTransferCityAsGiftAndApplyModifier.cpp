#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitTransferCityAsGiftAndApplyModifier.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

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

// Linux XP2 RVA 0x2372220
bool UnitTransferCityAsGiftAndApplyModifier::Apply(GameEffects::UnitReference object) {
    if (object != nullptr && object->GetPlot() != nullptr) {
        GameCore::Player::Instance & pOwnerPlayer = GameCore::Player::Manager::GetInstance().EditPlayer(object->GetOwner());
        GameCore::Player::Instance & pCityPlayer = GameCore::Player::Manager::GetInstance().EditPlayer(object->GetPlot()->GetOwner());
        if (pCityPlayer.IsValid() && pOwnerPlayer.IsValid() && pCityPlayer.IsMinor() && pOwnerPlayer.IsMajor()) {
            GameCore::City::Instance * pCity = GameCore::City::CManager::EditCity(object->GetPlot()->GetCityAttributes().GetOwningCity());
            if (pCity != nullptr) {
                GameCore::City::Instance * newCity = GameCore::City::Manager::Transfer(pCity, pOwnerPlayer.GetID(), GameCore::CityTransferTypes::BY_GIFT);
                if (newCity != nullptr) {
                    if (!m_ModifierId.empty() && m_pGameEffects != nullptr) {
                        const GameEffects::AttachModifierResult result =
                            m_pGameEffects->GetModifierSystem().AttachModifier(GameEffects::MakeObject(newCity), m_ModifierId, true);
                        static_cast<void>(result);
                    }
                    return true;
                }
            }
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x23723b0
bool UnitTransferCityAsGiftAndApplyModifier::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x23723c0
bool GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier::SupportsRemove() const {
    return false;
}

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>> autoregUnitTransferCityAsGiftAndApplyModifier;

} // namespace
