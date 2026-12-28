#include "GameEffects/Requirements/PlayerHasCityOnEmergencyPlotContinent.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "RecycledIDContainer.inl"
#include "au/GameEffects/Requirements/PlayerHasCityOnEmergencyPlotContinent.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bc7f0
const char * PlayerHasCityOnEmergencyPlotContinent::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_CITY_ON_EMERGENCY_PLOT_CONTINENT"; }

// Linux XP2 RVA 0x23bc800
void PlayerHasCityOnEmergencyPlotContinent::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bc8c0
// Linux XP2 RVA 0x23bc920
PlayerHasCityOnEmergencyPlotContinent::~PlayerHasCityOnEmergencyPlotContinent() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bcaa0
void PlayerHasCityOnEmergencyPlotContinent::OnPlayerTurnStart(const GameEffects::PlayerReference & player) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject && subject->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x23bc810
bool PlayerHasCityOnEmergencyPlotContinent::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerTurnStartHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2413de0
        [this](GameCore::Player::Instance* const& player) {
            OnPlayerTurnStart(player);
        });
    return true;
}

// Linux XP2 RVA 0x23bc940
RequirementState PlayerHasCityOnEmergencyPlotContinent::Test() {
    auto& manager = GameCore::Emergency::Manager::Edit();
    const auto* context = GetContext()->QueryInterface<IEmergencyInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!context || !subject) return RequirementState::NotMet;
    const auto* emergency = manager.EditEmergency(context->GetEmergency());
    const auto* player = subject->GetPlayer();
    if (!emergency || !player) return RequirementState::NotMet;
    for (auto it = emergency->GetData(GameCore::Emergency::Instance::CITY_ID);
         it != emergency->GetDataEnd(); ++it) {
        const auto* plot = GameCore::Map::GetInstance().GetPlot(static_cast<int>(*it));
        if (!player->GetCities().HasCityOnContinent(plot->GetContinentType())) continue;
        for (const auto& city : player->GetCities()) {
            (void)city;
            return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasCityOnEmergencyPlotContinent.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent>> autoregPlayerHasCityOnEmergencyPlotContinent;
}
