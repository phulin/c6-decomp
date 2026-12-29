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
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameEffects/Requirements/CityConverted.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b0020
void CityConverted::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b00e0
// Linux XP2 RVA 0x23b0140
CityConverted::~CityConverted() {
    m_OnCityConvertedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b0010
const char* CityConverted::GetTypeName() {
    return "REQUIREMENT_CITY_CONVERTED";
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

// Linux XP2 RVA 0x23b01f0
void CityConverted::OnCityConverted(const GameCore::Player::Instance* pkConvertingPlayer,
                                    const GameCore::Player::Instance* pkConvertedPlayer,
                                    const GameCore::City::Instance& city) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* owner = context->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    const auto* player = subject->GetPlayer();
    if (player && player->GetID() == pkConvertingPlayer->GetID() && owner &&
        owner->GetID() == city.GetOwner() && !pkConvertingPlayer->IsAtWarWith(pkConvertedPlayer->GetID())) {
        const auto emergencies = GameCore::Emergency::Manager::Get().GetPlayersEmergencies(
            owner->GetID(), GameCore::EmergencyTypes::NO_EMERGENCY);
        auto it = emergencies.begin();
        const auto end = emergencies.end();
        for (; it != end; ++it) {
            const auto* emergency = *it;
            const auto data = emergency->GetData(GameCore::Emergency::Instance::CITY_ID);
            if (data && *data == city.GetID()) return;
        }
        Invalidate();
    }
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityConverted>> autoregCityConverted;
}
