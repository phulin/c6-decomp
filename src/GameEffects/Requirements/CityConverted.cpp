#include "GameEffects/Requirements/CityConverted.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "Types/Vector.inl"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityConverted.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityConverted>> autoregCityConverted;
}
