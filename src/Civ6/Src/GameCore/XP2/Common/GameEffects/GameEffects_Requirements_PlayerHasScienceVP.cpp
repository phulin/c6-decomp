#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Requirements_PlayerHasScienceVP.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasScienceVP>> autoregPlayerHasScienceVP;
}
