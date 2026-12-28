#include "GameEffects/Requirements/PlayerHasScienceVP.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameEffects/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Message/Signal.inl"
#include "FixedPointT.inl"
#include "au/GameEffects/Requirements/PlayerHasScienceVP.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f3390
void PlayerHasScienceVP::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f3600
// Linux XP2 RVA 0x23f3660
PlayerHasScienceVP::~PlayerHasScienceVP() {
    m_OnScienceVPEarnedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23f3380
const char* PlayerHasScienceVP::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_SCIENCE_VICTORY_POINTS";
}

// Linux XP2 RVA 0x23f3520
bool PlayerHasScienceVP::OnInitialize(const RequirementParameters& parameters) {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!view) return false;

    m_PlayerId = view->GetPlayer()->GetID();
    if (m_PlayerId != GameCore::PlayerTypes::NO_PLAYER) {
        auto& signals = parameters.GameEffects.GetSignals();
        m_OnScienceVPEarnedEventHandle = signals.OnScienceVPChanged.Subscribe(
            // Linux XP2 RVA 0x241a7c0
            [this](GameCore::PlayerTypes player) {
                OnScienceVPEarned(player);
            });
    }
    return true;
}

// Linux XP2 RVA 0x23f3680
RequirementState PlayerHasScienceVP::Test() {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (view) {
        const auto* player = view->GetPlayer();
        if (player->GetStats().GetScienceVictoryPoints() >= player->GetStats().GetScienceVictoryPointsTotalNeeded()) {
            return RequirementState::AlwaysMet;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23f3700
void PlayerHasScienceVP::OnScienceVPEarned(GameCore::PlayerTypes player) {
    if (m_PlayerId == player) Invalidate();
}

// Linux XP2 RVA 0x23f33a0
bool PlayerHasScienceVP::GetProgress(int & current, int & total) const {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!view || !view->GetPlayer()) return false;
    current = view->GetPlayer()->GetStats().GetScienceVictoryPoints().AsInt();
    total = view->GetPlayer()->GetStats().GetScienceVictoryPointsTotalNeeded().AsInt();
    return true;
}


// Linux XP2 RVA 0x23f3440
void PlayerHasScienceVP::PushTextArguments(LocalizedString& str) const {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!view || !view->GetPlayer()) return;
    const int current = view->GetPlayer()->GetStats().GetScienceVictoryPoints().AsInt();
    const int total = view->GetPlayer()->GetStats().GetScienceVictoryPointsTotalNeeded().AsInt();
    str.PushArgument(current);
    str.NameArgument(str.GetArgumentCount(), "NumVictoryPoints");
    str.PushArgument(total);
    str.NameArgument(str.GetArgumentCount(), "TotalVictoryPoints");
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasScienceVP.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasScienceVP>> autoregPlayerHasScienceVP;
}
