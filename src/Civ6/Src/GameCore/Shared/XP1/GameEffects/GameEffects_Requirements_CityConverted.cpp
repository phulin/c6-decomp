#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityConverted.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b0010
const char* CityConverted::GetTypeName() {
    return "REQUIREMENT_CITY_CONVERTED";
}

// Linux XP2 RVA 0x23b0020
void CityConverted::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b0030
bool CityConverted::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityConvertedHandle = signals.OnCityConverted.Subscribe(
        // Linux XP2 RVA 0x240f330
        [this](
            const GameCore::Player::Instance* pkConvertingPlayer,
            const GameCore::Player::Instance* pkConvertedPlayer,
            const GameCore::City::Instance& city) {
            OnCityConverted(pkConvertingPlayer, pkConvertedPlayer, city);
        });
    return true;
}

// Linux XP2 RVA 0x23b00e0
// Linux XP2 RVA 0x23b0140
CityConverted::~CityConverted() {
    m_OnCityConvertedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b0160
RequirementState CityConverted::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (context && subject) {
        const auto* owner = context->GetPlayer();
        const auto* player = subject->GetPlayer();
        GameCore::Context::Globals::GetMap();
        owner->GetID();
        if (owner->GetDiplomacy().HasCityConvertedBy(player->GetID()))
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b01f0
void CityConverted::OnCityConverted(const GameCore::Player::Instance* pkConvertingPlayer,
                                    const GameCore::Player::Instance* pkConvertedPlayer,
                                    const GameCore::City::Instance& city) {
    const auto* ownerPlayer = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* opponentPlayer = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (opponentPlayer && opponentPlayer->GetID() == pkConvertingPlayer->GetID() && ownerPlayer &&
        ownerPlayer->GetID() == city.GetOwner()) {
        if (!pkConvertingPlayer->IsAtWarWith(pkConvertedPlayer->GetID())) {
            const auto& emergencyManager = GameCore::Emergency::Manager::Get();
            const auto religiousEmergencies = emergencyManager.GetPlayersEmergencies(ownerPlayer->GetID(), GameCore::EmergencyTypes::NO_EMERGENCY);
            bool isEmergencyTarget = false;
            for (const auto* const& emergency : religiousEmergencies) {
                const auto* const cityTarget = emergency->GetData(GameCore::Emergency::Instance::CITY_ID);
                if (cityTarget != nullptr && *cityTarget == city.GetID()) {
                    isEmergencyTarget = true;
                    break;
                }
            }
            if (!isEmergencyTarget) Invalidate();
        }
    }
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityConverted>> autoregCityConverted;

} // namespace
