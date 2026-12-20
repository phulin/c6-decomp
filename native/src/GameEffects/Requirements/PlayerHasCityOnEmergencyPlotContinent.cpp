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
    m_OnPlayerTurnStartHandle = parameters.GameEffects.GetSignals().OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2413de0
        [this](GameCore::Player::Instance* player) {
            OnPlayerTurnStart(player);
        });
    return true;
}

} // namespace GameEffects::Requirements
